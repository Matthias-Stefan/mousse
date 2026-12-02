/// @copyright Copyright (c) 2026 Mousse. All Rights Reserved.
/// @file input_system.hpp
/// @brief
/// @author Matthias Stefan
/// @version 0.1
/// @date 2026-12-01

#pragma once

#include <expected>

#include "mousse/core/container/handle_pool.hpp"
#include "mousse/core/error.hpp"
#include "mousse/input/input_action.hpp"
#include "mousse/input/input_handle.hpp"
#include "mousse/input/input_mapping_group.hpp"
#include "mousse/platform/input/platform_key_code.hpp"


class InputSystem
{
public:
    InputSystem() = default;

    InputSystem(const InputSystem&) = delete;
    InputSystem& operator=(const InputSystem&) = delete;
    InputSystem(InputSystem&&) noexcept = default;
    InputSystem& operator=(InputSystem&&) noexcept = default;

    [[nodiscard]] std::expected<InputActionHandle, Error>
    add_input_action(InputActionType action_type_);

    [[nodiscard]] std::expected<InputMappingGroupHandle, Error> add_input_mapping_group();

    [[nodiscard]] std::expected<InputMappingHandle, Error> add_input_mapping(
        InputMappingGroupHandle group_handle_, InputActionHandle action_handle_, KeyCode key_code_);

private:
    HandlePool<InputAction> m_actions{};
    HandlePool<InputMappingGroup> m_mapping_groups{};
};
