/// @copyright Copyright (c) 2026 Mousse. All Rights Reserved.
/// @file handle_pool.hpp
/// @brief
/// @author Matthias Stefan
/// @version 0.1
/// @date 2026-12-01

#pragma once

#include <expected>
#include <optional>
#include <ranges>
#include <vector>

#include "mousse/core/defines.hpp"
#include "mousse/core/error.hpp"
#include "mousse/core/handle.hpp"
#include "mousse/log/log.hpp"
#include "mousse/memory/memory_tag.hpp"
#include "mousse/memory/memory_tag_scope.hpp"


namespace mousse
{

/// @brief Slot storage that hands out generation-checked handles to values of type @c T.
/// @tparam T is the type of the stored values.
/// @tparam Tag is the type that distinguishes the handles of this pool, defaults to @c T.
template <typename T, typename Tag = T>
class HandlePool
{
public:
    HandlePool() = default;
    HandlePool(const HandlePool&) = delete;
    HandlePool& operator=(const HandlePool&) = delete;
    HandlePool(HandlePool&&) noexcept = default;
    HandlePool& operator=(HandlePool&&) noexcept = default;

    /// @brief Moves a value into a free slot and returns its handle.
    /// @param value_ is the @c T to store.
    /// @param memory_tag_ is the @ref MemoryTag for the allocation.
    /// @return The @ref Handle to the value, otherwise an @ref Error.
    [[nodiscard]] std::expected<Handle<Tag>, Error>
    create_handle(T&& value_, MemoryTag memory_tag_ = MemoryTag::Container);

    /// @brief Resolves a handle to its value.
    /// @param handle_ is the @ref Handle to resolve.
    /// @return The value, otherwise @c nullptr if the handle is invalid or stale.
    [[nodiscard]] T* get(Handle<Tag> handle_);

    /// @brief Resolves a handle to its value.
    /// @param handle_ is the @ref Handle to resolve.
    /// @return The value, otherwise @c nullptr if the handle is invalid or stale.
    [[nodiscard]] const T* get(Handle<Tag> handle_) const;

    /// @brief Destroys the value a handle refers to and invalidates the handle.
    /// @param handle_ is the @ref Handle to destroy, reset to invalid on success.
    /// @return @c true if destroyed, otherwise @c false if the handle is invalid or stale.
    bool destroy_handle(Handle<Tag>& handle_);

    /// @brief Destroys all values and invalidates all handles, keeping the slot capacity.
    void clear();

    /// @brief Gets a view over the used values.
    /// @return The view, empty if the pool holds no value.
    /// @warning Creating a value while iterating invalidates the view.
    [[nodiscard]] MOUSSE_INLINE_HINT auto values(this auto&& self)
    {
        return self.m_slots |
               std::views::filter([](const auto& slot) { return slot.value.has_value(); }) |
               std::views::transform([](auto& slot) -> auto& { return *slot.value; });
    }

private:
    /// @brief Storage cell holding a value and its generation.
    struct HandleSlot
    {
        /// @brief Stored value, empty if the slot is free.
        std::optional<T> value{};

        /// @brief Generation of the slot, incremented when the slot is freed.
        u32 generation{1};
    };

private:
    /// @brief Slots indexed by handle index.
    std::vector<HandleSlot> m_slots{};

    /// @brief Indices of free slots.
    std::vector<u32> m_free_indices{};
};

template <typename T, typename Tag>
inline std::expected<Handle<Tag>, Error>
HandlePool<T, Tag>::create_handle(T&& value_, MemoryTag memory_tag_)
{
    MEMORY_TAG_SCOPE(memory_tag_);

    u32 slot_index = 0;
    if (!m_free_indices.empty())
    {
        slot_index = m_free_indices.back();
        m_free_indices.pop_back();
    }
    else
    {
        if (m_slots.size() >= U32_MAX)
        {
            Log::fatal("failed to create handle: handle pool reached its maximum slot count");
            return std::unexpected(Error::ResourceExhausted);
        }

        m_slots.emplace_back();
        slot_index = static_cast<u32>(m_slots.size() - 1);
    }

    m_slots[slot_index].value = std::move(value_);
    Handle<Tag> handle{.index = slot_index, .generation = m_slots[slot_index].generation};

    return handle;
}

template <typename T, typename Tag>
inline T*
HandlePool<T, Tag>::get(Handle<Tag> handle_)
{
    if (handle_.index >= m_slots.size() || m_slots[handle_.index].generation != handle_.generation)
    {
        return nullptr;
    }

    std::optional<T>& slot_value = m_slots[handle_.index].value;
    return slot_value.has_value() ? &*slot_value : nullptr;
}

template <typename T, typename Tag>
inline const T*
HandlePool<T, Tag>::get(Handle<Tag> handle_) const
{
    return const_cast<HandlePool*>(this)->get(handle_);
}

template <typename T, typename Tag>
inline bool
HandlePool<T, Tag>::destroy_handle(Handle<Tag>& handle_)
{
    if (handle_.index >= m_slots.size() || m_slots[handle_.index].generation != handle_.generation)
    {
        return false;
    }

    HandleSlot& slot = m_slots[handle_.index];
    slot.value.reset();
    slot.generation++;
    m_free_indices.push_back(handle_.index);

    handle_ = Handle<Tag>::invalid();
    return true;
}

template <typename T, typename Tag>
inline void
HandlePool<T, Tag>::clear()
{
    m_free_indices.clear();
    for (usize slot_count = m_slots.size(); slot_count > 0; --slot_count)
    {
        const usize slot_index = slot_count - 1;
        HandleSlot& handle_slot = m_slots[slot_index];
        handle_slot.value.reset();
        handle_slot.generation++;
        m_free_indices.push_back(static_cast<u32>(slot_index));
    }
}

} // namespace mousse
