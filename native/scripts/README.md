# Glang C++ script packages

This folder is the first step toward project-authored C++ scripts.

For now, each package is compiled ahead of time into an Android ARM64 GDExtension. A package registers a named Godot class (usually a Node subclass). It is not yet a C++ file that Godot can attach as a Script resource.

## Package layout

Each package has:
- glang_script.json: package metadata (class name, base type, source, and entry symbol).
- SConstruct: Android ARM64 build definition using the shared native/godot-cpp checkout.
- A .gdextension descriptor.
- C++ source and registration files.

The CI workflow builds every immediate child folder containing an SConstruct file and uploads the resulting shared libraries.

## Example

See the Player package README. After building and including its library and descriptor in a Godot project, load the descriptor with GDExtensionManager.load_extension(). The registered GlangPlayerScript class can then be created as a native Godot class.

## Current limitation

This package format is a bridge toward the full language integration. It does not yet implement ScriptLanguageExtension, ScriptExtension, arbitrary script instances, or direct Inspector attachment of C++ files. Those require a separate runtime and editor integration layer.
