# Scripting and automation

Lua for the game, Python for the editor. Ideas, not commitments: see the [index](README.md).

- **2026-11-05** · Python for editor automation (Blender/FreeCAD style); Lua for game scripting shipped in builds.
- **2026-11-05** · Game scripting: Lua 5.4. The C++ binding (sol2 or LuaBridge3) is chosen after a prototype.
- **2026-11-05** · Editor automation: Python embedded in the editor only (Blender-style), never in shipped games. CPython comes from vcpkg like every other dependency; uv only manages the script packages. Bindings: nanobind.

## Languages of the project (2026-12-11)

- **2026-12-11** · CMake for the build; C++23 for all engine code. No C written by us for now: C is there through the Vulkan C API; a stable C interface for plugins in other languages stays an idea (see [open-questions.md](open-questions.md)). Slang for shaders, from the triangle step. Lua for game scripting and modding, which matters for a DayZ-like game: it comes with the gameplay. Python for tools next to the engine (scripts, the AI image pipeline, already in Python with ComfyUI) as soon as one is needed; Python embedded in the editor comes much later.
