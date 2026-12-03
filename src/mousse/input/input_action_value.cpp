/// @copyright Copyright (c) 2026 Mousse. All Rights Reserved.
/// @file input_action_value.cpp
/// @brief
/// @author Matthias Stefan
/// @version 0.1
/// @date 2026-12-02

#include "mousse/input/input_action_value.hpp"


namespace mousse
{

InputActionValue::InputActionValue(bool value_)
    : m_value(std::in_place_type<b8>, value_)
{
}

InputActionValue::InputActionValue(f32 value_)
    : m_value(std::in_place_type<f32>, value_)
{
}

b8
InputActionValue::as_bool() const
{
    const b8* value = std::get_if<b8>(&m_value);
    return value != nullptr ? *value : false;
}

f32
InputActionValue::as_float() const
{
    const f32* value = std::get_if<f32>(&m_value);
    return value != nullptr ? *value : 0.0f;
}

} // namespace mousse
