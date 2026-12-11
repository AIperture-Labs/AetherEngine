// Copyright (c) 2026 AIperture-Labs <xavier.beheydt@gmail.com>
// SPDX-License-Identifier: MPL-2.0
// Docs:
//   - https://github.com/gabime/spdlog/wiki/Custom-formatting
//   - https://github.com/gabime/spdlog/wiki/Sinks

#include <spdlog/common.h>
#include <spdlog/logger.h>
#include <spdlog/pattern_formatter.h>
#include <spdlog/sinks/basic_file_sink.h>
#include <spdlog/sinks/dist_sink.h>
#include <spdlog/sinks/stdout_color_sinks.h>

#include <aether/core/error.hpp>
#include <aether/core/logger.hpp>
#include <filesystem>
#include <format>
#include <memory>
#include <mutex>
#include <source_location>
#include <string>
#include <string_view>
#include <utility>

namespace aether::core {

namespace {

// spdlog is the backend, and stays private to this file: the engine logs through <aether/core/logger.hpp> only.
struct Backend
{
    std::shared_ptr<spdlog::sinks::dist_sink_mt> sinks = std::make_shared<spdlog::sinks::dist_sink_mt>();
    spdlog::logger                               logger{"aether", sinks};
    std::mutex                                   fileMutex;
    spdlog::sink_ptr                             file;

    Backend()
    {
        sinks->add_sink(withFormat(std::make_shared<spdlog::sinks::stderr_color_sink_mt>()));
        logger.set_level(spdlog::level::trace);
        logger.flush_on(spdlog::level::critical);
    }

    // "<UTC time> [<severity>] <message> (<file>:<line>)"; the message starts with its category.
    static spdlog::sink_ptr withFormat(spdlog::sink_ptr sink)
    {
        sink->set_formatter(std::make_unique<spdlog::pattern_formatter>("%Y-%m-%d %H:%M:%S.%e [%^%l%$] %v (%s:%#)",
                                                                        spdlog::pattern_time_type::utc));
        return sink;
    }
};

Backend& backend()
{
    static Backend instance;
    return instance;
}

spdlog::level::level_enum toLevel(ESeverity severity)
{
    switch (severity)
    {
        case ESeverity::Trace:
            return spdlog::level::trace;
        case ESeverity::Debug:
            return spdlog::level::debug;
        case ESeverity::Info:
            return spdlog::level::info;
        case ESeverity::Warning:
            return spdlog::level::warn;
        case ESeverity::Error:
            return spdlog::level::err;
        case ESeverity::Fatal:
            return spdlog::level::critical;
    }
    std::unreachable();
}

}  // namespace

void submit(ESeverity severity, std::string_view category, std::string_view message, std::source_location location)
{
    backend().logger.log(
        spdlog::source_loc{location.file_name(), static_cast<int>(location.line()), location.function_name()},
        toLevel(severity),
        std::format("[{}] {}", category, message));
}

Status logToFile(const std::filesystem::path& path)
{
    spdlog::sink_ptr file;
    // spdlog reports a file it cannot open with an exception.
    try
    {
        file = Backend::withFormat(std::make_shared<spdlog::sinks::basic_file_sink_mt>(path.string(), true));
    } catch (const spdlog::spdlog_ex& exception)
    {
        return makeError(EErrorCode::IoError,
                         std::format("cannot open the log file {}: {}", path.string(), exception.what()));
    }

    auto&                  state = backend();
    const std::scoped_lock lock(state.fileMutex);
    if (state.file)
    {
        state.sinks->remove_sink(state.file);
    }
    state.file = std::move(file);
    state.sinks->add_sink(state.file);
    return {};
}

void flush()
{
    backend().logger.flush();
}

}  // namespace aether::core
