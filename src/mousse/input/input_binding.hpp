/// @copyright Copyright (c) 2026 Mousse. All Rights Reserved.
/// @file input_binding.hpp
/// @brief
/// @author Matthias Stefan
/// @version 0.1
/// @date 2026-12-01

#pragma once

#include <functional>
#include <utility>


class InputBinding
{
public:
    explicit InputBinding(std::function<void()> on_action_)
        : m_on_action(std::move(on_action_))
    {
    }

private:
    [[maybe_unused]] std::function<void()> m_on_action = nullptr;
};
