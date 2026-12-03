/// @copyright Copyright (c) 2026 Mousse. All Rights Reserved.
/// @file input_action.hpp
/// @brief
/// @author Matthias Stefan
/// @version 0.1
/// @date 2026-12-01

#pragma once

#include "mousse/input/input_types.hpp"


namespace mousse
{

/// @brief Description of an input action: what kind of value it produces.
class InputAction
{
public:
    /// @brief Creates an input action of the given type.
    /// @param input_action_type_ Kind of value the action produces.
    explicit InputAction(InputActionType input_action_type_);

    /// @brief Gets the kind of value the action produces.
    /// @return The type of the action.
    [[nodiscard]] InputActionType get_input_action_type() const
    {
        return m_input_action_type;
    }

    /// @brief Starts a new frame, keeps the last state and clears the current one.
    MOUSSE_INLINE_HINT void begin_frame()
    {
        m_was_active = m_is_active;
        m_is_active = false;
    }

    /// @brief Marks the action as active in the current frame.
    MOUSSE_INLINE_HINT void activate()
    {
        m_is_active = true;
    }

    /// @brief Gets whether the action became active in the current frame.
    /// @return @c true if active now and not in the last frame.
    [[nodiscard]] MOUSSE_INLINE_HINT b8 is_started() const
    {
        return m_is_active && !m_was_active;
    }

    /// @brief Gets whether the action is active in the current frame.
    /// @return @c true if active now.
    [[nodiscard]] MOUSSE_INLINE_HINT b8 is_triggered() const
    {
        return m_is_active;
    }

    /// @brief Gets whether the action stopped being active in the current frame.
    /// @return @c true if not active now and active in the last frame.
    [[nodiscard]] MOUSSE_INLINE_HINT b8 is_completed() const
    {
        return !m_is_active && m_was_active;
    }

    /// @brief Gets whether the action is in a phase in the current frame.
    /// @param phase_ is the @ref InputActionPhase to check.
    /// @return @c true if the action is in the phase.
    [[nodiscard]] MOUSSE_INLINE_HINT b8 is_in_phase(InputActionPhase phase_) const
    {
        switch (phase_)
        {
            case InputActionPhase::Started:
                return is_started();
            case InputActionPhase::Triggered:
                return is_triggered();
            case InputActionPhase::Completed:
                return is_completed();
            case InputActionPhase::Count:
                break;
        }

        return false;
    }

private:
    /// @brief Kind of value the action produces.
    InputActionType m_input_action_type = InputActionType::Bool;

    /// @brief Whether the action is active in the current frame.
    b8 m_is_active = false;

    /// @brief Whether the action was active in the last frame.
    b8 m_was_active = false;
};

} // namespace mousse
