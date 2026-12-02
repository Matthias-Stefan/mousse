/// @copyright Copyright (c) 2026 Mousse. All Rights Reserved.
/// @file input_system.hpp
/// @brief
/// @author Matthias Stefan
/// @version 0.1
/// @date 2026-12-01

#pragma once

#include <expected>
#include <vector>

#include "mousse/core/error.hpp"
#include "mousse/input/input_action.hpp"
#include "mousse/input/input_action_handle.hpp"


class InputSystem
{
public:
    InputSystem();

    InputSystem(const InputSystem&) = delete;
    InputSystem& operator=(const InputSystem&) = delete;
    InputSystem(InputSystem&&) noexcept = default;
    InputSystem& operator=(InputSystem&&) noexcept = default;

    [[nodiscard]] std::expected<InputActionHandle, Error>
    add_input_action(InputAction input_action_);

private:
    std::vector<InputAction> m_input_actions{};
};
