// Copyright (c) 2026 AIperture-Labs <xavier.beheydt@gmail.com>
// SPDX-License-Identifier: MPL-2.0

#include <aether/core/error.hpp>
#include <aether/core/logger.hpp>
#include <chrono>
#include <filesystem>
#include <format>
#include <fstream>
#include <iostream>
#include <memory>
#include <mutex>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace aether::core {

namespace {

// Synchronous: an asynchronous logger replaces this with a queue drained by a thread.
struct Dispatcher
{
    std::mutex                          mutex;
    std::vector<std::shared_ptr<ISink>> sinks;
};

Dispatcher& dispatcher()
{
    static Dispatcher instance;
    return instance;
}

std::string_view toString(ESeverity severity)
{
    switch (severity)
    {
        case ESeverity::Trace:
            return "trace";
        case ESeverity::Debug:
            return "debug";
        case ESeverity::Info:
            return "info";
        case ESeverity::Warning:
            return "warning";
        case ESeverity::Error:
            return "error";
        case ESeverity::Fatal:
            return "fatal";
    }
    std::unreachable();
}

class ConsoleSink final : public ISink
{
public:
    void write(const LogRecord& record) override
    {
        std::clog << formatRecord(record) << '\n';
    }

    void flush() override
    {
        std::clog.flush();
    }
};

class FileSink final : public ISink
{
public:
    explicit FileSink(std::ofstream file) : m_file(std::move(file))
    {
    }

    void write(const LogRecord& record) override
    {
        m_file << formatRecord(record) << '\n';
    }

    void flush() override
    {
        m_file.flush();
    }

private:
    std::ofstream m_file;
};

}  // namespace

void addSink(std::shared_ptr<ISink> sink)
{
    auto& [mutex, sinks] = dispatcher();
    const std::scoped_lock lock(mutex);
    sinks.push_back(std::move(sink));
}

void removeSink(const std::shared_ptr<ISink>& sink)
{
    auto& [mutex, sinks] = dispatcher();
    const std::scoped_lock lock(mutex);
    std::erase(sinks, sink);
}

void submit(LogRecord record)
{
    auto& [mutex, sinks] = dispatcher();
    const std::scoped_lock lock(mutex);
    for (const auto& sink : sinks)
    {
        sink->write(record);
    }
    if (record.severity == ESeverity::Fatal)
    {
        for (const auto& sink : sinks)
        {
            sink->flush();
        }
    }
}

void flush()
{
    auto& [mutex, sinks] = dispatcher();
    const std::scoped_lock lock(mutex);
    for (const auto& sink : sinks)
    {
        sink->flush();
    }
}

std::string formatRecord(const LogRecord& record)
{
    const std::string_view path = record.location.file_name();
    // npos + 1 wraps to 0: a path without a directory is kept whole.
    // TODO-HUMAN: replace this extraction with aether::core::fileName (<aether/core/path.hpp>), then drop the comment
    // above if it no longer applies here.
    const std::string_view file = path.substr(path.find_last_of("/\\") + 1);
    return std::format("{:%F %T} [{}] [{}] {} ({}:{})",
                       std::chrono::floor<std::chrono::milliseconds>(record.time),
                       toString(record.severity),
                       record.category,
                       record.message,
                       file,
                       record.location.line());
}

std::shared_ptr<ISink> makeConsoleSink()
{
    return std::make_shared<ConsoleSink>();
}

Result<std::shared_ptr<ISink>> makeFileSink(const std::filesystem::path& path)
{
    std::ofstream file(path);
    if (!file)
    {
        return makeError(EErrorCode::IoError, std::format("cannot open the log file {}", path.string()));
    }
    return std::make_shared<FileSink>(std::move(file));
}

}  // namespace aether::core
