/// @copyright Copyright (c) 2026 Mousse. All Rights Reserved.
/// @file memory_tag.hpp
/// @brief Tags that attribute allocations to engine systems.
/// @author Matthias Stefan
/// @version 0.1
/// @date 2026-11-30

#pragma once

#include "mousse/core/defines.hpp"


namespace mousse
{

/// @brief Identifies the system an allocation belongs to.
enum class MemoryTag : u8
{
    /// @brief Allocations made outside of any memory scope.
    Untagged = 0,

    /// @brief Allocations of generic containers.
    Container,
    /// @brief Allocations of the engine core.
    Engine,
    /// @brief Allocations of the platform layer.
    Platform,
    /// @brief Allocations of the input subsystem.
    Input,

    Count
};

} // namespace mousse
