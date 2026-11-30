/// @copyright Copyright (c) 2026 Mousse. All Rights Reserved.
/// @file log.cpp
/// @brief
/// @author Matthias Stefan
/// @version 0.1
/// @date 2026-11-25

#include "mousse/log/log.hpp"

#include <cstdio>

#include "mousse/log/log_severity.hpp"
#include "mousse/platform/platform_detect.hpp"

#if defined(MOUSSE_PLATFORM_WINDOWS)
#include <windows.h>
#endif


void Log::info(std::string_view message_, std::source_location location_)
{
    Log::log(message_, location_, LogSeverity::Info);
}

void Log::success(std::string_view message_, std::source_location location_)
{
    Log::log(message_, location_, LogSeverity::Success);
}

void Log::warning(std::string_view message_, std::source_location location_)
{
    Log::log(message_, location_, LogSeverity::Warning);
}

void Log::error(std::string_view message_, std::source_location location_)
{
    Log::log(message_, location_, LogSeverity::Error);
}

void Log::fatal(std::string_view message_, std::source_location location_)
{
    Log::log(message_, location_, LogSeverity::Fatal);
}

void Log::verbose(std::string_view message_, std::source_location location_)
{
    Log::log(message_, location_, LogSeverity::Verbose);
}

void Log::set_console_color([[maybe_unused]] LogSeverity severity_)
{
#if defined(MOUSSE_PLATFORM_WINDOWS)
    HANDLE console_handle = GetStdHandle(STD_OUTPUT_HANDLE);
    WORD color_code = 0;
    switch (severity_)
    {
        default:
        case LogSeverity::Info:
            color_code = 7;
            break;
        case LogSeverity::Success:
            color_code = 10;
            break;
        case LogSeverity::Warning:
            color_code = 14;
            break;
        case LogSeverity::Error:
            color_code = 12;
            break;
        case LogSeverity::Fatal:
            color_code = 13;
            break;
        case LogSeverity::Verbose:
            color_code = 8;
            break;
    }

    SetConsoleTextAttribute(console_handle, color_code);
#endif
}

void Log::log(std::string_view message_, std::source_location location_, LogSeverity severity_)
{
    Log::set_console_color(severity_);
    std::printf(
        "[%s][%s:%u] %.*s\n",
        to_short_string(severity_).data(),
        location_.file_name(),
        location_.line(),
        static_cast<int>(message_.size()),
        message_.data());
}
