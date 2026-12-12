# Development

What every contributor needs before writing engine code.

## Prerequisites

- Git, with the submodules: `git clone --recurse-submodules` (see
  [dependencies.md](dependencies.md) for vcpkg).
- CMake 3.31 or newer, and Ninja.
- A C++23 compiler with `std::expected`: Clang 20 or newer, on Linux.
- clang-format and clang-tidy from LLVM 23 or newer.

## Code style

Formatting comes from `.clang-format`, the checks from `.clang-tidy`; names
follow [naming.md](naming.md).

## Error handling: avoid exceptions

Engine code avoids exceptions: it does not throw. A function that can fail says
so in its return type, `Result<T>` (a value or an `Error`) or `Status` (success
or an `Error`), and the caller decides what to do: report it and carry on,
retry, or pass it up.

```cpp
[[nodiscard]]
Result<Texture> loadTexture(const std::filesystem::path &path);

auto texture = loadTexture("hero.png");
if (!texture)
{
    log<ESeverity::Error>(kRender, "{}", texture.error().message);
    return fallbackTexture();
}
```

Why:

- **Predictable cost.** A thrown exception unwinds the stack at a cost and a
  moment the frame loop does not control. A `Result` is a plain return
  value, as cheap on failure as on success.
- **Failures are visible.** The signature says a function can fail, and a
  function returning a `Result` is marked `[[nodiscard]]`, so ignoring the
  error is a compiler warning. An exception is invisible until it is thrown.
- **Errors are reported, not fatal.** A missing texture or a bad config line
  is logged and handled where it happens; the engine keeps running.
- **Boundaries.** An exception must not cross a DLL built with another
  runtime, a C API, or a Lua or Python script. A `Result` crosses them all.
- **Portability.** Some platforms and many engines build without exceptions;
  code that never throws stays portable.

### Standard library exceptions

The standard library still throws (`std::bad_alloc` when memory runs out,
for instance), so exceptions stay enabled in the build. Engine code keeps
clear of them:

- Prefer the APIs that do not throw: `std::from_chars` over `std::stoi`, the
  `std::error_code` overloads of `std::filesystem`, `find` or `contains` over
  `at`, a `std::format` string checked at compile time.
- Catch what a standard or third-party call still throws at the call site,
  and turn it into a `Result`.
- Running out of memory is treated as fatal: there is no recovering from it
  in a game.

Building without exceptions (`-fno-exceptions`, `/EHs-c-`) would make the
binaries smaller and rule out any `throw`, but on x64 an exception that is
never thrown costs almost nothing at run time. The decision waits for
measurements.

## Build and test

One preset, `x64-debug-clang` (Clang, Ninja, static libraries):

```sh
cmake --preset x64-debug-clang -DBUILD_TESTS=ON
cmake --build --preset x64-debug-clang
ctest --test-dir out/build/x64-debug-clang --output-on-failure
```

CI runs the same three commands on Linux, and checks the formatting.

## Modules

An engine module, in `sources/aether/<module>/`, is declared with one CMake function,
`aether_add_engine_module()` (`cmake/helpers/PrivateEngineModule.cmake`):

```cmake
aether_add_engine_module(core SOURCES logger.cpp PUBLIC glm::glm)
```

It gives the target `aether_core`, the alias `AetherEngine::core` and the
macro `AETHER_CORE_API` in `<aether/core/export.hpp>`, which marks the public
symbols, and compiles with warnings as errors. Headers and sources sit side
by side in the module's directory, tests in its `tests/` subdirectory, and
headers are included as `<aether/<module>/<file>.hpp>`. `PUBLIC` and
`PRIVATE` list the targets it links, as `target_link_libraries()` does.

## Logging

`<aether/core/logger.hpp>`. A module declares a `Category`, and logs through
the macros, with the syntax of `std::format`:

```cpp
inline Category kRender{.name = "render"};

AETHER_LOG_INFO(kRender, "swapchain {}x{}", width, height);
```

Each record is one line, `<UTC time> [<severity>] [<category>] <message>
(<file>:<line>)`, written to the standard error stream, and to a file after
`logToFile(path)`. A fatal record flushes them. A category has its own minimum
severity, and the build profile compiles out the calls below its own.

The backend is [spdlog](https://github.com/gabime/spdlog), private to
`logger.cpp`: engine code only includes `<aether/core/logger.hpp>`, so the
backend can change without touching the callers.

## Build profiles

The profile says what is compiled in or out; it is independent of
`CMAKE_BUILD_TYPE`, which only sets the optimisation. One cache variable,
`AETHER_BUILD_PROFILE`, picks it, and `aether_apply_build_profile()`
(`cmake/helpers/BuildProfile.cmake`) turns it into definitions on `aether_core`,
which reach every target linking it.

|                                                  | Debug                  | Development                  | Shipping                  |
| ------------------------------------------------ | ---------------------- | ---------------------------- | ------------------------- |
| Definition                                       | `AETHER_PROFILE_DEBUG` | `AETHER_PROFILE_DEVELOPMENT` | `AETHER_PROFILE_SHIPPING` |
| Logs (`AETHER_LOG_MIN_SEVERITY`)                 | all                    | from `Info`                  | from `Warning`            |
| `AETHER_ASSERT`                                  | on                     | on                           | compiled out              |
| `AETHER_VERIFY`                                  | checks                 | checks                       | evaluates only            |
| `AETHER_VALIDATION` (internal validation checks) | `1`                    | `1`                          | `0`                       |

The preset uses `Debug`. Pass another profile with
`-DAETHER_BUILD_PROFILE=<profile>`: `Development` with an optimized build
keeps the logs, assertions and validation, for performance tests and
profiling; `Shipping` measures the final performance.

In code, read the profile from `<aether/core/profile.hpp>`: `kBuildProfile`,
`kAssertionsEnabled` and `kValidationEnabled`. Validation layers and other
costly checks key off `kValidationEnabled` or `#if AETHER_VALIDATION`.

## Assertions

`<aether/core/assert.hpp>`; the message is optional, with the syntax of
`std::format`:

```cpp
AETHER_ASSERT(index < size, "index {} out of range", index);
AETHER_VERIFY(file.close());  // the call stays in Shipping
AETHER_UNREACHABLE();
```

- `AETHER_ASSERT` checks the condition where assertions are enabled; in
  Shipping it compiles out, condition included, so it must have no side effect.
- `AETHER_VERIFY` always evaluates the condition, and checks it where
  assertions are enabled.
- `AETHER_UNREACHABLE` fails where assertions are enabled, and is an
  optimiser hint (`std::unreachable`) in Shipping.

A failure logs a fatal record (the `assert` category, with the expression, the
message, the file and the line), which flushes the logs, then breaks into the
debugger, or kills the process when there is none.

An assertion reports a bug in the code, never an expected failure: those are
`Result` and `Status` (see above).
