#include "mlagents_manager.h"
#include "mlagent.h"

#include "../protobuf/grpc_client.h"
#include "../protobuf/proto_structs.h"

#include <godot_cpp/classes/engine.hpp>
#include <godot_cpp/classes/scene_tree.hpp>
#include <godot_cpp/classes/window.hpp>
#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/core/memory.hpp>
#include <godot_cpp/variant/utility_functions.hpp>

using namespace godot;

MLAgentsManager *MLAgentsManager::singleton = nullptr;

void MLAgentsManager::_bind_methods()
{
    ClassDB::bind_method(D_METHOD("register_agent", "agent"), &MLAgentsManager::register_agent);
    ClassDB::bind_method(D_METHOD("unregister_agent_by_id", "agent_id"), &MLAgentsManager::unregister_agent_by_id);
    ClassDB::bind_method(D_METHOD("get_agent_count"), &MLAgentsManager::get_agent_count);
    ClassDB::bind_method(D_METHOD("get_agents"), &MLAgentsManager::get_agents);
    ClassDB::bind_method(D_METHOD("step"), &MLAgentsManager::step);
}

MLAgentsManager::MLAgentsManager()
{
    // Keep a C++ singleton pointer for quick access from native code
    singleton = this;

    _connect_frame_signal();
}

MLAgentsManager::~MLAgentsManager()
{
    if (singleton == this)
    {
        singleton = nullptr;
    }

    _disconnect_frame_signal();
}

MLAgentsManager *MLAgentsManager::get_singleton()
{
    return singleton;
}

int MLAgentsManager::register_agent(MLAgent *p_agent)
{
    if (!p_agent)
    {
        return -1;
    }
    for (int i = 0; i < agents.size(); i++)
    {
        if (agents[i] == p_agent)
        {
            // already registered, return existing id
            auto it = m_agent_ids.find(p_agent);
            return it != m_agent_ids.end() ? it->second : -1;
        }
    }
    agents.push_back(p_agent);
    int assigned_id = m_next_agent_id++;
    m_agent_ids[p_agent] = assigned_id;
    m_id_to_agent[assigned_id] = p_agent;
    return assigned_id;
}

void MLAgentsManager::unregister_agent_by_id(int agent_id)
{
    if (agent_id < 0)
        return;
    auto itptr = m_id_to_agent.find(agent_id);
    if (itptr == m_id_to_agent.end())
        return;
    MLAgent *p_agent = itptr->second;
    // Remove from vector
    for (int i = 0; i < agents.size(); i++)
    {
        if (agents[i] == p_agent)
        {
            agents.remove_at(i);
            break;
        }
    }
    // Erase maps
    m_id_to_agent.erase(itptr);
    m_agent_ids.erase(p_agent);
}

int32_t MLAgentsManager::get_agent_count() const
{
    return agents.size();
}

Array MLAgentsManager::get_agents() const
{
    Array a;
    a.resize(agents.size());
    for (int i = 0; i < agents.size(); i++)
    {
        a[i] = agents[i];
    }
    return a;
}

void MLAgentsManager::step()
{
    // Lazy-initialize the gRPC client and send Init once using the first agent's model props
    if (!m_initialized)
    {
        if (agents.is_empty())
        {
            return; // nothing to initialize yet
        }

        // Build InitProps from first agent
        MLAgent *first = agents[0];
        GDMLAgentInitProps init{};
        init.num_agents = agents.size();
        init.inputs = first->get_inputs();
        init.hiddens = first->get_hiddens();
        init.num_cont_actions = first->get_num_cont_actions();
        init.disc_actions = first->get_num_disc_actions();

        if (!m_client)
        {
            // TODO: Make endpoint configurable; use localhost default for now
            // m_client = std::make_unique<AgentClient>(std::string("127.0.0.1:50051"));
        }

        m_client->GDMLAgentsInit(init);
        m_initialized = true;
    }

    // TODO: Build StepProps per agent, call Step, and dispatch actions back to agents
}

void MLAgentsManager::_on_process_frame()
{
    step();
}

void MLAgentsManager::_connect_frame_signal()
{
    if (!Engine::get_singleton())
        return;

    MainLoop *ml = Engine::get_singleton()->get_main_loop();
    if (!ml)
        return;

    SceneTree *tree = Object::cast_to<SceneTree>(ml);
    if (!tree)
        return;

    // Connect to the per-frame signal once.
    if (!tree->is_connected("process_frame", callable_mp(this, &MLAgentsManager::_on_process_frame)))
    {
        tree->connect("process_frame", callable_mp(this, &MLAgentsManager::_on_process_frame));
    }
}

void MLAgentsManager::_disconnect_frame_signal()
{
    if (!Engine::get_singleton())
        return;

    MainLoop *ml = Engine::get_singleton()->get_main_loop();
    if (!ml)
        return;

    SceneTree *tree = Object::cast_to<SceneTree>(ml);
    if (!tree)
        return;

    if (tree->is_connected("process_frame", callable_mp(this, &MLAgentsManager::_on_process_frame)))
    {
        tree->disconnect("process_frame", callable_mp(this, &MLAgentsManager::_on_process_frame));
    }
}

void MLAgentsManager::end_agent_episode_by_id(int agent_id)
{
    if (!m_client)
        return;
    if (agent_id < 0)
        return;
    m_client->EndAgentEpisode(agent_id);
}
