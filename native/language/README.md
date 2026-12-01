# Glang language runtime — first native probe

This GDExtension registers two concrete classes derived from Godot's virtual
scripting-language extension points:

- `GlangScriptLanguage` derives from `ScriptLanguageExtension`.
- `GlangScript` derives from `ScriptExtension`.

This is deliberately a small API-availability and class-registration milestone.
It does **not** yet provide a working language, parser, source-code storage,
script instances, or attachable/runnable `.cpp` resources. Those require
implementing the required virtual callbacks and a safe ScriptInstance bridge.

## Build

The Android workflow builds this extension for Godot 4.7 / Android ARM64 and
checks whether the official godot-cpp bindings expose both base classes.
If those headers are unavailable, the workflow will fail visibly; Glang will
then need a Godot engine module rather than pretending GDExtension supports
the required API.
