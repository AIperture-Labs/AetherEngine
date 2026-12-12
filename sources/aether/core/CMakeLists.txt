# Copyright (c) 2026 AIperture-Labs <xavier.beheydt@gmail.com>
# SPDX-License-Identifier: MPL-2.0
# Docs:
#   - https://github.com/g-truc/glm/blob/master/manual.md
#   - https://github.com/gabime/spdlog/wiki

# aether_core: fundamental types, version, logger and assertions of the engine.
message(STATUS "Configuring aether_core")

find_package(glm CONFIG REQUIRED)
find_package(spdlog CONFIG REQUIRED)

aether_add_engine_module(
    core
    SOURCES
        assert.cpp
        logger.cpp
        version.cpp
    PUBLIC
        glm::glm
    PRIVATE
        spdlog::spdlog
)

# The version comes from project() only.
configure_file(
    version.hpp.in
    "${CMAKE_CURRENT_BINARY_DIR}/include/aether/core/version.hpp"
    @ONLY
)

# Every module links core, which carries the build profile to all of them.
aether_apply_build_profile(aether_core)

if(BUILD_TESTS)
    aether_add_doctest(
        NAME aether_core_tests
        SOURCES
            tests/assert.test.cpp
            tests/error.test.cpp
            tests/error_format.test.cpp
            tests/logger.test.cpp
            tests/types.test.cpp
            tests/version.test.cpp
        LIBS AetherEngine::core
    )

    # The child process that fails on purpose, run by assert.test.cpp.
    add_executable(aether_core_assert_helper tests/assert_helper.cpp)
    target_link_libraries(aether_core_assert_helper PRIVATE AetherEngine::core)
    aether_enable_warnings(aether_core_assert_helper)
    add_dependencies(aether_core_tests aether_core_assert_helper)
    target_compile_definitions(
        aether_core_tests
        PRIVATE
            "AETHER_ASSERT_HELPER=\"$<TARGET_FILE:aether_core_assert_helper>\""
    )
endif()
