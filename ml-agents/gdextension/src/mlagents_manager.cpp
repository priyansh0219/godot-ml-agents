#include "mlagents_manager.h"
#include "mlagent.h"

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
    ClassDB::bind_method(D_METHOD("unregister_agent", "agent"), &MLAgentsManager::unregister_agent);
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

void MLAgentsManager::register_agent(MLAgent *p_agent)
{
    if (!p_agent)
    {
        return;
    }
    for (int i = 0; i < agents.size(); i++)
    {
        if (agents[i] == p_agent)
        {
            return; // already registered
        }
    }
    agents.push_back(p_agent);
}

void MLAgentsManager::unregister_agent(MLAgent *p_agent)
{
    if (!p_agent)
    {
        return;
    }
    for (int i = 0; i < agents.size(); i++)
    {
        if (agents[i] == p_agent)
        {
            agents.remove_at(i);
            break;
        }
    }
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
    // Per-frame tick for MLAgents. For now, just a placeholder to show it runs.
    // In the future, you can iterate agents and drive inference or training steps.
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
