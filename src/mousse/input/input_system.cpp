/// @copyright Copyright (c) 2026 Mousse. All Rights Reserved.
/// @file input_system.cpp
/// @brief
/// @author Matthias Stefan
/// @version 0.1
/// @date 2026-12-02

#include "mousse/input/input_system.hpp"

#include <expected>
#include <handleapi.h>

#include "mousse/core/handle.hpp"
#include "mousse/input/input_action.hpp"
#include "mousse/input/input_action_type.hpp"
#include "mousse/input/input_mapping_group.hpp"


std::expected<InputActionHandle, Error>
InputSystem::add_input_action(InputActionType action_type_)
{
    if (action_type_ >= InputActionType::Count)
    {
        Log::error("invalid input action type");
        return std::unexpected(Error::InvalidArgument);
    }

    InputAction input_action(action_type_);

    auto create_handle_result = m_actions.create_handle(std::move(input_action));
    if (!create_handle_result)
    {
        return std::unexpected(std::move(create_handle_result).error());
    }

    return create_handle_result.value();
}

std::expected<InputMappingGroupHandle, Error>
InputSystem::add_input_mapping_group()
{
    auto create_handle_result = m_mapping_groups.create_handle(InputMappingGroup{});
    if (!create_handle_result)
    {
        return std::unexpected(std::move(create_handle_result).error());
    }

    return create_handle_result.value();
}

std::expected<InputMappingHandle, Error>
InputSystem::add_input_mapping(
    InputMappingGroupHandle group_handle_, InputActionHandle action_handle_, KeyCode key_code_)
{
    if (key_code_ >= KeyCode::Count)
    {
        Log::error("failed to add input mapping: invalid key code");
        return std::unexpected(Error::InvalidArgument);
    }

    if (m_actions.get(action_handle_) == nullptr)
    {
        Log::error("failed to add input mapping: unknown action handle");
        return std::unexpected(Error::InvalidArgument);
    }

    InputMappingGroup* mapping_group = m_mapping_groups.get(group_handle_);
    if (mapping_group == nullptr)
    {
        Log::error("failed to add input mapping: unknown mapping group handle");
        return std::unexpected(Error::InvalidArgument);
    }

    return mapping_group->add_input_mapping(action_handle_, key_code_);
}
