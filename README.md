# NexulMon — Godot C++ GDExtension

This repository contains a starter native C++ extension for Godot 4.7, a minimal Godot test project, and a GitHub Actions workflow to build the extension for Android ARM64.

## Test the extension in Godot

1. Download or clone this repository.
2. Open this folder in Godot 4.7.
3. Confirm that `native/my_extension/bin/android/libnexulmon.so` exists. The binary is published in this repository after a successful Android build.
4. Run the project. Its main scene is `test_scene.tscn`.
5. Check the scene and the Output panel:
   - **PASS** means Godot registered `NexulMonExample`, created the native object, and called `get_message()`.
   - **FAIL** means the extension class or method was unavailable. Check the Debugger and Output panels for the original GDExtension loading error.

The test scene uses GDScript's `ClassDB` to look up the C++ class, so the test script itself can still run and report a failure if the class was not registered.

## Build on GitHub

1. Open the **Actions** tab.
2. Select **Build NexulMon Android GDExtension**.
3. Choose **Run workflow**.
4. When the run succeeds, download the `nexulmon-android-arm64` artifact if needed.
5. The workflow also publishes the built library to `native/my_extension/bin/android/libnexulmon.so`.

The workflow fetches the official `godot-cpp` bindings at build time.

## Notes

- GDExtension loads native libraries; it does not add C++ as a built-in script language.
- The checked-in library is built for Android ARM64. It is not a desktop library.
- A successful CI build confirms compilation and linking, not runtime loading. The test scene must be run in a compatible Godot Android runtime to confirm that the extension loads on-device.
- Keep a backup of your original Godot project before merging or copying files into it.
