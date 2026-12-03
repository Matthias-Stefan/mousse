/// @copyright Copyright (c) 2026 Mousse. All Rights Reserved.
/// @file input_handle.hpp
/// @brief Handle aliases for the input system types.
/// @author Matthias Stefan
/// @version 0.1
/// @date 2026-12-01

#pragma once

#include "mousse/core/handle.hpp"


namespace mousse
{

class InputAction;
class InputMapping;
class InputMappingGroup;
class InputBinding;

/// @brief Handle to an @ref InputAction.
using InputActionHandle = Handle<InputAction>;

/// @brief Handle to an @ref InputMapping.
using InputMappingHandle = Handle<InputMapping>;

/// @brief Handle to an @ref InputMappingGroup.
using InputMappingGroupHandle = Handle<InputMappingGroup>;

/// @brief Handle to an @ref InputBinding.
using InputBindingHandle = Handle<InputBinding>;

} // namespace mousse
