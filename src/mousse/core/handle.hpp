/// @copyright Copyright (c) 2026 Mousse. All Rights Reserved.
/// @file handle.hpp
/// @brief
/// @author Matthias Stefan
/// @version 0.1
/// @date 2026-11-29

#pragma once

#include "mousse/core/defines.hpp"


template <typename Tag>
struct Handle
{
    static constexpr u32 INVALID_INDEX = U32_MAX;

    u32 index = INVALID_INDEX;
    u32 generation = 0;

    [[nodiscard]] static constexpr Handle invalid()
    {
        return {};
    }
    [[nodiscard]] constexpr bool is_valid() const
    {
        return index != INVALID_INDEX;
    }

    bool operator==(const Handle&) const = default;
};

struct InvalidHandle
{
    template <typename Tag>
    [[nodiscard]] constexpr operator Handle<Tag>() const
    {
        return {};
    }
};

inline constexpr InvalidHandle INVALID_HANDLE{};
