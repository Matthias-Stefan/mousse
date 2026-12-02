/// @copyright Copyright (c) 2026 Mousse. All Rights Reserved.
/// @file linux_platform.cpp
/// @brief
/// @author Matthias Stefan
/// @version 0.1
/// @date 2026-11-27

#include <utility>

#include "mousse/platform/backends/linux/wayland/wayland_platform.hpp"
#include "mousse/platform/platform.hpp"


std::expected<std::unique_ptr<Platform>, Error> Platform::create(PlatformCreateInfo create_info_)
{
    return WaylandPlatform::create(std::move(create_info_));
}
