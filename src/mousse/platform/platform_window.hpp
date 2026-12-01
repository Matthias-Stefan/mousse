/// @copyright Copyright (c) 2026 Mousse. All Rights Reserved.
/// @file platform_create_info.hpp
/// @brief Platform independent window interface.
/// @author Matthias Stefan
/// @version 0.1
/// @date 2026-11-29

#pragma once

#include <expected>
#include <string>
#include <functional>

#include "mousse/core/defines.hpp"
#include "mousse/core/handle.hpp"
#include "mousse/core/error.hpp"

class Window;


/// @brief Identifies a window created by the platform.
using WindowHandle = Handle<Window>;

/// @brief Called when a window requests to close.
using WindowClosedCallback = std::function<std::expected<void, Error>(WindowHandle)>;

/// @brief Describes the window to create.
struct WindowCreateInfo
{
    /// @brief Title shown in the title bar.
    std::string title;

    /// @brief Width of the window content in pixels.
    s32 width;

    /// @brief Height of the window content in pixels.
    s32 height;
};

/// @brief Platform independent window interface.
class Window
{
public:
    virtual ~Window() = default;

    Window(const Window&) = delete;
    Window& operator=(const Window&) = delete;

    /// @brief Sets the handle the window reports in its callbacks.
    /// @param window_handle_ is the @ref WindowHandle assigned by the platform.
    void set_handle(WindowHandle window_handle_);

    /// @brief Sets the callback invoked when the user requests to close the window.
    /// @param close_callback_ is the @ref WindowClosedCallback to invoke.
    void set_close_callback(WindowClosedCallback close_callback_);

protected:
    explicit Window(const WindowCreateInfo& create_info_)
        : m_width(create_info_.width)
        , m_height(create_info_.height)
    {
    }

    /// @brief Reports a close request to the platform.
    void request_close();

    /// @brief Width of the window content in pixels.
    s32 m_width;

    /// @brief Height of the window content in pixels.
    s32 m_height;

private:
    /// @brief Handle assigned by the platform, invalid until set.
    WindowHandle m_window_handle{};

    /// @brief Notifies the platform about a close request.
    WindowClosedCallback m_close_callback;
};
