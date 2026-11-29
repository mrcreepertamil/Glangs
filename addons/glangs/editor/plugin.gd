@tool
extends EditorPlugin
## Completes common Godot C++ lifecycle declarations when Enter is pressed.

var _connected_editors: Dictionary = {}

const LIFECYCLE_SIGNATURES := {
	"void _ready()": "void _ready() override",
	"void _enter_tree()": "void _enter_tree() override",
	"void _exit_tree()": "void _exit_tree() override",
	"void _process(double delta)": "void _process(double delta) override",
	"void _physics_process(double delta)": "void _physics_process(double delta) override",
}

func _process(_delta: float) -> void:
	var script_editor := EditorInterface.get_script_editor()
	if script_editor == null:
		return

	var current_editor := script_editor.get_current_editor()
	if current_editor == null:
		return

	var base_editor := current_editor.get_base_editor()
	if base_editor is CodeEdit:
		var code_edit := base_editor as CodeEdit
		var editor_id := code_edit.get_instance_id()
		if not _connected_editors.has(editor_id):
			code_edit.gui_input.connect(_on_code_edit_gui_input.bind(code_edit))
			_connected_editors[editor_id] = weakref(code_edit)

	# Drop stale editor references so the tracking dictionary stays small.
	for editor_id in _connected_editors.keys():
		var editor_ref: WeakRef = _connected_editors[editor_id]
		if editor_ref.get_ref() == null:
			_connected_editors.erase(editor_id)


func _on_code_edit_gui_input(event: InputEvent, code_edit: CodeEdit) -> void:
	if not event is InputEventKey:
		return

	var key_event := event as InputEventKey
	if not key_event.pressed or key_event.echo:
		return
	if key_event.keycode != KEY_ENTER and key_event.keycode != KEY_KP_ENTER:
		return
	if key_event.ctrl_pressed or key_event.alt_pressed or key_event.meta_pressed:
		return

	var line_index := code_edit.get_caret_line()
	var original_line := code_edit.get_line(line_index)
	var trimmed_line := original_line.strip_edges()
	if not LIFECYCLE_SIGNATURES.has(trimmed_line):
		return

	var indentation := original_line.substr(0, original_line.length() - original_line.lstrip(" \t").length())
	var completed_signature: String = LIFECYCLE_SIGNATURES[trimmed_line]
	var replacement := completed_signature + " {\n" + indentation + "\t\n" + indentation + "}"

	code_edit.remove_text(line_index, 0, line_index, original_line.length())
	code_edit.insert_text_at_caret(indentation + replacement)
	code_edit.set_caret_line(line_index + 1)
	code_edit.set_caret_column(indentation.length() + 1)
	code_edit.accept_event()
