/// @copyright Copyright (c) 2026 Mousse. All Rights Reserved.
/// @file log.cpp
/// @brief
/// @author Matthias Stefan
/// @version 0.1
/// @date 2026-11-25

#include "mousse/log/log.hpp"

#include <array>
#include <cstdio>
#include <format>

#include "mousse/core/defines.hpp"
#include "mousse/core/platform_detect.hpp"
#include "mousse/log/log_severity.hpp"


#if defined(MOUSSE_PLATFORM_WINDOWS)
#include <windows.h>
#endif


namespace mousse
{

void
Log::info(std::string_view message_, std::source_location location_)
{
    Log::log(message_, location_, LogSeverity::Info);
}

void
Log::success(std::string_view message_, std::source_location location_)
{
    Log::log(message_, location_, LogSeverity::Success);
}

void
Log::warning(std::string_view message_, std::source_location location_)
{
    Log::log(message_, location_, LogSeverity::Warning);
}

void
Log::error(std::string_view message_, std::source_location location_)
{
    Log::log(message_, location_, LogSeverity::Error);
}

void
Log::error_fn(std::string_view reason_, std::source_location location_)
{
    std::array<char, 1024> buffer{};
    const auto result = std::format_to_n(
        buffer.data(), buffer.size() - 1, "{} failed: {}", location_.function_name(), reason_);

    const usize length = static_cast<usize>(result.out - buffer.data());
    Log::log(std::string_view(buffer.data(), length), location_, LogSeverity::Error);
}

void
Log::fatal(std::string_view message_, std::source_location location_)
{
    Log::log(message_, location_, LogSeverity::Fatal);
}

void
Log::verbose(std::string_view message_, std::source_location location_)
{
    Log::log(message_, location_, LogSeverity::Verbose);
}

void
Log::set_console_color([[maybe_unused]] LogSeverity severity_)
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
#else
    const char* color_code = nullptr;
    switch (severity_)
    {
        default:
        case LogSeverity::Info:
            color_code = "\033[0m";
            break;
        case LogSeverity::Success:
            color_code = "\033[92m";
            break;
        case LogSeverity::Warning:
            color_code = "\033[93m";
            break;
        case LogSeverity::Error:
            color_code = "\033[91m";
            break;
        case LogSeverity::Fatal:
            color_code = "\033[95m";
            break;
        case LogSeverity::Verbose:
            color_code = "\033[90m";
            break;
    }

    std::fputs(color_code, stdout);
#endif
}

void
Log::log(std::string_view message_, std::source_location location_, LogSeverity severity_)
{
    Log::set_console_color(severity_);
    std::printf(
        "[%s][%s:%u] %.*s\n",
        to_short_string_capital(severity_).data(),
        location_.file_name(),
        location_.line(),
        static_cast<int>(message_.size()),
        message_.data());
#if !defined(MOUSSE_PLATFORM_WINDOWS)
    std::fputs("\033[0m", stdout);
#endif
}

} // namespace mousse
