/// @copyright Copyright (c) 2026 Mousse. All Rights Reserved.
/// @file wayland_window.cpp
/// @brief
/// @author Matthias Stefan
/// @version 0.1
/// @date 2026-11-29

#include "mousse/platform/linux/wayland/wayland_window.hpp"

#include <expected>

#include "mousse/log/log.hpp"


std::expected<std::unique_ptr<Window>, Error>
WaylandWindow::create(const WindowCreateInfo& create_info_, wl_compositor* compositor_)
{
    auto window = std::unique_ptr<WaylandWindow>(new (std::nothrow) WaylandWindow(create_info_));
    if (!window)
    {
        Log::fatal("failed to allocate memory for a window");
        return std::unexpected(Error::OutOfMemory);
    }

    if (auto result = window->create_surface(compositor_); !result)
    {
        return std::unexpected(std::move(result).error());
    }

    return window;
}

WaylandWindow::~WaylandWindow()
{
    if (m_surface == nullptr)
    {
        Log::warning("surface is already null on destruction");
        return;
    }

    Log::verbose("destroying window");
    wl_surface_destroy(m_surface);
    m_surface = nullptr;
}

WaylandWindow::WaylandWindow(const WindowCreateInfo& create_info_)
    : Window(create_info_)
{
}

std::expected<void, Error> WaylandWindow::create_surface(wl_compositor* compositor_)
{
    m_surface = wl_compositor_create_surface(compositor_);
    if (m_surface == nullptr)
    {
        Log::fatal("failed to create surface");
        return std::unexpected(Error::CreationFailed);
    }

    Log::verbose("created surface successfully");
    return {};
}
