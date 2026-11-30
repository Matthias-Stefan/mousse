/// @copyright Copyright (c) 2026 Mousse. All Rights Reserved.
/// @file memory_tag_scope.hpp
/// @brief
/// @author Matthias Stefan
/// @version 0.1
/// @date 2026-11-30

#pragma once

#include "mousse/memory/memory_tag.hpp"


class MemoryTagScope
{
public:
    explicit MemoryTagScope(MemoryTag tag_);
    ~MemoryTagScope();

    MemoryTagScope(const MemoryTagScope&) = delete;
    MemoryTagScope& operator=(const MemoryTagScope&) = delete;
    MemoryTagScope(MemoryTagScope&&) = delete;
    MemoryTagScope& operator=(MemoryTagScope&&) = delete;

private:
    MemoryTag m_previous_tag;
};
