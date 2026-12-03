/// @copyright Copyright (c) 2026 Mousse. All Rights Reserved.
/// @file wayland_keyboard.hpp
/// @brief Keyboard input from a Wayland seat.
/// @author Matthias Stefan
/// @version 0.1
/// @date 2026-12-03

#pragma once

#include "mousse/core/platform_detect.hpp"
#if defined(MOUSSE_PLATFORM_LINUX)

#include <cstdint>
#include <expected>
#include <memory>
#include <wayland-client-protocol.h>

#include "mousse/core/error.hpp"
#include "mousse/platform/input/platform_keyboard.hpp"


namespace mousse
{

/// @brief Keyboard state fed by the @c wl_keyboard of a seat.
class WaylandKeyboard : public PlatformKeyboard
{
public:
    /// @brief Creates a keyboard without a seat.
    /// @return The keyboard, otherwise an @ref Error.
    [[nodiscard]] static std::expected<std::unique_ptr<WaylandKeyboard>, Error> create();

    WaylandKeyboard(const WaylandKeyboard&) = delete;
    WaylandKeyboard& operator=(const WaylandKeyboard&) = delete;

    ~WaylandKeyboard() override;

    /// @brief Gets the @c wl_keyboard of a seat and listens to it.
    /// @param seat_ is the @c wl_seat that provides the keyboard.
    /// @return Nothing, otherwise an @ref Error.
    [[nodiscard]] std::expected<void, Error> acquire(wl_seat* seat_);

    /// @brief Releases the @c wl_keyboard of the seat.
    void release();

private:
    WaylandKeyboard() = default;

    /// @brief Receives the keymap file descriptor.
    static void on_keymap(
        void* user_data_,
        wl_keyboard* keyboard_,
        std::uint32_t format_,
        std::int32_t fd_,
        std::uint32_t size_);

    /// @brief Receives the keyboard focus.
    static void on_enter(
        void* user_data_,
        wl_keyboard* keyboard_,
        std::uint32_t serial_,
        wl_surface* surface_,
        wl_array* keys_);

    /// @brief Receives the loss of the keyboard focus.
    static void
    on_leave(void* user_data_, wl_keyboard* keyboard_, std::uint32_t serial_, wl_surface* surface_);

    /// @brief Receives a key state change.
    static void on_key(
        void* user_data_,
        wl_keyboard* keyboard_,
        std::uint32_t serial_,
        std::uint32_t time_,
        std::uint32_t key_,
        std::uint32_t state_);

    /// @brief Receives the modifier state.
    static void on_modifiers(
        void* user_data_,
        wl_keyboard* keyboard_,
        std::uint32_t serial_,
        std::uint32_t depressed_,
        std::uint32_t latched_,
        std::uint32_t locked_,
        std::uint32_t group_);

    /// @brief Receives the key repeat rate and delay.
    static void on_repeat_info(
        void* user_data_, wl_keyboard* keyboard_, std::int32_t rate_, std::int32_t delay_);

    /// @brief Translates an evdev key code to a @ref KeyCode.
    /// @param evdev_code_ is the key code from @c wl_keyboard.key, without the xkb offset of 8.
    /// @return The matching @ref KeyCode, otherwise @c KeyCode::Unknown.
    static KeyCode wayland_translate_keycode(u32 evdev_code_);

private:
    /// @brief Keyboard of the seat, @c nullptr without one.
    wl_keyboard* m_wl_keyboard = nullptr;

    /// @brief Listener for keyboard events.
    wl_keyboard_listener m_listener{};
};

} // namespace mousse

#endif // defined(MOUSSE_PLATFORM_LINUX)
