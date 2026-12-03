/// @copyright Copyright (c) 2026 Mousse. All Rights Reserved.
/// @file wayland_window.cpp
/// @brief Wayland implementation of the platform window.
/// @author Matthias Stefan
/// @version 0.1
/// @date 2026-11-29

#include "mousse/core/platform_detect.hpp"
#if defined(MOUSSE_PLATFORM_LINUX)

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <expected>
#include <new>
#include <sys/mman.h>
#include <unistd.h>
#include <wayland-client-protocol.h>

#include "mousse/log/log.hpp"
#include "mousse/platform/backends/linux/wayland/wayland_window.hpp"
#include "mousse/platform/window/platform_window.hpp"


namespace mousse
{

libdecor_frame_interface WaylandWindow::s_frame_interface = []
{
    libdecor_frame_interface frame_interface{};
    frame_interface.configure = &WaylandWindow::on_frame_configure;
    frame_interface.close = &WaylandWindow::on_frame_close;
    frame_interface.commit = &WaylandWindow::on_frame_commit;
    return frame_interface;
}();

std::expected<std::unique_ptr<Window>, Error>
WaylandWindow::create(
    const WindowCreateInfo& create_info_,
    wl_compositor* compositor_,
    libdecor* libdecor_context_,
    wl_shm* shm_)
{
    auto window = std::unique_ptr<WaylandWindow>(new (std::nothrow) WaylandWindow(create_info_));
    if (!window)
    {
        Log::fatal("failed to allocate memory for a window");
        return std::unexpected(Error::OutOfMemory);
    }
    window->m_shm = shm_;

    if (auto result = window->create_surface(compositor_); !result)
    {
        return std::unexpected(std::move(result).error());
    }

    if (auto result = window->create_frame(libdecor_context_, create_info_); !result)
    {
        return std::unexpected(std::move(result).error());
    }

    return window;
}

WaylandWindow::~WaylandWindow()
{
    Log::verbose("destroying window");

    if (m_frame != nullptr)
    {
        libdecor_frame_unref(m_frame);
        m_frame = nullptr;
    }

    if (m_buffer != nullptr)
    {
        wl_buffer_destroy(m_buffer);
        m_buffer = nullptr;
    }

    if (m_surface != nullptr)
    {
        wl_surface_destroy(m_surface);
        m_surface = nullptr;
    }
}

WaylandWindow::WaylandWindow(const WindowCreateInfo& create_info_)
    : Window(create_info_)
{
}

std::expected<void, Error>
WaylandWindow::create_surface(wl_compositor* compositor_)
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

std::expected<void, Error>
WaylandWindow::create_frame(libdecor* libdecor_context_, const WindowCreateInfo& create_info_)
{
    m_frame = libdecor_decorate(libdecor_context_, m_surface, &s_frame_interface, this);
    if (m_frame == nullptr)
    {
        Log::fatal("failed to create libdecor frame");
        return std::unexpected(Error::CreationFailed);
    }

    libdecor_frame_set_app_id(m_frame, "mousse");
    libdecor_frame_set_title(m_frame, create_info_.title.c_str());
    libdecor_frame_map(m_frame);

    Log::verbose("created libdecor frame successfully");
    return {};
}

std::expected<void, Error>
WaylandWindow::attach_placeholder_buffer()
{
    const s32 stride = m_width * 4;
    const auto size = static_cast<std::size_t>(stride) * static_cast<std::size_t>(m_height);

    const int shm_fd = memfd_create("mousse-shm", MFD_CLOEXEC);
    if (shm_fd == -1 || ftruncate(shm_fd, static_cast<off_t>(size)) == -1)
    {
        Log::fatal("failed to create shared memory for the window buffer");
        if (shm_fd != -1)
        {
            close(shm_fd);
        }
        return std::unexpected(Error::CreationFailed);
    }

    void* pixels = mmap(nullptr, size, PROT_READ | PROT_WRITE, MAP_SHARED, shm_fd, 0);
    if (pixels == MAP_FAILED)
    {
        Log::fatal("failed to map shared memory for the window buffer");
        close(shm_fd);
        return std::unexpected(Error::CreationFailed);
    }

    constexpr u32 color_dark_grey = 0xFF303030u;
    std::fill_n(static_cast<std::uint32_t*>(pixels), size / 4, color_dark_grey);
    munmap(pixels, size);

    wl_shm_pool* pool = wl_shm_create_pool(m_shm, shm_fd, static_cast<s32>(size));
    m_buffer =
        wl_shm_pool_create_buffer(pool, 0, m_width, m_height, stride, WL_SHM_FORMAT_XRGB8888);
    wl_shm_pool_destroy(pool);
    close(shm_fd);

    wl_surface_attach(m_surface, m_buffer, 0, 0);
    wl_surface_damage_buffer(m_surface, 0, 0, m_width, m_height);
    wl_surface_commit(m_surface);
    return {};
}

void
WaylandWindow::on_frame_configure(
    libdecor_frame* frame_, libdecor_configuration* configuration_, void* user_data_)
{
    auto* self = static_cast<WaylandWindow*>(user_data_);

    int width = self->m_width;
    int height = self->m_height;
    libdecor_configuration_get_content_size(configuration_, frame_, &width, &height);
    self->m_width = width;
    self->m_height = height;

    libdecor_state* state = libdecor_state_new(width, height);
    libdecor_frame_commit(frame_, state, configuration_);
    libdecor_state_free(state);

    if (!self->m_configured)
    {
        self->m_configured = true;
        if (!self->attach_placeholder_buffer())
        {
            self->request_close();
        }
    }
}

void
WaylandWindow::on_frame_close([[maybe_unused]] libdecor_frame* frame_, void* user_data_)
{
    auto* self = static_cast<WaylandWindow*>(user_data_);
    self->request_close();
}

void
WaylandWindow::on_frame_commit([[maybe_unused]] libdecor_frame* frame_, void* user_data_)
{
    auto* self = static_cast<WaylandWindow*>(user_data_);
    wl_surface_commit(self->m_surface);
}

} // namespace mousse

#endif // defined(MOUSSE_PLATFORM_LINUX)
