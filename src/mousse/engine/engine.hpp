/// @copyright Copyright (c) 2026 Mousse. All Rights Reserved.
/// @file engine.hpp
/// @brief
/// @author Matthias Stefan
/// @version 0.1
/// @date 2026-11-25

#pragma once

#include <expected>
#include <memory>
#include <type_traits>

#include "mousse/core/error.hpp"
#include "mousse/engine/engine_create_info.hpp"
#include "mousse/platform/linux/wayland/wayland_window.hpp"
#include "mousse/platform/platform.hpp"


class Engine
{
public:
    [[nodiscard]] static std::expected<Engine, Error>
        create(EngineCreateInfo create_info_);

    Engine(Engine&&) noexcept = default;
    Engine& operator=(Engine&&) noexcept = default;

    [[nodiscard]] std::expected<void, Error> run();
    [[nodiscard]] bool is_running() const { return m_is_running; }

private:
    explicit Engine(EngineCreateInfo create_info_, std::unique_ptr<Platform> platform_);

private:
    [[maybe_unused]] EngineCreateInfo m_create_info;
    [[maybe_unused]] std::unique_ptr<Platform> m_platform;
    [[maybe_unused]] std::unique_ptr<Window> m_main_window;
    bool m_is_running = false;
};

static_assert(std::is_nothrow_move_constructible_v<Engine>);
static_assert(std::is_nothrow_move_assignable_v<Engine>);
static_assert(!std::is_copy_constructible_v<Engine>);
static_assert(!std::is_copy_assignable_v<Engine>);
