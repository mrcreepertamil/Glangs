#ifndef GLANGS_TEMPLATE_H
#define GLANGS_TEMPLATE_H

#include <cstdint>

#include <godot_cpp/classes/node.hpp>
#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/variant/string.hpp>

namespace godot {

class GlangsTemplateNode : public Node {
	GDCLASS(GlangsTemplateNode, Node)

private:
	int64_t value = 0;

protected:
	static void _bind_methods();

public:
	void _ready() override;

	void set_value(int64_t new_value);
	int64_t get_value() const;
	String describe() const;
};

} // namespace godot

#endif
