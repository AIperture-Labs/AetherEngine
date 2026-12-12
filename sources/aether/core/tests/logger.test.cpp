// Copyright (c) 2026 AIperture-Labs <xavier.beheydt@gmail.com>
// SPDX-License-Identifier: MPL-2.0

#include <doctest/doctest.h>

#include <aether/core/error.hpp>
#include <aether/core/logger.hpp>
#include <algorithm>
#include <array>
#include <cstddef>
#include <filesystem>
#include <format>
#include <fstream>
#include <regex>
#include <source_location>
#include <string>
#include <string_view>
#include <thread>
#include <vector>

// The tests assert literal values, which are the point.
// NOLINTBEGIN(cppcoreguidelines-avoid-magic-numbers)
namespace aether::core {

namespace {

// Sends the logs to a file of its own for the scope of a test, and reads them back.
class LogFile
{
public:
    explicit LogFile(std::string_view name) :
        m_path(std::filesystem::temp_directory_path() / std::format("aether_core_tests_{}.log", name))
    {
        REQUIRE(logToFile(m_path).has_value());
    }

    LogFile(const LogFile&)            = delete;
    LogFile(LogFile&&)                 = delete;
    LogFile& operator=(const LogFile&) = delete;
    LogFile& operator=(LogFile&&)      = delete;

    ~LogFile()
    {
        std::filesystem::remove(m_path);
    }

    [[nodiscard]]
    std::vector<std::string> lines() const
    {
        std::ifstream            file(m_path);
        std::vector<std::string> lines;
        for (std::string line; std::getline(file, line);)
        {
            lines.push_back(line);
        }
        return lines;
    }

private:
    std::filesystem::path m_path;
};

}  // namespace

TEST_CASE("a log call writes one line with the UTC time, severity, category, message and location")
{
    const LogFile  file("format");
    const Category category{.name = "test"};

    const auto line = std::source_location::current().line() + 1;
    log<ESeverity::Warning>(category, "{} + {} = {}", 1, 2, 3);
    flush();

    const auto lines = file.lines();
    REQUIRE(lines.size() == 1);
    const std::regex pattern(std::format(
        R"(\d{{4}}-\d\d-\d\d \d\d:\d\d:\d\d\.\d{{3}} \[warning\] \[test\] 1 \+ 2 = 3 \(logger\.test\.cpp:{}\))",
        line));
    CHECK(std::regex_match(lines.front(), pattern));
}

TEST_CASE("the log macros write at their severity, with the location of the macro call")
{
    const LogFile  file("macros");
    const Category category{.name = "test"};

    const auto line = std::source_location::current().line() + 1;
    AETHER_LOG_TRACE(category, "{}", "first");
    AETHER_LOG_DEBUG(category, "message");
    AETHER_LOG_INFO(category, "message");
    AETHER_LOG_WARNING(category, "message");
    AETHER_LOG_ERROR(category, "message");
    AETHER_LOG_FATAL(category, "message");
    flush();

    // The macros compile out what is below kMinSeverity.
    constexpr std::array<std::string_view, 6> kNames{"trace", "debug", "info", "warning", "error", "critical"};
    const auto                                first = static_cast<std::size_t>(kMinSeverity);
    const auto                                lines = file.lines();
    REQUIRE(lines.size() == kNames.size() - first);
    for (std::size_t index = 0; index < lines.size(); ++index)
    {
        CHECK(lines[index].contains(std::format("[{}] [test]", kNames[first + index])));
        CHECK(lines[index].ends_with(std::format("(logger.test.cpp:{})", line + first + index)));
    }
}

TEST_CASE("records below the minimum severity of their category are dropped, the other categories are not filtered")
{
    const LogFile  file("filter");
    const Category quiet{.name = "quiet", .minSeverity = ESeverity::Error};
    const Category other{.name = "other"};

    log<ESeverity::Warning>(quiet, "dropped");
    log<ESeverity::Error>(quiet, "kept");
    log<ESeverity::Warning>(other, "kept");
    flush();

    const auto lines = file.lines();
    REQUIRE(lines.size() == 2);
    CHECK(lines[0].contains("[error] [quiet] kept"));
    CHECK(lines[1].contains("[warning] [other] kept"));
}

TEST_CASE("a fatal record flushes the log file by itself")
{
    const LogFile  file("fatal");
    const Category category{.name = "test"};

    log<ESeverity::Fatal>(category, "last words");

    const auto lines = file.lines();
    REQUIRE(lines.size() == 1);
    CHECK(lines.front().contains("[critical] [test] last words"));
}

TEST_CASE("a new log file replaces the previous one")
{
    const LogFile  first("first");
    const Category category{.name = "test"};
    {
        const LogFile second("second");
        log<ESeverity::Warning>(category, "to the second file");
        flush();
        CHECK(second.lines().size() == 1);
    }
    CHECK(first.lines().empty());
}

TEST_CASE("logging to a file fails with an IO error when the file cannot be opened")
{
    // A directory cannot be opened as a file.
    const auto result = logToFile(std::filesystem::temp_directory_path());

    REQUIRE_FALSE(result.has_value());
    CHECK(result.error().code == EErrorCode::IoError);
    CHECK(result.error().message.contains("cannot open the log file"));
}

TEST_CASE("concurrent log calls write whole lines that never interleave")
{
    constexpr int  kThreads = 8;
    constexpr int  kLines   = 250;
    const LogFile  file("threads");
    const Category category{.name = "threads"};
    {
        std::vector<std::jthread> threads;
        for (int thread = 0; thread < kThreads; ++thread)
        {
            threads.emplace_back([&category, thread] {
                for (int line = 0; line < kLines; ++line)
                {
                    log<ESeverity::Warning>(category, "thread {} line {}", thread, line);
                }
            });
        }
    }
    flush();

    const auto       lines = file.lines();
    const std::regex pattern(R"(\S+ \S+ \[warning\] \[threads\] thread \d+ line \d+ \(logger\.test\.cpp:\d+\))");
    CHECK(lines.size() == kThreads * kLines);
    CHECK(std::ranges::all_of(lines, [&pattern](const std::string& line) { return std::regex_match(line, pattern); }));
}

}  // namespace aether::core

// NOLINTEND(cppcoreguidelines-avoid-magic-numbers)
