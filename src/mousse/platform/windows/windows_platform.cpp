/// @copyright Copyright (c) 2026 Mousse. All Rights Reserved.
/// @file windows_platform.cpp
/// @brief
/// @author Matthias Stefan
/// @version 0.1
/// @date 2026-11-30

#include "mousse/platform/windows/windows_platform.hpp"

#include <memory>
#include <winuser.h>

#include "mousse/log/log.hpp"
#include "mousse/memory/memory_tag.hpp"
#include "mousse/memory/memory_tag_scope.hpp"
#include "mousse/platform/platform.hpp"
#include "mousse/platform/platform_create_info.hpp"
#include "mousse/platform/platform_window.hpp"
#include "mousse/platform/windows/windows_window.hpp"


constexpr const wchar_t* WINDOW_CLASS_NAME = L"MousseWindowClass";

LRESULT CALLBACK
window_procedure(HWND window_handle_, UINT message_, WPARAM wparam_, LPARAM lparam_);

std::expected<std::unique_ptr<Platform>, Error> Platform::create(PlatformCreateInfo create_info_)
{
    return WindowsPlatform::create(std::move(create_info_));
}

std::expected<std::unique_ptr<Platform>, Error>
WindowsPlatform::create(PlatformCreateInfo create_info_)
{
    MemoryTagScope memory_scope(MemoryTag::Platform);

    auto platform = std::unique_ptr<WindowsPlatform>(new (std::nothrow)
                                                         WindowsPlatform(std::move(create_info_)));
    if (!platform)
    {
        Log::fatal("failed to allocate memory for the platform layer");
        return std::unexpected(Error::OutOfMemory);
    }

    if (auto result = platform->register_window_class(); !result)
    {
        return std::unexpected(std::move(result).error());
    }

    return platform;
}

WindowsPlatform::~WindowsPlatform()
{
    if (m_window_class_registered)
    {
        UnregisterClassW(WINDOW_CLASS_NAME, m_instance);
    }
}

std::expected<std::unique_ptr<Window>, Error>
WindowsPlatform::make_window(const WindowCreateInfo& create_info_)
{
    return WindowsWindow::create(create_info_, m_instance, WINDOW_CLASS_NAME);
}

WindowsPlatform::WindowsPlatform(PlatformCreateInfo create_info_)
    : Platform(std::move(create_info_))
{
}

std::expected<void, Error> WindowsPlatform::register_window_class()
{
    WNDCLASSEXW window_class{};
    window_class.cbSize = sizeof(WNDCLASSEXW);
    window_class.style = CS_HREDRAW | CS_VREDRAW | CS_OWNDC;
    window_class.lpfnWndProc = window_procedure;
    window_class.hInstance = m_instance;
    window_class.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    window_class.lpszClassName = WINDOW_CLASS_NAME;

    if (RegisterClassExW(&window_class) == 0)
    {
        Log::fatal("failed to register the window class");
        return std::unexpected(Error::CreationFailed);
    }

    return {};
}

std::expected<void, Error> Platform::milk_messages()
{
    MSG message{};

    while (PeekMessageW(&message, nullptr, 0, 0, PM_REMOVE) != 0)
    {
        if (message.message == WM_QUIT)
        {
            m_shutdown_request = true;
            break;
        }

        TranslateMessage(&message);
        DispatchMessageW(&message);
    }

    return {};
}

LRESULT CALLBACK
window_procedure(HWND window_handle_, UINT message_, WPARAM wparam_, LPARAM lparam_)
{
    switch (message_)
    {
        case WM_CLOSE:
            DestroyWindow(window_handle_);
            return 0;
        case WM_DESTROY:
            PostQuitMessage(0);
            return 0;
        default:
            return DefWindowProcW(window_handle_, message_, wparam_, lparam_);
    }
}
