# Scripting and automation

Lua for the game, Python for the editor. Ideas, not commitments: see the [index](README.md).

- **2026-11-05** · Python for editor automation (Blender/FreeCAD style); Lua for game scripting shipped in builds.
- **2026-11-05** · Game scripting: Lua 5.4. The C++ binding (sol2 or LuaBridge3) is chosen after a prototype.
- **2026-11-05** · Editor automation: Python embedded in the editor only (Blender-style), never in shipped games. CPython comes from vcpkg like every other dependency; uv only manages the script packages. Bindings: nanobind.
