/// @copyright Copyright (c) 2026 Mousse. All Rights Reserved.
/// @file memory_tag_scope.hpp
/// @brief Scope guard that sets the active memory tag.
/// @author Matthias Stefan
/// @version 0.1
/// @date 2026-11-30

#pragma once

#include "mousse/core/defines.hpp"
#include "mousse/core/platform_detect.hpp"
#include "mousse/memory/memory_tag.hpp"


// clang-format off
#if defined(MOUSSE_DEBUG)
    /// @brief Activates a memory tag until the end of the enclosing scope.
    /// @param tag_ is the @ref MemoryTag to activate.
    #define MEMORY_TAG_SCOPE(tag_) MemoryTagScope MOUSSE_CONCAT(memory_tag_scope_, __LINE__)(tag_)
#else
    #define MEMORY_TAG_SCOPE(tag_) ((void)(tag_))
#endif
// clang-format on

namespace mousse
{

/// @brief Sets the active memory tag for its lifetime.
class MemoryTagScope
{
public:
    /// @brief Activates a memory tag.
    /// @param tag_ is the @ref MemoryTag to activate.
    explicit MemoryTagScope(MemoryTag tag_);

    /// @brief Restores the previously active memory tag.
    ~MemoryTagScope();

    MemoryTagScope(const MemoryTagScope&) = delete;
    MemoryTagScope& operator=(const MemoryTagScope&) = delete;
    MemoryTagScope(MemoryTagScope&&) = delete;
    MemoryTagScope& operator=(MemoryTagScope&&) = delete;

private:
    /// @brief Tag that was active before this scope, restored on destruction.
    MemoryTag m_previous_tag;
};

} // namespace mousse
