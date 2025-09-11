#ifndef MLAGENTS_MANAGER_H
#define MLAGENTS_MANAGER_H

#include <godot_cpp/classes/object.hpp>
#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/templates/vector.hpp>
#include <godot_cpp/variant/array.hpp>
#include <godot_cpp/classes/scene_tree.hpp>
#include <memory>
#include <unordered_map>

// Forward declare the global AgentClient type from the gRPC client
class AgentClient;

namespace godot
{

    class MLAgent; // forward declaration

    class MLAgentsManager : public Object
    {
        GDCLASS(MLAgentsManager, Object)

    private:
        static MLAgentsManager *singleton;
        Vector<MLAgent *> agents;

        // One-time init state and client
        bool m_initialized = false;
        std::unique_ptr<AgentClient> m_client;

        void _on_process_frame();
        void _connect_frame_signal();
        void _disconnect_frame_signal();

    protected:
        static void _bind_methods();

    public:
        MLAgentsManager();
        ~MLAgentsManager();

        static MLAgentsManager *get_singleton();

        int register_agent(MLAgent *p_agent);
        void unregister_agent_by_id(int agent_id);

        int32_t get_agent_count() const;
        Array get_agents() const;

        // Called every frame (connected to SceneTree::process_frame)
        void step();

        // End episode API (id-based)
        void end_agent_episode_by_id(int agent_id);

    private:
        // ID management
        int m_next_agent_id = 0;
        std::unordered_map<MLAgent *, int> m_agent_ids;   // pointer -> id
        std::unordered_map<int, MLAgent *> m_id_to_agent; // id -> pointer
    };

} // namespace godot

#endif // MLAGENTS_MANAGER_H
