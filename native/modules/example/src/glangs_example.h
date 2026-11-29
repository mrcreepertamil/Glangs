#ifndef GLANGS_EXAMPLE_H
#define GLANGS_EXAMPLE_H

#include <cstdint>

#include <godot_cpp/classes/node.hpp>
#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/variant/dictionary.hpp>
#include <godot_cpp/variant/string.hpp>

namespace godot {

class GlangsExample : public Node {
	GDCLASS(GlangsExample, Node)

private:
	int64_t counter = 0;
	int64_t process_calls = 0;
	bool entered_tree = false;
	bool ready = false;
	bool exited_tree = false;

protected:
	static void _bind_methods();

public:
	void _enter_tree() override;
	void _ready() override;
	void _process(double delta) override;
	void _exit_tree() override;

	String get_message() const;
	void set_counter(int64_t value);
	int64_t get_counter() const;
	int64_t increment_counter(int64_t amount = 1);
	void reset_counter();
	Dictionary get_lifecycle_state() const;
};

} // namespace godot

#endif
