#include "glangs_example.h"

#include <godot_cpp/variant/utility_functions.hpp>

using namespace godot;

void GlangsExample::_bind_methods() {
	ClassDB::bind_method(D_METHOD("get_message"), &GlangsExample::get_message);
}

void GlangsExample::_ready() {
	UtilityFunctions::print("Glangs: the example C++ module is running.");
}

String GlangsExample::get_message() const {
	return "Hello from a separately compiled Glangs C++ module!";
}
