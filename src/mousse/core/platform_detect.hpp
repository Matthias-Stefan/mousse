/// @copyright Copyright (c) 2026 Mousse. All Rights Reserved.
/// @file platform_detect.hpp
/// @brief
/// @author Matthias Stefan
/// @version 0.1
/// @date 2026-11-25

#pragma once


namespace mousse
{

// clang-format off
#if defined(_WIN32)
    #define MOUSSE_PLATFORM_WINDOWS 1
#elif defined(__linux__)
    #define MOUSSE_PLATFORM_LINUX 1
#else
    #error "Unsupported platform"
#endif

#if !defined(NDEBUG)
    #define MOUSSE_DEBUG 1
#endif

#if defined(MOUSSE_DEBUG)
    #define MOUSSE_DEBUG_BREAK() __builtin_debugtrap()
#else
    #define MOUSSE_DEBUG_BREAK() ((void)0)
#endif
// clang-format on

} // namespace mousse
