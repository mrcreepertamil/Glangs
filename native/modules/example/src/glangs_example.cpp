#include "glangs_example.h"

#include <godot_cpp/variant/utility_functions.hpp>

using namespace godot;

void GlangsExample::_bind_methods() {
	ClassDB::bind_method(D_METHOD("get_message"), &GlangsExample::get_message);
	ClassDB::bind_method(D_METHOD("set_counter", "value"), &GlangsExample::set_counter);
	ClassDB::bind_method(D_METHOD("get_counter"), &GlangsExample::get_counter);
	ClassDB::bind_method(
			D_METHOD("increment_counter", "amount"),
			&GlangsExample::increment_counter,
			DEFVAL(1));
	ClassDB::bind_method(D_METHOD("reset_counter"), &GlangsExample::reset_counter);
	ClassDB::bind_method(D_METHOD("get_lifecycle_state"), &GlangsExample::get_lifecycle_state);

	ADD_PROPERTY(PropertyInfo(Variant::INT, "counter"), "set_counter", "get_counter");
	ADD_SIGNAL(MethodInfo("counter_changed", PropertyInfo(Variant::INT, "value")));
}

void GlangsExample::_enter_tree() {
	entered_tree = true;
	set_process(true);
	UtilityFunctions::print("Glangs C++ lifecycle: _enter_tree()");
}

void GlangsExample::_ready() {
	ready = true;
	UtilityFunctions::print("Glangs C++ lifecycle: _ready()");
}

void GlangsExample::_process(double delta) {
	process_calls++;
}

void GlangsExample::_exit_tree() {
	exited_tree = true;
	UtilityFunctions::print("Glangs C++ lifecycle: _exit_tree()");
}

String GlangsExample::get_message() const {
	return "Hello from a separately compiled Glangs C++ module!";
}

void GlangsExample::set_counter(int64_t value) {
	if (counter == value) {
		return;
	}
	counter = value;
	emit_signal("counter_changed", counter);
}

int64_t GlangsExample::get_counter() const {
	return counter;
}

int64_t GlangsExample::increment_counter(int64_t amount) {
	set_counter(counter + amount);
	return counter;
}

void GlangsExample::reset_counter() {
	set_counter(0);
}

Dictionary GlangsExample::get_lifecycle_state() const {
	Dictionary state;
	state["entered_tree"] = entered_tree;
	state["ready"] = ready;
	state["process_calls"] = process_calls;
	state["exited_tree"] = exited_tree;
	return state;
}
