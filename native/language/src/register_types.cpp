#include <godot_cpp/godot.hpp>
#include <godot_cpp/core/class_db.hpp>

#include "glang_script_language.h"
#include "glang_script.h"

using namespace godot;

void initialize_glang_language(ModuleInitializationLevel level) {
    if (level != MODULE_INITIALIZATION_LEVEL_SCENE) {
        return;
    }

    ClassDB::register_class<GlangScriptLanguage>();
    ClassDB::register_class<GlangScript>();
}

void uninitialize_glang_language(ModuleInitializationLevel) {
}

extern "C" {
GDExtensionBool GDE_EXPORT glang_language_init(
        GDExtensionInterfaceGetProcAddress get_proc_address,
        GDExtensionClassLibraryPtr library,
        GDExtensionInitialization *initialization) {
    GDExtensionBinding::InitObject init_obj(get_proc_address, library, initialization);
    init_obj.register_initializer(initialize_glang_language);
    init_obj.register_terminator(uninitialize_glang_language);
    init_obj.set_minimum_library_initialization_level(MODULE_INITIALIZATION_LEVEL_SCENE);
    return init_obj.init();
}
}
