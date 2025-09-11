#ifndef VECTOR_SENSOR_H
#define VECTOR_SENSOR_H

#include <godot_cpp/classes/ref_counted.hpp>
#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/variant/packed_vector3_array.hpp>
#include <godot_cpp/variant/vector3.hpp>

namespace godot
{

    // A simple container for a list of Vector3 observations that GDScript can append to.
    class VectorSensor : public RefCounted
    {
        GDCLASS(VectorSensor, RefCounted)

    private:
        PackedVector3Array values;

    protected:
        static void _bind_methods();

    public:
        VectorSensor() = default;
        ~VectorSensor() = default;

        // Adds a Vector3 to the internal array.
        void add(const Vector3 &p_value);
        // Clears the stored values.
        void clear();

        // Read-only in GDScript via property getter.
        PackedVector3Array get_values() const;
    };

} // namespace godot

#endif // VECTOR_SENSOR_H
