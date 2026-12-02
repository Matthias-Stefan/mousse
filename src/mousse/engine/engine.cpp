/// @copyright Copyright (c) 2026 Mousse. All Rights Reserved.
/// @file engine.cpp
/// @brief
/// @author Matthias Stefan
/// @version 0.1
/// @date 2026-11-25

#include "mousse/engine/engine.hpp"

#include <format>

#include "mousse/core/error.hpp"
#include "mousse/log/log.hpp"
#include "mousse/memory/memory_system.hpp"
#include "mousse/memory/memory_tag.hpp"
#include "mousse/platform/input/platform_keyboard.hpp"


std::expected<Engine, Error> Engine::create(EngineCreateInfo create_info_)
{
    auto platform_result = Platform::create({});
    if (!platform_result)
    {
        return std::unexpected(std::move(platform_result).error());
    }

    Engine engine(std::move(create_info_), std::move(platform_result.value()));

    Log::success("created engine");
    return engine;
}

std::expected<void, Error> Engine::run()
{
    auto create_window_result =
        m_platform->create_window({.title = "Mousse Engine", .width = 960, .height = 540});
    if (!create_window_result)
    {
        return std::unexpected(std::move(create_window_result).error());
    }
    m_main_window = create_window_result.value();

    Log::info("start loop");
    m_is_running = true;
    while (m_is_running)
    {
        m_platform->get_keyboard().update();

        if (auto result = m_platform->milk_messages(); !result)
        {
            return std::unexpected(std::move(result).error());
        }

        if (m_platform->has_shutdown_request())
        {
            m_is_running = false;
            break;
        }

        // update subsystems
    }

    Log::info(
        std::format("platform bytes: {}", MemorySystem::get_allocated_bytes(MemoryTag::Platform)));

    m_platform->destroy_window(create_window_result.value());
    return {};
}

Engine::Engine(EngineCreateInfo create_info_, std::unique_ptr<Platform> platform_)
    : m_create_info(std::move(create_info_))
    , m_platform(std::move(platform_))
{
}
