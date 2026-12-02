/// @copyright Copyright (c) 2026 Mousse. All Rights Reserved.
/// @file input_mapping.hpp
/// @brief
/// @author Matthias Stefan
/// @version 0.1
/// @date 2026-12-01

#pragma once

#include "mousse/input/input_handle.hpp"
#include "mousse/platform/input/platform_key_code.hpp"


class InputMapping
{
public:
    explicit InputMapping(InputActionHandle action_handle_, KeyCode key_code_)
        : m_action_handle(action_handle_)
        , m_key_code(key_code_)
    {
    }

private:
    [[maybe_unused]] InputActionHandle m_action_handle;
    [[maybe_unused]] KeyCode m_key_code; ///< TODO: later: VirtualInput
};
