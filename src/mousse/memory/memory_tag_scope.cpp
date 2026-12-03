/// @copyright Copyright (c) 2026 Mousse. All Rights Reserved.
/// @file memory_tag_scope.cpp
/// @brief Scope guard that sets the active memory tag.
/// @author Matthias Stefan
/// @version 0.1
/// @date 2026-11-30

#include "mousse/memory/memory_tag_scope.hpp"

#include "mousse/memory/memory_system.hpp"


namespace mousse
{

MemoryTagScope::MemoryTagScope(MemoryTag tag_)
    : m_previous_tag(MemorySystem::get_active_memory_scope())
{
    MemorySystem::set_active_memory_scope(tag_);
}

MemoryTagScope::~MemoryTagScope()
{
    MemorySystem::set_active_memory_scope(m_previous_tag);
}

} // namespace mousse
