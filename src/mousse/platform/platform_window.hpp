/// @copyright Copyright (c) 2026 Mousse. All Rights Reserved.
/// @file platform_create_info.hpp
/// @brief
/// @author Matthias Stefan
/// @version 0.1
/// @date 2026-11-29

#pragma once

#include "mousse/core/defines.hpp"
#include "mousse/core/handle.hpp"


class Window;
using WindowHandle = Handle<Window>;

struct WindowCreateInfo
{
    usize width;
    usize height;
};

class Window
{
public:
    virtual ~Window() = default;

    Window(const Window&) = delete;
    Window& operator=(const Window&) = delete;

protected:
    explicit Window(const WindowCreateInfo& create_info_)
        : m_width(create_info_.width)
        , m_height(create_info_.height)
    {
    }

    usize m_width;
    usize m_height;
};
