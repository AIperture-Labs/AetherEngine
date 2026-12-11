# Copyright (c) 2026 AIperture-Labs <xavier.beheydt@gmail.com>
# SPDX-License-Identifier: MPL-2.0
# Docs:
#   - https://cmake.org/cmake/help/v4.1/index.html
#   - https://cliutils.gitlab.io/modern-cmake/README.html

cmake_minimum_required(VERSION 3.31...4.1)

project(
    AetherEngine
    VERSION 0.1.0
    LANGUAGES CXX
)

list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/cmake")
list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/cmake/helpers")
list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/cmake/modules")

include(Config)
include(BuildProfile)
include(CompilerWarnings)
include(CompileCommands)
include(PrivateEngineModule)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(AETHER_EXPORT_COMPILE_COMMANDS)
    aether_link_compile_commands()
endif()

# Unit tests live next to the code they test, in each module's directory.
if(BUILD_TESTS)
    enable_testing()
    include(Doctest)
endif()

add_subdirectory(sources)
