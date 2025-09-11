#include "vector_sensor.h"

using namespace godot;

void VectorSensor::_bind_methods()
{
    ClassDB::bind_method(D_METHOD("add", "value"), &VectorSensor::add);
    ClassDB::bind_method(D_METHOD("clear"), &VectorSensor::clear);
    ClassDB::bind_method(D_METHOD("get_values"), &VectorSensor::get_values);

    ADD_PROPERTY(PropertyInfo(Variant::PACKED_VECTOR3_ARRAY, "values"), "", "get_values");
}

void VectorSensor::add(const Vector3 &p_value)
{
    values.push_back(p_value);
}

void VectorSensor::clear()
{
    values.resize(0);
}

PackedVector3Array VectorSensor::get_values() const
{
    return values;
}
