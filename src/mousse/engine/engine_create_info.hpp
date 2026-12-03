/// @copyright Copyright (c) 2026 Mousse. All Rights Reserved.
/// @file engine_create_info.hpp
/// @brief Parameters for creating the engine.
/// @author Matthias Stefan
/// @version 0.1
/// @date 2026-11-25

#pragma once

#include "mousse/platform/window/platform_window.hpp"


namespace mousse
{

/// @brief Describes the engine to create.
struct EngineCreateInfo
{
    /// @brief Describes the main window.
    WindowCreateInfo main_window;
};

} // namespace mousse
