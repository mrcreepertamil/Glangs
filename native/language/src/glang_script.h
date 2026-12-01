#ifndef GLANG_SCRIPT_H
#define GLANG_SCRIPT_H

#include <godot_cpp/classes/script_extension.hpp>
#include <godot_cpp/core/class_db.hpp>

namespace godot {

// Initial ScriptExtension type registration.
// Source storage, compilation and ScriptInstance creation are not implemented yet.
class GlangScript : public ScriptExtension {
    GDCLASS(GlangScript, ScriptExtension)

protected:
    static void _bind_methods();

public:
    GlangScript() = default;
};

} // namespace godot

#endif
