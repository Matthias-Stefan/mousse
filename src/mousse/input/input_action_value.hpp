/// @copyright Copyright (c) 2026 Mousse. All Rights Reserved.
/// @file input_action_value.hpp
/// @brief Typed value that an input action hands to its bindings.
/// @author Matthias Stefan
/// @version 0.1
/// @date 2026-12-02

#pragma once

#include <variant>

#include "mousse/input/input_types.hpp"


namespace mousse
{

/// @brief Value of an input action, its type follows the @ref InputActionType.
class InputActionValue
{
public:
    explicit InputActionValue(bool value_);
    explicit InputActionValue(f32 value_);
    // explicit InputActionValue(Vector2D value_);
    // explicit InputActionValue(Vector3D value_);

    /// @brief Gets the type of the stored value.
    /// @return The @ref InputActionType of the value.
    [[nodiscard]] MOUSSE_INLINE_HINT InputActionType get_type() const
    {
        return static_cast<InputActionType>(m_value.index());
    }

    /// @brief Gets the value as boolean.
    /// @return The stored @c b8, otherwise @c false if the value is not a boolean.
    [[nodiscard]] b8 as_bool() const;

    /// @brief Gets the value as float.
    /// @return The stored @c f32, otherwise @c 0.0f if the value is not a float.
    [[nodiscard]] f32 as_float() const;
    //[[nodiscard]] Vector2D as_vector2d() const;
    //[[nodiscard]] Vector3D as_vector3d() const;

private:
    /// @brief Stored value, the variant index matches the @ref InputActionType.
    std::variant<b8, f32 /*, Vector2D, Vector3D */> m_value{false};
};

} // namespace mousse
