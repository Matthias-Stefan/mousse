/// @copyright Copyright (c) 2026 Mousse. All Rights Reserved.
/// @file windows_window.hpp
/// @brief Windows implementation of the platform window.
/// @author Matthias Stefan
/// @version 0.1
/// @date 2026-11-30

#pragma once

#include "mousse/core/platform_detect.hpp"
#if defined(MOUSSE_PLATFORM_WINDOWS)

#include <expected>
#include <memory>
#include <windows.h>

#include "mousse/core/error.hpp"
#include "mousse/platform/window/platform_window.hpp"


namespace mousse
{

/// @brief Window backed by a Win32 window handle.
class WindowsWindow final : public Window
{
public:
    /// @brief Creates a Windows window.
    /// @param create_info_ is the @ref WindowCreateInfo describing the window.
    /// @param instance_ is the module handle that owns the window class.
    /// @param class_name_ is the name of the registered window class.
    /// @return The window, or an @ref Error on failure.
    [[nodiscard]] static std::expected<std::unique_ptr<Window>, Error>
    create(const WindowCreateInfo& create_info_, HINSTANCE instance_, LPCWSTR class_name_);

    ~WindowsWindow() override;

    /// @brief Handles messages sent to a Mousse window.
    /// @param window_handle_ is the receiving window.
    /// @param message_ is the message, e.g. @c WM_CLOSE.
    /// @param wparam_ is the first message parameter.
    /// @param lparam_ is the second message parameter.
    /// @return @c 0 if handled here, otherwise the result of @c DefWindowProcW.
    static LRESULT CALLBACK
    window_procedure(HWND window_handle_, UINT message_, WPARAM wparam_, LPARAM lparam_);

private:
    /// @brief Initializes the window state from the create info.
    explicit WindowsWindow(const WindowCreateInfo& create_info_);

    /// @brief Creates the Win32 window and shows it.
    [[nodiscard]] std::expected<void, Error> create_native_window(
        const WindowCreateInfo& create_info_, HINSTANCE instance_, LPCWSTR class_name_);

private:
    /// @brief Win32 window handle, @c nullptr until the native window is created.
    HWND m_window_handle = nullptr;
};

} // namespace mousse

#endif // defined(MOUSSE_PLATFORM_WINDOWS)
