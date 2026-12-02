/// @copyright Copyright (c) 2026 Mousse. All Rights Reserved.
/// @file memory_tag.hpp
/// @brief
/// @author Matthias Stefan
/// @version 0.1
/// @date 2026-11-30

#pragma once

#include "mousse/core/defines.hpp"


enum class MemoryTag : u8
{
    Untagged = 0,

    Container,
    Platform,

    Count
};
