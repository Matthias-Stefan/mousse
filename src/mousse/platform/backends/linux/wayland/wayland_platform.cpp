/// @copyright Copyright (c) 2026 Mousse. All Rights Reserved.
/// @file wayland_platform.cpp
/// @brief
/// @author Matthias Stefan
/// @version 0.1
/// @date 2026-11-27

#include "mousse/core/platform_detect.hpp"
#if defined(MOUSSE_PLATFORM_LINUX)

#include <algorithm>
#include <cerrno>
#include <cstring>
#include <expected>
#include <new>
#include <poll.h>
#include <wayland-client-protocol.h>
#include <xdg-shell-client-protocol.h>

#include "mousse/core/error.hpp"
#include "mousse/memory/memory_tag.hpp"
#include "mousse/memory/memory_tag_scope.hpp"
#include "mousse/platform/backends/linux/wayland/wayland_platform.hpp"
#include "mousse/platform/backends/linux/wayland/wayland_window.hpp"


namespace mousse
{

libdecor_interface WaylandPlatform::s_libdecor_interface = []
{
    libdecor_interface decor_interface{};
    decor_interface.error = &WaylandPlatform::on_libdecor_error;
    return decor_interface;
}();

std::expected<std::unique_ptr<Platform>, Error>
WaylandPlatform::create(PlatformCreateInfo create_info_)
{
    MEMORY_TAG_SCOPE(MemoryTag::Platform);

    auto platform = std::unique_ptr<WaylandPlatform>(new (std::nothrow)
                                                         WaylandPlatform(std::move(create_info_)));
    if (!platform)
    {
        Log::fatal("failed to allocate memory for the platform layer");
        return std::unexpected(Error::OutOfMemory);
    }

    TRY_EXPECTED(keyboard, WaylandKeyboard::create());
    platform->m_wayland_keyboard = keyboard.get();
    platform->m_keyboard = std::move(keyboard);

    if (auto result = platform->connect_to_compositor(); !result)
    {
        return std::unexpected(std::move(result).error());
    }

    if (auto result = platform->fetch_registry(); !result)
    {
        return std::unexpected(std::move(result).error());
    }

    if (auto result = platform->listen_for_globals(); !result)
    {
        return std::unexpected(std::move(result).error());
    }

    if (auto result = platform->sync_with_compositor(); !result)
    {
        return std::unexpected(std::move(result).error());
    }

    if (auto result = platform->verify_required_globals(); !result)
    {
        return std::unexpected(std::move(result).error());
    }

    platform->m_libdecor = libdecor_new(platform->m_display, &s_libdecor_interface);
    if (platform->m_libdecor == nullptr)
    {
        Log::fatal("failed to create libdecor context");
        return std::unexpected(Error::CreationFailed);
    }

    return platform;
}

WaylandPlatform::~WaylandPlatform()
{
    if (m_wayland_keyboard != nullptr)
    {
        m_wayland_keyboard->release();
    }

    destroy_all_windows();

    if (m_libdecor != nullptr)
    {
        libdecor_unref(m_libdecor);
        m_libdecor = nullptr;
    }

    if (m_shm != nullptr)
    {
        wl_shm_destroy(m_shm);
    }

    if (m_wm_base != nullptr)
    {
        xdg_wm_base_destroy(m_wm_base);
    }

    if (m_seat != nullptr)
    {
        if (wl_seat_get_version(m_seat) >= WL_SEAT_RELEASE_SINCE_VERSION)
        {
            wl_seat_release(m_seat);
        }
        else
        {
            wl_seat_destroy(m_seat);
        }
    }

    if (m_compositor != nullptr)
    {
        wl_compositor_destroy(m_compositor);
    }

    if (m_registry != nullptr)
    {
        wl_registry_destroy(m_registry);
    }

    if (m_display != nullptr)
    {
        wl_display_disconnect(m_display);
    }
}

std::expected<void, Error>
WaylandPlatform::pump_messages()
{
    while (wl_display_prepare_read(m_display) != 0)
    {
        if (wl_display_dispatch_pending(m_display) == -1)
        {
            Log::fatal("failed to dispatch queued wayland events");
            return std::unexpected(Error::OperationFailed);
        }
    }

    if (wl_display_flush(m_display) == -1 && errno != EAGAIN)
    {
        wl_display_cancel_read(m_display);
        Log::fatal("lost connection to the wayland compositor");
        return std::unexpected(Error::OperationFailed);
    }

    pollfd display_poll{};
    display_poll.fd = wl_display_get_fd(m_display);
    display_poll.events = POLLIN;

    if (poll(&display_poll, 1, 0) > 0)
    {
        if (wl_display_read_events(m_display) == -1)
        {
            Log::fatal("failed to read events from the wayland compositor");
            return std::unexpected(Error::OperationFailed);
        }
    }
    else
    {
        wl_display_cancel_read(m_display);
    }

    if (wl_display_dispatch_pending(m_display) == -1)
    {
        Log::fatal("failed to dispatch wayland events");
        return std::unexpected(Error::OperationFailed);
    }

    libdecor_dispatch(m_libdecor, 0);

    return {};
}

std::expected<std::unique_ptr<Window>, Error>
WaylandPlatform::make_window(const WindowCreateInfo& create_info_)
{
    auto window = WaylandWindow::create(create_info_, m_compositor, m_libdecor, m_shm);
    if (window)
    {
        wl_display_roundtrip(m_display);
    }

    return window;
}

WaylandPlatform::WaylandPlatform(PlatformCreateInfo create_info_)
    : Platform(std::move(create_info_))
{
}

std::expected<void, Error>
WaylandPlatform::connect_to_compositor()
{
    m_display = wl_display_connect(nullptr);
    if (m_display == nullptr)
    {
        Log::fatal("failed to connect to a wayland compositor");
        return std::unexpected(Error::CreationFailed);
    }

    Log::verbose("connected to the wayland compositor successfully");
    return {};
}

std::expected<void, Error>
WaylandPlatform::fetch_registry()
{
    m_registry = wl_display_get_registry(m_display);
    if (m_registry == nullptr)
    {
        Log::fatal("failed to get registry object");
        return std::unexpected(Error::CreationFailed);
    }

    Log::verbose("got registry object successfully");
    return {};
}

std::expected<void, Error>
WaylandPlatform::listen_for_globals()
{
    m_registry_listener = {
        .global = &WaylandPlatform::on_global_added,
        .global_remove = &WaylandPlatform::on_global_removed,
    };

    if (wl_registry_add_listener(m_registry, &m_registry_listener, this) != 0)
    {
        Log::fatal("failed to add registry listener");
        return std::unexpected(Error::CreationFailed);
    }

    Log::verbose("added registry listener successfully");
    return {};
}

std::expected<void, Error>
WaylandPlatform::sync_with_compositor()
{
    if (wl_display_roundtrip(m_display) == -1)
    {
        Log::fatal("failed to receive globals from the wayland compositor");
        return std::unexpected(Error::CreationFailed);
    }

    Log::verbose("received globals successfully");
    return {};
}

std::expected<void, Error>
WaylandPlatform::verify_required_globals()
{
    if (m_compositor == nullptr)
    {
        Log::fatal("the Wayland compositor does not offer wl_compositor");
        return std::unexpected(Error::CreationFailed);
    }

    if (m_wm_base == nullptr)
    {
        Log::fatal("the Wayland compositor does not offer xdg_wm_base");
        return std::unexpected(Error::CreationFailed);
    }

    Log::success("all required globals are available");
    return {};
}

void
WaylandPlatform::on_wm_base_ping(
    [[maybe_unused]] void* user_data_, xdg_wm_base* wm_base_, std::uint32_t serial_)
{
    xdg_wm_base_pong(wm_base_, serial_);
}

void
WaylandPlatform::on_global_added(
    void* user_data_,
    wl_registry* registry_,
    std::uint32_t name_,
    const char* interface_name_,
    std::uint32_t version_)
{
    auto* platform = static_cast<WaylandPlatform*>(user_data_);

    if (std::strcmp(interface_name_, wl_compositor_interface.name) == 0)
    {
        platform->m_compositor = static_cast<wl_compositor*>(
            wl_registry_bind(registry_, name_, &wl_compositor_interface, std::min(version_, 4u)));
    }
    else if (std::strcmp(interface_name_, wl_seat_interface.name) == 0)
    {
        platform->m_seat = static_cast<wl_seat*>(
            wl_registry_bind(registry_, name_, &wl_seat_interface, std::min(version_, 10u)));

        platform->m_seat_listener = {
            .capabilities = &WaylandPlatform::on_seat_capabilities,
            .name = &WaylandPlatform::on_seat_name,
        };

        wl_seat_add_listener(platform->m_seat, &platform->m_seat_listener, platform);
    }
    else if (std::strcmp(interface_name_, xdg_wm_base_interface.name) == 0)
    {
        platform->m_wm_base = static_cast<xdg_wm_base*>(
            wl_registry_bind(registry_, name_, &xdg_wm_base_interface, std::min(version_, 7u)));

        platform->m_wm_base_listener = {
            .ping = &WaylandPlatform::on_wm_base_ping,
        };

        xdg_wm_base_add_listener(platform->m_wm_base, &platform->m_wm_base_listener, platform);
    }
    else if (std::strcmp(interface_name_, wl_shm_interface.name) == 0)
    {
        platform->m_shm = static_cast<wl_shm*>(
            wl_registry_bind(registry_, name_, &wl_shm_interface, std::min(version_, 2u)));
    }
}

void
WaylandPlatform::on_global_removed(
    [[maybe_unused]] void* user_data_,
    [[maybe_unused]] wl_registry* registry_,
    [[maybe_unused]] std::uint32_t name_)
{
}

void
WaylandPlatform::on_libdecor_error(
    [[maybe_unused]] libdecor* context_,
    [[maybe_unused]] libdecor_error error_,
    const char* message_)
{
    Log::fatal(message_);
}

void
WaylandPlatform::on_seat_capabilities(void* user_data_, wl_seat* seat_, std::uint32_t capabilities_)
{
    auto* platform = static_cast<WaylandPlatform*>(user_data_);
    const bool has_keyboard = (capabilities_ & WL_SEAT_CAPABILITY_KEYBOARD) != 0;

    if (has_keyboard)
    {
        // Errors are logged in acquire(), the platform runs on without a keyboard.
        auto _ = platform->m_wayland_keyboard->acquire(seat_);
    }
    else
    {
        platform->m_wayland_keyboard->release();
    }
}

void
WaylandPlatform::on_seat_name(
    [[maybe_unused]] void* user_data_,
    [[maybe_unused]] wl_seat* seat_,
    [[maybe_unused]] const char* name_)
{
    // intentionally empty
}

} // namespace mousse

#endif // defined(MOUSSE_PLATFORM_LINUX)
