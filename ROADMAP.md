# AetherEngine roadmap

The planning document of the engine. No GitHub Project, no milestones: the
steps below are the plan, and their checkboxes are the state. Issues are
optional, for bugs and for ideas to park.

## Goal

AetherEngine is built for a game: 3D, open world, survival and simulation
in the spirit of DayZ, first and third person, multiplayer. The engine grows
with the game: a feature is developed when the game needs it.

## How the roadmap is written

1. The roadmap holds only the steps chosen so far. A new step is added when
   the next feature of the game is selected, not before.
2. Each step ends with something that runs and can be shown.
3. One step at a time.
4. Ideas come from [docs/ideas/](docs/ideas/README.md), the brainstorming of
   the project, including the target architecture: it is a direction, not a
   prerequisite.
5. When a step is done, its feature is documented in `docs/` (what was
   chosen, why, and how it works), and
   [docs/architecture.md](docs/architecture.md) is updated to draw the engine
   as it now is.
6. Work goes through a pull request into `main`.

## Steps

Status: `[ ]` to do, `[~]` in progress, `[x]` done.

### Phase 0: setup

- [x] **Setup.** A quick repository setup, brought back from
  AetherEngine-legacy-2 and trimmed: one CMake preset (Clang, Ninja, debug),
  vcpkg submodule and manifest, clang-format and clang-tidy, `AGENTS.md` and
  `.agents/`, CI on Linux (formatting, build, tests), and `core` (types,
  logger on spdlog, assertions, `Error`) with its tests.
  *Done when:* a fresh clone configures, builds and passes the tests,
  locally and in CI.

### Phase 1: Vulkan triangle

Tutorial mode: the code is written simply, in one program, following
Sascha Willems' [How to Vulkan in 2026](https://www.howtovulkan.com), with
the [Khronos Vulkan Tutorial](https://docs.vulkan.org/tutorial/latest/00_Introduction.html)
as reference for the explanations. Vulkan C API, with volk and VMA. No
render graph and no module split yet, but the code follows the naming
conventions of [docs/naming.md](docs/naming.md) from the first line.

- [ ] **1.1 · Window and loop.** SDL3 window, event pump, main loop with a
  frame time, clean exit.
  *Done when:* the window opens, resizes and closes without error.
- [ ] **1.2 · Vulkan clear.** Instance, device, swapchain, clear the screen,
  resize handling, validation layer messages in the log.
  *Done when:* the window shows a cleared color, survives a resize, and the
  validation layer reports nothing.
- [ ] **1.3 · Triangle.** Slang shaders compiled at build time, graphics
  pipeline, frames in flight.
  *Done when:* a triangle is drawn and the program shuts down cleanly.

### Next

Chosen together once the triangle runs: where the game should go first.
[vkguide.dev](https://vkguide.dev) is the lead to go further on rendering.

## History

- 2026-11-05 · First restart. Previous code archived as AetherEngine-legacy.
- 2026-12-11 · Second restart, from an empty repository. Previous code
  archived as AetherEngine-legacy-2. Planning moves from the organization
  plan, milestones and GitHub Project to this file.
- 2026-12-11 · Re-scoping: the engine is built for the game, the roadmap
  is written one step at a time, the former design log becomes the ideas
  folder, and the first steps are a setup and a Vulkan triangle in tutorial
  mode.
