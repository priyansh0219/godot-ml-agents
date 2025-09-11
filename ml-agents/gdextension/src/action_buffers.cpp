#include "action_buffers.h"

using namespace godot;

void ActionBuffers::_bind_methods()
{
    // Read-only property exposure for GDScript: bind only getters.
    ClassDB::bind_method(D_METHOD("get_continuous_actions"), &ActionBuffers::get_continuous_actions);
    ADD_PROPERTY(PropertyInfo(Variant::PACKED_FLOAT32_ARRAY, "ContinuousActions"), "", "get_continuous_actions");

    ClassDB::bind_method(D_METHOD("get_discrete_actions"), &ActionBuffers::get_discrete_actions);
    ADD_PROPERTY(PropertyInfo(Variant::PACKED_INT32_ARRAY, "DiscreteActions"), "", "get_discrete_actions");
}

// Floats
void ActionBuffers::set_continuous_actions(const PackedFloat32Array &p_values) { continuous_actions = p_values; }
PackedFloat32Array ActionBuffers::get_continuous_actions() const { return continuous_actions; }

// Ints
void ActionBuffers::set_discrete_actions(const PackedInt32Array &p_values) { discrete_actions = p_values; }
PackedInt32Array ActionBuffers::get_discrete_actions() const { return discrete_actions; }
