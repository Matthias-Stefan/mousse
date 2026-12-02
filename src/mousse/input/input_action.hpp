/// @copyright Copyright (c) 2026 Mousse. All Rights Reserved.
/// @file input_action.hpp
/// @brief
/// @author Matthias Stefan
/// @version 0.1
/// @date 2026-12-01

#pragma once

#include "mousse/input/input_action_type.hpp"


/// @brief Description of an input action: what kind of value it produces.
class InputAction
{
public:
    /// @brief Creates an input action of the given type.
    /// @param input_action_type_ Kind of value the action produces.
    explicit InputAction(InputActionType input_action_type_);

    /// @brief Gets the kind of value the action produces.
    /// @return The type of the action.
    [[nodiscard]] InputActionType get_input_action_type() const
    {
        return m_input_action_type;
    }

private:
    [[maybe_unused]] InputActionType m_input_action_type = InputActionType::Bool;
};
