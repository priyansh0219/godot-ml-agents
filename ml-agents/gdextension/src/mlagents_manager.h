#ifndef MLAGENTS_MANAGER_H
#define MLAGENTS_MANAGER_H

#include <godot_cpp/classes/object.hpp>
#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/templates/vector.hpp>
#include <godot_cpp/variant/array.hpp>
#include <godot_cpp/classes/scene_tree.hpp>

namespace godot
{

    class MLAgent; // forward declaration

    class MLAgentsManager : public Object
    {
        GDCLASS(MLAgentsManager, Object)

    private:
        static MLAgentsManager *singleton;
        Vector<MLAgent *> agents;

        void _on_process_frame();
        void _connect_frame_signal();
        void _disconnect_frame_signal();

    protected:
        static void _bind_methods();

    public:
        MLAgentsManager();
        ~MLAgentsManager();

        static MLAgentsManager *get_singleton();

        void register_agent(MLAgent *p_agent);
        void unregister_agent(MLAgent *p_agent);

        int32_t get_agent_count() const;
        Array get_agents() const;

        // Called every frame (connected to SceneTree::process_frame)
        void step();
    };

} // namespace godot

#endif // MLAGENTS_MANAGER_H
