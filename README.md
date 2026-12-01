# Glang — Godot C++ language integration

Glang is a framework for bringing C++ development into Godot. Its first target is **Godot 4.7 on Android ARM64**.

The repository currently has a native GDExtension foundation, reusable C++ modules, and an initial ahead-of-time C++ script-package format. The full custom C++ scripting-language layer is still under development.

## Current features

- Load and unload compiled GDExtension modules through the Glang GDScript helper.
- Register custom C++ Godot classes derived from engine classes such as Node.
- Expose C++ methods, typed properties, default arguments, and signals to Godot.
- Use Godot Node lifecycle callbacks from registered C++ classes.
- Start a project-authored C++ package from the example under native/scripts/player/.
- Generate new C++ package boilerplate with `python tools/new_glang_script.py EnemyAI`.
- Describe a C++ package with glang_script.json and build it into an Android ARM64 shared library.
- Automatically build native modules and C++ script packages through GitHub Actions.
- Use the editor helper for common C++ Node lifecycle method declarations.

## Android-only target

**Current target:** Godot 4.7 on Android ARM64.

The Android libraries are built by GitHub Actions. Desktop platforms and other architectures are not release targets in this phase.

## Native modules

Each folder under native/modules/ with an SConstruct file is built as an independent GDExtension. Modules can register native Godot classes, expose properties and methods, emit signals, and implement Node lifecycle callbacks.

See native/modules/README.md and native/modules/template/README.md.

## C++ script packages — initial implementation

Each package under native/scripts/ is compiled ahead of time into a native GDExtension. The package includes:
- glang_script.json metadata.
- An SConstruct build definition.
- A .gdextension descriptor.
- C++ source and class-registration code.

The Player example registers a GlangPlayerScript Node class. Build the Android workflow, include the generated library and descriptor in the project, load the descriptor, and instantiate the registered native class.

### Generate a package

From the repository root, run:

```sh
python tools/new_glang_script.py EnemyAI
```

Optional base class:

```sh
python tools/new_glang_script.py CameraController --base Camera2D
```

The generator creates a package under `native/scripts/` with a header, implementation, registration entry point, GDExtension descriptor, SCons build file, manifest, and README. Commit and push the generated package, then run the **Build Glang Android GDExtensions** workflow.

**Important limitation:** this is a package/build/registration path, not yet a true C++ Script resource. A .cpp file cannot yet be attached directly to a Node in the Inspector. The current package compiles into a registered native class.

## Load an extension

The helper is at res://addons/glangs/glangs.gd and has the global class name Glangs.

```gdscript
var result := Glangs.load_module(
    "res://native/modules/example/glangs_example.gdextension"
)
if result == OK:
    print("C++ module loaded")
else:
    push_error("Could not load C++ module: " + str(result))
```

Pass the path to the .gdextension descriptor, not directly to the .so file. Do not unload a module while objects from it are still alive.

## Build for Android

1. Open the repository's Actions tab.
2. Select Build Glang Android GDExtensions.
3. Choose Run workflow.
4. Wait for the core extension, native modules, and C++ script packages to compile.

The workflow uses the official godot-cpp 10.0.0 bindings and targets Godot 4.7 Android ARM64. It uploads separate artifacts for the core extension, modules, and script packages.

## What is still being developed

- A real ScriptLanguageExtension implementation for C++.
- A ScriptExtension resource that owns source code, build state, and script instances.
- Direct attachment of C++ script resources to Godot objects in the Inspector.
- Script instance lifecycle and safe binding to Godot objects.
- An Android build/deployment pipeline driven by script resources, with stale-build detection.
- Syntax-aware editing, diagnostics, templates, and reload support.
- Runtime validation on an Android device.

The native package example and generator are tooling foundations; they do not mean the full scripting language is finished.


## Native scripting-language integration — first probe

The first native language-runtime probe is under `native/language/`:

- `GlangScriptLanguage` derives from Godot's `ScriptLanguageExtension`.
- `GlangScript` derives from Godot's `ScriptExtension`.
- Both classes are registered by a separate Android ARM64 GDExtension.
- The Android workflow now builds and uploads this probe separately.

This milestone checks whether the Godot 4.7 `godot-cpp` bindings expose the required virtual base classes to a GDExtension. The build result is the gate for choosing the next implementation step.

**Not implemented yet:** language callbacks, C++ parsing/compilation, script source storage, ScriptInstance creation, attaching a `.cpp` resource to a Node, or runtime execution. The probe is not yet a usable scripting language.

## Naming

The framework and Godot project display name are Glang. The GitHub repository remains named Glangs for now. Some original native extension files retain historical NexulMon names for compatibility.
