/// @copyright Copyright (c) 2026 Mousse. All Rights Reserved.
/// @file windows_window.cpp
/// @brief
/// @author Matthias Stefan
/// @version 0.1
/// @date 2026-11-30

#include "mousse/platform/windows/windows_window.hpp"

#include "mousse/log/log.hpp"
#include "mousse/memory/memory_tag_scope.hpp"


std::expected<std::unique_ptr<Window>, Error> WindowsWindow::create(
    const WindowCreateInfo& create_info_, HINSTANCE instance_, LPCWSTR class_name_)
{
    MemoryTagScope memory_scope(MemoryTag::Platform);

    RECT window_rect{
        .left = 0,
        .top = 0,
        .right = static_cast<LONG>(create_info_.width),
        .bottom = static_cast<LONG>(create_info_.height)};
    AdjustWindowRect(&window_rect, WS_OVERLAPPEDWINDOW, FALSE);

    HWND window_handle = CreateWindowExW(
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
        nullptr);
    if (window_handle == nullptr)
    {
        Log::error("failed to create the window");
        return std::unexpected(Error::CreationFailed);
    }

    auto window = std::unique_ptr<WindowsWindow>(new (std::nothrow)
                                                     WindowsWindow(create_info_, window_handle));
    if (!window)
    {
        DestroyWindow(window_handle);
        Log::fatal("failed to allocate memory for the window");
        return std::unexpected(Error::OutOfMemory);
    }

    ShowWindow(window_handle, SW_SHOW);
    return window;
}

WindowsWindow::~WindowsWindow()
{
    if (m_window_handle == nullptr)
    {
        Log::warning("window handle is already null on destruction");
        return;
    }

    Log::verbose("destroying window");
    DestroyWindow(m_window_handle);
    m_window_handle = nullptr;
}

WindowsWindow::WindowsWindow(const WindowCreateInfo& create_info_, HWND window_handle_)
    : Window(create_info_)
    , m_window_handle(window_handle_)
{
}
