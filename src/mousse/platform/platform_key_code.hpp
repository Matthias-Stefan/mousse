/// @copyright Copyright (c) 2026 Mousse. All Rights Reserved.
/// @file platform_key_code.hpp
/// @brief
/// @author Matthias Stefan
/// @version 0.1
/// @date 2026-11-30

#pragma once

#include <array>

#include "mousse/core/defines.hpp"


// clang-format off
enum class KeyCode : u16
{
    Unknown = 0,

    // Letters
    A, B, C, D, E, F, G, H, I, J, K, L, M,
    N, O, P, Q, R, S, T, U, V, W, X, Y, Z,

    // Digits (top row)
    Num0, Num1, Num2, Num3, Num4, Num5, Num6, Num7, Num8, Num9,

    // Punctuation (named after the key position on a US layout)
    Grave, Minus, Equals, LeftBracket, RightBracket, Backslash,
    Semicolon, Apostrophe, Comma, Period, Slash, IntlBackslash,

    // Navigation
    Left, Right, Up, Down,
    Home, End, PageUp, PageDown,

    // Editing and whitespace
    Space, Enter, Tab, Backspace, Delete, Insert, Escape,

    // Modifiers
    LeftShift, RightShift, LeftControl, RightControl, LeftAlt, RightAlt,
    LeftSuper, RightSuper, Menu,

    // Lock keys
    CapsLock, NumLock, ScrollLock,

    // System
    PrintScreen, Pause,

    // Function keys
    F1, F2, F3, F4, F5, F6, F7, F8, F9, F10, F11, F12,
    F13, F14, F15, F16, F17, F18, F19, F20, F21, F22, F23, F24,

    // Numpad
    Numpad0, Numpad1, Numpad2, Numpad3, Numpad4,
    Numpad5, Numpad6, Numpad7, Numpad8, Numpad9,
    NumpadAdd, NumpadSubtract, NumpadMultiply, NumpadDivide,
    NumpadDecimal, NumpadEnter,

    Count
};
// clang-format on
