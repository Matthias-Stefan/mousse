/// @copyright Copyright (c) 2026 Mousse. All Rights Reserved.
/// @file wayland_window.cpp
/// @brief
/// @author Matthias Stefan
/// @version 0.1
/// @date 2026-11-29

#include "mousse/platform/linux/wayland/wayland_window.hpp"

#include <cstdint>
#include <expected>
#include <format>
#include <wayland-client-protocol.h>
#include <xdg-shell-client-protocol.h>

#include "mousse/log/log.hpp"


std::expected<std::unique_ptr<Window>, Error>
WaylandWindow::create(
    const WindowCreateInfo& create_info_,
    wl_compositor* compositor_,
    xdg_wm_base* wm_base_)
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

    if (auto result = window->create_xdg_surface(wm_base_); !result)
    {
        return std::unexpected(std::move(result).error());
    }

    if (auto result = window->create_toplevel(); !result)
    {
        return std::unexpected(std::move(result).error());
    }

    if (auto result = window->register_listeners(); !result)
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

std::expected<void, Error> WaylandWindow::create_xdg_surface(xdg_wm_base* wm_base_)
{
    m_xdg_surface = xdg_wm_base_get_xdg_surface(wm_base_, m_surface);
    if (m_xdg_surface == nullptr)
    {
        Log::fatal("failed to create xdg surface");
        return std::unexpected(Error::CreationFailed);
    }

    Log::verbose("created xdg surface successfully");
    return {};
}

std::expected<void, Error> WaylandWindow::create_toplevel()
{
    m_xdg_toplevel = xdg_surface_get_toplevel(m_xdg_surface);
    if (m_xdg_toplevel == nullptr)
    {
        Log::fatal("failed to create xdg toplevel");
        return std::unexpected(Error::CreationFailed);
    }

    Log::verbose("created xdg toplevel successfully");
    return {};
}

std::expected<void, Error> WaylandWindow::register_listeners()
{
    m_xdg_surface_listener = {
        .configure = &WaylandWindow::on_xdg_surface_configure,
    };
    m_xdg_toplevel_listener = {
        .configure = &WaylandWindow::on_toplevel_configure,
        .close = &WaylandWindow::on_toplevel_close,
        .configure_bounds = &WaylandWindow::on_toplevel_configure_bounds,
        .wm_capabilities = &WaylandWindow::on_toplevel_wm_capabilities,
    };

    if (xdg_surface_add_listener(m_xdg_surface, &m_xdg_surface_listener, this) != 0 ||
        xdg_toplevel_add_listener(m_xdg_toplevel, &m_xdg_toplevel_listener, this) != 0)
    {
        Log::fatal("failed to add xdg listeners");
        return std::unexpected(Error::CreationFailed);
    }

    wl_surface_commit(m_surface);

    Log::verbose("registered xdg listeners successfully");
    return {};
}

void WaylandWindow::on_xdg_surface_configure(
    [[maybe_unused]] void* user_data_,
    xdg_surface* xdg_surface_,
    std::uint32_t serial_)
{
    xdg_surface_ack_configure(xdg_surface_, serial_);
    Log::verbose("acknowledged xdg surface configure");
}

void WaylandWindow::on_toplevel_configure(
    [[maybe_unused]] void* user_data_,
    [[maybe_unused]] xdg_toplevel* toplevel_,
    std::int32_t width_,
    std::int32_t height_,
    [[maybe_unused]] wl_array* states_)
{
    Log::verbose(std::format("toplevel configure: {}x{}", width_, height_));
}

void WaylandWindow::on_toplevel_close(
    [[maybe_unused]] void* user_data_,
    [[maybe_unused]] xdg_toplevel* toplevel_)
{
    Log::verbose("toplevel close requested");
}

void WaylandWindow::on_toplevel_configure_bounds(
    [[maybe_unused]] void* user_data_,
    [[maybe_unused]] xdg_toplevel* toplevel_,
    [[maybe_unused]] std::int32_t width_,
    [[maybe_unused]] std::int32_t height_)
{
}

void WaylandWindow::on_toplevel_wm_capabilities(
    [[maybe_unused]] void* user_data_,
    [[maybe_unused]] xdg_toplevel* toplevel_,
    [[maybe_unused]] wl_array* capabilities_)
{
}
