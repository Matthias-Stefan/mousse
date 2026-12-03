/// @copyright Copyright (c) 2026 Mousse. All Rights Reserved.
/// @file defines.hpp
/// @brief Fixed-width type aliases, limits and common macros.
/// @author Matthias Stefan
/// @version 0.1
/// @date 2026-11-29

#pragma once

#include <cstddef>
#include <cstdint>
#include <limits>

#include "mousse/core/platform_detect.hpp"


namespace mousse
{

using u8 = std::uint8_t;
inline constexpr u8 U8_MIN = std::numeric_limits<u8>::min();
inline constexpr u8 U8_MAX = std::numeric_limits<u8>::max();

using u16 = std::uint16_t;
inline constexpr u16 U16_MIN = std::numeric_limits<u16>::min();
inline constexpr u16 U16_MAX = std::numeric_limits<u16>::max();

using u32 = std::uint32_t;
inline constexpr u32 U32_MIN = std::numeric_limits<u32>::min();
inline constexpr u32 U32_MAX = std::numeric_limits<u32>::max();

using u64 = std::uint64_t;
inline constexpr u64 U64_MIN = std::numeric_limits<u64>::min();
inline constexpr u64 U64_MAX = std::numeric_limits<u64>::max();

using s8 = std::int8_t;
inline constexpr s8 S8_MIN = std::numeric_limits<s8>::min();
inline constexpr s8 S8_MAX = std::numeric_limits<s8>::max();

using s16 = std::int16_t;
inline constexpr s16 S16_MIN = std::numeric_limits<s16>::min();
inline constexpr s16 S16_MAX = std::numeric_limits<s16>::max();

using s32 = std::int32_t;
inline constexpr s32 S32_MIN = std::numeric_limits<s32>::min();
inline constexpr s32 S32_MAX = std::numeric_limits<s32>::max();

using s64 = std::int64_t;
inline constexpr s64 S64_MIN = std::numeric_limits<s64>::min();
inline constexpr s64 S64_MAX = std::numeric_limits<s64>::max();

using f32 = float;
inline constexpr f32 F32_LOWEST = std::numeric_limits<f32>::lowest();
inline constexpr f32 F32_MAX = std::numeric_limits<f32>::max();

using f64 = double;
inline constexpr f64 F64_LOWEST = std::numeric_limits<f64>::lowest();
inline constexpr f64 F64_MAX = std::numeric_limits<f64>::max();

using b8 = bool;
using usize = std::size_t;

} // namespace mousse

#define MOUSSE_CONCAT_INNER(left, right) left##right

/// @brief Pastes two tokens together, after expanding macro arguments.
/// @param left is the first token.
/// @param right is the second token.
#define MOUSSE_CONCAT(left, right) MOUSSE_CONCAT_INNER(left, right)

/// @brief Unwraps a @c std::expected into a new variable, otherwise returns its error.
/// @param variable is the name of the new variable that holds the value.
/// @param expression is the @c std::expected to unwrap.
#define TRY_EXPECTED(variable, expression)                                                         \
    auto variable##_result = (expression);                                                         \
    if (!variable##_result)                                                                        \
    {                                                                                              \
        return std::unexpected(std::move(variable##_result).error());                              \
    }                                                                                              \
    [[maybe_unused]] auto variable = std::move(variable##_result).value()


/// @brief Returns the error of a @c std::expected<void, Error>, otherwise continues.
/// @param expression is the @c std::expected to check.
#define CHECK_EXPECTED(expression)                                                                 \
    do                                                                                             \
    {                                                                                              \
        if (auto expected_result = (expression); !expected_result)                                 \
        {                                                                                          \
            return std::unexpected(std::move(expected_result).error());                            \
        }                                                                                          \
    } while (0)

// clang-format off
#if defined(MOUSSE_DEBUG)
    /// @brief Forces a function to be inlined, only a plain @c inline in debug builds.
    #define MOUSSE_INLINE_HINT inline
#elif defined(_MSC_VER) && !defined(__clang__)
    /// @brief Forces a function to be inlined, only a plain @c inline in debug builds.
    #define MOUSSE_INLINE_HINT __forceinline
#else
    /// @brief Forces a function to be inlined, only a plain @c inline in debug builds.
    #define MOUSSE_INLINE_HINT inline __attribute__((always_inline))
#endif
// clang-format on
