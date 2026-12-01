# Glangs Android roadmap

## Scope

This roadmap is for **Godot 4.7 on Android ARM64 only**. Windows, Linux, macOS, iOS, and other architectures are not release targets in this phase.

## Design constraints

- GDExtension modules are native shared libraries, not source-code scripts.
- Android builds are produced by the repository's GitHub Actions workflow.
- The project must not claim that arbitrary `.cpp` files can be compiled or attached in the Inspector until that feature exists.
- Keep the existing native module API working while the scripting layer is developed.
- Never unload a module while objects, resources, or script instances from it remain alive.

## Milestones

### 1. Stabilize the native module foundation

- Keep automatic discovery of module folders with an `SConstruct`.
- Validate each module's descriptor and Android ARM64 library output.
- Keep the example and template modules as regression tests.
- Make the test scene report clear failures for missing or unloadable modules.

### 2. Define the C++ script packaging format

Before implementing script resources, decide how a project-authored C++ script is packaged into an Android-compatible native library. The format must define the script entry point, Godot base type, exported members, dependencies, and version compatibility.

A plain source file cannot be loaded as a GDExtension. It must first be compiled into a compatible shared library and described to Godot.

### 3. Implement the language and script resource layer

- Implement and register the C++ language integration using Godot's extension APIs.
- Implement the script resource, source storage, validation, reload, and instance lifecycle.
- Define how a compiled script class is bound to its target Godot Object.
- Report compiler and validation diagnostics in a useful form.

### 4. Add Android build and deployment workflow

- Build project-authored C++ scripts for Android ARM64.
- Package generated libraries and descriptors in a predictable project location.
- Detect stale builds and rebuild when source or build settings change.
- Keep compilation logs and errors visible to the developer.

### 5. Add editor integration

- Add a C++ script resource type and Inspector workflow.
- Add templates, syntax-aware editing, diagnostics, and reload support.
- Test script attachment, instantiation, callbacks, and cleanup on an Android device.

## Release definition

The first real Glangs C++ scripting release is not complete until a developer can create a C++ script resource, build it for Android ARM64, attach it to a Godot object, run it, receive useful errors, and safely reload or remove it.
