extends Control

@onready var result_label: Label = $ResultLabel


func _ready() -> void:
	result_label.text = "Checking Glangs C++ modules..."

	if not ClassDB.class_exists("NexulMonExample"):
		_show_failure(
			"FAIL: NexulMonExample is not registered.\n"
			+ "Check the core GDExtension manifest and Android library."
		)
		return

	var core_object: Object = ClassDB.instantiate("NexulMonExample")
	if core_object == null or not core_object.has_method("get_message"):
		_show_failure("FAIL: Could not create the core C++ test object.")
		return

	var core_message := str(core_object.call("get_message"))

	if not ClassDB.class_exists("GlangsExample"):
		_show_failure(
			"FAIL: GlangsExample is not registered.\n"
			+ "Check native/modules/example/glangs_example.gdextension "
			+ "and its compiled library."
		)
		return

	var module_node := ClassDB.instantiate("GlangsExample") as Node
	if module_node == null:
		_show_failure("FAIL: Godot found GlangsExample but could not create it.")
		return

	add_child(module_node)
	if not module_node.has_method("get_message"):
		_show_failure("FAIL: The example module has no get_message() method.")
		return

	var module_message := str(module_node.call("get_message"))
	result_label.text = (
		"GLANGS C++ MODULE TEST: PASS!\n\n"
		+ core_message + "\n\n"
		+ module_message
	)
	print("GLANGS C++ MODULE TEST: PASS")
	print(core_message)
	print(module_message)


func _show_failure(message: String) -> void:
	result_label.text = message
	push_error("GLANGS C++ MODULE TEST: " + message)
