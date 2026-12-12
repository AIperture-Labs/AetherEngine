# Repository layout

Where things live. Read this before creating a file or a directory; if
nothing fits, ask instead of adding a top-level directory.

| Path                           | Content                                                                  |
| ------------------------------ | ------------------------------------------------------------------------ |
| `cmake/`                       | `Config.cmake`, the build options                                        |
| `cmake/helpers/`               | CMake functions, included by name                                        |
| `cmake/triplets/`              | vcpkg triplets and their toolchains                                      |
| `extern/vcpkg/`                | vcpkg, a git submodule pinned to the `builtin-baseline` commit           |
| `blog/`                        | The development blog, one Markdown file per article                      |
| `docs/`                        | Engine documentation (Markdown)                                          |
| `docs/architecture.md`         | The engine as it is built, drawn in Mermaid, updated with each step      |
| `docs/ideas/`                  | The brainstorming: ideas, choices discussed, open questions              |
| `sources/aether/<module>/`     | An engine module, its tests in `tests/` (see [Modules](#modules))        |
| `.github/workflows/`           | CI (`ci.yml`)                                                            |
| `.agents/instructions/`        | Agent instructions                                                       |
| `.agents/instructions/coding/` | Coding rules, one file per language                                      |
| `.agents/skills/`              | Skills, one directory per skill                                          |
| `.claude/skills`               | Link to `.agents/skills`, so Claude Code finds the same skills           |
| `.worktrees/`                  | Git worktrees, ignored by git (see [repo-workflow.md](repo-workflow.md)) |
| `out/build/<preset>/`          | Build directories, ignored by git                                        |

Root files: `CMakeLists.txt`, `CMakePresets.json`, `vcpkg.json`,
`.clang-format`, `.clang-tidy`, `.clangd`, `.editorconfig`, `.gitattributes`,
`.gitignore`, `.gitmodules`, `AGENTS.md`, `LICENSE`, `README.md`,
`ROADMAP.md`.

## Modules

A module `<name>` is one directory, `sources/aether/<name>/`, holding side by
side its headers (`<file>.hpp`), its sources (`<file>.cpp`) and its
`CMakeLists.txt`, added from `sources/CMakeLists.txt`. Its tests
(`<file>.test.cpp`) and their helpers are in its `tests/` subdirectory. Headers are public; a header meant only for the
module's own sources goes in `sources/aether/<name>/private/`, which code
outside the module never includes.

## Rules

- Build outputs and generated files never go in the tree: they live in the
  build directory, ignored by git.
- A dependency is declared in `vcpkg.json` (manifest mode, pinned by its
  `builtin-baseline`); see
  [docs/dependencies.md](../../docs/dependencies.md).
- A new directory or a new kind of file updates this page in the same
  change.
