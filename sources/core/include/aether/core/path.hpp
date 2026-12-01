// Copyright (c) 2026 AIperture-Labs <xavier.beheydt@gmail.com>
// SPDX-License-Identifier: MPL-2.0
// Doc: https://en.cppreference.com/w/cpp/string/basic_string_view

#pragma once

#include <string_view>

namespace aether::core {

// The last component of a path, split on '/' or '\', e.g. "loader.cpp" for "src/io\loader.cpp"; a path without a
// separator is returned whole.
[[nodiscard]]
constexpr std::string_view fileName(std::string_view path) noexcept
{
    // TODO-HUMAN: return the part of `path` after its last '/' or '\', or the whole of `path` if it has none.
    (void)path;
    return {};
}

}  // namespace aether::core
