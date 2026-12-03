/// @copyright Copyright (c) 2026 Mousse. All Rights Reserved.
/// @file memory_system.hpp
/// @brief
/// @author Matthias Stefan
/// @version 0.1
/// @date 2026-11-30

#pragma once

#include <array>
#include <atomic>

#include "mousse/core/defines.hpp"
#include "mousse/memory/memory_tag.hpp"


namespace mousse
{

class MemorySystem
{
public:
    static void set_active_memory_scope(MemoryTag memory_tag_);
    [[nodiscard]] static MemoryTag get_active_memory_scope();

    static void track_allocation(MemoryTag memory_tag_, usize size_);
    static void track_deallocation(MemoryTag memory_tag_, usize size_);

    [[nodiscard]] static u64 get_allocated_bytes(MemoryTag memory_tag_);
    [[nodiscard]] static u64 get_total_allocated_bytes();

private:
    static inline constinit thread_local MemoryTag s_active_tag = MemoryTag::Untagged;

    static inline constinit std::array<std::atomic<u64>, static_cast<usize>(MemoryTag::Count)>
        s_allocated_bytes{};
};

} // namespace mousse
