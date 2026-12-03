/// @copyright Copyright (c) 2026 Mousse. All Rights Reserved.
/// @file platform.hpp
/// @brief
/// @author Matthias Stefan
/// @version 0.1
/// @date 2026-11-26

#pragma once

#include <expected>
#include <memory>
#include <unordered_map>

#include "mousse/core/container/handle_pool.hpp"
#include "mousse/core/error.hpp"
#include "mousse/core/id/common_ids.hpp"
#include "mousse/platform/input/platform_keyboard.hpp"
#include "mousse/platform/platform_create_info.hpp"
#include "mousse/platform/window/platform_window.hpp"


namespace mousse
{

/// @brief Is the interface to the operating system (windows, input, events).
class Platform
{
public:
    /// @brief Creates the platform layer for the current operating system.
    /// @param create_info_ is the @ref PlatformCreateInfo for the platform layer.
    /// @return The platform on success, otherwise an @ref Error.
    [[nodiscard]] static std::expected<std::unique_ptr<Platform>, Error>
    create(PlatformCreateInfo create_info_);

    virtual ~Platform() = default;

    Platform(const Platform&) = delete;
    Platform& operator=(const Platform&) = delete;
    Platform(Platform&&) = delete;
    Platform& operator=(Platform&&) = delete;

    /// @brief Requests the application to quit.
    void request_shutdown()
    {
        m_shutdown_request = true;
    }

protected:
    explicit Platform(PlatformCreateInfo create_info_);

protected:
    /// @brief
    bool m_shutdown_request = false;

private:
    [[maybe_unused]] PlatformCreateInfo m_create_info{};

    //~================================================================================
    // Window

public:
    /// @brief Creates a window.
    /// @param create_info_ is the @ref WindowCreateInfo for the window.
    /// @return A handle to the window on success, otherwise an @ref Error.
    [[nodiscard]] std::expected<WindowHandle, Error>
    create_window(const WindowCreateInfo& create_info_);

    /// @brief Destroys a window and invalidates its handle.
    /// @param handle_ is the @ref WindowHandle of the window to destroy.
    void destroy_window(WindowHandle& handle_);

    /// @brief Looks up a window by its handle.
    /// @param handle_ is the @ref WindowHandle of the window.
    /// @return The window, or @c nullptr if the handle is invalid.
    [[nodiscard]] Window* get_window(WindowHandle handle_);

    /// @brief Registers a callback invoked when a window requests to close.
    /// @param callback_ is the @ref WindowClosedCallback to invoke.
    /// @return The @ref CallbackId to deregister the callback with.
    [[nodiscard]] CallbackId register_window_closed_callback(WindowClosedCallback callback_);

    /// @brief Removes a callback registered with @ref register_window_closed_callback.
    /// @param callback_id_ is the @ref CallbackId returned on registration.
    void deregister_window_closed_callback(CallbackId callback_id_);

    /// @brief Invokes all registered window closed callbacks.
    /// @param window_handle_ is the @ref WindowHandle of the window that requests to close.
    /// @return Nothing on success, otherwise the @ref Error of the first failing callback.
    [[nodiscard]] std::expected<void, Error> notify_window_closed(WindowHandle window_handle_);

protected:
    /// @brief Creates the platform specific window.
    [[nodiscard]] virtual std::expected<std::unique_ptr<Window>, Error>
    make_window(const WindowCreateInfo& create_info_) = 0;

    /// @brief Destroys all windows, so derived platforms can do it before releasing what the
    /// windows need.
    void destroy_all_windows();

private:
    /// @brief Owns all windows, accessed through @ref WindowHandle.
    HandlePool<std::unique_ptr<Window>, Window> m_windows{};

    /// @brief Callbacks invoked when a window requests to close.
    std::unordered_map<CallbackId, WindowClosedCallback> m_window_closed_callbacks{};

    //~================================================================================
    // Messages

public:
    /// @brief Processes the message queue.
    /// @return Nothing on success, otherwise an @ref Error.
    [[nodiscard]] std::expected<void, Error> milk_messages();

protected:
    /// @brief Processes the platform specific message queue.
    /// @return Nothing on success, otherwise an @ref Error.
    [[nodiscard]] virtual std::expected<void, Error> pump_messages() = 0;

    //~================================================================================
    // Input

public:
    /// @brief Returns the mutable keyboard state.
    /// @return The mutable @ref PlatformKeyboard of this platform.
    [[nodiscard]] PlatformKeyboard& get_keyboard()
    {
        return *m_keyboard;
    }

    /// @brief Returns the immutable keyboard state.
    /// @return The immutable @ref PlatformKeyboard of this platform.
    [[nodiscard]] const PlatformKeyboard& get_keyboard() const
    {
        return *m_keyboard;
    }

protected:
    /// @brief Keyboard input of the platform.
    std::unique_ptr<PlatformKeyboard> m_keyboard;
};

} // namespace mousse
