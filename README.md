# Glangs — Godot Languages (Real C++ module prototype)

Glangs is being developed as a framework for adding programming-language integrations to Godot. The first integration is native C++.

This repository currently contains:
- A small core GDExtension used to verify native loading.
- A separately compiled C++ module example.
- A GDScript helper for loading and unloading compiled GDExtension modules.
- A GitHub Actions workflow that builds both libraries for Android ARM64.

## How the C++ module workflow works

1. Write normal C++ source files in a module folder, such as `native/modules/example/src/`.
2. Make the module expose Godot classes using `godot-cpp`.
3. Build the module into a native shared library (`.so` on Android).
4. Describe the library in a `.gdextension` file.
5. Godot loads the extension and registers its C++ classes. Those classes can then be created from Godot and can inherit from engine classes such as `Node`.

The example module registers `GlangsExample`, a native `Node` class. Its `_ready()` method prints a message and its `get_message()` method returns a string.

## Loading a module through Glangs

The helper is at `res://addons/glangs/glangs.gd` and has the global class name `Glangs`.

```gdscript
var result := Glangs.load_module(
    "res://path/to/my_module.gdextension"
)

if result == OK:
    print("C++ module loaded")
else:
    push_error("Could not load C++ module: " + str(result))
```

The path must point to the `.gdextension` descriptor, not directly to the shared library. A descriptor already loaded by Godot can report that it is already loaded. Do not unload a module while objects from that module are still in use.

## Build on GitHub

1. Open the **Actions** tab.
2. Select **Build NexulMon and Glangs Android GDExtensions**.
3. Choose **Run workflow**.
4. Wait for both native libraries to compile.
5. The workflow publishes the Android ARM64 libraries in the repository and uploads separate artifacts.

The workflow fetches the official `godot-cpp` 4.7 bindings at build time.

## Test in Godot Android Editor

1. Open this project in Godot 4.7.
2. Wait for the GDExtension files and native libraries to be available.
3. Run the main test scene.
4. **GLANGS C++ MODULE TEST: PASS** means Godot registered and instantiated both the core test class and the separately compiled `GlangsExample` class.

## Current scope and limitations

- This is the first **compiled C++ module** milestone. It proves that ordinary C++ source can be built into a separate native library and its Godot classes loaded.
- It is **not yet a complete custom C++ script language**. It does not yet make arbitrary `.cpp` files attachable as Script resources in the Inspector, provide a C++ code editor, or implement Godot's `ScriptLanguageExtension` / `ScriptExtension` interfaces. Those are later milestones.
- Android cannot compile arbitrary C++ source from inside the Godot project with this setup. The current Android build is performed by GitHub Actions; the resulting ARM64 library is then included in the project.
- The checked-in libraries target Android ARM64. They are not desktop libraries.
- A successful CI build confirms compilation and linking. Run the test scene on the target Godot device to confirm runtime loading.

## Project naming

The framework concept is called **Glangs**. Existing core files still use the historical NexulMon names; they have not been mass-renamed in this prototype.
