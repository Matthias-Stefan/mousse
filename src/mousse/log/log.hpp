/// @copyright Copyright (c) 2026 Mousse. All Rights Reserved.
/// @file log.hpp
/// @brief
/// @author Matthias Stefan
/// @version 0.1
/// @date 2026-11-25

#pragma once

#include <source_location>
#include <string_view>

#include "mousse/log/log_severity.hpp"


class Log
{
public:
    static void info(
        std::string_view message_,
        std::source_location location_ = std::source_location::current());

    static void success(
        std::string_view message_,
        std::source_location location_ = std::source_location::current());

    static void warning(
        std::string_view message_,
        std::source_location location_ = std::source_location::current());

    static void error(
        std::string_view message_,
        std::source_location location_ = std::source_location::current());

    static void fatal(
        std::string_view message_,
        std::source_location location_ = std::source_location::current());

    static void verbose(
        std::string_view message_,
        std::source_location location_ = std::source_location::current());

private:
    static void set_console_color(
        LogSeverity severity_);

    static void log(
        std::string_view message_,
        std::source_location location_,
        LogSeverity severity_
    );

    static bool console_supports_color();
};
