# Open questions

Questions not settled yet. Each one is answered when the game needs the
feature it belongs to; the answer is then documented with that feature, and
the idea is updated in its file (see the [index](README.md)).

## Questions

- **Plugin registration** — plugins follow the module and linking model
  ([legacy-2 #44](https://github.com/AIperture-Labs/AetherEngine-legacy-2/issues/44)), with an entry point per plugin; how they register
  and how their APIs accept validation layers ([legacy-2 #36](https://github.com/AIperture-Labs/AetherEngine-legacy-2/issues/36)) is
  settled with the first plugin.
- **Stable C interface** — to be checked: actual cost, generator design,
  memory ownership rules across the boundary, and whether it is worth it
  before a first Rust plugin.
- **Base body model** — Anny (Apache-2.0, open assets), SMPL-X (non-commercial license) or both (SMPL-X to prototype, a free model before any release). Several vision models are also non-commercial (Sapiens: CC-BY-NC 4.0). To settle from the body reconstruction spike, with each license checked in its repository.
- **Visual scripting** — something more technical than Blueprints, for
  example nodes holding code blocks (Lua), like Houdini's code nodes. To think
  through later.

## Comparisons to run

To run when the feature is implemented, before choosing:

- ECS: EnTT vs flecs.
- Lua binding: sol2 vs LuaBridge3.
- Jobs: enkiTS vs Taskflow.
- Reflection: the C++26 switch, with GCC 16.
- Behavior trees: BehaviorTree.CPP vs in-house on the node graph.
- Body reconstruction from photos: multi-image fitting of a body model (Anny or SMPL-X) vs feed-forward models (HART, PF-LHM, HAMSt3R), measured in cm against real measurements; a spike ([legacy-2 #43](https://github.com/AIperture-Labs/AetherEngine-legacy-2/issues/43)), before the AI plugin needs it. The same spike checks that the chosen body model can be driven by motion estimated from video (the *Motion capture from video* decision).
