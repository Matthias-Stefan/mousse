/// @copyright Copyright (c) 2026 Mousse. All Rights Reserved.
/// @file wayland_window.hpp
/// @brief
/// @author Matthias Stefan
/// @version 0.1
/// @date 2026-11-29

#pragma once

#include <expected>
#include <memory>
#include <wayland-client-protocol.h>
#include <xdg-shell-client-protocol.h>

#include "mousse/core/error.hpp"
#include "mousse/platform/platform_window.hpp"


class WaylandWindow final : public Window
{
public:
    /// @brief
    /// @param create_info_
    /// @param compositor_
    /// @return
    [[nodiscard]] static std::expected<std::unique_ptr<Window>, Error>
    create(const WindowCreateInfo& create_info_, wl_compositor* compositor_, xdg_wm_base* wm_base_);

    ~WaylandWindow() override;

private:
    explicit WaylandWindow(const WindowCreateInfo& create_info_);

    [[nodiscard]] std::expected<void, Error> create_surface(wl_compositor* compositor_);

    [[nodiscard]] std::expected<void, Error> create_xdg_surface(xdg_wm_base* wm_base_);

    [[nodiscard]] std::expected<void, Error> create_toplevel();

    [[nodiscard]] std::expected<void, Error> register_listeners();

    static void on_xdg_surface_configure(
        void* user_data_,
        xdg_surface* xdg_surface_,
        std::uint32_t serial_);

    static void on_toplevel_configure(
        void* user_data_,
        xdg_toplevel* toplevel_,
        std::int32_t width_,
        std::int32_t height_,
        wl_array* states_);

    static void on_toplevel_close(
        void* user_data_,
        xdg_toplevel* toplevel_);

    static void on_toplevel_configure_bounds(
        void* user_data_, xdg_toplevel* toplevel_, std::int32_t width_, std::int32_t height_);

    static void on_toplevel_wm_capabilities(
        void* user_data_, xdg_toplevel* toplevel_, wl_array* capabilities_);

private:
    wl_surface* m_surface = nullptr;
    xdg_surface* m_xdg_surface = nullptr;
    xdg_toplevel* m_xdg_toplevel = nullptr;

    xdg_surface_listener m_xdg_surface_listener{};
    xdg_toplevel_listener m_xdg_toplevel_listener{};
};
