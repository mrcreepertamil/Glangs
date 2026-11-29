#include "glangs_template.h"

#include <godot_cpp/variant/utility_functions.hpp>

using namespace godot;

void GlangsTemplateNode::_bind_methods() {
	ClassDB::bind_method(D_METHOD("set_value", "new_value"), &GlangsTemplateNode::set_value);
	ClassDB::bind_method(D_METHOD("get_value"), &GlangsTemplateNode::get_value);
	ClassDB::bind_method(D_METHOD("describe"), &GlangsTemplateNode::describe);
	ADD_PROPERTY(PropertyInfo(Variant::INT, "value"), "set_value", "get_value");
}

void GlangsTemplateNode::_ready() {
	UtilityFunctions::print("Glangs template module loaded successfully.");
}

void GlangsTemplateNode::set_value(int64_t new_value) {
	value = new_value;
}

int64_t GlangsTemplateNode::get_value() const {
	return value;
}

String GlangsTemplateNode::describe() const {
	return "GlangsTemplateNode is a native C++ Node.";
}
