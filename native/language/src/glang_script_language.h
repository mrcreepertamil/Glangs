#ifndef GLANG_SCRIPT_LANGUAGE_H
#define GLANG_SCRIPT_LANGUAGE_H

#include <godot_cpp/classes/script_language_extension.hpp>
#include <godot_cpp/core/class_db.hpp>

namespace godot {

// First API-availability probe for Glang's custom language runtime.
// The callbacks and parser are added in the next implementation stage.
class GlangScriptLanguage : public ScriptLanguageExtension {
    GDCLASS(GlangScriptLanguage, ScriptLanguageExtension)

protected:
    static void _bind_methods();

public:
    GlangScriptLanguage() = default;
};

} // namespace godot

#endif
