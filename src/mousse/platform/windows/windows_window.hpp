/// @copyright Copyright (c) 2026 Mousse. All Rights Reserved.
/// @file windows_window.hpp
/// @brief
/// @author Matthias Stefan
/// @version 0.1
/// @date 2026-11-30

#pragma once

#include <expected>
#include <memory>
#include <windows.h>

#include "mousse/core/error.hpp"
#include "mousse/platform/platform_window.hpp"



class WindowsWindow final : public Window
{
public:
    [[nodiscard]] static std::expected<std::unique_ptr<Window>, Error>
    create(const WindowCreateInfo& create_info_, HINSTANCE instance_, LPCWSTR class_name_);

    ~WindowsWindow() override;

private:
    explicit WindowsWindow(const WindowCreateInfo& create_info_, HWND window_handle_);

    [[maybe_unused]] HWND m_window_handle = 0;
};
