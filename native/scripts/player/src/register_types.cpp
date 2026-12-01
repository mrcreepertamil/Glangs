#include <godot_cpp/godot.hpp>

#include "glang_player_script.h"

using namespace godot;

void initialize_glang_player_script(ModuleInitializationLevel level) {
	if (level != MODULE_INITIALIZATION_LEVEL_SCENE) {
		return;
	}
	ClassDB::register_class<GlangPlayerScript>();
}

void uninitialize_glang_player_script(ModuleInitializationLevel level) {
	if (level != MODULE_INITIALIZATION_LEVEL_SCENE) {
		return;
	}
}

extern "C" {
GDExtensionBool GDE_EXPORT glang_player_script_init(
		GDExtensionInterfaceGetProcAddress get_proc_address,
		GDExtensionClassLibraryPtr library,
		GDExtensionInitialization *initialization) {
	GDExtensionBinding::InitObject init_obj(
			get_proc_address, library, initialization);
	init_obj.register_initializer(initialize_glang_player_script);
	init_obj.register_terminator(uninitialize_glang_player_script);
	init_obj.set_minimum_library_initialization_level(
			MODULE_INITIALIZATION_LEVEL_SCENE);
	return init_obj.init();
}
}
