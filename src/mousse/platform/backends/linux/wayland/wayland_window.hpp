/// @copyright Copyright (c) 2026 Mousse. All Rights Reserved.
/// @file wayland_window.hpp
/// @brief Wayland implementation of the platform window.
/// @author Matthias Stefan
/// @version 0.1
/// @date 2026-11-29

#pragma once

#include "mousse/core/platform_detect.hpp"
#if defined(MOUSSE_PLATFORM_LINUX)

#include <expected>
#include <libdecor.h>
#include <memory>
#include <wayland-client-protocol.h>

#include "mousse/core/error.hpp"
#include "mousse/platform/window/platform_window.hpp"


namespace mousse
{

/// @brief Window backed by a Wayland surface decorated through libdecor.
class WaylandWindow final : public Window
{
public:
    /// @brief Creates a Wayland window.
    /// @param create_info_ is the @ref WindowCreateInfo describing the window.
    /// @param compositor_ is the bound wl_compositor.
    /// @param libdecor_context_ is the libdecor context providing the decorations.
    /// @param shm_ is the bound wl_shm.
    /// @return The window, or an @ref Error on failure.
    [[nodiscard]] static std::expected<std::unique_ptr<Window>, Error> create(
        const WindowCreateInfo& create_info_,
        wl_compositor* compositor_,
        libdecor* libdecor_context_,
        wl_shm* shm_);

    ~WaylandWindow() override;

private:
    /// @brief Initializes the window state from the create info.
    explicit WaylandWindow(const WindowCreateInfo& create_info_);

    /// @brief Creates the wl_surface.
    [[nodiscard]] std::expected<void, Error> create_surface(wl_compositor* compositor_);

    /// @brief Creates the decorated frame with title and app id and maps it.
    [[nodiscard]] std::expected<void, Error>
    create_frame(libdecor* libdecor_context_, const WindowCreateInfo& create_info_);

    /// @brief Attaches a solid gray shm buffer so the window becomes visible.
    [[nodiscard]] std::expected<void, Error> attach_placeholder_buffer();

    /// @brief Applies the configured content size, commits the frame state and attaches the first
    /// buffer.
    static void on_frame_configure(
        libdecor_frame* frame_, libdecor_configuration* configuration_, void* user_data_);

    /// @brief Flags the window for closing.
    static void on_frame_close(libdecor_frame* frame_, void* user_data_);

    /// @brief Commits the surface after libdecor changed the decorations.
    static void on_frame_commit(libdecor_frame* frame_, void* user_data_);

    /// @brief Callbacks for libdecor frame events, non-const because libdecor takes a mutable
    /// pointer.
    static libdecor_frame_interface s_frame_interface;

private:
    /// @brief Wayland surface, the pixel area the compositor shows.
    wl_surface* m_surface = nullptr;

    /// @brief Decorated window frame, owns the xdg_surface and xdg_toplevel.
    libdecor_frame* m_frame = nullptr;

    /// @brief Shared memory global borrowed from the platform, not owned.
    wl_shm* m_shm = nullptr;

    /// @brief Buffer with the pixels attached to the surface.
    wl_buffer* m_buffer = nullptr;

    /// @brief @c true after the first configure.
    b8 m_configured = false;
};

} // namespace mousse

#endif // defined(MOUSSE_PLATFORM_LINUX)
