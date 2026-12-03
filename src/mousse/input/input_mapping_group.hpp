/// @copyright Copyright (c) 2026 Mousse. All Rights Reserved.
/// @file input_binding_group.hpp
/// @brief Group of key to action mappings that is enabled as a whole.
/// @author Matthias Stefan
/// @version 0.1
/// @date 2026-12-01

#pragma once

#include <expected>

#include "mousse/core/container/handle_pool.hpp"
#include "mousse/input/input_handle.hpp"
#include "mousse/input/input_mapping.hpp"


namespace mousse
{

/// @brief Set of mappings that can be enabled and disabled together.
class InputMappingGroup
{
public:
    /// @brief Maps a key to an action.
    /// @param action_handle_ is the @ref InputActionHandle the key triggers.
    /// @param key_code_ is the @ref KeyCode to map.
    /// @return The @ref InputMappingHandle, otherwise an @ref Error.
    [[nodiscard]] std::expected<InputMappingHandle, Error>
    add_input_mapping(InputActionHandle action_handle_, KeyCode key_code_);

    /// @brief Removes a mapping.
    /// @param mapping_handle_ is the @ref InputMappingHandle to remove, reset on success.
    /// @return Nothing, otherwise an @ref Error.
    [[nodiscard]] std::expected<void, Error>
    remove_input_mapping(InputMappingHandle& mapping_handle_);

    /// @brief Gets a view over the mappings of the group.
    /// @return The view, empty if the group has no mapping.
    /// @warning Adding a mapping while iterating invalidates the view.
    [[nodiscard]] MOUSSE_INLINE_HINT auto input_mappings(this auto&& self)
    {
        return self.m_input_mappings.values();
    }

    /// @brief Gets whether the mappings of the group are evaluated.
    /// @return @c true if the group is enabled.
    [[nodiscard]] MOUSSE_INLINE_HINT b8 enabled() const
    {
        return m_enabled;
    }

    /// @brief Enables or disables the group.
    /// @param enabled_ is whether the mappings of the group are evaluated.
    MOUSSE_INLINE_HINT void set_enabled(b8 enabled_)
    {
        m_enabled = enabled_;
    }

private:
    /// @brief Mappings of the group.
    HandlePool<InputMapping> m_input_mappings{};

    /// @brief Whether the mappings are evaluated.
    b8 m_enabled = true;
};

} // namespace mousse
