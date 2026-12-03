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

#include "mousse/core/error.hpp"
#include "mousse/core/handle.hpp"
#include "mousse/log/log.hpp"
#include "mousse/memory/memory_tag.hpp"
#include "mousse/memory/memory_tag_scope.hpp"
#include "mousse/platform/window/platform_window.hpp"


namespace mousse
{

Platform::Platform(PlatformCreateInfo create_info_)
    : m_create_info(std::move(create_info_))
{
}

std::expected<WindowHandle, Error>
Platform::create_window(const WindowCreateInfo& create_info_)
{
    MEMORY_TAG_SCOPE(MemoryTag::Platform);

    if (create_info_.width == 0 || create_info_.height == 0)
    {
        Log::error("failed to create window: one of the dimensions is 0");
        return std::unexpected(Error::CreationFailed);
    }

    auto make_window_result = make_window(create_info_);
    if (!make_window_result)
    {
        return std::unexpected(std::move(make_window_result).error());
    }
    std::unique_ptr<Window> window = std::move(make_window_result).value();
    Window* window_ptr = window.get();

    auto create_handle_result = m_windows.create_handle(std::move(window));
    if (!create_handle_result)
    {
        return std::unexpected(std::move(create_handle_result).error());
    }
    WindowHandle window_handle = create_handle_result.value();

    window_ptr->set_handle(window_handle);
    window_ptr->set_close_callback([this](WindowHandle closed_handle_)
                                   { return notify_window_closed(closed_handle_); });

    return window_handle;
}

void
Platform::destroy_window(WindowHandle& handle_)
{
    if (!m_windows.destroy_handle(handle_))
    {
        Log::warning("unable to destroy a window: invalid or stale handle");
    }
}

CallbackId
Platform::register_window_closed_callback(WindowClosedCallback callback_)
{
    MEMORY_TAG_SCOPE(MemoryTag::Platform);

    if (!callback_)
    {
        Log::warning("failed to register window closed callback: callback is empty");
        return CallbackId{};
    }

    const CallbackId callback_id = CallbackId::next();
    m_window_closed_callbacks.emplace(callback_id, std::move(callback_));
    return callback_id;
}

void
Platform::deregister_window_closed_callback(CallbackId callback_id_)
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

std::expected<void, Error>
Platform::notify_window_closed(WindowHandle window_handle_)
{
    request_shutdown();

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

void
Platform::destroy_all_windows()
{
    m_windows.clear();
}

std::expected<void, Error>
Platform::milk_messages()
{
    m_keyboard->update();
    return pump_messages();
}

} // namespace mousse
