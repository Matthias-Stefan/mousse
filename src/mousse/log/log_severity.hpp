/// @copyright Copyright (c) 2026 Mousse. All Rights Reserved.
/// @file log_severity.hpp
/// @brief
/// @author Matthias Stefan
/// @version 0.1
/// @date 2026-11-25

#pragma once

#include <string_view>


/// @brief The severity of the log message.
enum class LogSeverity
{
    Info,
    Success,
    Warning,
    Error,
    Fatal,
    Verbose
};

[[nodiscard]] constexpr std::string_view to_string(LogSeverity severity_)
{
    switch (severity_)
    {
        case LogSeverity::Info:
            return "info";
        case LogSeverity::Success:
            return "success";
        case LogSeverity::Warning:
            return "warning";
        case LogSeverity::Error:
            return "error";
        case LogSeverity::Fatal:
            return "fatal";
        case LogSeverity::Verbose:
            return "verbose";
    }

    return "unknown";
}

[[nodiscard]] constexpr std::string_view to_short_string(LogSeverity severity_)
{
    switch (severity_)
    {
        case LogSeverity::Info:
            return "inf";
        case LogSeverity::Success:
            return "suc";
        case LogSeverity::Warning:
            return "wrn";
        case LogSeverity::Error:
            return "err";
        case LogSeverity::Fatal:
            return "ftl";
        case LogSeverity::Verbose:
            return "vrb";
    }

    return "unk";
}

[[nodiscard]] constexpr std::string_view to_short_string_capital(LogSeverity severity_)
{
    switch (severity_)
    {
        case LogSeverity::Info:
            return "INF";
        case LogSeverity::Success:
            return "SUC";
        case LogSeverity::Warning:
            return "WRN";
        case LogSeverity::Error:
            return "ERR";
        case LogSeverity::Fatal:
            return "FTL";
        case LogSeverity::Verbose:
            return "VRB";
    }

    return "UNK";
}
