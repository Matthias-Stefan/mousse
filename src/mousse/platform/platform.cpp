/// @copyright Copyright (c) 2026 Mousse. All Rights Reserved.
/// @file platform.cpp
/// @brief
/// @author Matthias Stefan
/// @version 0.1
/// @date 2026-11-26

#include "mousse/platform/platform.hpp"

#include <expected>
#include <memory>
#include <utility>

#include "mousse/core/handle.hpp"
#include "mousse/log/log.hpp"
#include "mousse/memory/memory_tag_scope.hpp"


Platform::Platform(PlatformCreateInfo create_info_)
    : m_create_info(std::move(create_info_))
{
}

std::expected<WindowHandle, Error> Platform::create_window(const WindowCreateInfo& create_info_)
{
    MemoryTagScope memory_scope(MemoryTag::Platform);

    if (create_info_.width == 0 || create_info_.height == 0)
    {
        Log::error("failed to create window: one of the dimensions is 0");
        return std::unexpected(Error::CreationFailed);
    }

    std::expected<std::unique_ptr<Window>, Error> make_window_result = make_window(create_info_);
    if (!make_window_result)
    {
        return std::unexpected(std::move(make_window_result).error());
    }

    u32 slot_index = 0;
    if (!m_free_window_slots.empty())
    {
        slot_index = m_free_window_slots.back();
        m_free_window_slots.pop_back();
    }
    else
    {
        slot_index = static_cast<u32>(m_window_slots.size());
        m_window_slots.push_back(WindowSlot{.window = nullptr, .generation = 1});
    }

    WindowSlot& slot = m_window_slots[slot_index];
    slot.window = std::move(make_window_result).value();

    return WindowHandle{.index = slot_index, .generation = slot.generation};
}

void Platform::destroy_window(WindowHandle& handle_)
{
    if (handle_ == INVALID_HANDLE)
    {
        Log::warning("unable to destroy an invalid handle");
        return;
    }
}

Window* Platform::get_window(WindowHandle handle_)
{
    if (handle_ == INVALID_HANDLE)
    {
        Log::error("unable to provide window due to an invalid handle");
        return nullptr;
    }

    return nullptr;
}
