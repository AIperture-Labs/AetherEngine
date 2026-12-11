# Ideas

The brainstorming thread of the engine: every idea, choice and discussion
kept since the first restart, grouped by subject. None of it is a
commitment. An idea becomes real when the game needs it: it is then
selected as a step of the [roadmap](../../ROADMAP.md), confirmed or changed
at that moment, and documented with the feature in `docs/`. Entries dated
2026-11 come from the organization plan written at the first restart. Links
to `legacy-2` point to the archived repository of that period.

## The game

- **2026-12-11** · The engine is built for a game: 3D, open world, survival and simulation in the spirit of DayZ, played in first and third person, multiplayer. Multiplayer weighs on the architecture early (authoritative server, replication), even if networking comes late.
- **2026-12-11** · Features are developed when the game needs them. For example texturing comes when the game needs textures, and that is when the AI image generation pipeline is integrated.
- **2026-12-11** · The code is written by Xavier and by agents, depending on his availability: when he writes, an agent reviews; when he is away, agents write and he reviews.

## Restart of 2026-12-11

- **2026-12-11** · AetherEngine restarts from an empty repository; the previous one is archived as `AetherEngine-legacy-2` and used as a source to pick from, like `AetherEngine-legacy`.
- **2026-12-11** · Planning: `ROADMAP.md` in this repository, written one step at a time as game features are selected; this folder keeps the ideas; each feature is documented in `docs/` once built. No decision log, no organization plan, no milestones, no GitHub Project.
- **2026-12-11** · Branches: one long-lived branch, `main`. Work goes through pull requests into `main`, squash-merged. No `dev` branch.
- **2026-12-11** · CI runs on Linux only for now. Windows stays a target of the engine; its CI job comes back later.
- **2026-12-11** · Simple first: one build preset (Linux, Clang, debug, static), CI limited to formatting, build and tests, a library instead of in-house code where one fits. Coverage, the shared build, clang-tidy in CI, the Windows presets and the Lua and Python rules come back when a step needs them.
- **2026-12-11** · The architecture of 2026-11 stays the target, drawn in [docs/architecture.md](../architecture.md). Its elements are integrated when a step of the roadmap needs them, and the build configuration and the systems evolve along the way.
- **2026-12-11** · Start in tutorial mode: a quick repository setup (phase 0), then a Vulkan triangle written simply, following Sascha Willems' *How to Vulkan in 2026* with the Khronos tutorial as reference, on the Vulkan C API (volk, VMA). No render graph and no module split before the game needs them. After the triangle, the next steps are chosen together; vkguide.dev is the lead to go further.

## Project and process

- **2026-11-05** · AetherEngine restarts from an empty repository; the old one is archived as `AetherEngine-legacy` and used as a source to pick from.
- **2026-11-05** · License: MPL-2.0. Games can stay closed; modified engine files must be published with them.
- **2026-11-05** · VS Code support is dropped; Neovim will be integrated later.
- **2026-11-05** · Agent setup carried over: `AGENTS.md` (no `CLAUDE.md`), `.agents/` instructions and skills, `.claude/skills` symlink.
- **2026-11-05** · Documentation lives in each repository's `docs/`; no GitHub wiki.
- **2026-11-08** · Version: `VERSION` in `project()` only, set by a release PR before each tag; pre-releases (`-alpha.N`, `-beta.N`, `-rc.N`) are carried by the tag.
- **2026-11-08** · Header comment of source and config files: organization copyright, SPDX identifier, optional doc link; no contributors list (authorship is in git).

## Language, build and tooling

- **2026-11-05** · C++23, Vulkan, CMake with the Ninja generator.
- **2026-11-05** · Dependencies: vcpkg in manifest mode, pinned with a baseline and per-library overrides; overlay ports for patched libraries or our forks.
- **2026-11-05** · Toolchain: Clang everywhere (clang-cl on Windows, which still needs the Visual Studio Build Tools for the MS STL); an MSVC CI job may come later.
- **2026-11-05** · Tests: doctest.
- **2026-11-05** · CI: GitHub Actions on hosted Linux and Windows runners, Vulkan tests on lavapipe. Performance tests on a self-hosted GPU runner (homelab), triggered manually or from `dev`, never from fork PRs. Wine/Proton for quick local Windows checks.
- **2026-11-08** · vcpkg is the `extern/vcpkg` git submodule, pinned to the `builtin-baseline` commit; the presets load its toolchain, which bootstraps vcpkg on the first configure. No system install, no `VCPKG_ROOT`.
- **2026-11-08** · Tooling: LLVM 23 minimum for clang-format and clang-tidy. The C++ standard and the warning flags are set in CMake only; clang-format detects the standard, clangd reads `compile_commands.json`.
- **2026-11-09** · CI Linux jobs run on Ubuntu 26.04 runners (Clang 20+), needed for `std::expected`.
- **2026-11-09** · Naming: kind prefixes (`E` enum, `I` interface, `T` template parameter, `k` constant, `b` boolean) and scope prefixes (`m_`, `s_`, `g_`), so a review reads right without an IDE; checked by clang-tidy (`docs/naming.md`).
- **2026-11-05** · Debugger: LLDB on Linux and Windows, driven from Neovim through DAP (nvim-dap, lldb-dap).
- **2026-11-05** · Neovim: first as the external code editor (open a file at a line, hot reload on save) with a Neovim plugin to drive the engine; embedding it in an editor panel comes later.

## Core services

- **2026-12-11** · Logging: spdlog, behind the engine's own header and `AETHER_LOG_*` macros (severities, per-module categories, console and file). spdlog stays private to `core`, so the backend can change without touching the callers. Synchronous for now; spdlog's asynchronous mode replaces it when a frame needs it. Replaces the in-house logger of 2026-11, to have less code to maintain.
- **2026-11-09** · Errors: engine code avoids exceptions, so a failure never stops the program: `Result<T>` / `Status` over `std::expected`, the standard APIs that do not throw, out-of-memory is fatal. Building without exceptions is decided after measurements ([legacy-2 #32](https://github.com/AIperture-Labs/AetherEngine-legacy-2/issues/32)).
- **2026-11-09** · Memory: the allocator strategy (mimalloc or rpmalloc as global allocator, `std::pmr` frame arenas and pools, no separate container library by default) is chosen from Tracy measurements ([legacy-2 #31](https://github.com/AIperture-Labs/AetherEngine-legacy-2/issues/31), [legacy-2 #34](https://github.com/AIperture-Labs/AetherEngine-legacy-2/issues/34)).
- **2026-11-10** · Validation, like Vulkan's: build profiles (`Debug`, `Development`, `Shipping`) compile checks and logs in or out, with macros in `core` (assertions, log macros that drop their arguments below the minimum severity); the native validation of external libraries is routed to the logger; module APIs get in-house validation layers, enabled at launch without rebuilding and absent from Shipping, designed with the plugin model ([legacy-2 #7](https://github.com/AIperture-Labs/AetherEngine-legacy-2/issues/7), [legacy-2 #36](https://github.com/AIperture-Labs/AetherEngine-legacy-2/issues/36)). Vulkan itself uses `VK_LAYER_KHRONOS_validation` outside Shipping, its messages routed to the logger.
- **2026-11-05** · Profiling: Tracy (CPU/GPU timings, memory, locks). GPU debugging: RenderDoc, with its in-app capture API later.
- **2026-11-05** · Crash reporting with Sentry Native (minidumps). Memory: allocation tracking per subsystem through our allocators and Tracy, leak detection at shutdown, dumps on crash.
- **2026-11-05** · Math: glm via vcpkg. `core` defines the engine nomenclature as aliases (`u32`, `f32`, `Vec3`, `Mat4`, `Quat`…); real wrapper classes only where a need appears.

## Architecture: modules, content, plugins, projects

- **2026-11-05** · Targets: Linux and Windows. All OS-specific code lives in an isolated `platform` module, so Android, VR or macOS can be added later.
- **2026-11-05** · First modules, each depending only on those below it: `core` (types, logger, assertions, `std::expected` errors, memory), `platform` (the only module talking to the OS, via SDL3: window, input, files, time, shared-library loading, Vulkan surface), `render` (Vulkan: device, swapchain, pipelines, frame sync, deferred deletion, Slang shaders).
- **2026-11-05** · Linking: engine core modules are static by default, shared with a CMake option; export macros from the first module, and a CI job building shared. Plugins and optional modules are shared by default (hot reload) and can be linked statically for a monolithic shipping build.
- **2026-11-05** · Content (a demo, a game) is a shared-library module with a standard entry point, run by two hosts: the `player` (standalone executable) and the editor (in its viewport). `render` always draws to an offscreen image, then presents it to the window or shows it in an ImGui panel.
- **2026-11-11** · Module and linking model: two build modes, dynamic (engine and content shared, content loaded at run time; development and the editor) and monolithic (everything static in one executable named after the content; Shipping), never mixed, so engine state such as the logger exists once; a third-party library with global state is linked into one engine module only. A `runtime` module holds the main loop and the content lifecycle, shared by the hosts. Its `Runtime` object is the engine context: it owns the subsystems and is handed to the content; modules above `core` keep no global state, only `core` services (logger, assertions) are global. Content implements `IContent` and exports `aetherContent()`, checked at load against the engine version, the build profile and the identity of `core`. Content reads time only from the runtime, so an offline host (video or audio export) can drive it with a fixed step. A project is not only a game (music, video, VFX…): project types are templates chosen at project creation, picking plugins and exports. No module descriptor file until the editor ([legacy-2 #44](https://github.com/AIperture-Labs/AetherEngine-legacy-2/issues/44)).
- **2026-11-05** · Modules and plugins, Unreal-style: a module is a unit of compiled code; a plugin packages modules and assets with a TOML descriptor (name, version, dependencies), at engine or project level. Gameplay features are plugins that can be toggled at runtime.
- **2026-11-05** · Plugin contract: C++ first (plugins use the engine classes directly, with a version check at load). A stable C interface for external plugins and other languages (Rust…), generated from reflection like Godot's GDExtension, is a later track; reflection must therefore describe functions as well as fields.
- **2026-11-05** · Projects, Unreal-style: a folder with `project.toml` (name, engine version, modules, enabled plugins) and `source/`, `content/`, `scripts/`, `config/`, `plugins/`. The engine lives apart and is found through a small registry of installations: built from source first, prebuilt releases on GitHub Releases later. A template generates new projects.
- **2026-11-05** · Reflection: registration macros behind a `reflect<T>()` interface designed to switch to C++26 static reflection. GCC 16 already implements it, Clang not yet: the switch is prototyped with GCC 16 until Clang ships it. Used by the editor, serialization, Lua and Python.
- **2026-11-05** · Jobs: one task system for the whole engine (Jolt and others plug into it), behind our interface. enkiTS and Taskflow are prototyped before choosing; an in-house system stays possible later.
- **2026-11-05** · ECS: an external library behind our interface. EnTT and flecs are prototyped on critical cases (large scene hierarchy, iterating thousands of entities, frequent component add/remove, exposure to the editor and Lua) before choosing; an in-house ECS stays possible later.
- **2026-11-05** · Serialization: scenes and assets as JSON (glaze) in the editor, splittable per entity or zone for large scenes; binary compressed with zstd or LZ4 in shipped games. Configuration files in TOML (toml++).
- **2026-11-05** · Serialization: one reflection-based serializer for scenes, save games and network replication.

## Platform, input and UI

- **2026-11-05** · Window and input: SDL3.
- **2026-11-05** · UI: Dear ImGui (docking branch) and its extensions for the editor; RmlUi for in-game UI. Editor panels may be described from Python, Blender-style.
- **2026-11-05** · Input: action-based mapping (Enhanced Input-like) over SDL3, with contexts and rebinding. Actions bind to scancodes so layouts (QWERTY, AZERTY…) work unchanged; key names are shown in the player's layout; letter shortcuts in the editor use keycodes.
- **2026-11-05** · Localization: text keys, never hard-coded strings, translated with Fluent; text rendering with FreeType and HarfBuzz.
- **2026-11-05** · Editor basics: undo/redo through a command system, selection, gizmos with ImGuizmo; node editing with imgui-node-editor for every node graph.
- **2026-11-05** · Cinematics: an in-house sequencer timeline, displayed with ImSequencer.

## Rendering

- **2026-11-05** · Vulkan: the C API with volk and VMA, wrapped in thin C++ RAII types with a deferred deletion queue. Minimum version 1.4.
- **2026-11-05** · Shaders: Slang, compiled to SPIR-V at build time.
- **2026-11-05** · Rendering architecture: a render graph from the start (passes declare what they read and write; the engine derives order, barriers and transient memory) with bindless resources.
- **2026-11-05** · Advanced rendering, after ray tracing and in this order, each as a demo: path tracing (reference renderer), real-time global illumination, GPU particles, fluids (compute), virtualized geometry with meshlets and mesh shaders (meshoptimizer).
- **2026-11-05** · Visual effects: a node-based VFX system (Niagara-like) with GPU particles; volumetric fire and smoke as grid fluid simulation in compute shaders, with volumetric rendering also used for fog and clouds; a water system (ocean waves, rivers, lakes, reflections, refraction, caustics) and particle-based liquid simulation. Part of the fluids work.

## Audio

- **2026-11-05** · Audio: miniaudio (output, mixing, decoding, node graph) and Steam Audio (HRTF spatialization, occlusion, reverb). A modular synthesizer lives in the audio engine as graph nodes, edited as nodes in the editor: first basic C++ modules (oscillators, filters, envelopes, noise) for demos, advanced modules later in Pure Data (libpd) and Faust. Real-time DSP is C++ or compiled Faust only; Python assembles graphs and generates sounds offline.

## Scripting and automation

- **2026-11-05** · Python for editor automation (Blender/FreeCAD style); Lua for game scripting shipped in builds.
- **2026-11-05** · Game scripting: Lua 5.4. The C++ binding (sol2 or LuaBridge3) is chosen after a prototype.
- **2026-11-05** · Editor automation: Python embedded in the editor only (Blender-style), never in shipped games. CPython comes from vcpkg like every other dependency; uv only manages the script packages. Bindings: nanobind.

## Assets, export and modding

- **2026-11-05** · 3D assets: glTF 2.0 as the main import path (fastgltf), textures in KTX2 with Basis Universal, converted to an engine runtime format. Other formats come later as import/export plugins: ufbx for FBX, Assimp for the rest.
- **2026-11-05** · Assets: each asset has a unique ID in a TOML sidecar file next to it, so moving or renaming never breaks references. Imported data goes to a git-ignored cache. The editor watches files and hot-reloads textures, shaders, sounds and scripts.
- **2026-11-05** · Node graphs: one shared node graph system for audio, animation, materials and AI pipelines.
- **2026-11-05** · Export (cooking): scenes and assets converted to compressed binary and packed into archives (`.pak`-like), splittable for updates and DLC, shipped with the player and the game code linked statically, per platform.
- **2026-11-05** · Modding: a virtual file system mounting mod archives and folders over the game's, with priorities; mods are plugins with the same TOML descriptor, dependencies and load order; Lua as the modding language in a sandbox; native mods possible later through the stable C interface; the editor doubles as the modding kit with a mod project template. Steam Workshop / mod.io later.

## Simulation and world

- **2026-11-05** · Physics: Jolt Physics.
- **2026-11-05** · Animation: ozz-animation behind our interface (skeletal animation from glTF, blending, IK), ACL optional for compression; state machines and an animation node graph in the editor. Motion matching later.
- **2026-11-05** · Networking: client-server with an authoritative server (listen server for co-op, headless dedicated server otherwise), transport with GameNetworkingSockets, replication driven by reflection with relevancy and delta updates, designed for about a hundred players per server. Multi-server worlds later. Comes after the ECS.
- **2026-11-05** · Navigation and NPC AI: Recast and Detour (navmesh, pathfinding); behavior trees with BehaviorTree.CPP or in-house on the node graph (to compare).
- **2026-11-05** · Large worlds: double-precision world coordinates (Jolt supports them), zone streaming, terrain and vegetation in-house with GPU instancing.
- **2026-11-05** · Procedural terrain, Houdini/Gaea-style: a heightmap sculpted by hand and generated by a non-destructive node graph (noises with FastNoise2, erosion in compute shaders, masks). Caves and overhangs need voxels, later.
- **2026-11-05** · Procedural placement, like Unreal's PCG: a rule graph places props and vegetation on surfaces or along splines (density, slope, altitude, exclusion zones) and re-runs when something moves; in the editor with a frozen result at export, or at runtime for generated content.
- **2026-11-05** · Destruction, like Chaos Destruction: Voronoi fracture prepared in the editor with several levels; at runtime pieces break off past damage thresholds and become Jolt bodies; debris lifetime, pooling and limits, with dust and sparks from particles. Free-form voxel destruction (Teardown-like) later.

## AI

- **2026-11-05** · AI plugin: inference in C++, usable in the editor and in games (ONNX Runtime; ggml family: llama.cpp, whisper.cpp, stable-diffusion.cpp); models managed as assets with ID and version, downloadable from Hugging Face, each with its license checked; ComfyUI-like pipelines as node graphs in the editor for textures, images, 3D, sounds and voices. In games, only lightweight models. Blender/GIMP-like editing tools are a separate long-term track.
- **2026-11-05** · Motion capture from video: an AI plugin pipeline producing animation assets (pose detection with MediaPipe or an ONNX model, cleanup and foot locking, retargeting to the character skeleton, saved as a regular animation played by ozz), with its own editor tool.
- **2026-11-11** · Character modeling from photos (AI plugin track): the body is reconstructed as a parametric body model fitted to several photos of the same person, then rigged and used as the base for clothing and soft-body simulation. The pipeline and the base body model are chosen by a benchmark spike ([legacy-2 #43](https://github.com/AIperture-Labs/AetherEngine-legacy-2/issues/43)) against real measurements (see *Prototypes*). The same body then serves as the target of the motion capture from video pipeline, so the spike also checks that it can be driven by video motion estimation and exported as a glTF skeleton for ozz.

## Superseded

Kept for the record; replaced by the entries of 2026-12-11 above.

- **2026-11-05** · Priorities: the engine first, then test projects and a game; the website is secondary.
- **2026-11-05** · Priorities: test projects come next to the engine, each one demonstrating and validating features as they are developed; the game follows afterwards; the website is secondary.
- **2026-11-05** · Test projects: one samples repository, one folder per test project, each validating one feature (triangle, audio…); a project that grows can move to its own repository.
- **2026-11-05** · Branches: features → `dev` (squash merge), `dev` → `main` (merge commit); `dev` is the default branch.
- **2026-11-05** · Planning: this file, then milestones and issues per repository, and one organization-level GitHub Project.
- **2026-11-05** · Milestones reorganized: the engine skeleton and the editor come first; rendering features (triangle, basics, ray tracing) are demos running inside the engine.
- **2026-11-08** · Labels: `scope:` (part of the repository), `agent:` and `model:` (who does the work); the Project's Area field stays the product.
