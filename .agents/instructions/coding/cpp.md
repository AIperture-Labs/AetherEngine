# C++ coding rules

Applies to every C++ source, header and test under `sources/`, never
to `extern/`. `.clang-format` and `.clang-tidy` at the root are the source of
truth.

- C++23. Headers `.hpp`, sources `.cpp`, tests `*.test.cpp`.
- The layout (indentation, line length, braces, pointers, attributes) is the
  one clang-format produces: see the
  [cpp-format](../../skills/cpp-format/SKILL.md) skill.
- Namespaces `aether::<module>`, closed with `}  // namespace aether::<module>`.
- Names follow [docs/naming.md](../../../docs/naming.md) (kind and scope
  prefixes), checked by clang-tidy; the boolean `b` prefix is checked in
  review.
- A module's headers and sources sit side by side in
  `sources/aether/<module>/` (`logger.hpp`, `logger.cpp`); its tests are in
  its `tests/` subdirectory (`tests/logger.test.cpp`).
  Headers are included with angle brackets and their full prefix, also from
  inside the module: `#include <aether/core/version.hpp>`. A header for the
  module's own sources only goes in `private/` and is never included from
  another module. The module's own
  header comes first, then the others, sorted by clang-format.
- A file includes every header it uses directly, and only those: it never
  relies on what another header includes, its own header included. Checked
  by clang-tidy (`misc-include-cleaner`).
- Avoid exceptions, so a failure never stops the program and the success
  path stays cheap: a function that can fail returns `Result<T>` or `Status`
  (`aether::core`), is `[[nodiscard]]`, and does not `throw`. Prefer the
  standard APIs that do not throw (`std::from_chars`, the `std::error_code`
  overloads of `std::filesystem`, `find` over `at`); catch what a standard or
  third-party call still throws at the call site and turn it into a `Result`.
  Why: [docs/development.md](../../../docs/development.md).
- Mark functions `noexcept` when they cannot throw.
- Prefer the `modernize-*` and `cppcoreguidelines-*` idioms: `nullptr`,
  `auto` where the type is obvious, smart pointers over owning raw pointers,
  `constexpr`/`const` by default.
- First-party code compiles with warnings as errors: fix the cause, never
  silence it with a pragma without a documented reason next to it.
- Tests use doctest: one `TEST_CASE` per behaviour, its name a sentence
  describing that behaviour. Every test checks something, at run time or
  with `static_assert`; when part of what it proves is that some code
  compiles, its name says so ("... compiles, and ...").
