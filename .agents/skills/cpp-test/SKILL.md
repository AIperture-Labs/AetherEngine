---
name: cpp-test
description: Build and run the AetherEngine unit tests (doctest + CTest), or add new tests. Use when asked to run, write or fix tests, or to verify a change with tests.
---

# Test

Unit tests use [doctest](https://github.com/doctest/doctest), installed by vcpkg at configure time, and are run through CTest.

## 1. Configure and build with tests enabled

`BUILD_TESTS` is `OFF` by default:

```bash
cmake --preset <preset> -DBUILD_TESTS=ON
cmake --build --preset <preset>
```

See the [cmake-configure](../cmake-configure/SKILL.md) and [cmake-build](../cmake-build/SKILL.md) skills
for choosing the preset and handling failures.

## 2. Run

There are no test presets; point CTest at the binary directory:

```bash
ctest --test-dir out/build/<preset> --output-on-failure
```

| Goal                   | Flag         |
| ---------------------- | ------------ |
| Tests matching a regex | `-R <regex>` |
| Exclude tests          | `-E <regex>` |
| List without running   | `-N`         |
| Parallel run           | `-j <n>`     |

Test names are prefixed with their executable: `<executable>/<test case>`.

**If CTest prints `No tests were found`, report exactly that.** It means nothing ran — never
present it as a passing run.

## 3. Add tests

1. Put sources in the module's `tests/` subdirectory, `sources/aether/<module>/tests/`, named
   `<file>.test.cpp`, one executable per engine module.
2. Register the executable with `aether_add_doctest()` (`cmake/helpers/Doctest.cmake`) in the
   `if(BUILD_TESTS)` block of the module's `CMakeLists.txt`:

   ```cmake
   aether_add_doctest(
       NAME aether_<module>_tests
       SOURCES
           tests/foo.test.cpp
       LIBS AetherEngine::<module>
   )
   ```

   `LIBS` is optional. The helper creates the executable with its `main()`, links doctest, enables the
   warnings, and registers every test case with CTest as `<NAME>/<test case>`.

## Report

State the preset, the command, and the counts CTest prints (passed, failed, not run). For each
failure, give the test name and the assertion output.
