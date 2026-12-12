# Copyright (c) 2026 AIperture-Labs <xavier.beheydt@gmail.com>
# SPDX-License-Identifier: MPL-2.0
# Docs:
#   - https://cmake.org/cmake/help/v4.1/command/add_library.html
#   - https://cmake.org/cmake/help/v4.1/module/GenerateExportHeader.html

include(GenerateExportHeader)

# aether_add_module(<name> [INCLUDE_ROOT <directory>] [INCLUDE_PREFIX <directory>] SOURCES <source>...
#                   [PUBLIC <target>...] [PRIVATE <target>...])
#
# Declare the module <name>: a library in C++23, with hidden symbols and an export macro. It is static, or
# shared with BUILD_SHARED_LIBS.
#
# - INCLUDE_ROOT is the directory the headers are included from; it defaults to include/, next to the
#   calling CMakeLists.txt.
# - <NAME>_API, from the generated <INCLUDE_PREFIX>/export.hpp, marks the exported symbols. INCLUDE_PREFIX
#   defaults to <name>.
# - PUBLIC and PRIVATE list the targets it links, as target_link_libraries() does.
function(aether_add_module name)
    cmake_parse_arguments(PARSE_ARGV 1 ARG "" "INCLUDE_ROOT;INCLUDE_PREFIX" "SOURCES;PUBLIC;PRIVATE")
    if(NOT ARG_INCLUDE_ROOT)
        set(ARG_INCLUDE_ROOT "${CMAKE_CURRENT_SOURCE_DIR}/include")
    endif()
    if(NOT ARG_INCLUDE_PREFIX)
        set(ARG_INCLUDE_PREFIX "${name}")
    endif()

    add_library(${name} ${ARG_SOURCES})
    target_link_libraries(${name} PUBLIC ${ARG_PUBLIC} PRIVATE ${ARG_PRIVATE})

    target_compile_features(${name} PUBLIC cxx_std_23)
    # Hidden by default so that only the symbols marked <NAME>_API are public; the shared and static builds
    # then expose the same interface.
    set_target_properties(
        ${name}
        PROPERTIES
            CXX_EXTENSIONS OFF
            CXX_VISIBILITY_PRESET hidden
            VISIBILITY_INLINES_HIDDEN ON
    )

    string(TOUPPER "${name}" upper_name)
    generate_export_header(
        ${name}
        BASE_NAME ${upper_name}
        EXPORT_MACRO_NAME ${upper_name}_API
        EXPORT_FILE_NAME "${CMAKE_CURRENT_BINARY_DIR}/include/${ARG_INCLUDE_PREFIX}/export.hpp"
    )
    target_include_directories(
        ${name}
        PUBLIC
            "${ARG_INCLUDE_ROOT}"
            "${CMAKE_CURRENT_BINARY_DIR}/include"
    )
endfunction()
