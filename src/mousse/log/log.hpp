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


namespace mousse
{

/// @brief Writes severity-tagged messages to the console.
class Log
{
public:
    /// @brief Logs an info message.
    /// @param message_ is the text to log.
    /// @param location_ is the call site, set automatically.
    static void info(
        std::string_view message_,
        std::source_location location_ = std::source_location::current());

    /// @brief Logs a success message.
    /// @param message_ is the text to log.
    /// @param location_ is the call site, set automatically.
    static void success(
        std::string_view message_,
        std::source_location location_ = std::source_location::current());

    /// @brief Logs a warning message.
    /// @param message_ is the text to log.
    /// @param location_ is the call site, set automatically.
    static void warning(
        std::string_view message_,
        std::source_location location_ = std::source_location::current());

    /// @brief Logs an error message.
    /// @param message_ is the text to log.
    /// @param location_ is the call site, set automatically.
    static void error(
        std::string_view message_,
        std::source_location location_ = std::source_location::current());

    /// @brief Logs an error as "<function> failed: <reason>".
    /// @param reason_ is why the calling function failed.
    /// @param location_ is the call site, set automatically.
    static void error_fn(
        std::string_view reason_, std::source_location location_ = std::source_location::current());

    /// @brief Logs a fatal message.
    /// @param message_ is the text to log.
    /// @param location_ is the call site, set automatically.
    static void fatal(
        std::string_view message_,
        std::source_location location_ = std::source_location::current());

    /// @brief Logs a verbose message.
    /// @param message_ is the text to log.
    /// @param location_ is the call site, set automatically.
    static void verbose(
        std::string_view message_,
        std::source_location location_ = std::source_location::current());

private:
    /// @brief Sets the console color for a severity.
    static void set_console_color(LogSeverity severity_);

    /// @brief Writes a message with the given severity.
    static void
    log(std::string_view message_, std::source_location location_, LogSeverity severity_);

    /// @brief Checks whether the console supports colors.
    static bool console_supports_color();
};

} // namespace mousse
