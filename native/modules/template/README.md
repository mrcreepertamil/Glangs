# Glangs C++ module template

This folder is a small, buildable starting point for a native C++ GDExtension module.

## Files

- `src/glangs_template.h` — declares the native Godot class.
- `src/glangs_template.cpp` — implements methods and an exported property.
- `src/register_types.cpp` — registers the class with Godot and exposes the GDExtension entry point.
- `SConstruct` — builds the source with the shared `native/godot-cpp` bindings.
- `glangs_template.gdextension` — tells Godot where the compiled library is located.

## Build

From this folder, run:

```sh
scons platform=android target=template_release arch=arm64 api_version=4.7
```

The Android ARM64 output is `bin/android/libglangs_template.so`.

The repository's GitHub Actions workflow builds this template automatically. It uses the official Godot C++ bindings and publishes the resulting library with the other Android ARM64 artifacts.

## Use in Godot

After the library is built, the extension registers `GlangsTemplateNode`. You can create it from GDScript:

```gdscript
var node := ClassDB.instantiate("GlangsTemplateNode") as Node
add_child(node)
node.value = 42
print(node.describe())
```

## Adapting the template

When creating a separate module, copy this folder and give the module its own:

1. C++ class names and header/source files.
2. GDExtension entry-point symbol (the name passed to `GDE_EXPORT` must match `entry_symbol`).
3. Shared-library output name and matching path in the `.gdextension` file.
4. SCons target name.

Keep the Godot API version used by the module consistent with the project's Godot version. This template targets Godot 4.7 and Android ARM64; other platforms need their own library entries and build targets.
