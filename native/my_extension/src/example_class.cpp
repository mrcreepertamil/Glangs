#include "example_class.h"
#include <godot_cpp/core/class_db.hpp>

using namespace godot;

void NexulMonExample::_bind_methods() {
    ClassDB::bind_method(D_METHOD("get_message"), &NexulMonExample::get_message);
}

String NexulMonExample::get_message() const {
    return "Hello from NexulMon's C++ GDExtension!";
}
