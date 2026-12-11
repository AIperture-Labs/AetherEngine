# Assets, export and modding

Import, asset IDs, node graphs, cooking, modding. Ideas, not commitments: see the [index](README.md).

- **2026-11-05** · 3D assets: glTF 2.0 as the main import path (fastgltf), textures in KTX2 with Basis Universal, converted to an engine runtime format. Other formats come later as import/export plugins: ufbx for FBX, Assimp for the rest.
- **2026-11-05** · Assets: each asset has a unique ID in a TOML sidecar file next to it, so moving or renaming never breaks references. Imported data goes to a git-ignored cache. The editor watches files and hot-reloads textures, shaders, sounds and scripts.
- **2026-11-05** · Node graphs: one shared node graph system for audio, animation, materials and AI pipelines.
- **2026-11-05** · Export (cooking): scenes and assets converted to compressed binary and packed into archives (`.pak`-like), splittable for updates and DLC, shipped with the player and the game code linked statically, per platform.
- **2026-11-05** · Modding: a virtual file system mounting mod archives and folders over the game's, with priorities; mods are plugins with the same TOML descriptor, dependencies and load order; Lua as the modding language in a sandbox; native mods possible later through the stable C interface; the editor doubles as the modding kit with a mod project template. Steam Workshop / mod.io later.
