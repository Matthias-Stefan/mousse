/// @copyright Copyright (c) 2026 Mousse. All Rights Reserved.
/// @file wayland_platform.hpp
/// @brief
/// @author Matthias Stefan
/// @version 0.1
/// @date 2026-11-27

#pragma once

#include "mousse/core/platform_detect.hpp"
#if defined(MOUSSE_PLATFORM_LINUX)

#include <cstdint>
#include <expected>
#include <libdecor.h>
#include <memory>
#include <wayland-client-protocol.h>
#include <xdg-shell-client-protocol.h>

#include "mousse/core/error.hpp"
#include "mousse/platform/backends/linux/wayland/wayland_keyboard.hpp"
#include "mousse/platform/platform.hpp"
#include "mousse/platform/window/platform_window.hpp"

struct wl_compositor;
struct wl_display;
struct wl_registry;
struct wl_seat;
struct wl_surface;
struct xdg_wm_base;


namespace mousse
{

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

    static void on_seat_capabilities(void* user_data_, wl_seat* seat_, std::uint32_t capabilities_);

    static void on_seat_name(void* user_data_, wl_seat* seat_, const char* name_);

private:
    /// @brief Connection to the Wayland compositor.
    wl_display* m_display = nullptr;

    /// @brief Registry used to discover globals.
    wl_registry* m_registry = nullptr;

    /// @brief Listener for global added and removed events.
    wl_registry_listener m_registry_listener{};

    /// @brief Compositor global, creates surfaces.
    wl_compositor* m_compositor = nullptr;

    /// @brief Seat global, provides the input devices.
    wl_seat* m_seat = nullptr;

    /// @brief Listener for seat capability and name events.
    wl_seat_listener m_seat_listener{};

    /// @brief XDG shell global, assigns window roles to surfaces.
    xdg_wm_base* m_wm_base = nullptr;

    /// @brief Listener for XDG shell ping events.
    xdg_wm_base_listener m_wm_base_listener{};

    /// @brief Shared memory global for pixel buffers.
    wl_shm* m_shm = nullptr;

    /// @brief Callback table passed to libdecor.
    static libdecor_interface s_libdecor_interface;

    /// @brief libdecor context providing the window decorations.
    libdecor* m_libdecor = nullptr;

    /// @brief Keyboard input of the seat.
    WaylandKeyboard* m_wayland_keyboard = nullptr;
};

} // namespace mousse

#endif // defined(MOUSSE_PLATFORM_LINUX)
