/// @copyright Copyright (c) 2026 Mousse. All Rights Reserved.
/// @file platform.hpp
/// @brief
/// @author Matthias Stefan
/// @version 0.1
/// @date 2026-11-26

#pragma once

#include <cstddef>
#include <expected>
#include <functional>
#include <memory>
#include <unordered_map>
#include <vector>

#include "mousse/core/error.hpp"
#include "mousse/core/id/common_ids.hpp"
#include "mousse/platform/platform_create_info.hpp"
#include "mousse/platform/platform_keyboard.hpp"
#include "mousse/platform/platform_window.hpp"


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

    /// @brief Returns whether the OS has requested the application to quit.
    /// @return @c true if a shutdown was requested, otherwise @c false.
    [[nodiscard]] bool has_shutdown_request() const
    {
        return m_shutdown_request;
    }

protected:
    explicit Platform(PlatformCreateInfo create_info_);

private:
    [[maybe_unused]] PlatformCreateInfo m_create_info{};

    /// @brief
    bool m_shutdown_request = false;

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
    /// @brief Owns a window and tells apart reuses of the same slot.
    struct WindowSlot
    {
        /// @brief Window owned by the slot, @c nullptr if the slot is free.
        std::unique_ptr<Window> window;

        /// @brief Incremented each time the slot is freed, invalidates old handles.
        u32 generation = 0;
    };

    /// @brief All window slots, indexed by the slot index of a @ref WindowHandle.
    std::vector<WindowSlot> m_window_slots{};

    /// @brief Indices of free slots, reused before @c m_window_slots grows.
    std::vector<u32> m_free_window_slots{};

    /// @brief Callbacks invoked when a window requests to close.
    std::unordered_map<CallbackId, WindowClosedCallback> m_window_closed_callbacks{};

    //~================================================================================
    // Messages

public:
    /// @brief Processes the message queue.
    /// @return Nothing on success, otherwise an @ref Error.
    [[nodiscard]] virtual std::expected<void, Error> milk_messages() = 0;

    //~================================================================================
    // Input

public:
    /// @brief Returns the mutable keyboard state.
    /// @return The mutable @ref PlatformKeyboard of this platform.
    [[nodiscard]] PlatformKeyboard& get_keyboard()
    {
        return m_keyboard;
    }

    /// @brief Returns the immutable keyboard state.
    /// @return The immutable @ref PlatformKeyboard of this platform.
    [[nodiscard]] const PlatformKeyboard& get_keyboard() const
    {
        return m_keyboard;
    }

private:
    /// @brief
    PlatformKeyboard m_keyboard{};
};
