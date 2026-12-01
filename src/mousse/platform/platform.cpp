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

    const WindowHandle window_handle{.index = slot_index, .generation = slot.generation};
    slot.window->set_handle(window_handle);
    slot.window->set_close_callback([this](WindowHandle closed_handle_)
                                    { return notify_window_closed(closed_handle_); });

    return window_handle;
}

void Platform::destroy_window(WindowHandle& handle_)
{
    if (handle_ == INVALID_HANDLE)
    {
        Log::warning("unable to destroy an invalid handle");
        return;
    }

    if (handle_.index >= m_window_slots.size())
    {
        Log::warning("unable to destroy a window: handle out of range");
        return;
    }

    WindowSlot& slot = m_window_slots[handle_.index];
    if (slot.generation != handle_.generation || slot.window == nullptr)
    {
        Log::warning("unable to destroy a window: stale handle");
        return;
    }

    slot.window.reset();
    ++slot.generation;
    m_free_window_slots.push_back(handle_.index);
    handle_ = INVALID_HANDLE;
}

CallbackId Platform::register_window_closed_callback(WindowClosedCallback callback_)
{
    if (!callback_)
    {
        Log::warning("failed to register window closed callback: callback is empty");
        return CallbackId{};
    }

    const CallbackId callback_id = CallbackId::next();
    m_window_closed_callbacks.emplace(callback_id, std::move(callback_));
    return callback_id;
}

void Platform::deregister_window_closed_callback(CallbackId callback_id_)
{
    if (!callback_id_.is_valid())
    {
        Log::warning("failed to deregister window closed callback: invalid callback id");
        return;
    }

    if (m_window_closed_callbacks.erase(callback_id_) == 0)
    {
        Log::warning("failed to deregister window closed callback: unknown callback id");
    }
}

std::expected<void, Error> Platform::notify_window_closed(WindowHandle window_handle_)
{
    request_shutdown();

    // Copy, a callback may deregister itself while we iterate
    const auto callbacks = m_window_closed_callbacks;
    for (const auto& [callback_id, callback] : callbacks)
    {
        if (auto result = callback(window_handle_); !result)
        {
            return std::unexpected(std::move(result).error());
        }
    }
    return {};
}

void Platform::destroy_all_windows()
{
    m_window_slots.clear();
    m_free_window_slots.clear();
}
