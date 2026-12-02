/// @copyright Copyright (c) 2026 Mousse. All Rights Reserved.
/// @file input_action_type.hpp
/// @brief
/// @author Matthias Stefan
/// @version 0.1
/// @date 2026-12-01

#pragma once

#include "mousse/core/defines.hpp"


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

    /// @brief Number of types, not a valid type itself.
    Count
};
