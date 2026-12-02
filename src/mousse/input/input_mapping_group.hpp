/// @copyright Copyright (c) 2026 Mousse. All Rights Reserved.
/// @file input_binding_group.hpp
/// @brief
/// @author Matthias Stefan
/// @version 0.1
/// @date 2026-12-01

#pragma once

#include <expected>

#include "mousse/core/container/handle_pool.hpp"
#include "mousse/input/input_handle.hpp"
#include "mousse/input/input_mapping.hpp"


class InputMappingGroup
{
public:
    [[nodiscard]] std::expected<InputMappingHandle, Error>
    add_input_mapping(InputActionHandle action_handle_, KeyCode key_code_);

    [[nodiscard]] std::expected<void, Error>
    remove_input_mapping(InputMappingHandle& mapping_handle_);

private:
    HandlePool<InputMapping> m_input_mappings{};
};
