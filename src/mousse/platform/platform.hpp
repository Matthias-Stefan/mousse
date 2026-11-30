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
#include "mousse/platform/platform_create_info.hpp"
#include "mousse/platform/platform_window.hpp"


class Platform
{
public:
    [[nodiscard]] static std::expected<std::unique_ptr<Platform>, Error>
        create(PlatformCreateInfo create_info_);

    virtual ~Platform() = default;

    Platform(const Platform&) = delete;
    Platform& operator=(const Platform&) = delete;
    Platform(Platform&&) = delete;
    Platform& operator=(Platform&&) = delete;

protected:
    explicit Platform(PlatformCreateInfo create_info_);

private:
    [[maybe_unused]] PlatformCreateInfo m_create_info;

    //~================================================================================
    // Window

public:
    [[nodiscard]] std::expected<WindowHandle, Error>
        create_window(const WindowCreateInfo& create_info_);

    void destroy_window(WindowHandle& handle_);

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

    std::vector<WindowSlot> m_window_slots;
    std::vector<u32>        m_free_window_slots;
};
