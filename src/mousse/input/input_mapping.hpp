/// @copyright Copyright (c) 2026 Mousse. All Rights Reserved.
/// @file input_mapping.hpp
/// @brief Mapping of a key to an input action.
/// @author Matthias Stefan
/// @version 0.1
/// @date 2026-12-01

#pragma once

#include "mousse/input/input_handle.hpp"
#include "mousse/platform/input/platform_key_code.hpp"


namespace mousse
{

/// @brief Maps a key to the input action it triggers.
class InputMapping
{
public:
    /// @brief Creates a mapping.
    /// @param action_handle_ is the @ref InputActionHandle the key triggers.
    /// @param key_code_ is the @ref KeyCode to map.
    explicit InputMapping(InputActionHandle action_handle_, KeyCode key_code_)
        : m_action_handle(action_handle_)
        , m_key_code(key_code_)
    {
    }

    /// @brief Gets the action the key triggers.
    /// @return The @ref InputActionHandle of the action.
    [[nodiscard]] MOUSSE_INLINE_HINT InputActionHandle get_action_handle() const
    {
        return m_action_handle;
    }

    /// @brief Gets the mapped key.
    /// @return The @ref KeyCode of the key.
    [[nodiscard]] MOUSSE_INLINE_HINT KeyCode key_code() const
    {
        return m_key_code;
    }

private:
    /// @brief Action the key triggers.
    InputActionHandle m_action_handle;

    // TODO: later: VirtualInput instead of KeyCode
    /// @brief Mapped key.
    KeyCode m_key_code;
};

} // namespace mousse
