/// @copyright Copyright (c) 2026 Mousse. All Rights Reserved.
/// @file platform_create_info.hpp
/// @brief
/// @author Matthias Stefan
/// @version 0.1
/// @date 2026-11-29

#pragma once

#include <string>

#include "mousse/core/defines.hpp"
#include "mousse/core/handle.hpp"


class Window;
using WindowHandle = Handle<Window>;

struct WindowCreateInfo
{
    std::string title;
    s32 width;
    s32 height;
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

    s32 m_width;
    s32 m_height;
};
