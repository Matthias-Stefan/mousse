/// @copyright Copyright (c) 2026 Mousse. All Rights Reserved.
/// @file input_action_value.hpp
/// @brief
/// @author Matthias Stefan
/// @version 0.1
/// @date 2026-12-02

#pragma once

#include <variant>

#include "mousse/input/input_types.hpp"


class InputActionValue
{
public:
    explicit InputActionValue(bool value_);
    explicit InputActionValue(f32 value_);
    // explicit InputActionValue(Vector2D value_);
    // explicit InputActionValue(Vector3D value_);

    [[nodiscard]] InputActionType get_type() const
    {
        return static_cast<InputActionType>(m_value.index());
    }

    [[nodiscard]] b8 as_bool() const;
    [[nodiscard]] f32 as_float() const;
    //[[nodiscard]] Vector2D as_vector2d() const;
    //[[nodiscard]] Vector3D as_vector3d() const;

private:
    std::variant<b8, f32 /*, Vector2D, Vector3D */> m_value{false};
};
