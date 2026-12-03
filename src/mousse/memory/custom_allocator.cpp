/// @copyright Copyright (c) 2026 Mousse. All Rights Reserved.
/// @file custom_allocator.cpp
/// @brief
/// @author Matthias Stefan
/// @version 0.1
/// @date 2026-11-30

#include <cstddef>
#include <cstdlib>
#include <new>

#include "mousse/core/defines.hpp"
#include "mousse/core/platform_detect.hpp"
#include "mousse/memory/memory_system.hpp"
#include "mousse/memory/memory_tag.hpp"


#if defined(MOUSSE_PLATFORM_WINDOWS) && defined(__has_feature)
#if __has_feature(address_sanitizer)
#define MOUSSE_ASAN_ENABLED 1
#endif
#endif

#if !defined(MOUSSE_ASAN_ENABLED)

namespace
{

struct alignas(alignof(std::max_align_t)) MemoryBlockHeader
{
    mousse::usize size;
    mousse::MemoryTag tag;
};

static_assert(sizeof(MemoryBlockHeader) % alignof(std::max_align_t) == 0);

} // namespace

void*
operator new(std::size_t size_)
{
    if (size_ == 0)
    {
        size_ = 1;
    }

    constexpr std::size_t max_payload_size =
        std::numeric_limits<std::size_t>::max() - sizeof(MemoryBlockHeader);
    if (size_ > max_payload_size)
    {
        throw std::bad_alloc();
    }

    void* block = std::malloc(sizeof(MemoryBlockHeader) + size_);
    if (block == nullptr)
    {
        throw std::bad_alloc();
    }

    const mousse::MemoryTag tag = mousse::MemorySystem::get_active_memory_scope();

#ifdef MOUSSE_DEBUG
    if (tag == mousse::MemoryTag::Untagged)
    {
        MOUSSE_DEBUG_BREAK();
    }
#endif

    auto* header = static_cast<MemoryBlockHeader*>(block);
    header->size = size_;
    header->tag = tag;

    mousse::MemorySystem::track_allocation(tag, size_);

    return static_cast<unsigned char*>(block) + sizeof(MemoryBlockHeader);
}

void
operator delete(void* pointer_) noexcept
{
    if (pointer_ == nullptr)
    {
        return;
    }

    auto* block = static_cast<unsigned char*>(pointer_) - sizeof(MemoryBlockHeader);
    auto* header = reinterpret_cast<MemoryBlockHeader*>(block);

    mousse::MemorySystem::track_deallocation(header->tag, header->size);
    std::free(block);
}

#endif // !MOUSSE_ASAN_ENABLED
