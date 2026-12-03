/// @copyright Copyright (c) 2026 Mousse. All Rights Reserved.
/// @file vector2d.inl
/// @brief
/// @author Matthias Stefan
/// @version 0.1
/// @date 2026-12-03

#pragma once

#include <algorithm>
#include <cassert>
#include <cmath>
#include <concepts>
#include <type_traits>

#include "mousse/core/math/vector2d.hpp"


namespace mousse
{

//~================================================================================
// Operators (members)

template <typename T>
constexpr Vector2<T>&
Vector2<T>::operator+=(const Vector2& other_) noexcept
{
    x += other_.x;
    y += other_.y;
    return *this;
}

template <typename T>
constexpr Vector2<T>&
Vector2<T>::operator-=(const Vector2& other_) noexcept
{
    x -= other_.x;
    y -= other_.y;
    return *this;
}

template <typename T>
constexpr Vector2<T>&
Vector2<T>::operator*=(T scalar_) noexcept
{
    x *= scalar_;
    y *= scalar_;
    return *this;
}

template <typename T>
constexpr Vector2<T>&
Vector2<T>::operator/=(T scalar_) noexcept
{
    x /= scalar_;
    y /= scalar_;
    return *this;
}

//~================================================================================
// Operators (free)

template <typename T>
constexpr Vector2<T>
operator+(const Vector2<T>& left_, const Vector2<T>& right_) noexcept
{
    return Vector2<T>(left_.x + right_.x, left_.y + right_.y);
}

template <typename T>
constexpr Vector2<T>
operator-(const Vector2<T>& left_, const Vector2<T>& right_) noexcept
{
    return Vector2<T>(left_.x - right_.x, left_.y - right_.y);
}

template <typename T>
constexpr Vector2<T>
operator-(const Vector2<T>& vector_) noexcept
{
    return Vector2<T>(-vector_.x, -vector_.y);
}

template <typename T>
constexpr Vector2<T>
operator*(const Vector2<T>& vector_, std::type_identity_t<T> scalar_) noexcept
{
    return Vector2<T>(vector_.x * scalar_, vector_.y * scalar_);
}

template <typename T>
constexpr Vector2<T>
operator*(std::type_identity_t<T> scalar_, const Vector2<T>& vector_) noexcept
{
    return Vector2<T>(scalar_ * vector_.x, scalar_ * vector_.y);
}

template <typename T>
constexpr Vector2<T>
operator/(const Vector2<T>& vector_, std::type_identity_t<T> scalar_) noexcept
{
    return Vector2<T>(vector_.x / scalar_, vector_.y / scalar_);
}

template <typename T>
constexpr b8
operator==(const Vector2<T>& left_, const Vector2<T>& right_) noexcept
{
    return left_.x == right_.x && left_.y == right_.y;
}

//~================================================================================
// Products

template <typename T>
constexpr T
Vector2<T>::dot(const Vector2& left_, const Vector2& right_) noexcept
{
    return static_cast<T>(left_.x * right_.x + left_.y * right_.y);
}

template <typename T>
constexpr T
Vector2<T>::cross(const Vector2& left_, const Vector2& right_) noexcept
{
    return static_cast<T>(left_.x * right_.y - right_.x * left_.y);
}

template <typename T>
constexpr Vector2<T>
Vector2<T>::multiply_components(const Vector2& left_, const Vector2& right_) noexcept
{
    return Vector2<T>(static_cast<T>(left_.x * right_.x), static_cast<T>(left_.y * right_.y));
}

template <typename T>
constexpr Vector2<T>
Vector2<T>::divide_components(const Vector2& left_, const Vector2& right_) noexcept
{
    return Vector2<T>(static_cast<T>(left_.x / right_.x), static_cast<T>(left_.y / right_.y));
}

//~================================================================================
// Length and distance

template <typename T>
constexpr T
Vector2<T>::length_squared(const Vector2& vector_) noexcept
{
    return static_cast<T>(vector_.x * vector_.x + vector_.y * vector_.y);
}

template <typename T>
T
Vector2<T>::length(const Vector2& vector_) noexcept
    requires std::floating_point<T>
{
    return std::sqrt(length_squared(vector_));
}

template <typename T>
constexpr T
Vector2<T>::distance_squared(const Vector2& from_, const Vector2& to_) noexcept
{
    const T delta_x = static_cast<T>(to_.x - from_.x);
    const T delta_y = static_cast<T>(to_.y - from_.y);
    return static_cast<T>(delta_x * delta_x + delta_y * delta_y);
}

template <typename T>
T
Vector2<T>::distance(const Vector2& from_, const Vector2& to_) noexcept
    requires std::floating_point<T>
{
    return std::sqrt(distance_squared(from_, to_));
}

//~================================================================================
// Normalization

template <typename T>
Vector2<T>
Vector2<T>::normalized(const Vector2& vector_) noexcept
    requires std::floating_point<T>
{
    return vector_ / length(vector_);
}

template <typename T>
Vector2<T>
Vector2<T>::normalized_or_zero(const Vector2& vector_) noexcept
    requires std::floating_point<T>
{
    const T length_value = length(vector_);
    if (!(length_value > T{0}))
    {
        return Vector2<T>::zero();
    }
    return vector_ / length_value;
}

template <typename T>
Vector2<T>
Vector2<T>::with_length(const Vector2& vector_, T length_) noexcept
    requires std::floating_point<T>
{
    return normalized_or_zero(vector_) * length_;
}

template <typename T>
Vector2<T>
Vector2<T>::clamp_length(const Vector2& vector_, T max_length_) noexcept
    requires std::floating_point<T>
{
    const T length_value = length(vector_);
    if (!(length_value > max_length_))
    {
        return vector_;
    }

    return vector_ * (max_length_ / length_value);
}

//~================================================================================
// Angles and rotation

template <typename T>
T
Vector2<T>::angle(const Vector2& vector_) noexcept
    requires std::floating_point<T>
{
    return std::atan2(vector_.y, vector_.x);
}

template <typename T>
T
Vector2<T>::angle_between(const Vector2& left_, const Vector2& right_) noexcept
    requires std::floating_point<T>
{
    return std::atan2(std::abs(Vector2<T>::cross(left_, right_)), Vector2<T>::dot(left_, right_));
}

template <typename T>
T
Vector2<T>::signed_angle_between(const Vector2& from_, const Vector2& to_) noexcept
    requires std::floating_point<T>
{
    return std::atan2(Vector2<T>::cross(from_, to_), Vector2<T>::dot(from_, to_));
}

template <typename T>
Vector2<T>
Vector2<T>::from_angle(T angle_radians_) noexcept
    requires std::floating_point<T>
{
    return Vector2<T>(std::cos(angle_radians_), std::sin(angle_radians_));
}

template <typename T>
Vector2<T>
Vector2<T>::rotate(const Vector2& vector_, T angle_radians_) noexcept
    requires std::floating_point<T>
{
    const T cos_value = std::cos(angle_radians_);
    const T sin_value = std::sin(angle_radians_);
    return Vector2<T>(
        vector_.x * cos_value - vector_.y * sin_value,
        vector_.x * sin_value + vector_.y * cos_value);
}

template <typename T>
Vector2<T>
Vector2<T>::rotate_around(const Vector2& vector_, const Vector2& pivot_, T angle_radians_) noexcept
    requires std::floating_point<T>
{
    return rotate(vector_ - pivot_, angle_radians_) + pivot_;
}

template <typename T>
constexpr Vector2<T>
Vector2<T>::perpendicular_left(const Vector2& vector_) noexcept
{
    return Vector2<T>(-vector_.y, vector_.x);
}

template <typename T>
constexpr Vector2<T>
Vector2<T>::perpendicular_right(const Vector2& vector_) noexcept
{
    return Vector2<T>(vector_.y, -vector_.x);
}

//~================================================================================
// Projection and reflection

template <typename T>
constexpr Vector2<T>
Vector2<T>::project(const Vector2& vector_, const Vector2& onto_) noexcept
    requires std::floating_point<T>
{
    return onto_ * (Vector2<T>::dot(vector_, onto_) / Vector2<T>::length_squared(onto_));
}

template <typename T>
constexpr Vector2<T>
Vector2<T>::reject(const Vector2& vector_, const Vector2& from_) noexcept
    requires std::floating_point<T>
{
    return vector_ - Vector2<T>::project(vector_, from_);
}

template <typename T>
constexpr Vector2<T>
Vector2<T>::reflect(const Vector2& vector_, const Vector2& normal_) noexcept
    requires std::floating_point<T>
{
    return vector_ - normal_ * (T{2} * Vector2<T>::dot(vector_, normal_));
}

//~================================================================================
// Interpolation

template <typename T>
constexpr Vector2<T>
Vector2<T>::lerp(const Vector2& from_, const Vector2& to_, T blend_) noexcept
    requires std::floating_point<T>
{
    return from_ * (T{1} - blend_) + to_ * blend_;
}

template <typename T>
Vector2<T>
Vector2<T>::move_towards(const Vector2& from_, const Vector2& to_, T max_distance_) noexcept
    requires std::floating_point<T>
{
    const Vector2 delta = to_ - from_;
    const T distance_to_target = Vector2<T>::length(delta);

    if (distance_to_target <= max_distance_)
    {
        return to_;
    }

    return from_ + delta * (max_distance_ / distance_to_target);
}

//~================================================================================
// Component-wise

template <typename T>
constexpr Vector2<T>
Vector2<T>::min_components(const Vector2& left_, const Vector2& right_) noexcept
{
    return Vector2<T>(std::min(left_.x, right_.x), std::min(left_.y, right_.y));
}

template <typename T>
constexpr Vector2<T>
Vector2<T>::max_components(const Vector2& left_, const Vector2& right_) noexcept
{
    return Vector2<T>(std::max(left_.x, right_.x), std::max(left_.y, right_.y));
}

template <typename T>
constexpr Vector2<T>
Vector2<T>::clamp_components(
    const Vector2& vector_, const Vector2& min_, const Vector2& max_) noexcept
{
    assert(min_.x <= max_.x && min_.y <= max_.y);
    return Vector2<T>(std::clamp(vector_.x, min_.x, max_.x), std::clamp(vector_.y, min_.y, max_.y));
}

template <typename T>
Vector2<T>
Vector2<T>::abs_components(const Vector2& vector_) noexcept
    requires std::is_signed_v<T>
{
    return Vector2<T>(std::abs(vector_.x), std::abs(vector_.y));
}

template <typename T>
Vector2<T>
Vector2<T>::floor_components(const Vector2& vector_) noexcept
    requires std::floating_point<T>
{
    return Vector2<T>(std::floor(vector_.x), std::floor(vector_.y));
}

template <typename T>
Vector2<T>
Vector2<T>::ceil_components(const Vector2& vector_) noexcept
    requires std::floating_point<T>
{
    return Vector2<T>(std::ceil(vector_.x), std::ceil(vector_.y));
}

template <typename T>
Vector2<T>
Vector2<T>::round_components(const Vector2& vector_) noexcept
    requires std::floating_point<T>
{
    return Vector2<T>(std::round(vector_.x), std::round(vector_.y));
}

//~================================================================================
// Comparison

template <typename T>
constexpr b8
Vector2<T>::is_zero(const Vector2& vector_) noexcept
{
    return vector_.x == T{0} && vector_.y == T{0};
}

template <typename T>
b8
Vector2<T>::is_nearly_zero(const Vector2& vector_, T tolerance_) noexcept
    requires std::floating_point<T>
{
    return std::abs(vector_.x) <= tolerance_ && std::abs(vector_.y) <= tolerance_;
}

template <typename T>
b8
Vector2<T>::is_nearly_equal(const Vector2& left_, const Vector2& right_, T tolerance_) noexcept
    requires std::floating_point<T>
{
    return Vector2<T>::is_nearly_zero(left_ - right_, tolerance_);
}

template <typename T>
b8
Vector2<T>::is_normalized(const Vector2& vector_, T tolerance_) noexcept
    requires std::floating_point<T>
{
    return std::abs(Vector2<T>::length(vector_) - T{1}) <= tolerance_;
}

//~================================================================================
// Polar coordinates

template <typename T>
Vector2<T>
Vector2<T>::from_polar(T radius_, T angle_radians_) noexcept
    requires std::floating_point<T>
{
    return Vector2<T>::from_angle(angle_radians_) * radius_;
}

template <typename T>
Vector2<T>
Vector2<T>::to_polar(const Vector2& vector_) noexcept
    requires std::floating_point<T>
{
    return Vector2<T>(Vector2<T>::length(vector_), Vector2<T>::angle(vector_));
}

} // namespace mousse
