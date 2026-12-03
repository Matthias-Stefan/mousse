/// @copyright Copyright (c) 2026 Mousse. All Rights Reserved.
/// @file engine.hpp
/// @brief Engine that owns all systems and drives the main loop.
/// @author Matthias Stefan
/// @version 0.1
/// @date 2026-11-25

#pragma once

#include <expected>
#include <memory>
#include <type_traits>

#include "mousse/core/error.hpp"
#include "mousse/engine/engine_create_info.hpp"
#include "mousse/input/input_system.hpp"
#include "mousse/memory/memory_system.hpp"
#include "mousse/platform/platform.hpp"


namespace mousse
{

/// @brief Owns the engine systems and runs the main loop.
class Engine
{
public:
    /// @brief Creates the engine and its systems.
    /// @param create_info_ is the @ref EngineCreateInfo for the engine.
    /// @return The engine on success, otherwise an @ref Error.
    [[nodiscard]] static std::expected<Engine, Error> create(EngineCreateInfo create_info_);

    Engine(Engine&&) noexcept = default;
    Engine& operator=(Engine&&) noexcept = default;

    /// @brief Opens the main window and runs the main loop until it closes.
    /// @return Nothing on success, otherwise an @ref Error.
    [[nodiscard]] std::expected<void, Error> run();

    /// @brief Returns whether the main loop is running.
    /// @return @c true while the main loop runs, otherwise @c false.
    [[nodiscard]] bool is_running() const
    {
        return m_is_running;
    }

    /// @brief
    /// @return
    [[nodiscard]] InputSystem& get_input_system()
    {
        return m_input_system;
    }

private:
    /// @brief Initializes the engine state from the create info and the platform.
    explicit Engine(EngineCreateInfo create_info_, std::unique_ptr<Platform> platform_);

    /// @brief Ends the main loop if the closed window is the main window.
    std::expected<void, Error> on_window_closed(WindowHandle window_handle_);

private:
    /// @brief Create info the engine was created with.
    EngineCreateInfo m_create_info;

    /// @brief Platform layer, owns all windows.
    [[maybe_unused]] std::unique_ptr<Platform> m_platform;

    /// @brief
    [[maybe_unused]] InputSystem m_input_system{};

    /// @brief Window whose close ends the main loop, invalid until @ref run creates it.
    [[maybe_unused]] WindowHandle m_main_window;

    /// @brief @c true while the main loop runs.
    bool m_is_running = false;
};

static_assert(std::is_nothrow_move_constructible_v<Engine>);
static_assert(std::is_nothrow_move_assignable_v<Engine>);
static_assert(!std::is_copy_constructible_v<Engine>);
static_assert(!std::is_copy_assignable_v<Engine>);

} // namespace mousse
