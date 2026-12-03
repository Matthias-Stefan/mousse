/// @copyright Copyright (c) 2026 Mousse. All Rights Reserved.
/// @file error.hpp
/// @brief Common error codes for fallible operations.
/// @author Matthias Stefan
/// @version 0.1
/// @date 2026-11-26

#pragma once


namespace mousse
{

/// @brief Error codes returned by fallible operations.
enum class Error
{
    /// @brief An argument had a value that is not allowed.
    InvalidArgument,

    /// @brief An object could not be created.
    CreationFailed,

    /// @brief An operation could not be completed.
    OperationFailed,

    /// @brief An internal limit was reached.
    ResourceExhausted,

    /// @brief A memory allocation failed.
    OutOfMemory,
};

} // namespace mousse
