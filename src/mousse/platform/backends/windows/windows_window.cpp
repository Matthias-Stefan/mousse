/// @copyright Copyright (c) 2026 Mousse. All Rights Reserved.
/// @file windows_window.cpp
/// @brief Windows implementation of the platform window.
/// @author Matthias Stefan
/// @version 0.1
/// @date 2026-11-30

#include "mousse/core/platform_detect.hpp"
#if defined(MOUSSE_PLATFORM_WINDOWS)

#include "mousse/log/log.hpp"
#include "mousse/memory/memory_tag_scope.hpp"
#include "mousse/platform/backends/windows/windows_window.hpp"


namespace mousse
{

std::expected<std::unique_ptr<Window>, Error>
WindowsWindow::create(
    const WindowCreateInfo& create_info_, HINSTANCE instance_, LPCWSTR class_name_)
{
    MEMORY_TAG_SCOPE(MemoryTag::Platform);

    auto window = std::unique_ptr<WindowsWindow>(new (std::nothrow) WindowsWindow(create_info_));
    if (!window)
    {
        Log::fatal("failed to allocate memory for the window");
        return std::unexpected(Error::OutOfMemory);
    }

    if (auto result = window->create_native_window(create_info_, instance_, class_name_); !result)
    {
        return std::unexpected(std::move(result).error());
    }

    return window;
}

WindowsWindow::~WindowsWindow()
{
    if (m_window_handle == nullptr)
    {
        return;
    }

    Log::verbose("destroying window");
    SetWindowLongPtrW(m_window_handle, GWLP_USERDATA, 0);
    DestroyWindow(m_window_handle);
    m_window_handle = nullptr;
}

WindowsWindow::WindowsWindow(const WindowCreateInfo& create_info_)
    : Window(create_info_)
{
}

std::expected<void, Error>
WindowsWindow::create_native_window(
    const WindowCreateInfo& create_info_, HINSTANCE instance_, LPCWSTR class_name_)
{
    RECT window_rect{
        .left = 0,
        .top = 0,
        .right = static_cast<LONG>(create_info_.width),
        .bottom = static_cast<LONG>(create_info_.height)};
    AdjustWindowRect(&window_rect, WS_OVERLAPPEDWINDOW, FALSE);

    m_window_handle = CreateWindowExW(
        0,
        class_name_,
        L"mousse",
        WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT,
        CW_USEDEFAULT,
        window_rect.right - window_rect.left,
        window_rect.bottom - window_rect.top,
        nullptr,
        nullptr,
        instance_,
        this);
    if (m_window_handle == nullptr)
    {
        Log::error("failed to create the window");
        return std::unexpected(Error::CreationFailed);
    }

    ShowWindow(m_window_handle, SW_SHOW);
    return {};
}

LRESULT CALLBACK
WindowsWindow::window_procedure(HWND window_handle_, UINT message_, WPARAM wparam_, LPARAM lparam_)
{
    auto* window =
        reinterpret_cast<WindowsWindow*>(GetWindowLongPtrW(window_handle_, GWLP_USERDATA));

    switch (message_)
    {
        case WM_NCCREATE:
        {
            const auto* create_struct = reinterpret_cast<const CREATESTRUCTW*>(lparam_);
            SetWindowLongPtrW(
                window_handle_,
                GWLP_USERDATA,
                reinterpret_cast<LONG_PTR>(create_struct->lpCreateParams));
            return DefWindowProcW(window_handle_, message_, wparam_, lparam_);
        }

        case WM_CLOSE:
            if (window != nullptr)
            {
                window->request_close();
            }
            return 0;

        default:
            return DefWindowProcW(window_handle_, message_, wparam_, lparam_);
    }
}

} // namespace mousse

#endif // defined(MOUSSE_PLATFORM_WINDOWS)
