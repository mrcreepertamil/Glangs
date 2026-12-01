# Glangs — Godot Languages

Glangs is a framework for adding programming-language integrations to Godot. Its first integration is **native C++ for Android ARM64**.

The project currently provides a native GDExtension foundation and separately compiled C++ modules. The long-term goal is to make C++ scripts feel like normal Godot Script resources, but that scripting-language layer is not implemented yet.

## Platform scope

**Current target:** Godot 4.7 on Android ARM64.

Desktop targets are intentionally out of scope for this stage. Their libraries and platform descriptors can be added later without changing the module concept.

## Current C++ module support

The repository includes:

- A core GDExtension used to verify native loading.
- A separately compiled C++ module example that registers a Godot Node.
- A reusable C++ module template under `native/modules/template/`.
- A GDScript helper for loading and unloading compiled GDExtension modules.
- An Android ARM64 GitHub Actions build that automatically builds every module folder containing an `SConstruct` file.
- An editor helper that completes common Godot C++ Node lifecycle declarations.

The example module demonstrates registering a C++ class derived from Node, exposing a typed integer property, calling native methods from GDScript, using a default method argument, emitting a Godot signal from C++, and receiving `_enter_tree()`, `_ready()`, `_process(double delta)`, and `_exit_tree()`.

## How a C++ module works

1. Write normal C++ source and header files in a module folder.
2. Use the official `godot-cpp` bindings to interact with Godot.
3. Register native classes in the module's GDExtension entry point.
4. Compile the module into an Android ARM64 shared library (`.so`).
5. Describe the library in a `.gdextension` file.
6. Godot loads the library and registers its C++ classes.

Start with the module template at `native/modules/template/README.md`. General module structure and automatic build discovery are documented in `native/modules/README.md`.

## Loading a module through Glangs

The helper is at `res://addons/glangs/glangs.gd` and has the global class name `Glangs`.

```gdscript
var result := Glangs.load_module(
    "res://native/modules/example/glangs_example.gdextension"
)
if result == OK:
    print("C++ module loaded")
else:
    push_error("Could not load C++ module: " + str(result))
```

Pass the path to the `.gdextension` descriptor, not directly to the shared library. Do not unload a module while objects from that module are still in use.

## Build for Android

The GitHub Actions workflow builds the core extension and automatically discovers all module folders under `native/modules/` that contain an `SConstruct` file. It builds them for Android ARM64 and uploads them as artifacts.

1. Open the repository's Actions tab.
2. Select **Build Glangs Android GDExtensions**.
3. Choose **Run workflow**.
4. Wait for the core extension and all discovered C++ modules to compile.

The workflow fetches the official `godot-cpp 10.0.0` bindings and targets Godot 4.7.

## Test in Godot Android Editor

1. Open this project in Godot 4.7.
2. Make sure the Android ARM64 GDExtension libraries are present.
3. Run the main test scene.
4. `GLANGS C++ MODULE TEST: PASS` confirms that the test scene found and instantiated the core class, example module, and template module, and tested the example's property, methods, default argument, signal, and Node lifecycle callbacks.

A successful CI build confirms compilation and linking. Running the test scene on the target Android device confirms runtime loading and lifecycle behavior.

## Android-specific compilation boundary

Android cannot compile arbitrary C++ source from inside this project with the current setup. The Android libraries are built by GitHub Actions and target Android ARM64. For now, project-authored C++ code must be built as a native module and packaged with the project.

This is deliberate: Glangs will not pretend that a `.cpp` file is an executable Godot script until the compiler, packaging, loading, and runtime integration are actually implemented.

## What is not finished yet

The current implementation is the compiled C++ module layer, **not** the complete custom C++ scripting language. Arbitrary `.cpp` files are not yet attachable as Script resources in the Inspector.

Remaining work:

- A real `ScriptLanguageExtension` implementation for C++.
- A `ScriptExtension` resource that owns source code, compilation state, and script instances.
- An Android-compatible compilation and packaging pipeline for project-authored C++ scripts.
- Script instance lifecycle and safe binding to Godot objects.
- Editor integration, diagnostics, and code editing support.

The scripting layer should be developed in stages, with native module loading kept as the stable foundation. See `docs/ANDROID_ROADMAP.md` for the planned milestones.

## Project naming

The framework concept is called Glangs. Some core files and the original test extension still use historical NexulMon names; they are retained for compatibility during this stage and have not been mass-renamed.
