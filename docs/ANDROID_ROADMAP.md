# Glang Android roadmap

## Scope

This roadmap targets **Godot 4.7 on Android ARM64 only**. Other platforms and architectures are outside the current phase.

## Design constraints

- GDExtension modules are native shared libraries, not source-code Script resources.
- Android builds are produced by GitHub Actions.
- Do not claim that arbitrary .cpp files can be attached in the Inspector until the ScriptLanguageExtension and ScriptExtension runtime exists.
- Keep the existing native module API working.
- Never unload a module while objects, resources, or script instances from it remain alive.

## Milestones

### 1. Native module foundation — implemented

- Native core GDExtension and example/template modules.
- Automatic Android ARM64 module builds.
- Runtime helper for loading and unloading extension descriptors.
- Regression test scene for native class behavior.

### 2. C++ package format and Android build — initial implementation

- Added a package manifest (glang_script.json).
- Added a Player C++ package that registers a Node-derived native class.
- Added an Android ARM64 SCons build definition and GDExtension descriptor.
- Extended CI to discover, compile, verify, publish, and upload script package libraries.

This is ahead-of-time native class packaging. It is not a custom Script resource and does not yet allow direct .cpp attachment in the Inspector.

### 3. Implement the language and Script resource layer — initial API probe added

- Added native GlangScriptLanguage deriving from ScriptLanguageExtension.
- Added native GlangScript deriving from ScriptExtension.
- Added a separate Android ARM64 GDExtension target and CI build step to verify the godot-cpp bindings expose both base classes.
- Still needed: language callbacks, source storage, validation, reload, ScriptInstance creation, and binding compiled script classes to Godot Objects.
- Report compiler and validation diagnostics.

### 4. Android script build and deployment — partial foundation

- Package-level Android ARM64 compilation exists.
- Still needed: build jobs driven by editable script resources, dependency tracking, stale-build detection, and useful per-script diagnostics.

### 5. Editor integration — not implemented

- Add a real C++ Script resource type and Inspector workflow.
- Add templates, syntax-aware editing, diagnostics, and reload support.
- Test attachment, instantiation, callbacks, and cleanup on an Android device.

## Release definition

The first real Glang C++ scripting release is complete only when a developer can create a C++ Script resource, build it for Android ARM64, attach it to a Godot object, run it, receive useful errors, and safely reload or remove it.
