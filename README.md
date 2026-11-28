# NexulMon — Godot C++ GDExtension

This repository contains a starter native C++ extension for the NexulMon Godot 4.7 project, plus a GitHub Actions workflow to build it for Android ARM64.

## Build on GitHub

1. Open the **Actions** tab.
2. Select **Build NexulMon Android GDExtension**.
3. Choose **Run workflow**.
4. When the run succeeds, download the `nexulmon-android-arm64` artifact.
5. Put `libnexulmon.so` at `native/my_extension/bin/android/libnexulmon.so` in your Godot project.

The workflow fetches the official `godot-cpp` bindings at build time.

## Test from GDScript

Attach this to a Node after the native library has been built and copied into place:

```gdscript
extends Node

func _ready() -> void:
    var native_object := NexulMonExample.new()
    print(native_object.get_message())
```

## Notes

- GDExtension loads native libraries; it does not add C++ as a built-in script language.
- This repository contains the starter extension and build workflow, not a compiled Android library.
- The workflow must be run and its build logs checked before the Android binary can be considered ready.
- Keep a backup of your original Godot project before copying project files into this repository.
