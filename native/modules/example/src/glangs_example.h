#ifndef GLANGS_EXAMPLE_H
#define GLANGS_EXAMPLE_H

#include <godot_cpp/classes/node.hpp>
#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/variant/string.hpp>

namespace godot {

class GlangsExample : public Node {
	GDCLASS(GlangsExample, Node)

protected:
	static void _bind_methods();
	void _ready() override;

public:
	String get_message() const;
};

} // namespace godot

#endif
