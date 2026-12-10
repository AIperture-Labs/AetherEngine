# AetherEngine roadmap

The planning document of the engine. No GitHub Project, no milestones: the
steps below are the plan, and their checkboxes are the state. Issues are
optional, for bugs and for ideas to park.

The design of the engine (architecture, choices and the reasons behind them)
lives in [`docs/design/`](docs/design/README.md). The roadmap says in which
order that design is built.

## Goal

Get a working base quickly: a window, a Vulkan renderer that draws, a debug
UI, logs and tests, building on Linux. Everything else is integrated on top
of that base, one visible result at a time, and the build configuration and
the systems evolve as each element comes in.

## Rules

1. Each step ends with something that runs and can be shown.
2. One step at a time. The next step is detailed only when the current one
   is done.
3. The architecture in `docs/design/` is the direction, not a prerequisite:
   an element is integrated when a step needs it.
4. A choice is recorded in `docs/design/decisions.md` when it is taken, and
   corrected there when it changes.
5. Work goes through a pull request into `main`.

## Steps

Status: `[ ]` to do, `[~]` in progress, `[x]` done.

### Phase A: working base

- [x] **A0 · Bootstrap.** Bring back what already works from
  AetherEngine-legacy-2, trimmed to the minimum: one CMake preset (Clang,
  Ninja, debug), vcpkg submodule and manifest, clang-format, clang-tidy,
  `AGENTS.md` and `.agents/`, CI on Linux (formatting, build, tests), and
  `core` (types, logger on spdlog, assertions, `Error`) with its tests.
  *Done when:* a fresh clone configures, builds and passes the tests, locally
  and in CI.
- [ ] **A1 · Window and loop.** SDL3 window, event pump, main loop with a
  frame time, clean exit, in one executable.
  *Done when:* the window opens, resizes and closes without error.
- [ ] **A2 · Vulkan clear.** Instance, device, swapchain, one pass that
  clears the screen, resize handling, validation layer messages routed to
  the logger (volk, VMA).
  *Done when:* the window shows a cleared color, survives a resize, and the
  validation layer reports nothing.
- [ ] **A3 · Triangle.** Slang shaders compiled at build time, graphics
  pipeline, frames in flight, deferred deletion.
  *Done when:* a triangle is drawn and the program shuts down cleanly.
- [ ] **A4 · Debug UI.** Dear ImGui (docking) on top of the frame: a log
  console and a frame-time panel.
  *Done when:* the logs of the engine are readable in the window.

End of phase A: the working base. From here every feature can be seen and
debugged inside the engine.

### Phase B: first real content

- [ ] **B1 · Textured mesh and camera.** Buffers, uniforms, textures, depth,
  a free camera, a glTF model (fastgltf).
- [ ] **B2 · Modules and content.** Split what phase A produced into
  `platform`, `render` and `runtime`, following the module and linking model
  of the design. Content becomes a module loaded by a `player` host.
- [ ] **B3 · Editor shell.** Offscreen rendering shown in an ImGui viewport,
  the same content running in the player and in the editor.

### Phase C: features, each as a demo

Order to confirm when phase B is done: audio basics (miniaudio, Steam Audio,
synth nodes), Tracy profiling, ray tracing, ECS, Lua scripting, physics.

### Later

Everything else described in `docs/design/decisions.md`, not scheduled:
advanced rendering, networking, animation, input actions, localization,
asset pipeline, export, modding, plugins and projects, reflection, Python
automation, node graphs, the AI plugin, navigation, large worlds, procedural
terrain and placement, cinematics, VFX, destruction, Neovim integration,
test projects, the game, the website.

Coming back when they are needed: the shared-library build, release and
sanitizer presets, code coverage, clang-tidy in CI, Windows (presets and CI),
Vulkan tests on lavapipe, the Lua and Python rules for agents.

## History

- 2026-11-05 · First restart. Previous code archived as AetherEngine-legacy.
- 2026-12-11 · Second restart, from an empty repository. Previous code
  archived as AetherEngine-legacy-2. Planning moves from the organization
  plan, milestones and GitHub Project to this file.
