/// @copyright Copyright (c) 2026 Mousse. All Rights Reserved.
/// @file platform_window.cpp
/// @brief Platform independent window interface.
/// @author Matthias Stefan
/// @version 0.1
/// @date 2026-12-01

#include "mousse/platform/window/platform_window.hpp"

#include <utility>

#include "mousse/log/log.hpp"


namespace mousse
{

void
Window::set_handle(WindowHandle window_handle_)
{
    m_window_handle = window_handle_;
}

void
Window::set_close_callback(WindowClosedCallback close_callback_)
{
    m_close_callback = std::move(close_callback_);
}

void
Window::request_close()
{
    if (m_close_callback && !m_close_callback(m_window_handle))
    {
        Log::error("window closed callback failed");
    }
}

} // namespace mousse
