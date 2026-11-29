class_name Glangs
extends RefCounted
## Small runtime helper for loading compiled C++ GDExtension modules.
##
## A module path must point to its .gdextension descriptor, not directly to
## the .so/.dll/.dylib file.

static func load_module(extension_path: String) -> int:
	if extension_path.is_empty():
		return ERR_INVALID_PARAMETER

	var absolute_path := _to_absolute_path(extension_path)
	if not FileAccess.file_exists(extension_path) and not FileAccess.file_exists(absolute_path):
		push_error("Glangs: GDExtension descriptor not found: " + extension_path)
		return ERR_FILE_NOT_FOUND

	return GDExtensionManager.load_extension(absolute_path)


static func is_module_loaded(extension_path: String) -> bool:
	if extension_path.is_empty():
		return false
	return GDExtensionManager.is_extension_loaded(_to_absolute_path(extension_path))


static func unload_module(extension_path: String) -> int:
	if extension_path.is_empty():
		return ERR_INVALID_PARAMETER
	return GDExtensionManager.unload_extension(_to_absolute_path(extension_path))


static func _to_absolute_path(path: String) -> String:
	if path.begins_with("res://") or path.begins_with("user://"):
		return ProjectSettings.globalize_path(path)
	return path
