/// @copyright Copyright (c) 2026 Mousse. All Rights Reserved.
/// @file windows_platform.cpp
/// @brief
/// @author Matthias Stefan
/// @version 0.1
/// @date 2026-11-30

#include "mousse/platform/windows/windows_platform.hpp"

#include <memory>
#include <winuser.h>

#include "mousse/log/log.hpp"
#include "mousse/memory/memory_tag.hpp"
#include "mousse/memory/memory_tag_scope.hpp"
#include "mousse/platform/platform.hpp"
#include "mousse/platform/platform_create_info.hpp"
#include "mousse/platform/platform_window.hpp"
#include "mousse/platform/windows/windows_window.hpp"


/// @brief Name of the registered Win32 window class.
constexpr const wchar_t* WINDOW_CLASS_NAME = L"MousseWindowClass";

/// @brief Handles messages sent to a Mousse window.
/// @param window_handle_ is the receiving window.
/// @param message_ is the message, e.g. @c WM_CLOSE.
/// @param wparam_ is the first message parameter.
/// @param lparam_ is the second message parameter.
/// @return @c 0 if handled here, otherwise the result of @c DefWindowProcW.
LRESULT CALLBACK
win32_window_procedure(HWND window_handle_, UINT message_, WPARAM wparam_, LPARAM lparam_);

/// @brief Updates the key state from a Win32 key message.
/// @param keyboard_ is the @ref PlatformKeyboard to update.
/// @param message_ is one of @c WM_KEYDOWN, @c WM_KEYUP, @c WM_SYSKEYDOWN, @c WM_SYSKEYUP.
/// @param lparam_ is the message's @c lParam.
void win32_process_keyboard(PlatformKeyboard& keyboard_, UINT message_, LPARAM lparam_);

/// @brief Translates a scancode into a @ref KeyCode.
/// @param scancode_ is the hardware scancode.
/// @param is_extended_ is @c true for extended keys.
/// @return The @ref KeyCode, or @c KeyCode::Unknown if unmapped.
[[nodiscard]] KeyCode win32_translate_scancode(u32 scancode_, bool is_extended_);


std::expected<std::unique_ptr<Platform>, Error> Platform::create(PlatformCreateInfo create_info_)
{
    return WindowsPlatform::create(std::move(create_info_));
}

std::expected<void, Error> WindowsPlatform::milk_messages()
{
    MSG message{};
    while (PeekMessageW(&message, nullptr, 0, 0, PM_REMOVE))
    {
        if (message.message == WM_QUIT)
        {
            m_shutdown_request = true;
        }

        switch (message.message)
        {
            case WM_KEYDOWN:
            case WM_KEYUP:
            case WM_SYSKEYDOWN:
            case WM_SYSKEYUP:
                win32_process_keyboard(m_keyboard, message.message, message.lParam);
                break;
            default:
                break;
        }

        TranslateMessage(&message);
        DispatchMessageW(&message);
    }

    return {};
}

std::expected<std::unique_ptr<Platform>, Error>
WindowsPlatform::create(PlatformCreateInfo create_info_)
{
    MemoryTagScope memory_scope(MemoryTag::Platform);

    auto platform = std::unique_ptr<WindowsPlatform>(new (std::nothrow)
                                                         WindowsPlatform(std::move(create_info_)));
    if (!platform)
    {
        Log::fatal("failed to allocate memory for the platform layer");
        return std::unexpected(Error::OutOfMemory);
    }

    if (auto result = platform->register_window_class(); !result)
    {
        return std::unexpected(std::move(result).error());
    }

    return platform;
}

WindowsPlatform::~WindowsPlatform()
{
    if (m_window_class_registered)
    {
        UnregisterClassW(WINDOW_CLASS_NAME, m_instance);
    }
}

std::expected<std::unique_ptr<Window>, Error>
WindowsPlatform::make_window(const WindowCreateInfo& create_info_)
{
    return WindowsWindow::create(create_info_, m_instance, WINDOW_CLASS_NAME);
}

WindowsPlatform::WindowsPlatform(PlatformCreateInfo create_info_)
    : Platform(std::move(create_info_))
{
}

std::expected<void, Error> WindowsPlatform::register_window_class()
{
    WNDCLASSEXW window_class{};
    window_class.cbSize = sizeof(WNDCLASSEXW);
    window_class.style = CS_HREDRAW | CS_VREDRAW | CS_OWNDC;
    window_class.lpfnWndProc = win32_window_procedure;
    window_class.hInstance = m_instance;
    window_class.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    window_class.lpszClassName = WINDOW_CLASS_NAME;

    if (RegisterClassExW(&window_class) == 0)
    {
        Log::fatal("failed to register the window class");
        return std::unexpected(Error::CreationFailed);
    }

    return {};
}

LRESULT CALLBACK
win32_window_procedure(HWND window_handle_, UINT message_, WPARAM wparam_, LPARAM lparam_)
{
    switch (message_)
    {
        case WM_CLOSE:
            DestroyWindow(window_handle_);
            return 0;
        case WM_DESTROY:
            PostQuitMessage(0);
            return 0;

        default:
            return DefWindowProcW(window_handle_, message_, wparam_, lparam_);
    }
}

void win32_process_keyboard(PlatformKeyboard& keyboard_, UINT message_, LPARAM lparam_)
{
    const u32 flags = static_cast<u32>(lparam_);

    const u32 scancode = (flags >> 16) & 0xFF;
    const bool is_extended = (flags & (1u << 24)) != 0;
    const bool was_down = (flags & (1u << 30)) != 0;
    const bool is_down = (message_ == WM_KEYDOWN) || (message_ == WM_SYSKEYDOWN);

    if (is_down && was_down)
    {
        return;
    }

    const KeyCode key_code = win32_translate_scancode(scancode, is_extended);
    if (key_code == KeyCode::Unknown)
    {
        return;
    }

    keyboard_.set_key(key_code, is_down);
}

KeyCode win32_translate_scancode(u32 scancode_, bool is_extended_)
{
    const u32 index = scancode_ | (is_extended_ ? 0x100u : 0u);

    // clang-format off
    switch (index)
    {
        case 0x001: return KeyCode::Escape;
        case 0x002: return KeyCode::Num1;
        case 0x003: return KeyCode::Num2;
        case 0x004: return KeyCode::Num3;
        case 0x005: return KeyCode::Num4;
        case 0x006: return KeyCode::Num5;
        case 0x007: return KeyCode::Num6;
        case 0x008: return KeyCode::Num7;
        case 0x009: return KeyCode::Num8;
        case 0x00A: return KeyCode::Num9;
        case 0x00B: return KeyCode::Num0;
        case 0x00C: return KeyCode::Minus;
        case 0x00D: return KeyCode::Equals;
        case 0x00E: return KeyCode::Backspace;
        case 0x00F: return KeyCode::Tab;

        case 0x010: return KeyCode::Q;
        case 0x011: return KeyCode::W;
        case 0x012: return KeyCode::E;
        case 0x013: return KeyCode::R;
        case 0x014: return KeyCode::T;
        case 0x015: return KeyCode::Y;
        case 0x016: return KeyCode::U;
        case 0x017: return KeyCode::I;
        case 0x018: return KeyCode::O;
        case 0x019: return KeyCode::P;
        case 0x01A: return KeyCode::LeftBracket;
        case 0x01B: return KeyCode::RightBracket;
        case 0x01C: return KeyCode::Enter;
        case 0x01D: return KeyCode::LeftControl;

        case 0x01E: return KeyCode::A;
        case 0x01F: return KeyCode::S;
        case 0x020: return KeyCode::D;
        case 0x021: return KeyCode::F;
        case 0x022: return KeyCode::G;
        case 0x023: return KeyCode::H;
        case 0x024: return KeyCode::J;
        case 0x025: return KeyCode::K;
        case 0x026: return KeyCode::L;
        case 0x027: return KeyCode::Semicolon;
        case 0x028: return KeyCode::Apostrophe;
        case 0x029: return KeyCode::Grave;
        case 0x02A: return KeyCode::LeftShift;
        case 0x02B: return KeyCode::Backslash;

        case 0x02C: return KeyCode::Z;
        case 0x02D: return KeyCode::X;
        case 0x02E: return KeyCode::C;
        case 0x02F: return KeyCode::V;
        case 0x030: return KeyCode::B;
        case 0x031: return KeyCode::N;
        case 0x032: return KeyCode::M;
        case 0x033: return KeyCode::Comma;
        case 0x034: return KeyCode::Period;
        case 0x035: return KeyCode::Slash;
        case 0x036: return KeyCode::RightShift;
        case 0x037: return KeyCode::NumpadMultiply;
        case 0x038: return KeyCode::LeftAlt;
        case 0x039: return KeyCode::Space;
        case 0x03A: return KeyCode::CapsLock;

        case 0x03B: return KeyCode::F1;
        case 0x03C: return KeyCode::F2;
        case 0x03D: return KeyCode::F3;
        case 0x03E: return KeyCode::F4;
        case 0x03F: return KeyCode::F5;
        case 0x040: return KeyCode::F6;
        case 0x041: return KeyCode::F7;
        case 0x042: return KeyCode::F8;
        case 0x043: return KeyCode::F9;
        case 0x044: return KeyCode::F10;
        case 0x057: return KeyCode::F11;
        case 0x058: return KeyCode::F12;
        case 0x064: return KeyCode::F13;
        case 0x065: return KeyCode::F14;
        case 0x066: return KeyCode::F15;
        case 0x067: return KeyCode::F16;
        case 0x068: return KeyCode::F17;
        case 0x069: return KeyCode::F18;
        case 0x06A: return KeyCode::F19;
        case 0x06B: return KeyCode::F20;
        case 0x06C: return KeyCode::F21;
        case 0x06D: return KeyCode::F22;
        case 0x06E: return KeyCode::F23;
        case 0x076: return KeyCode::F24;

        case 0x045: return KeyCode::Pause;
        case 0x046: return KeyCode::ScrollLock;
        case 0x056: return KeyCode::IntlBackslash;

        case 0x047: return KeyCode::Numpad7;
        case 0x048: return KeyCode::Numpad8;
        case 0x049: return KeyCode::Numpad9;
        case 0x04A: return KeyCode::NumpadSubtract;
        case 0x04B: return KeyCode::Numpad4;
        case 0x04C: return KeyCode::Numpad5;
        case 0x04D: return KeyCode::Numpad6;
        case 0x04E: return KeyCode::NumpadAdd;
        case 0x04F: return KeyCode::Numpad1;
        case 0x050: return KeyCode::Numpad2;
        case 0x051: return KeyCode::Numpad3;
        case 0x052: return KeyCode::Numpad0;
        case 0x053: return KeyCode::NumpadDecimal;

        // Extended keys (0xE0 prefix)
        case 0x11C: return KeyCode::NumpadEnter;
        case 0x11D: return KeyCode::RightControl;
        case 0x135: return KeyCode::NumpadDivide;
        case 0x137: return KeyCode::PrintScreen;
        case 0x138: return KeyCode::RightAlt;
        case 0x145: return KeyCode::NumLock;
        case 0x147: return KeyCode::Home;
        case 0x148: return KeyCode::Up;
        case 0x149: return KeyCode::PageUp;
        case 0x14B: return KeyCode::Left;
        case 0x14D: return KeyCode::Right;
        case 0x14F: return KeyCode::End;
        case 0x150: return KeyCode::Down;
        case 0x151: return KeyCode::PageDown;
        case 0x152: return KeyCode::Insert;
        case 0x153: return KeyCode::Delete;
        case 0x15B: return KeyCode::LeftSuper;
        case 0x15C: return KeyCode::RightSuper;
        case 0x15D: return KeyCode::Menu;

        default: return KeyCode::Unknown;
    }
    // clang-format on
}
