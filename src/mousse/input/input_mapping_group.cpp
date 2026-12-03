/// @copyright Copyright (c) 2026 Mousse. All Rights Reserved.
/// @file input_binding_group.cpp
/// @brief Group of key to action mappings that is enabled as a whole.
/// @author Matthias Stefan
/// @version 0.1
/// @date 2026-12-02

#include "mousse/input/input_mapping_group.hpp"

#include <utility>

#include "mousse/input/input_mapping.hpp"
#include "mousse/memory/memory_tag.hpp"


namespace mousse
{

std::expected<InputMappingHandle, Error>
InputMappingGroup::add_input_mapping(InputActionHandle action_handle_, KeyCode key_code_)
{
    InputMapping input_mapping(action_handle_, key_code_);
    return m_input_mappings.create_handle(std::move(input_mapping), MemoryTag::Input);
}

std::expected<void, Error>
InputMappingGroup::remove_input_mapping(InputMappingHandle& mapping_handle_)
{
    if (!m_input_mappings.destroy_handle(mapping_handle_))
    {
        Log::error_fn("unknown mapping handle");
        return std::unexpected(Error::InvalidArgument);
    }

    return {};
}

} // namespace mousse
