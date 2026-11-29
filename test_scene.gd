extends Control

@onready var result_label: Label = $ResultLabel
var _last_counter_signal: int = -1

func _ready() -> void:
	result_label.text = "Checking Glangs C++ modules..."

	if not ClassDB.class_exists("NexulMonExample"):
		_show_failure("FAIL: NexulMonExample is not registered.")
		return
	var core_object: Object = ClassDB.instantiate("NexulMonExample")
	if core_object == null or not core_object.has_method("get_message"):
		_show_failure("FAIL: Could not create the core C++ test object.")
		return
	var core_message := str(core_object.call("get_message"))

	if not ClassDB.class_exists("GlangsExample"):
		_show_failure("FAIL: GlangsExample is not registered. Check its .gdextension and library.")
		return
	var module_node := ClassDB.instantiate("GlangsExample") as Node
	if module_node == null:
		_show_failure("FAIL: Could not instantiate GlangsExample.")
		return
	add_child(module_node)
	if not module_node.has_method("get_message"):
		_show_failure("FAIL: GlangsExample has no get_message() method.")
		return

	var lifecycle_state: Dictionary = module_node.call("get_lifecycle_state")
	if not bool(lifecycle_state.get("entered_tree", false)):
		_show_failure("FAIL: C++ _enter_tree() was not called.")
		return
	if not bool(lifecycle_state.get("ready", false)):
		_show_failure("FAIL: C++ _ready() was not called.")
		return

	module_node.connect("counter_changed", Callable(self, "_on_glangs_counter_changed"))
	module_node.set("counter", 5)
	if int(module_node.get("counter")) != 5:
		_show_failure("FAIL: The C++ counter property did not store its value.")
		return
	var incremented := int(module_node.call("increment_counter", 3))
	if incremented != 8 or _last_counter_signal != 8:
		_show_failure("FAIL: C++ method call or counter_changed signal failed.")
		return
	var default_increment := int(module_node.call("increment_counter"))
	if default_increment != 9:
		_show_failure("FAIL: The C++ method default argument did not work.")
		return
	module_node.call("reset_counter")
	if int(module_node.get("counter")) != 0:
		_show_failure("FAIL: reset_counter() failed.")
		return
	var module_message := str(module_node.call("get_message"))

	# Let an idle frame pass so Godot can call the native _process().
	await get_tree().process_frame
	await get_tree().process_frame
	lifecycle_state = module_node.call("get_lifecycle_state")
	if int(lifecycle_state.get("process_calls", 0)) < 1:
		_show_failure("FAIL: C++ _process() was not called.")
		return

	# Removing the node invokes _exit_tree() without freeing the object.
	remove_child(module_node)
	lifecycle_state = module_node.call("get_lifecycle_state")
	if not bool(lifecycle_state.get("exited_tree", false)):
		_show_failure("FAIL: C++ _exit_tree() was not called.")
		return

	if not ClassDB.class_exists("GlangsTemplateNode"):
		_show_failure("FAIL: GlangsTemplateNode is not registered. Check the template library.")
		return
	var template_node := ClassDB.instantiate("GlangsTemplateNode") as Node
	if template_node == null:
		_show_failure("FAIL: Could not instantiate GlangsTemplateNode.")
		return
	add_child(template_node)
	template_node.set("value", 42)
	if int(template_node.get("value")) != 42:
		_show_failure("FAIL: The template C++ property did not work.")
		return
	var template_message := str(template_node.call("describe"))

	result_label.text = (
		"GLANGS C++ MODULE TEST: PASS!\n\n"
		+ core_message + "\n\n"
		+ module_message + "\n\n"
		+ "Properties, methods, default arguments and signals: PASS\n"
		+ "C++ _enter_tree(), _ready(), _process(), _exit_tree(): PASS\n\n"
		+ template_message
	)
	print("GLANGS C++ MODULE TEST: PASS")
	print(core_message)
	print(module_message)
	print("C++ Node lifecycle callbacks: PASS")
	print(template_message)

func _on_glangs_counter_changed(value: int) -> void:
	_last_counter_signal = value

func _show_failure(message: String) -> void:
	result_label.text = message
	push_error("GLANGS C++ MODULE TEST: " + message)
