/// @copyright Copyright (c) 2026 Mousse. All Rights Reserved.
/// @file input_binding.hpp
/// @brief Callback that is invoked when an input action reaches a given phase.
/// @author Matthias Stefan
/// @version 0.1
/// @date 2026-12-01

#pragma once

#include <functional>
#include <utility>

#include "mousse/input/input_action_value.hpp"
#include "mousse/input/input_handle.hpp"
#include "mousse/input/input_types.hpp"


namespace mousse
{

/// @brief Connects an input action and phase to a callback.
class InputBinding
{
public:
    /// @brief Creates a binding for an action and phase.
    /// @param action_handle_ is the action to listen to.
    /// @param phase_ is the phase that fires the callback.
    /// @param on_action_ is the callback to invoke.
    explicit InputBinding(
        InputActionHandle action_handle_,
        InputActionPhase phase_,
        std::function<void(const InputActionValue&)> on_action_)
        : m_action_handle(action_handle_)
        , m_phase(phase_)
        , m_on_action(std::move(on_action_))
    {
    }

    /// @brief Gets the action the binding listens to.
    /// @return The action handle.
    [[nodiscard]] InputActionHandle get_action_handle() const
    {
        return m_action_handle;
    }

    /// @brief Gets the phase that fires the callback.
    /// @return The phase.
    [[nodiscard]] InputActionPhase get_phase() const
    {
        return m_phase;
    }

    /// @brief Invokes the callback if one is set.
    /// @param value_ is the value passed to the callback.
    void invoke(const InputActionValue& value_) const
    {
        if (m_on_action)
        {
            m_on_action(value_);
        }
    }

private:
    /// @brief Action the binding listens to.
    InputActionHandle m_action_handle;

    /// @brief Phase at which the callback is invoked.
    InputActionPhase m_phase;

    /// @brief Callback to invoke, empty if none is set.
    std::function<void(const InputActionValue&)> m_on_action = nullptr;
};

} // namespace mousse
