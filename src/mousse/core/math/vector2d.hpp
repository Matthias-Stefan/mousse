/// @copyright Copyright (c) 2026 Mousse. All Rights Reserved.
/// @file vector2d.hpp
/// @brief
/// @author Matthias Stefan
/// @version 0.1
/// @date 2026-12-03

#pragma once

#include <concepts>
#include <type_traits>

#include "mousse/core/defines.hpp"


namespace mousse
{

template <typename T>
class Vector2
{
public:
    constexpr Vector2() = default;
    constexpr Vector2(T x0_, T x1_) noexcept
        : x(x0_)
        , y(x1_)
    {
    }

    // clang-format off

    /// @brief Default tolerance of the @c is_nearly_* functions.
    static constexpr T default_tolerance = static_cast<T>(1e-6);

    //~================================================================================
    // Factories

    /// @brief Creates the zero vector.
    /// @return The vector (0, 0).
    [[nodiscard]] MOUSSE_INLINE_HINT static constexpr Vector2 zero() noexcept { return Vector2(T{0}, T{0}); }

    //~================================================================================
    // Operators (members)

    /// @brief Adds a vector to this vector.
    /// @param other_ is the @ref Vector2 to add.
    /// @return This vector.
    constexpr Vector2& operator+=(const Vector2& other_) noexcept;

    /// @brief Subtracts a vector from this vector.
    /// @param other_ is the @ref Vector2 to subtract.
    /// @return This vector.
    constexpr Vector2& operator-=(const Vector2& other_) noexcept;

    /// @brief Multiplies both components by a scalar.
    /// @param scalar_ is the factor.
    /// @return This vector.
    constexpr Vector2& operator*=(T scalar_) noexcept;

    /// @brief Divides both components by a scalar.
    /// @param scalar_ is the divisor.
    /// @return This vector.
    constexpr Vector2& operator/=(T scalar_) noexcept;

    //~================================================================================
    // Products

    /// @brief Dot product of two vectors.
    /// @param left_ First vector.
    /// @param right_ Second vector.
    /// @return Sum of the component-wise products.
    [[nodiscard]] MOUSSE_INLINE_HINT static constexpr T dot(const Vector2& left_, const Vector2& right_) noexcept;

    /// @brief 2D cross product (the Z component of the 3D cross product).
    /// @param left_ First vector.
    /// @param right_ Second vector.
    /// @return Positive if @c right_ lies counter-clockwise of @c left_ (x right, y up), negative if clockwise, zero if parallel.
    [[nodiscard]] MOUSSE_INLINE_HINT static constexpr T cross(const Vector2& left_, const Vector2& right_) noexcept;

    /// @brief Component-wise product (Hadamard product).
    /// @param left_ First vector.
    /// @param right_ Second vector.
    /// @return Vector of the per-component products.
    [[nodiscard]] MOUSSE_INLINE_HINT static constexpr Vector2 multiply_components(const Vector2& left_, const Vector2& right_) noexcept;

    /// @brief Component-wise division.
    /// @pre No component of @c right_ is zero (undefined behavior for integer @c T).
    /// @param left_ Dividend vector.
    /// @param right_ Divisor vector.
    /// @return Vector of the per-component quotients.
    [[nodiscard]] MOUSSE_INLINE_HINT static constexpr Vector2 divide_components(const Vector2& left_, const Vector2& right_) noexcept;

    //~================================================================================
    // Length and distance

    /// @brief Squared length (avoids the square root).
    /// @param vector_ is the @ref Vector2 to measure.
    /// @return The squared length.
    [[nodiscard]] MOUSSE_INLINE_HINT static constexpr T length_squared(const Vector2& vector_) noexcept;

    /// @brief Euclidean length.
    /// @param vector_ is the @ref Vector2 to measure.
    /// @return The length.
    [[nodiscard]] MOUSSE_INLINE_HINT static T length(const Vector2& vector_) noexcept
        requires std::floating_point<T>;

    /// @brief Squared distance between two points.
    /// @param from_ is the first point.
    /// @param to_ is the second point.
    /// @return The squared distance.
    [[nodiscard]] MOUSSE_INLINE_HINT static constexpr T distance_squared(const Vector2& from_, const Vector2& to_) noexcept;

    /// @brief Distance between two points.
    /// @param from_ is the first point.
    /// @param to_ is the second point.
    /// @return The distance.
    [[nodiscard]] MOUSSE_INLINE_HINT static T distance(const Vector2& from_, const Vector2& to_) noexcept
        requires std::floating_point<T>;

    //~================================================================================
    // Normalization

    /// @brief Unit vector pointing in the same direction.
    /// @pre @c vector_ has a non-zero length.
    /// @param vector_ is the @ref Vector2 to normalize.
    /// @return The normalized vector.
    [[nodiscard]] MOUSSE_INLINE_HINT static Vector2 normalized(const Vector2& vector_) noexcept
        requires std::floating_point<T>;

    /// @brief Like @ref normalized, but safe for the zero vector.
    /// @param vector_ is the @ref Vector2 to normalize.
    /// @return The normalized vector, or the zero vector if @c vector_ has zero length.
    [[nodiscard]] MOUSSE_INLINE_HINT static Vector2 normalized_or_zero(const Vector2& vector_) noexcept
        requires std::floating_point<T>;

    /// @brief Rescales a vector to the given length, keeping its direction.
    /// @param vector_ is the @ref Vector2 to rescale.
    /// @param length_ is the new length.
    /// @return The rescaled vector, or the zero vector if @c vector_ has zero length.
    [[nodiscard]] MOUSSE_INLINE_HINT static Vector2 with_length(const Vector2& vector_, T length_) noexcept
        requires std::floating_point<T>;

    /// @brief Limits the length of a vector, keeping its direction.
    /// @param vector_ is the @ref Vector2 to limit.
    /// @param max_length_ is the maximum allowed length.
    /// @return @c vector_ unchanged if it is short enough, otherwise rescaled to @c max_length_.
    [[nodiscard]] MOUSSE_INLINE_HINT static Vector2 clamp_length(const Vector2& vector_, T max_length_) noexcept
        requires std::floating_point<T>;

    //~================================================================================
    // Angles and rotation

    /// @brief Angle between the positive x axis and a vector.
    /// @param vector_ is the @ref Vector2 to measure.
    /// @return The angle in radians in (-pi, pi].
    [[nodiscard]] MOUSSE_INLINE_HINT static T angle(const Vector2& vector_) noexcept
        requires std::floating_point<T>;

    /// @brief Unsigned angle between two vectors.
    /// @param left_ is the first @ref Vector2.
    /// @param right_ is the second @ref Vector2.
    /// @return The angle in radians in [0, pi].
    [[nodiscard]] MOUSSE_INLINE_HINT static T angle_between(const Vector2& left_, const Vector2& right_) noexcept
        requires std::floating_point<T>;

    /// @brief Signed angle from one vector to another.
    /// @param from_ is the start @ref Vector2.
    /// @param to_ is the target @ref Vector2.
    /// @return The angle in radians in (-pi, pi], positive if counter-clockwise (y up).
    [[nodiscard]] MOUSSE_INLINE_HINT static T signed_angle_between(const Vector2& from_, const Vector2& to_) noexcept
        requires std::floating_point<T>;

    /// @brief Unit vector for an angle.
    /// @param angle_radians_ is the angle to the positive x axis in radians.
    /// @return The vector (cos, sin).
    [[nodiscard]] MOUSSE_INLINE_HINT static Vector2 from_angle(T angle_radians_) noexcept
        requires std::floating_point<T>;

    /// @brief Rotates a vector around the origin.
    /// @param vector_ is the @ref Vector2 to rotate.
    /// @param angle_radians_ is the rotation in radians, positive counter-clockwise (y up).
    /// @return The rotated vector.
    [[nodiscard]] MOUSSE_INLINE_HINT static Vector2 rotate(const Vector2& vector_, T angle_radians_) noexcept
        requires std::floating_point<T>;

    /// @brief Rotates a point around a pivot point.
    /// @param vector_ is the point to rotate.
    /// @param pivot_ is the point to rotate around.
    /// @param angle_radians_ is the rotation in radians, positive counter-clockwise (y up).
    /// @return The rotated point.
    [[nodiscard]] MOUSSE_INLINE_HINT static Vector2 rotate_around(const Vector2& vector_, const Vector2& pivot_, T angle_radians_) noexcept
        requires std::floating_point<T>;

    /// @brief Vector rotated by 90 degrees counter-clockwise (y up).
    /// @param vector_ is the @ref Vector2 to rotate.
    /// @return The vector (-y, x).
    [[nodiscard]] MOUSSE_INLINE_HINT static constexpr Vector2 perpendicular_left(const Vector2& vector_) noexcept;

    /// @brief Vector rotated by 90 degrees clockwise (y up).
    /// @param vector_ is the @ref Vector2 to rotate.
    /// @return The vector (y, -x).
    [[nodiscard]] MOUSSE_INLINE_HINT static constexpr Vector2 perpendicular_right(const Vector2& vector_) noexcept;

    //~================================================================================
    // Projection and reflection

    /// @brief Projection of a vector onto another vector.
    /// @pre @c onto_ has a non-zero length.
    /// @param vector_ is the @ref Vector2 to project.
    /// @param onto_ is the @ref Vector2 to project onto.
    /// @return The part of @c vector_ that is parallel to @c onto_.
    [[nodiscard]] MOUSSE_INLINE_HINT static constexpr Vector2 project(const Vector2& vector_, const Vector2& onto_) noexcept
        requires std::floating_point<T>;

    /// @brief Rejection of a vector from another vector.
    /// @pre @c from_ has a non-zero length.
    /// @param vector_ is the @ref Vector2 to split.
    /// @param from_ is the @ref Vector2 to reject from.
    /// @return The part of @c vector_ that is perpendicular to @c from_.
    [[nodiscard]] MOUSSE_INLINE_HINT static constexpr Vector2 reject(const Vector2& vector_, const Vector2& from_) noexcept
        requires std::floating_point<T>;

    /// @brief Reflects a vector at a surface.
    /// @pre @c normal_ is normalized.
    /// @param vector_ is the incoming @ref Vector2.
    /// @param normal_ is the surface normal.
    /// @return The reflected vector.
    [[nodiscard]] MOUSSE_INLINE_HINT static constexpr Vector2 reflect(const Vector2& vector_, const Vector2& normal_) noexcept
        requires std::floating_point<T>;

    //~================================================================================
    // Interpolation

    /// @brief Linear interpolation between two vectors (not clamped).
    /// @param from_ is the start @ref Vector2.
    /// @param to_ is the end @ref Vector2.
    /// @param blend_ is the blend factor, @c 0 gives @c from_ and @c 1 gives @c to_.
    /// @return The interpolated vector.
    [[nodiscard]] MOUSSE_INLINE_HINT static constexpr Vector2 lerp(const Vector2& from_, const Vector2& to_, T blend_) noexcept
        requires std::floating_point<T>;

    /// @brief Moves a point towards a target without overshooting.
    /// @param from_ is the current point.
    /// @param to_ is the target point.
    /// @param max_distance_ is the maximum distance to move.
    /// @return The new point, equal to @c to_ if it is within reach.
    [[nodiscard]] MOUSSE_INLINE_HINT static Vector2 move_towards(const Vector2& from_, const Vector2& to_, T max_distance_) noexcept
        requires std::floating_point<T>;

    //~================================================================================
    // Component-wise

    /// @brief Component-wise minimum.
    /// @param left_ is the first @ref Vector2.
    /// @param right_ is the second @ref Vector2.
    /// @return Vector of the smaller values per component.
    [[nodiscard]] MOUSSE_INLINE_HINT static constexpr Vector2 min_components(const Vector2& left_, const Vector2& right_) noexcept;

    /// @brief Component-wise maximum.
    /// @param left_ is the first @ref Vector2.
    /// @param right_ is the second @ref Vector2.
    /// @return Vector of the larger values per component.
    [[nodiscard]] MOUSSE_INLINE_HINT static constexpr Vector2 max_components(const Vector2& left_, const Vector2& right_) noexcept;

    /// @brief Clamps each component to a range.
    /// @pre @c min_ is less than or equal to @c max_ per component.
    /// @param vector_ is the @ref Vector2 to clamp.
    /// @param min_ is the lower bound per component.
    /// @param max_ is the upper bound per component.
    /// @return The clamped vector.
    [[nodiscard]] MOUSSE_INLINE_HINT static constexpr Vector2 clamp_components(const Vector2& vector_, const Vector2& min_, const Vector2& max_) noexcept;

    /// @brief Absolute value of each component.
    /// @param vector_ is the @ref Vector2 to process.
    /// @return The vector with non-negative components.
    [[nodiscard]] MOUSSE_INLINE_HINT static Vector2 abs_components(const Vector2& vector_) noexcept
        requires std::is_signed_v<T>;

    /// @brief Rounds each component down.
    /// @param vector_ is the @ref Vector2 to process.
    /// @return The vector with floored components.
    [[nodiscard]] MOUSSE_INLINE_HINT static Vector2 floor_components(const Vector2& vector_) noexcept
        requires std::floating_point<T>;

    /// @brief Rounds each component up.
    /// @param vector_ is the @ref Vector2 to process.
    /// @return The vector with ceiled components.
    [[nodiscard]] MOUSSE_INLINE_HINT static Vector2 ceil_components(const Vector2& vector_) noexcept
        requires std::floating_point<T>;

    /// @brief Rounds each component to the nearest integer value.
    /// @param vector_ is the @ref Vector2 to process.
    /// @return The vector with rounded components.
    [[nodiscard]] MOUSSE_INLINE_HINT static Vector2 round_components(const Vector2& vector_) noexcept
        requires std::floating_point<T>;

    //~================================================================================
    // Comparison

    /// @brief Checks if both components are exactly zero.
    /// @param vector_ is the @ref Vector2 to check.
    /// @return @c true if both components are zero, otherwise @c false.
    [[nodiscard]] MOUSSE_INLINE_HINT static constexpr b8 is_zero(const Vector2& vector_) noexcept;

    /// @brief Checks if both components are within a tolerance of zero.
    /// @param vector_ is the @ref Vector2 to check.
    /// @param tolerance_ is the maximum allowed absolute value per component.
    /// @return @c true if both components are within @c tolerance_, otherwise @c false.
    [[nodiscard]] MOUSSE_INLINE_HINT static b8 is_nearly_zero(const Vector2& vector_, T tolerance_ = default_tolerance) noexcept
        requires std::floating_point<T>;

    /// @brief Checks if two vectors are equal within a tolerance.
    /// @param left_ is the first @ref Vector2.
    /// @param right_ is the second @ref Vector2.
    /// @param tolerance_ is the maximum allowed difference per component.
    /// @return @c true if both components differ by at most @c tolerance_, otherwise @c false.
    [[nodiscard]] MOUSSE_INLINE_HINT static b8 is_nearly_equal(const Vector2& left_, const Vector2& right_, T tolerance_ = default_tolerance) noexcept
        requires std::floating_point<T>;

    /// @brief Checks if a vector has unit length within a tolerance.
    /// @param vector_ is the @ref Vector2 to check.
    /// @param tolerance_ is the maximum allowed deviation of the length from @c 1.
    /// @return @c true if the length is within @c tolerance_ of @c 1, otherwise @c false.
    [[nodiscard]] MOUSSE_INLINE_HINT static b8 is_normalized(const Vector2& vector_, T tolerance_ = default_tolerance) noexcept
        requires std::floating_point<T>;

    //~================================================================================
    // Polar coordinates

    /// @brief Vector from polar coordinates.
    /// @param radius_ is the distance from the origin.
    /// @param angle_radians_ is the angle to the positive x axis in radians.
    /// @return The vector (radius_ * cos(angle_radians_), radius_ * sin(angle_radians_)).
    [[nodiscard]] MOUSSE_INLINE_HINT static Vector2 from_polar(T radius_, T angle_radians_) noexcept
        requires std::floating_point<T>;

    /// @brief Polar coordinates of a vector.
    /// @param vector_ is the @ref Vector2 to convert.
    /// @return A vector with the radius in @c x and the angle in radians in @c y, in the range (-pi, pi].
    [[nodiscard]] MOUSSE_INLINE_HINT static Vector2 to_polar(const Vector2& vector_) noexcept
        requires std::floating_point<T>;

    #pragma clang diagnostic push
    #pragma clang diagnostic ignored "-Wgnu-anonymous-struct"
    #pragma clang diagnostic ignored "-Wnested-anon-types"
    union
    {
        struct { T x; T y; };
        struct { T u; T v; };
    };
    #pragma clang diagnostic pop

    // clang-format on
};


//~================================================================================
// Operators (free)

/// @brief Adds two vectors.
/// @param left_ is the first @ref Vector2.
/// @param right_ is the @ref Vector2 to add.
/// @return The sum of both vectors.
template <typename T>
[[nodiscard]] constexpr Vector2<T>
operator+(const Vector2<T>& left_, const Vector2<T>& right_) noexcept;

/// @brief Subtracts two vectors.
/// @param left_ is the @ref Vector2 to subtract from.
/// @param right_ is the @ref Vector2 to subtract.
/// @return The difference of both vectors.
template <typename T>
[[nodiscard]] constexpr Vector2<T>
operator-(const Vector2<T>& left_, const Vector2<T>& right_) noexcept;

/// @brief Negates both components.
/// @param vector_ is the @ref Vector2 to negate.
/// @return The negated vector.
template <typename T>
[[nodiscard]] constexpr Vector2<T> operator-(const Vector2<T>& vector_) noexcept;

/// @brief Multiplies both components by a scalar.
/// @param vector_ is the @ref Vector2 to scale.
/// @param scalar_ is the factor.
/// @return The scaled vector.
template <typename T>
[[nodiscard]] constexpr Vector2<T>
operator*(const Vector2<T>& vector_, std::type_identity_t<T> scalar_) noexcept;

/// @brief Multiplies both components by a scalar.
/// @param scalar_ is the factor.
/// @param vector_ is the @ref Vector2 to scale.
/// @return The scaled vector.
template <typename T>
[[nodiscard]] constexpr Vector2<T>
operator*(std::type_identity_t<T> scalar_, const Vector2<T>& vector_) noexcept;

/// @brief Divides both components by a scalar.
/// @param vector_ is the @ref Vector2 to divide.
/// @param scalar_ is the divisor.
/// @return The divided vector.
template <typename T>
[[nodiscard]] constexpr Vector2<T>
operator/(const Vector2<T>& vector_, std::type_identity_t<T> scalar_) noexcept;

/// @brief Compares both components for equality.
/// @param left_ is the first @ref Vector2.
/// @param right_ is the second @ref Vector2.
/// @return @c true if both components are equal, otherwise @c false.
template <typename T>
[[nodiscard]] constexpr b8 operator==(const Vector2<T>& left_, const Vector2<T>& right_) noexcept;

} // namespace mousse

#include "mousse/core/math/vector2d.inl"
