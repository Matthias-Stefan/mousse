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
    create(const WindowCreateInfo& create_info_, wl_compositor* compositor_);

    ~WaylandWindow() override;

private:
    explicit WaylandWindow(const WindowCreateInfo& create_info_);

    [[nodiscard]] std::expected<void, Error> create_surface(wl_compositor* compositor_);

    //[[nodiscard]] std::expected<void, Error> create_xdg_surface(xdg_wm_base* wm_base_);

    //[[nodiscard]] std::expected<void, Error> create_toplevel();

    wl_surface* m_surface = nullptr;
};
