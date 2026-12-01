// Copyright (c) 2026 AIperture-Labs <xavier.beheydt@gmail.com>
// SPDX-License-Identifier: MPL-2.0

#include <doctest/doctest.h>

#include <aether/core/path.hpp>
#include <string_view>

namespace aether::core {

TEST_CASE("fileName keeps what follows the last slash")
{
    CHECK(fileName("sources/core/src/logger.cpp") == "logger.cpp");
}

TEST_CASE("fileName keeps what follows the last backslash")
{
    CHECK(fileName("C:\\engine\\sources\\logger.cpp") == "logger.cpp");
}

TEST_CASE("fileName returns a path without a separator whole")
{
    CHECK(fileName("logger.cpp") == "logger.cpp");
}

TEST_CASE("fileName compiles in a constant expression, and gives the same file name")
{
    constexpr std::string_view kFile = fileName("sources/core/src/logger.cpp");
    CHECK(kFile == "logger.cpp");
}

}  // namespace aether::core
