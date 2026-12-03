/// @copyright Copyright (c) 2026 Mousse. All Rights Reserved.
/// @file memory_system.cpp
/// @brief
/// @author Matthias Stefan
/// @version 0.1
/// @date 2026-11-30

#include "mousse/memory/memory_system.hpp"

#include <cassert>


namespace mousse
{

void
MemorySystem::set_active_memory_scope(MemoryTag memory_tag_)
{
    const bool is_valid_tag =
        static_cast<usize>(memory_tag_) < static_cast<usize>(MemoryTag::Count);
    assert(is_valid_tag);

    MemorySystem::s_active_tag = is_valid_tag ? memory_tag_ : MemoryTag::Untagged;
}

MemoryTag
MemorySystem::get_active_memory_scope()
{
    return MemorySystem::s_active_tag;
}

void
MemorySystem::track_allocation(MemoryTag memory_tag_, usize size_)
{
    s_allocated_bytes[static_cast<usize>(memory_tag_)].fetch_add(size_, std::memory_order_relaxed);
}

void
MemorySystem::track_deallocation(MemoryTag memory_tag_, usize size_)
{
    s_allocated_bytes[static_cast<usize>(memory_tag_)].fetch_sub(size_, std::memory_order_relaxed);
}

u64
MemorySystem::get_allocated_bytes(MemoryTag memory_tag_)
{
    return s_allocated_bytes[static_cast<usize>(memory_tag_)].load(std::memory_order_relaxed);
}

u64
MemorySystem::get_total_allocated_bytes()
{
    u64 total_bytes = 0;
    for (const std::atomic<u64>& tag_bytes : s_allocated_bytes)
    {
        total_bytes += tag_bytes.load(std::memory_order_relaxed);
    }

    return total_bytes;
}

} // namespace mousse
