/// @copyright Copyright (c) 2026 Mousse. All Rights Reserved.
/// @file platform.hpp
/// @brief
/// @author Matthias Stefan
/// @version 0.1
/// @date 2026-11-26

#pragma once

#include <expected>
#include <memory>
#include <vector>

#include "mousse/core/error.hpp"
#include "mousse/platform/input/platform_keyboard.hpp"
#include "mousse/platform/platform_create_info.hpp"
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

    /// @brief Returns whether the OS has requested the application to quit.
    /// @return @c true if a shutdown was requested, otherwise @c false.
    [[nodiscard]] bool has_shutdown_request() const
    {
        return m_shutdown_request;
    }

protected:
    explicit Platform(PlatformCreateInfo create_info_);

protected:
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

protected:
    [[nodiscard]] virtual std::expected<std::unique_ptr<Window>, Error>
    make_window(const WindowCreateInfo& create_info_) = 0;

private:
    struct WindowSlot
    {
        std::unique_ptr<Window> window;
        u32 generation = 0;
    };

    std::vector<WindowSlot> m_window_slots{};
    std::vector<u32> m_free_window_slots{};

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

protected:
    PlatformKeyboard m_keyboard{};
};
