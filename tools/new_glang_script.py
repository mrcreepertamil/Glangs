#!/usr/bin/env python3
"""Generate an ahead-of-time Glang C++ script package.

This creates a native GDExtension class package. It does not create a
Godot Script resource; that requires the future ScriptLanguageExtension
runtime.
"""
from __future__ import annotations

import argparse
import json
import re
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
SCRIPTS = ROOT / "native" / "scripts"


def identifier(value: str) -> str:
    parts = re.findall(r"[A-Za-z0-9]+", value)
    if not parts:
        raise argparse.ArgumentTypeError("Name must contain letters or numbers")
    result = "".join(part[:1].upper() + part[1:] for part in parts)
    if result[0].isdigit():
        result = "Glang" + result
    return result


def main() -> int:
    parser = argparse.ArgumentParser(description="Create a Glang C++ script package")
    parser.add_argument("name", help="Package/class name, e.g. EnemyAI")
    parser.add_argument("--base", default="Node", help="Godot base class (default: Node)")
    args = parser.parse_args()

    class_name = identifier(args.name)
    base = args.base
    if not re.fullmatch(r"[A-Za-z_][A-Za-z0-9_]*", base):
        parser.error("--base must be a simple C++ class identifier")

    package = re.sub(r"[^a-z0-9]+", "_", args.name.lower()).strip("_")
    destination = SCRIPTS / package
    if destination.exists():
        parser.error(f"Package already exists: {destination.relative_to(ROOT)}")

    source = destination / "src"
    source.mkdir(parents=True)
    (destination / "glang_script.json").write_text(
        json.dumps({
            "name": args.name,
            "class_name": class_name,
            "base_class": base,
            "platform": "android",
            "architecture": "arm64",
            "api_version": "4.7"
        }, indent=2) + "\n",
        encoding="utf-8",
    )
    (destination / "SConstruct").write_text(
        '''#!/usr/bin/env python
from SCons.Script import Environment, SConscript, Glob, Default

env = Environment(tools=["default"], PLATFORM="")
env = SConscript("../../godot-cpp/SConstruct", {"api_version": "4.7", "env": env})
env.Append(CPPPATH=["src/"])
library = env.SharedLibrary(
    target="bin/android/libglang_%s" ,
    source=Glob("src/*.cpp"),
)
Default(library)
''' % package,
        encoding="utf-8",
    )
    (destination / f"glang_{package}.gdextension").write_text(
        f'''[configuration]
entry_symbol = "glang_{package}_init"
compatibility_minimum = "4.7"

[libraries]
android.arm64 = "res://native/scripts/{package}/bin/android/libglang_{package}.so"
''',
        encoding="utf-8",
    )
    (source / f"{package}.h").write_text(
        f'''#ifndef GLANG_{package.upper()}_H
#define GLANG_{package.upper()}_H

#include <godot_cpp/classes/{base.lower()}.hpp>
#include <godot_cpp/core/class_db.hpp>

namespace godot {{

class {class_name} : public {base} {{
    GDCLASS({class_name}, {base})

protected:
    static void _bind_methods();

public:
    void _ready() override;
}};

}} // namespace godot
#endif
''',
        encoding="utf-8",
    )
    (source / f"{package}.cpp").write_text(
        f'''#include "{package}.h"
#include <godot_cpp/variant/utility_functions.hpp>

using namespace godot;

void {class_name}::_bind_methods() {{}}

void {class_name}::_ready() {{
    UtilityFunctions::print("{class_name} is running.");
}}
''',
        encoding="utf-8",
    )
    (source / "register_types.cpp").write_text(
        f'''#include <godot_cpp/godot.hpp>
#include "{package}.h"

using namespace godot;

void initialize_{package}(ModuleInitializationLevel level) {{
    if (level == MODULE_INITIALIZATION_LEVEL_SCENE) {{
        ClassDB::register_class<{class_name}>();
    }}
}}

void uninitialize_{package}(ModuleInitializationLevel) {{}}

extern "C" {{
GDExtensionBool GDE_EXPORT glang_{package}_init(
        GDExtensionInterfaceGetProcAddress get_proc_address,
        GDExtensionClassLibraryPtr library,
        GDExtensionInitialization *initialization) {{
    GDExtensionBinding::InitObject init_obj(get_proc_address, library, initialization);
    init_obj.register_initializer(initialize_{package});
    init_obj.register_terminator(uninitialize_{package});
    init_obj.set_minimum_library_initialization_level(MODULE_INITIALIZATION_LEVEL_SCENE);
    return init_obj.init();
}}
}}
''',
        encoding="utf-8",
    )
    (destination / "README.md").write_text(
        f"""# {args.name}

Generated Glang ahead-of-time C++ package.

- Registered Godot class: `{class_name}`
- Base class: `{base}`
- Target: Android ARM64
- Build: run the repository's **Build Glang Android GDExtensions** workflow.

This package compiles to a GDExtension class. It is not yet an attachable
`.cpp` Script resource; that requires Glang's future script-language runtime.
""",
        encoding="utf-8",
    )
    print(f"Created {destination.relative_to(ROOT)}")
    print("Next: commit/push the package, then run the Android build workflow.")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
