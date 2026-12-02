/// @copyright Copyright (c) 2026 Mousse. All Rights Reserved.
/// @file wayland_platform.hpp
/// @brief
/// @author Matthias Stefan
/// @version 0.1
/// @date 2026-11-27

#pragma once

#include <cstdint>
#include <expected>
#include <libdecor.h>
#include <memory>
#include <wayland-client-protocol.h>
#include <xdg-shell-client-protocol.h>

#include "mousse/core/error.hpp"
#include "mousse/platform/platform.hpp"
#include "mousse/platform/window/platform_window.hpp"


struct wl_compositor;
struct wl_display;
struct wl_registry;
struct wl_seat;
struct xdg_wm_base;
struct wl_surface;


class WaylandPlatform final : public Platform
{
public:
    [[nodiscard]] static std::expected<std::unique_ptr<Platform>, Error>
    create(PlatformCreateInfo create_info_);

    ~WaylandPlatform() override;

    [[nodiscard]] std::expected<void, Error> pump_messages() override;

protected:
    [[nodiscard]] std::expected<std::unique_ptr<Window>, Error>
    make_window(const WindowCreateInfo& create_info_) override;

private:
    explicit WaylandPlatform(PlatformCreateInfo create_info_);

    [[nodiscard]] std::expected<void, Error> connect_to_compositor();

    [[nodiscard]] std::expected<void, Error> fetch_registry();

    [[nodiscard]] std::expected<void, Error> listen_for_globals();

    [[nodiscard]] std::expected<void, Error> sync_with_compositor();

    [[nodiscard]] std::expected<void, Error> verify_required_globals();

    static void on_wm_base_ping(void* user_data_, xdg_wm_base* wm_base_, std::uint32_t serial_);

    static void on_global_added(
        void* data_,
        wl_registry* registry_,
        uint32_t name_,
        const char* interface_,
        uint32_t version_);

    static void on_global_removed(void* data_, wl_registry* registry_, uint32_t name_);

    static void on_libdecor_error(libdecor* context_, libdecor_error error_, const char* message_);

private:
    wl_display* m_display = nullptr;
    wl_registry* m_registry = nullptr;
    wl_registry_listener m_registry_listener{};

    wl_compositor* m_compositor = nullptr;
    wl_seat* m_seat = nullptr;
    xdg_wm_base* m_wm_base = nullptr;
    xdg_wm_base_listener m_wm_base_listener{};
    wl_shm* m_shm = nullptr;

    static libdecor_interface s_libdecor_interface;
    libdecor* m_libdecor = nullptr;
};
