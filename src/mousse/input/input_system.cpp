/// @copyright Copyright (c) 2026 Mousse. All Rights Reserved.
/// @file input_system.cpp
/// @brief
/// @author Matthias Stefan
/// @version 0.1
/// @date 2026-12-02

#include "mousse/input/input_system.hpp"

#include <expected>
#include <functional>
#include <utility>

#include "mousse/core/handle.hpp"
#include "mousse/input/input_action.hpp"
#include "mousse/input/input_action_value.hpp"
#include "mousse/input/input_binding.hpp"
#include "mousse/input/input_mapping.hpp"
#include "mousse/input/input_mapping_group.hpp"
#include "mousse/input/input_types.hpp"
#include "mousse/memory/memory_tag.hpp"


namespace mousse
{

std::expected<void, Error>
InputSystem::update(const PlatformKeyboard& keyboard_)
{
    for (InputAction& action : m_actions.values())
    {
        action.begin_frame();
    }

    for (InputMappingGroup& mapping_group : m_mapping_groups.values())
    {
        if (!mapping_group.enabled())
        {
            continue;
        }

        for (const InputMapping& mapping : mapping_group.input_mappings())
        {
            if (!keyboard_.is_held(mapping.key_code()))
            {
                continue;
            }

            InputAction* action = m_actions.get(mapping.get_action_handle());
            if (action == nullptr)
            {
                continue;
            }

            action->activate();
        }
    }

    for (const InputBinding& binding : m_input_bindings.values())
    {
        InputAction* action = m_actions.get(binding.get_action_handle());
        if (action == nullptr)
        {
            continue;
        }

        if (!action->is_in_phase(binding.get_phase()))
        {
            continue;
        }

        binding.invoke(InputActionValue(action->is_triggered()));
    }

    return {};
}

std::expected<InputActionHandle, Error>
InputSystem::add_input_action(InputActionType action_type_)
{
    if (action_type_ >= InputActionType::Count)
    {
        Log::error_fn("invalid input action type");
        return std::unexpected(Error::InvalidArgument);
    }

    return m_actions.create_handle(InputAction(action_type_), MemoryTag::Input);
}

std::expected<InputMappingGroupHandle, Error>
InputSystem::add_input_mapping_group()
{
    return m_mapping_groups.create_handle(InputMappingGroup{}, MemoryTag::Input);
}

std::expected<void, Error>
InputSystem::remove_input_mapping_group(InputMappingGroupHandle& group_handle_)
{
    if (!m_mapping_groups.destroy_handle(group_handle_))
    {
        Log::error_fn("unknown mapping group handle");
        return std::unexpected(Error::InvalidArgument);
    }

    return {};
}

std::expected<void, Error>
InputSystem::set_input_mapping_group_enabled(InputMappingGroupHandle group_handle_, bool enabled_)
{
    InputMappingGroup* mapping_group = m_mapping_groups.get(group_handle_);
    if (mapping_group == nullptr)
    {
        Log::error_fn("unknown mapping group handle");
        return std::unexpected(Error::InvalidArgument);
    }

    mapping_group->set_enabled(enabled_);
    return {};
}

std::expected<InputMappingHandle, Error>
InputSystem::add_input_mapping(
    InputMappingGroupHandle group_handle_, InputActionHandle action_handle_, KeyCode key_code_)
{
    if (key_code_ >= KeyCode::Count)
    {
        Log::error_fn("invalid key code");
        return std::unexpected(Error::InvalidArgument);
    }

    if (m_actions.get(action_handle_) == nullptr)
    {
        Log::error_fn("unknown action handle");
        return std::unexpected(Error::InvalidArgument);
    }

    InputMappingGroup* mapping_group = m_mapping_groups.get(group_handle_);
    if (mapping_group == nullptr)
    {
        Log::error_fn("unknown mapping group handle");
        return std::unexpected(Error::InvalidArgument);
    }

    return mapping_group->add_input_mapping(action_handle_, key_code_);
}

std::expected<void, Error>
InputSystem::remove_input_mapping(
    InputMappingGroupHandle group_handle_, InputMappingHandle& mapping_handle_)
{
    InputMappingGroup* mapping_group = m_mapping_groups.get(group_handle_);
    if (mapping_group == nullptr)
    {
        Log::error_fn("unknown mapping group handle");
        return std::unexpected(Error::InvalidArgument);
    }

    return mapping_group->remove_input_mapping(mapping_handle_);
}

std::expected<InputBindingHandle, Error>
InputSystem::add_input_binding(
    InputActionHandle action_handle_,
    InputActionPhase phase_,
    std::function<void(const InputActionValue&)> on_action_)
{
    if (phase_ >= InputActionPhase::Count)
    {
        Log::error_fn("invalid input action phase");
        return std::unexpected(Error::InvalidArgument);
    }

    if (m_actions.get(action_handle_) == nullptr)
    {
        Log::error_fn("unknown action handle");
        return std::unexpected(Error::InvalidArgument);
    }

    if (on_action_ == nullptr)
    {
        Log::error_fn("invalid callback");
        return std::unexpected(Error::InvalidArgument);
    }

    return m_input_bindings.create_handle(
        InputBinding(action_handle_, phase_, std::move(on_action_)), MemoryTag::Input);
}

std::expected<void, Error>
InputSystem::remove_input_binding(InputBindingHandle& binding_handle_)
{
    if (!m_input_bindings.destroy_handle(binding_handle_))
    {
        Log::error_fn("unknown binding handle");
        return std::unexpected(Error::InvalidArgument);
    }

    return {};
}

} // namespace mousse
