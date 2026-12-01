#ifndef GLANG_PLAYER_SCRIPT_H
#define GLANG_PLAYER_SCRIPT_H

#include <godot_cpp/classes/node.hpp>
#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/variant/string.hpp>

namespace godot {

class GlangPlayerScript : public Node {
	GDCLASS(GlangPlayerScript, Node)

protected:
	static void _bind_methods();

public:
	void _ready() override;
	String get_status() const;
};

} // namespace godot

#endif
