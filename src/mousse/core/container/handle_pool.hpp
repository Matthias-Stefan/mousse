/// @copyright Copyright (c) 2026 Mousse. All Rights Reserved.
/// @file handle_pool.hpp
/// @brief
/// @author Matthias Stefan
/// @version 0.1
/// @date 2026-12-01

#pragma once

#include <expected>
#include <optional>
#include <vector>

#include "mousse/core/defines.hpp"
#include "mousse/core/error.hpp"
#include "mousse/core/handle.hpp"
#include "mousse/memory/memory_tag.hpp"
#include "mousse/memory/memory_tag_scope.hpp"


/// @brief Slot storage that hands out generation-checked handles to values of type @c T.
template <typename T>
class HandlePool
{
public:
    HandlePool() = default;
    HandlePool(const HandlePool&) = delete;
    HandlePool& operator=(const HandlePool&) = delete;
    HandlePool(HandlePool&&) noexcept = default;
    HandlePool& operator=(HandlePool&&) noexcept = default;

    /// @brief Moves a value into a free slot and returns a handle to it.
    /// @param value_ is the @c T to store in the pool.
    /// /// @param memory_tag_ is the @ref MemoryTag used to attribute the allocation.
    /// @return The @ref Handle to the stored value, otherwise an @ref Error if the slot could not
    /// be allocated.
    std::expected<Handle<T>, Error>
    create_handle(T&& value_, MemoryTag memory_tag_ = MemoryTag::Container);

private:
    /// @brief Storage cell holding a value and its generation.
    struct HandleSlot
    {
        /// @brief Stored value, empty if the slot is free.
        std::optional<T> value{};

        /// @brief Generation of the slot, incremented when the slot is freed.
        u32 generation{};
    };

private:
    /// @brief Slots indexed by handle index.
    std::vector<HandleSlot> m_slots{};

    /// @brief Indices of free slots.
    std::vector<u32> m_free_indices{};
};

template <typename T>
inline std::expected<Handle<T>, Error>
HandlePool<T>::create_handle(T&& value_, MemoryTag memory_tag_)
{
    MemoryTagScope memory_scope(memory_tag_);

    if (!m_free_indices.empty())
    {
        u32 slot_index = m_free_indices.back();
        m_free_indices.pop_back();
    }
    else
    {
        m_slots.emplace_back(std::move(value_));
    }

    Handle<T> handle{};

    return handle;
}
