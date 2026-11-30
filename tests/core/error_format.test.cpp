// Copyright (c) 2026 AIperture-Labs <xavier.beheydt@gmail.com>
// SPDX-License-Identifier: MPL-2.0

#include <doctest/doctest.h>

#include <aether/core/error.hpp>
#include <aether/core/types.hpp>
#include <format>
#include <source_location>
#include <string>
#include <string_view>

namespace aether::core {

TEST_CASE("toString names every error code")
{
    CHECK(toString(EErrorCode::Unknown) == "Unknown");
    CHECK(toString(EErrorCode::InvalidArgument) == "InvalidArgument");
    CHECK(toString(EErrorCode::NotFound) == "NotFound");
    CHECK(toString(EErrorCode::OutOfRange) == "OutOfRange");
    CHECK(toString(EErrorCode::Unsupported) == "Unsupported");
    CHECK(toString(EErrorCode::IoError) == "IoError");
}

TEST_CASE("toString compiles in a constant expression, and gives the same name")
{
    constexpr std::string_view kName = toString(EErrorCode::NotFound);
    CHECK(kName == "NotFound");
}

TEST_CASE("an Error formats as its code, its message and the file name and line of its location")
{
    const u32   line  = std::source_location::current().line() + 1;
    const Error error = makeError(EErrorCode::NotFound, "shader.slang").error();

    CHECK(std::format("{}", error) == std::format("NotFound: shader.slang (error_format.test.cpp:{})", line));
}

TEST_CASE("the format spec of a string applies to the whole text")
{
    constexpr usize   kWidth = 80;  // The width written in the format strings below.
    const Error       error  = makeError(EErrorCode::IoError, "disk full").error();
    const std::string plain  = std::format("{}", error);

    REQUIRE(plain.size() < kWidth);
    CHECK(std::format("{:>80}", error) == std::string(kWidth - plain.size(), ' ') + plain);
    CHECK(std::format("{:*<80}", error) == plain + std::string(kWidth - plain.size(), '*'));
}

}  // namespace aether::core
