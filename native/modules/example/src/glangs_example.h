#ifndef GLANGS_EXAMPLE_H
#define GLANGS_EXAMPLE_H

#include <cstdint>

#include <godot_cpp/classes/node.hpp>
#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/variant/string.hpp>

namespace godot {

class GlangsExample : public Node {
	GDCLASS(GlangsExample, Node)

private:
	int64_t counter = 0;

protected:
	static void _bind_methods();
	void _ready() override;

public:
	String get_message() const;

	void set_counter(int64_t value);
	int64_t get_counter() const;
	int64_t increment_counter(int64_t amount = 1);
	void reset_counter();
};

} // namespace godot

#endif
