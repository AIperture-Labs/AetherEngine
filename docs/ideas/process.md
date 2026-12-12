# Project and process

Planning, branches, versions, licensing, priorities. Ideas, not commitments: see the [index](README.md).

## Restart of 2026-12-11

- **2026-12-11** · AetherEngine restarts from an empty repository; the previous one is archived as `AetherEngine-legacy-2` and used as a source to pick from, like `AetherEngine-legacy`.
- **2026-12-11** · Planning: `ROADMAP.md` in this repository, written one step at a time as game features are selected; this folder keeps the ideas; each feature is documented in `docs/` once built. No decision log.
- **2026-12-11** · Branches: one long-lived branch, `main`. Work goes through pull requests into `main`, squash-merged. No `dev` branch.
- **2026-12-11** · CI runs on Linux only for now. Windows stays a target of the engine; its CI job comes back later.
- **2026-12-11** · Simple first: one build preset (Linux, Clang, debug, static), CI limited to formatting, build and tests, a library instead of in-house code where one fits. Coverage, the shared build, clang-tidy in CI, the Windows presets and the Lua and Python rules come back when a step needs them.
- **2026-12-11** · The architecture of 2026-11 stays the target, kept in [target-architecture.md](target-architecture.md); [docs/architecture.md](../architecture.md) draws only what is built. Its elements are integrated when a step of the roadmap needs them, and the build configuration and the systems evolve along the way.
- **2026-12-11** · Start in tutorial mode: a quick repository setup (phase 0), then a Vulkan triangle written simply, following Sascha Willems' *How to Vulkan in 2026* with the Khronos tutorial as reference, on the Vulkan C API (volk, VMA). No render graph and no module split before the game needs them. After the triangle, the next steps are chosen together; vkguide.dev is the lead to go further.
- **2026-12-11** · Blog: articles in Markdown in the `blog/` folder of this repository for now, read on GitHub. The separate `blog` repository (Hugo, GitHub Pages) is set aside.
- **2026-12-11** · Agent instructions trimmed to what phase 0 and the triangle need. Come back when needed: the release process (version PR, tags, pre-releases; see the 2026-11-08 *Version* entry), the shared-library rules (export macros, hidden symbols, the reusable `aether_add_module()`), the learning mode (`TODO-HUMAN` exercises kept for the maintainer, prepared in the learning repository), and the procedure to add a new language or tool (coding rules, format/lint/test skills, repo-wide configs).

## Since the first restart (2026-11)

- **2026-11-05** · AetherEngine restarts from an empty repository; the old one is archived as `AetherEngine-legacy` and used as a source to pick from.
- **2026-11-05** · License: MPL-2.0. Games can stay closed; modified engine files must be published with them.
- **2026-11-05** · VS Code support is dropped; Neovim will be integrated later.
- **2026-11-05** · Agent setup carried over: `AGENTS.md` (no `CLAUDE.md`), `.agents/` instructions and skills, `.claude/skills` symlink.
- **2026-11-05** · Documentation lives in each repository's `docs/`; no GitHub wiki.
- **2026-11-08** · Version: `VERSION` in `project()` only, set by a release PR before each tag; pre-releases (`-alpha.N`, `-beta.N`, `-rc.N`) are carried by the tag.
- **2026-11-08** · Header comment of source and config files: organization copyright, SPDX identifier, optional doc link; no contributors list (authorship is in git).

## Superseded

Kept for the record; replaced by the entries of 2026-12-11 above.

- **2026-11-05** · Priorities: the engine first, then test projects and a game; the website is secondary.
- **2026-11-05** · Priorities: test projects come next to the engine, each one demonstrating and validating features as they are developed; the game follows afterwards; the website is secondary.
- **2026-11-05** · Test projects: one samples repository, one folder per test project, each validating one feature (triangle, audio…); a project that grows can move to its own repository.
- **2026-11-05** · Branches: features → `dev` (squash merge), `dev` → `main` (merge commit); `dev` is the default branch.
- **2026-11-05** · Planning: this file, then milestones and issues per repository, and one organization-level GitHub Project.
- **2026-11-05** · Milestones reorganized: the engine skeleton and the editor come first; rendering features (triangle, basics, ray tracing) are demos running inside the engine.
- **2026-11-08** · Labels: `scope:` (part of the repository), `agent:` and `model:` (who does the work); the Project's Area field stays the product.
