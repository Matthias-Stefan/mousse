/// @copyright Copyright (c) 2026 Mousse. All Rights Reserved.
/// @file input_types.hpp
/// @brief
/// @author Matthias Stefan
/// @version 0.1
/// @date 2026-12-01

#pragma once

#include "mousse/core/defines.hpp"


namespace mousse
{

/// @brief Kind of value an input action produces.
enum class InputActionType : u8
{
    /// @brief On/off value.
    Bool,
    /// @brief Single analog value.
    Float,
    /// @brief Two analog values.
    Vector2D,
    /// @brief Three analog values.
    Vector3D,

    Count
};

/// @brief Moment in the life of an input action at which a binding fires.
enum class InputActionPhase : u8
{
    /// @brief The action became active.
    Started,
    /// @brief The action is active, fires every frame.
    Triggered,
    /// @brief The action became inactive.
    Completed,

    Count
};

} // namespace mousse
