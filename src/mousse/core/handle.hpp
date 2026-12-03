/// @copyright Copyright (c) 2026 Mousse. All Rights Reserved.
/// @file handle.hpp
/// @brief Typed generational handle used to reference pool resources.
/// @author Matthias Stefan
/// @version 0.1
/// @date 2026-11-29

#pragma once

#include "mousse/core/defines.hpp"


namespace mousse
{

/// @brief Typed reference to a pool slot, made of an index and a generation.
/// @tparam Tag is the type that distinguishes handles of different pools.
template <typename Tag>
struct Handle
{
    /// @brief Creates a handle that refers to no slot.
    /// @return A default-constructed @ref Handle with @c INVALID_INDEX as @c index.
    [[nodiscard]] static constexpr Handle invalid()
    {
        return {};
    }

    /// @brief Checks whether the handle refers to a slot.
    /// @return @c true if @c index is not @c INVALID_INDEX, otherwise @c false.
    /// @note The generation is not checked.
    [[nodiscard]] constexpr bool is_valid() const
    {
        return index != INVALID_INDEX;
    }

    /// @brief Index value that marks a handle as invalid.
    static constexpr u32 INVALID_INDEX = U32_MAX;

    /// @brief Slot index inside the owning pool.
    u32 index = INVALID_INDEX;

    /// @brief Generation of the slot when the handle was created.
    u32 generation = 0;


    bool operator==(const Handle&) const = default;
};

struct InvalidHandle
{
    /// @brief Converts to an invalid @ref Handle.
    /// @tparam Tag is the tag of the target @ref Handle.
    /// @return A default-constructed @ref Handle with @c INVALID_INDEX as @c index.
    template <typename Tag>
    [[nodiscard]] constexpr operator Handle<Tag>() const
    {
        return {};
    }
};

inline constexpr InvalidHandle INVALID_HANDLE{};

} // namespace mousse
