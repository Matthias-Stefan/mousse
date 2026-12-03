/// @copyright Copyright (c) 2026 Mousse. All Rights Reserved.
/// @file platform_keyboard.hpp
/// @brief
/// @author Matthias Stefan
/// @version 0.1
/// @date 2026-11-30

#pragma once

#include <array>

#include "mousse/platform/input/platform_key_code.hpp"


namespace mousse
{

/// @brief Is the raw keyboard state of the current and the previous frame.
class PlatformKeyboard
{
public:
    virtual ~PlatformKeyboard() = default;

    /// @brief Copies the current keyboard state to the previous one.
    void update();

    /// @brief Releases all keys.
    void reset();

    /// @brief Sets the state of a key for the current frame.
    /// @param key_code_ is the @ref KeyCode of the key.
    /// @param is_down_ is @c true if the key went down, @c false if it went up.
    void set_key(KeyCode key_code_, bool is_down_);

    /// @brief Returns whether the key was pressed in this frame.
    /// @param key_code_ is the @ref KeyCode of the key.
    /// @return @c true only in the frame where the key went down, otherwise @c false.
    [[nodiscard]] bool is_pressed(KeyCode key_code_) const;

    /// @brief Returns whether the key is currently down.
    /// @param key_code_ is the @ref KeyCode of the key.
    /// @return @c true as long as the key is held down, otherwise @c false.
    [[nodiscard]] bool is_held(KeyCode key_code_) const;

    /// @brief Returns whether the key was released in this frame.
    /// @param key_code_ is the @ref KeyCode of the key.
    /// @return @c true only in the frame where the key went up, otherwise @c false.
    [[nodiscard]] bool is_released(KeyCode key_code_) const;

private:
    static bool is_valid_key_code(KeyCode key_code_);

private:
    std::array<bool, static_cast<usize>(KeyCode::Count)> m_current_state{false};
    std::array<bool, static_cast<usize>(KeyCode::Count)> m_previous_state{false};
};

} // namespace mousse
