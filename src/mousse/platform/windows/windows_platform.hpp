/// @copyright Copyright (c) 2026 Mousse. All Rights Reserved.
/// @file windows_platform.hpp
/// @brief
/// @author Matthias Stefan
/// @version 0.1
/// @date 2026-11-30

#pragma once

#include <windows.h>

#include "mousse/platform/platform.hpp"


class WindowsPlatform final : public Platform
{
public:
    [[nodiscard]] static std::expected<std::unique_ptr<Platform>, Error>
    create(PlatformCreateInfo create_info_);

    ~WindowsPlatform() override;

    [[nodiscard]] std::expected<void, Error> milk_messages() override;

protected:
    [[nodiscard]] std::expected<std::unique_ptr<Window>, Error>
    make_window(const WindowCreateInfo& create_info_) override;

private:
    explicit WindowsPlatform(PlatformCreateInfo create_info_);

    [[nodiscard]] std::expected<void, Error> register_window_class();

private:
    HINSTANCE m_instance = nullptr;
    bool m_window_class_registered = false;
};
