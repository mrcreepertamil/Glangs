# Native C++ modules

Each folder under `native/modules/` is an independently compiled GDExtension module.

A module normally contains:
- A `.gdextension` descriptor with its entry point and platform library paths.
- An `SConstruct` file that builds against the shared `native/godot-cpp` checkout.
- C++ headers and source files.
- A registration source file that registers native classes with Godot.

The module's shared library is separate from the core Glangs extension. A module can register one or more Godot classes, including classes derived from engine types such as `Node`.

Start with [the template module](template/README.md). The example module demonstrates a property, methods, and a signal exposed to GDScript.

**Current boundary:** these are compiled native GDExtension modules. They are not yet arbitrary `.cpp` Script resources. The full Glangs language layer still needs a `ScriptLanguageExtension` and `ScriptExtension` implementation, source compilation/loading, and editor integration.
