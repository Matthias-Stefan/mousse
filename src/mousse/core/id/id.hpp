/// @copyright Copyright (c) 2026 Mousse. All Rights Reserved.
/// @file id.hpp
/// @brief Strongly typed integer ids.
/// @author Matthias Stefan
/// @version 0.1
/// @date 2026-12-01

#pragma once

#include <atomic>
#include <cstddef>
#include <functional>

#include "mousse/core/defines.hpp"


namespace mousse
{

/// @brief Integer id that cannot be mixed up with ids of another @p Tag.
template <typename Tag>
struct Id
{
    /// @brief Value of an id that refers to nothing.
    static constexpr u32 invalid_value = U32_MAX;

    /// @brief Raw id value, @ref invalid_value if unset.
    u32 value = invalid_value;

    /// @brief Checks if the id refers to something.
    /// @return @c true if @c value is not @ref invalid_value.
    [[nodiscard]] constexpr b8 is_valid() const
    {
        return value != invalid_value;
    }

    /// @brief Creates an id that was not handed out before for this @p Tag.
    /// @return The new @ref Id.
    [[nodiscard]] static Id next()
    {
        static std::atomic<u32> counter{0};
        return Id{.value = counter.fetch_add(1, std::memory_order_relaxed)};
    }

    constexpr b8 operator==(const Id&) const = default;
    constexpr auto operator<=>(const Id&) const = default;
};

} // namespace mousse

template <typename Tag>
struct std::hash<mousse::Id<Tag>>
{
    [[nodiscard]] std::size_t operator()(const mousse::Id<Tag>& id_) const noexcept
    {
        return std::hash<mousse::u32>{}(id_.value);
    }
};
