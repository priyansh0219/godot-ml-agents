#ifndef ACTION_BUFFERS_H
#define ACTION_BUFFERS_H

#include <godot_cpp/classes/ref_counted.hpp>
#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/variant/packed_float32_array.hpp>
#include <godot_cpp/variant/packed_int32_array.hpp>

namespace godot
{

    // Read-only buffers of actions exposed to GDScript
    class ActionBuffers : public RefCounted
    {
        GDCLASS(ActionBuffers, RefCounted)

    private:
        PackedFloat32Array continuous_actions;
        PackedInt32Array discrete_actions;

    protected:
        static void _bind_methods();

    public:
        ActionBuffers() = default;
        ~ActionBuffers() = default;

        // ContinuousActions (read-only in GDScript)
        void set_continuous_actions(const PackedFloat32Array &p_values);
        PackedFloat32Array get_continuous_actions() const;

        // DiscreteActions (read-only in GDScript)
        void set_discrete_actions(const PackedInt32Array &p_values);
        PackedInt32Array get_discrete_actions() const;
    };

}

#endif // ACTION_BUFFERS_H
