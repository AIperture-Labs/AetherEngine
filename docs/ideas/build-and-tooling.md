# Language, build and tooling

C++, CMake, vcpkg, compilers, CI, editors and debugger. Ideas, not commitments: see the [index](README.md).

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
