extends Control

@onready var result_label: Label = $ResultLabel


func _ready() -> void:
    result_label.text = "Checking NexulMon C++ GDExtension..."

    if not ClassDB.class_exists("NexulMonExample"):
        _show_failure(
            "FAIL: NexulMonExample is not registered.\n"
            + "Check the GDExtension manifest, Android library, "
            + "and Godot output log."
        )
        return

    var native_object: Object = ClassDB.instantiate("NexulMonExample")
    if native_object == null:
        _show_failure("FAIL: Godot found the class but could not create it.")
        return

    if not native_object.has_method("get_message"):
        _show_failure("FAIL: The native object has no get_message() method.")
        return

    var native_message := str(native_object.call("get_message"))
    result_label.text = (
        "PASS!\n\n"
        + "The NexulMon C++ GDExtension loaded.\n\n"
        + native_message
    )
    print("NEXULMON GDEXTENSION TEST: PASS")
    print(native_message)


func _show_failure(message: String) -> void:
    result_label.text = message
    push_error("NEXULMON GDEXTENSION TEST: " + message)
