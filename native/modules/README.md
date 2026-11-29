# Native C++ modules

Each child folder under `native/modules/` is an independently compiled GDExtension module.

A module normally contains:
- A `.gdextension` descriptor with its entry point and platform library paths.
- An `SConstruct` file that builds against the shared `native/godot-cpp` checkout.
- C++ headers and source files.
- A registration source file that registers native classes with Godot.

The module's shared library is separate from the core Glangs extension. A module can register one or more Godot classes, including classes derived from engine types such as `Node`.

Start with [the template module](template/README.md). The example module demonstrates a property, methods, default arguments, and a signal exposed to GDScript.

## Automatic Android builds

The GitHub Actions workflow scans each immediate child folder under `native/modules/`. Every folder containing an `SConstruct` file is built for Android ARM64. Its generated `.so` file is checked, committed to the repository, and included in the shared modules artifact.

To add another module to the automatic build, create a new folder under `native/modules/` with its own `SConstruct`, C++ sources, and matching `.gdextension` descriptor. The build workflow does not require a new hard-coded build step for each module.

**Current boundary:** these are compiled native GDExtension modules. They are not yet arbitrary `.cpp` Script resources. The full Glangs language layer still needs a `ScriptLanguageExtension` and `ScriptExtension` implementation, source compilation/loading, and editor integration.
