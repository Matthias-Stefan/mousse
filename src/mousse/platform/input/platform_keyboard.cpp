/// @copyright Copyright (c) 2026 Mousse. All Rights Reserved.
/// @file platform_keyboard.hpp
/// @brief
/// @author Matthias Stefan
/// @version 0.1
/// @date 2026-11-30

#include "mousse/platform/input/platform_keyboard.hpp"

#include <cassert>

#include "mousse/log/log.hpp"


namespace mousse
{

void
PlatformKeyboard::update()
{
    m_previous_state = m_current_state;
}

void
PlatformKeyboard::reset()
{
    m_current_state.fill(false);
}

void
PlatformKeyboard::set_key(KeyCode key_code_, bool is_down_)
{
    if (!is_valid_key_code(key_code_))
    {
        return;
    }

    m_current_state[static_cast<usize>(key_code_)] = is_down_;
}

bool
PlatformKeyboard::is_pressed(KeyCode key_code_) const
{
    if (!PlatformKeyboard::is_valid_key_code(key_code_))
        return false;

    const usize index = static_cast<usize>(key_code_);
    return m_current_state[index] && !m_previous_state[index];
}


bool
PlatformKeyboard::is_held(KeyCode key_code_) const
{
    if (!PlatformKeyboard::is_valid_key_code(key_code_))
        return false;

    const usize index = static_cast<usize>(key_code_);
    return m_current_state[index] && m_previous_state[index];
}


bool
PlatformKeyboard::is_released(KeyCode key_code_) const
{
    if (!PlatformKeyboard::is_valid_key_code(key_code_))
        return false;

    const usize index = static_cast<usize>(key_code_);
    return !m_current_state[index] && m_previous_state[index];
}

bool
PlatformKeyboard::is_valid_key_code(KeyCode key_code_)
{
    if (key_code_ == KeyCode::Unknown || key_code_ >= KeyCode::Count)
    {
        Log::warning("invalid key code");
        assert(false && "invalid key code");
        return false;
    }

    return true;
}

} // namespace mousse
