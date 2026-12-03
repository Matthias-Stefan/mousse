/// @copyright Copyright (c) 2026 Mousse. All Rights Reserved.
/// @file platform_key_code.hpp
/// @brief
/// @author Matthias Stefan
/// @version 0.1
/// @date 2026-12-03

#include "mousse/platform/input/platform_key_code.hpp"


namespace mousse
{

std::string_view
get_physical_key_name(KeyCode key_code_)
{
    // clang-format off
    switch (key_code_)
    {
        case KeyCode::A: return "A";
        case KeyCode::B: return "B";
        case KeyCode::C: return "C";
        case KeyCode::D: return "D";
        case KeyCode::E: return "E";
        case KeyCode::F: return "F";
        case KeyCode::G: return "G";
        case KeyCode::H: return "H";
        case KeyCode::I: return "I";
        case KeyCode::J: return "J";
        case KeyCode::K: return "K";
        case KeyCode::L: return "L";
        case KeyCode::M: return "M";
        case KeyCode::N: return "N";
        case KeyCode::O: return "O";
        case KeyCode::P: return "P";
        case KeyCode::Q: return "Q";
        case KeyCode::R: return "R";
        case KeyCode::S: return "S";
        case KeyCode::T: return "T";
        case KeyCode::U: return "U";
        case KeyCode::V: return "V";
        case KeyCode::W: return "W";
        case KeyCode::X: return "X";
        case KeyCode::Y: return "Y";
        case KeyCode::Z: return "Z";

        case KeyCode::Num0: return "Num0";
        case KeyCode::Num1: return "Num1";
        case KeyCode::Num2: return "Num2";
        case KeyCode::Num3: return "Num3";
        case KeyCode::Num4: return "Num4";
        case KeyCode::Num5: return "Num5";
        case KeyCode::Num6: return "Num6";
        case KeyCode::Num7: return "Num7";
        case KeyCode::Num8: return "Num8";
        case KeyCode::Num9: return "Num9";

        case KeyCode::Grave:         return "Grave";
        case KeyCode::Minus:         return "Minus";
        case KeyCode::Equals:        return "Equals";
        case KeyCode::LeftBracket:   return "LeftBracket";
        case KeyCode::RightBracket:  return "RightBracket";
        case KeyCode::Backslash:     return "Backslash";
        case KeyCode::Semicolon:     return "Semicolon";
        case KeyCode::Apostrophe:    return "Apostrophe";
        case KeyCode::Comma:         return "Comma";
        case KeyCode::Period:        return "Period";
        case KeyCode::Slash:         return "Slash";
        case KeyCode::IntlBackslash: return "IntlBackslash";

        case KeyCode::Left:     return "Left";
        case KeyCode::Right:    return "Right";
        case KeyCode::Up:       return "Up";
        case KeyCode::Down:     return "Down";
        case KeyCode::Home:     return "Home";
        case KeyCode::End:      return "End";
        case KeyCode::PageUp:   return "PageUp";
        case KeyCode::PageDown: return "PageDown";

        case KeyCode::Space:     return "Space";
        case KeyCode::Enter:     return "Enter";
        case KeyCode::Tab:       return "Tab";
        case KeyCode::Backspace: return "Backspace";
        case KeyCode::Delete:    return "Delete";
        case KeyCode::Insert:    return "Insert";
        case KeyCode::Escape:    return "Escape";

        case KeyCode::LeftShift:    return "LeftShift";
        case KeyCode::RightShift:   return "RightShift";
        case KeyCode::LeftControl:  return "LeftControl";
        case KeyCode::RightControl: return "RightControl";
        case KeyCode::LeftAlt:      return "LeftAlt";
        case KeyCode::RightAlt:     return "RightAlt";
        case KeyCode::LeftSuper:    return "LeftSuper";
        case KeyCode::RightSuper:   return "RightSuper";
        case KeyCode::Menu:         return "Menu";

        case KeyCode::CapsLock:   return "CapsLock";
        case KeyCode::NumLock:    return "NumLock";
        case KeyCode::ScrollLock: return "ScrollLock";

        case KeyCode::PrintScreen: return "PrintScreen";
        case KeyCode::Pause:       return "Pause";

        case KeyCode::F1:  return "F1";
        case KeyCode::F2:  return "F2";
        case KeyCode::F3:  return "F3";
        case KeyCode::F4:  return "F4";
        case KeyCode::F5:  return "F5";
        case KeyCode::F6:  return "F6";
        case KeyCode::F7:  return "F7";
        case KeyCode::F8:  return "F8";
        case KeyCode::F9:  return "F9";
        case KeyCode::F10: return "F10";
        case KeyCode::F11: return "F11";
        case KeyCode::F12: return "F12";
        case KeyCode::F13: return "F13";
        case KeyCode::F14: return "F14";
        case KeyCode::F15: return "F15";
        case KeyCode::F16: return "F16";
        case KeyCode::F17: return "F17";
        case KeyCode::F18: return "F18";
        case KeyCode::F19: return "F19";
        case KeyCode::F20: return "F20";
        case KeyCode::F21: return "F21";
        case KeyCode::F22: return "F22";
        case KeyCode::F23: return "F23";
        case KeyCode::F24: return "F24";

        case KeyCode::Numpad0:        return "Numpad0";
        case KeyCode::Numpad1:        return "Numpad1";
        case KeyCode::Numpad2:        return "Numpad2";
        case KeyCode::Numpad3:        return "Numpad3";
        case KeyCode::Numpad4:        return "Numpad4";
        case KeyCode::Numpad5:        return "Numpad5";
        case KeyCode::Numpad6:        return "Numpad6";
        case KeyCode::Numpad7:        return "Numpad7";
        case KeyCode::Numpad8:        return "Numpad8";
        case KeyCode::Numpad9:        return "Numpad9";
        case KeyCode::NumpadAdd:      return "NumpadAdd";
        case KeyCode::NumpadSubtract: return "NumpadSubtract";
        case KeyCode::NumpadMultiply: return "NumpadMultiply";
        case KeyCode::NumpadDivide:   return "NumpadDivide";
        case KeyCode::NumpadDecimal:  return "NumpadDecimal";
        case KeyCode::NumpadEnter:    return "NumpadEnter";

        case KeyCode::Unknown:
        case KeyCode::Count:
            break;
    }
    // clang-format on

    return "Unknown";
}

} // namespace mousse
