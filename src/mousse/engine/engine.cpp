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
#include "mousse/memory/memory_tag_scope.hpp"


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
    MEMORY_TAG_SCOPE(MemoryTag::Engine);

    auto create_window_result = m_platform->create_window(m_create_info.main_window);
    if (!create_window_result)
    {
        return std::unexpected(std::move(create_window_result).error());
    }
    m_main_window = create_window_result.value();

    const CallbackId window_closed_callback_id = m_platform->register_window_closed_callback(
        std::bind_front(&Engine::on_window_closed, this));

    Log::info("start loop");
    m_is_running = true;
    while (m_is_running)
    {
        if (auto result = m_platform->milk_messages(); !result)
        {
            return std::unexpected(std::move(result).error());
        }

        // update subsystems
    }

    Log::info(
        std::format("platform bytes: {}", MemorySystem::get_allocated_bytes(MemoryTag::Platform)));

    m_platform->deregister_window_closed_callback(window_closed_callback_id);
    m_platform->destroy_window(create_window_result.value());
    return {};
}

Engine::Engine(EngineCreateInfo create_info_, std::unique_ptr<Platform> platform_)
    : m_create_info(std::move(create_info_))
    , m_platform(std::move(platform_))
{
}

std::expected<void, Error> Engine::on_window_closed(WindowHandle window_handle_)
{
    if (window_handle_ == m_main_window)
    {
        m_is_running = false;
    }
    return {};
}
