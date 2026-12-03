/// @copyright Copyright (c) 2026 Mousse. All Rights Reserved.
/// @file common_ids.hpp
/// @brief Id types shared across the engine.
/// @author Matthias Stefan
/// @version 0.1
/// @date 2026-12-01

#pragma once

#include "mousse/core/id/id.hpp"


namespace mousse
{

/// @brief Identifies a registered callback.
using CallbackId = Id<struct CallbackIdTag>;

} // namespace mousse
