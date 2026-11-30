// Copyright (c) 2026 AIperture-Labs <xavier.beheydt@gmail.com>
// SPDX-License-Identifier: MPL-2.0
// Docs: https://en.cppreference.com/w/cpp/utility/expected

#pragma once

#include <expected>
#include <format>
#include <source_location>
#include <string>
#include <string_view>
#include <utility>

namespace aether::core {

enum class EErrorCode {
    Unknown,
    InvalidArgument,
    NotFound,
    OutOfRange,
    Unsupported,
    IoError,
};

struct Error
{
    EErrorCode           code = EErrorCode::Unknown;
    std::string          message;
    std::source_location location;
};

template <typename T>
using Result = std::expected<T, Error>;

using Status = Result<void>;

// Returns an `std::unexpected` so it converts to any Result<T> or Status; the location is the caller's.
[[nodiscard]]
inline std::unexpected<Error> makeError(EErrorCode           code,
                                        std::string          message,
                                        std::source_location location = std::source_location::current())
{
    return std::unexpected<Error>(Error{.code = code, .message = std::move(message), .location = location});
}

// The enumerator's name, e.g. "NotFound".
[[nodiscard]]
constexpr std::string_view errorCodeName(EErrorCode code) noexcept
{
    // TODO-HUMAN: return the name of each enumerator with an exhaustive switch, then remove this comment and the cast.
    static_cast<void>(code);
    return {};
}

}  // namespace aether::core

// Formats an Error as "<code>: <message> (<file name>:<line>)", e.g. "NotFound: shader.slang (loader.cpp:42)".
// Width, fill and alignment apply to the whole text, as for a string: "{:>60}".
template <>
struct std::formatter<aether::core::Error> : std::formatter<std::string_view>  // NOLINT(readability-identifier-naming)
{
    auto format(const aether::core::Error &error, std::format_context &context) const
    {
        // TODO-HUMAN: build the text, keep only the file name of error.location, and hand it to the base formatter
        // so the format spec applies; then remove this comment and the cast.
        static_cast<void>(error);
        return std::formatter<std::string_view>::format({}, context);
    }
};
