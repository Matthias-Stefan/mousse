/// @copyright Copyright (c) 2026 Mousse. All Rights Reserved.
/// @file platform_window_handle.hpp
/// @brief Handle alias for @ref Window.
/// @author Matthias Stefan
/// @version 0.1
/// @date 2026-12-02

#pragma once

#include "mousse/core/handle.hpp"


namespace mousse
{

class Window;

/// @brief Handle to a @ref Window.
using WindowHandle = Handle<Window>;

} // namespace mousse
