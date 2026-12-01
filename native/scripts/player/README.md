# Player C++ package

This is a minimal ahead-of-time C++ package for the current Android ARM64 target.

1. Build the repository's Android workflow.
2. Include bin/android/libglang_player_script.so and this package's .gdextension descriptor in the Godot project.
3. Load res://native/scripts/player/glang_player_script.gdextension.
4. Create a GlangPlayerScript node from the registered native class.

This demonstrates the package/build/registration path only. It is not yet a custom Godot Script resource, and the C++ source cannot be attached directly in the Inspector.
