# Ideas

The brainstorming of AetherEngine: every idea, choice and discussion kept
since the first restart, one file per subject. None of it is a commitment.
An idea becomes real when the game needs it: it is then selected as a step
of the [roadmap](../../ROADMAP.md), confirmed or changed at that moment, and
documented with the feature in `docs/`. The engine as it is built is drawn
in [docs/architecture.md](../architecture.md).

Entries dated 2026-11 come from the organization plan written at the first
restart. Links to `legacy-2` point to the archived repository of that
period.

## Index

| File | Subject |
| --- | --- |
| [game.md](game.md) | The game, and how it drives the engine |
| [target-architecture.md](target-architecture.md) | The split imagined in 2026-11: modules, hosts, content, build modes, plugins |
| [process.md](process.md) | Planning, branches, versions, licensing, priorities |
| [build-and-tooling.md](build-and-tooling.md) | C++, CMake, vcpkg, compilers, CI, editors and debugger |
| [core-services.md](core-services.md) | Logging, errors, memory, validation, profiling, math |
| [modules-and-plugins.md](modules-and-plugins.md) | Modules, content, plugins, projects, ECS, jobs, reflection, serialization |
| [platform-input-ui.md](platform-input-ui.md) | Window, input, editor and in-game UI, localization, cinematics |
| [rendering.md](rendering.md) | Vulkan, shaders, render graph, advanced rendering, VFX |
| [audio.md](audio.md) | Audio output, spatialization, synthesis |
| [scripting.md](scripting.md) | Lua for the game, Python for the editor |
| [assets-and-modding.md](assets-and-modding.md) | Import, asset IDs, node graphs, cooking, modding |
| [simulation-and-world.md](simulation-and-world.md) | Physics, animation, networking, navigation, large worlds, procedural, destruction |
| [ai.md](ai.md) | The AI plugin: inference, motion capture, characters from photos |
| [open-questions.md](open-questions.md) | Questions not settled yet, and the comparisons to run before choosing |

## How it works

- A new idea, or the outcome of a discussion, is added as one dated entry
  in the file of its subject. A subject that grows gets its own file, listed
  in the index above.
- Nothing is deleted: an idea that changes is rewritten with its new date,
  and the old one moves to a *Superseded* section of its file when its
  reason is worth keeping.
- Annotations go next to the entry they comment on.
- Research around a feature (articles, talks, libraries compared) goes in
  the file of its subject, next to the idea; general resources are linked
  from the `awesome-gamedev` list.
- When the game needs a feature, it becomes a step of the roadmap; once
  built, its documentation is written in `docs/`.
