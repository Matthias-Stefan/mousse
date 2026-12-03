/// @copyright Copyright (c) 2026 Mousse. All Rights Reserved.
/// @file input_system.hpp
/// @brief
/// @author Matthias Stefan
/// @version 0.1
/// @date 2026-12-01

#pragma once

#include <expected>
#include <functional>

#include "mousse/core/container/handle_pool.hpp"
#include "mousse/core/error.hpp"
#include "mousse/input/input_action.hpp"
#include "mousse/input/input_binding.hpp"
#include "mousse/input/input_handle.hpp"
#include "mousse/input/input_mapping_group.hpp"
#include "mousse/platform/input/platform_key_code.hpp"
#include "mousse/platform/input/platform_keyboard.hpp"


namespace mousse
{

/// @brief Owns input actions, mapping groups and bindings.
class InputSystem
{
public:
    InputSystem() = default;

    InputSystem(const InputSystem&) = delete;
    InputSystem& operator=(const InputSystem&) = delete;
    InputSystem(InputSystem&&) noexcept = default;
    InputSystem& operator=(InputSystem&&) noexcept = default;

    /// @brief Evaluates all active mappings and fires the matching bindings.
    /// @param keyboard_ is the @ref PlatformKeyboard to read the key states from.
    /// @return Nothing, otherwise an @ref Error.
    [[nodiscard]] std::expected<void, Error> update(const PlatformKeyboard& keyboard_);

    //~================================================================================
    // Input Action

    /// @brief Adds an input action.
    /// @param action_type_ is the @ref InputActionType of the action.
    /// @return The @ref InputActionHandle, otherwise an @ref Error.
    [[nodiscard]] std::expected<InputActionHandle, Error>
    add_input_action(InputActionType action_type_);

    //~================================================================================
    // Input Mapping Group

    /// @brief Adds an empty mapping group.
    /// @return The @ref InputMappingGroupHandle, otherwise an @ref Error.
    [[nodiscard]] std::expected<InputMappingGroupHandle, Error> add_input_mapping_group();

    /// @brief Removes a mapping group and its mappings.
    /// @param group_handle_ is the @ref InputMappingGroupHandle to remove, reset on success.
    /// @return Nothing, otherwise an @ref Error.
    [[nodiscard]] std::expected<void, Error>
    remove_input_mapping_group(InputMappingGroupHandle& group_handle_);

    /// @brief Enables or disables a mapping group.
    /// @param group_handle_ is the @ref InputMappingGroupHandle of the group.
    /// @param enabled_ is whether the mappings of the group are evaluated.
    /// @return Nothing, otherwise an @ref Error.
    [[nodiscard]] std::expected<void, Error>
    set_input_mapping_group_enabled(InputMappingGroupHandle group_handle_, bool enabled_);

    //~================================================================================
    // Input Mapping

    /// @brief Maps a key to an action within a group.
    /// @param group_handle_ is the @ref InputMappingGroupHandle to add the mapping to.
    /// @param action_handle_ is the @ref InputActionHandle the key triggers.
    /// @param key_code_ is the @ref KeyCode to map.
    /// @return The @ref InputMappingHandle, otherwise an @ref Error.
    [[nodiscard]] std::expected<InputMappingHandle, Error> add_input_mapping(
        InputMappingGroupHandle group_handle_, InputActionHandle action_handle_, KeyCode key_code_);

    /// @brief Removes a mapping from a group.
    /// @param group_handle_ is the @ref InputMappingGroupHandle the mapping belongs to.
    /// @param mapping_handle_ is the @ref InputMappingHandle to remove, reset on success.
    /// @return Nothing, otherwise an @ref Error.
    [[nodiscard]] std::expected<void, Error> remove_input_mapping(
        InputMappingGroupHandle group_handle_, InputMappingHandle& mapping_handle_);

    //~================================================================================
    // Input Binding

    /// @brief Binds a callback to an action and phase.
    /// @param action_handle_ is the @ref InputActionHandle to listen to.
    /// @param phase_ is the @ref InputActionPhase that fires the callback.
    /// @param on_action_ is the callback to invoke.
    /// @return The @ref InputBindingHandle, otherwise an @ref Error.
    [[nodiscard]] std::expected<InputBindingHandle, Error> add_input_binding(
        InputActionHandle action_handle_,
        InputActionPhase phase_,
        std::function<void(const InputActionValue&)> on_action_);

    /// @brief Removes a binding.
    /// @param binding_handle_ is the @ref InputBindingHandle to remove, reset on success.
    /// @return Nothing, otherwise an @ref Error.
    [[nodiscard]] std::expected<void, Error>
    remove_input_binding(InputBindingHandle& binding_handle_);

private:
    /// @brief Registered input actions.
    HandlePool<InputAction> m_actions{};

    /// @brief Registered mapping groups.
    HandlePool<InputMappingGroup> m_mapping_groups{};

    /// @brief Registered bindings.
    HandlePool<InputBinding> m_input_bindings{};
};

} // namespace mousse
