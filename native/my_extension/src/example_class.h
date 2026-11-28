#ifndef NEXULMON_EXAMPLE_CLASS_H
#define NEXULMON_EXAMPLE_CLASS_H

#include <godot_cpp/classes/ref_counted.hpp>
#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/variant/string.hpp>

namespace godot {

class NexulMonExample : public RefCounted {
    GDCLASS(NexulMonExample, RefCounted)

protected:
    static void _bind_methods();

public:
    String get_message() const;
};

} // namespace godot

#endif
