/// @copyright Copyright (c) 2026 Mousse. All Rights Reserved.
/// @file mousse_log.cpp
/// @brief
/// @author Matthias Stefan
/// @version 0.1
/// @date 2026-11-25

#include "mousse/log/log.hpp"

#include <cstdio>

#include "mousse/log/log_severity.hpp"

#if defined(MOUSSE_PLATFORM_WINDOWS)
    #include <io.h>
    #include <windows.h>
#else
    #include <unistd.h>
#endif


void Log::info(
    std::string_view message_,
    std::source_location location_)
{
    Log::log(message_, location_, LogSeverity::Info);
}

void Log::success(
    std::string_view message_,
    std::source_location location_)
{
    Log::log(message_, location_, LogSeverity::Success);
}

void Log::warning(
    std::string_view message_,
    std::source_location location_)
{
    Log::log(message_, location_, LogSeverity::Warning);
}

void Log::error(
    std::string_view message_,
    std::source_location location_)
{
    Log::log(message_, location_, LogSeverity::Error);
}

void Log::fatal(
    std::string_view message_,
    std::source_location location_)
{
    Log::log(message_, location_, LogSeverity::Fatal);
}

void Log::verbose(
    std::string_view message_,
    std::source_location location_)
{
    Log::log(message_, location_, LogSeverity::Verbose);
}

void Log::set_console_color(LogSeverity severity_)
{
    if (!console_supports_color())
    {
        return;
    }

    const char* color_code = nullptr;
    switch (severity_)
    {
        default:
        case LogSeverity::Info:
            color_code = "\033[0m";  // reset / default
            break;
        case LogSeverity::Success:
            color_code = "\033[92m"; // bright green
            break;
        case LogSeverity::Warning:
            color_code = "\033[93m"; // bright yellow
            break;
        case LogSeverity::Error:
            color_code = "\033[91m"; // bright red
            break;
        case LogSeverity::Fatal:
            color_code = "\033[95m"; // bright magenta
            break;
        case LogSeverity::Verbose:
            color_code = "\033[90m"; // gray
            break;
    }

    std::fputs(color_code, stdout);
}

void Log::log(
    std::string_view message_,
    std::source_location location_,
    LogSeverity severity_)
{
    Log::set_console_color(severity_);
    std::printf("[%s][%s:%u] %.*s\n",
        to_short_string(severity_).data(),
        location_.file_name(),
        location_.line(),
        static_cast<int>(message_.size()), message_.data());
}

bool Log::console_supports_color()
{
    static const bool supported = []
    {
#if defined(MOUSSE_PLATFORM_WINDOWS)
        if (_isatty(_fileno(stdout)) == 0)
        {
            return false;
        }

        HANDLE console_handle = GetStdHandle(STD_OUTPUT_HANDLE);
        DWORD console_mode = 0;
        if (GetConsoleMode(console_handle, &console_mode) == 0)
        {
            return false;
        }

        return SetConsoleMode(
            console_handle,
            console_mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING) != 0;
#else
        return isatty(fileno(stdout)) != 0;
#endif
    }();

    return supported;
}
