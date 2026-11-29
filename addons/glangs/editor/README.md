# Glangs C++ Enter Completion

This editor plugin adds a small productivity feature for Godot C++ code.

## Enable

The plugin is enabled by default in this project through `project.godot`. In another project, copy this folder to `res://addons/glangs/editor/`, then enable **Glangs C++ Enter Completion** in Project > Project Settings > Plugins.

## Use

Type one of these declarations in the Godot script editor and press Enter:

- `void _ready()`
- `void _enter_tree()`
- `void _exit_tree()`
- `void _process(double delta)`
- `void _physics_process(double delta)`

Glangs adds `override`, inserts braces and places the caret inside the function body. Other lines keep the editor's normal Enter behavior.

This is editor-side convenience only. It does not implement the C++ ScriptLanguageExtension or compile arbitrary C++ scripts.
