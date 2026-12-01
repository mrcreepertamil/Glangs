#include "glang_player_script.h"

#include <godot_cpp/variant/utility_functions.hpp>

using namespace godot;

void GlangPlayerScript::_bind_methods() {
	ClassDB::bind_method(D_METHOD("get_status"), &GlangPlayerScript::get_status);
}

void GlangPlayerScript::_ready() {
	UtilityFunctions::print("Glang Player C++ package is running.");
}

String GlangPlayerScript::get_status() const {
	return "Glang Player package loaded";
}
