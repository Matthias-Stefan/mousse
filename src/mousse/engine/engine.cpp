/// @copyright Copyright (c) 2026 Mousse. All Rights Reserved.
/// @file engine.cpp
/// @brief
/// @author Matthias Stefan
/// @version 0.1
/// @date 2026-11-25

#include "mousse/engine/engine.hpp"

#include <format>

#include "mousse/core/defines.hpp"
#include "mousse/core/error.hpp"
#include "mousse/core/math/vector2d.hpp"
#include "mousse/input/input_system.hpp"
#include "mousse/input/input_types.hpp"
#include "mousse/log/log.hpp"
#include "mousse/memory/memory_tag.hpp"
#include "mousse/memory/memory_tag_scope.hpp"


namespace mousse
{

static void
on_test_action(const InputActionValue&)
{
    [[maybe_unused]] int x = 5;
    [[maybe_unused]] int y = x;
    Log::success("invoked!!!");
}

std::expected<Engine, Error>
Engine::create(EngineCreateInfo create_info_)
{
    TRY_EXPECTED(platform, Platform::create({}));
    Engine engine(std::move(create_info_), std::move(platform));

    // TEST CODE
    InputSystem& input_system = engine.get_input_system();
    TRY_EXPECTED(test_action_handle, input_system.add_input_action(InputActionType::Bool));
    TRY_EXPECTED(test_group_handle, input_system.add_input_mapping_group());
    TRY_EXPECTED(
        test_mapping_handle,
        input_system.add_input_mapping(test_group_handle, test_action_handle, KeyCode::K));
    TRY_EXPECTED(
        test_binding_handle,
        input_system.add_input_binding(
            test_action_handle, InputActionPhase::Started, on_test_action));
    // -------

    mousse::Vector2<f32> test_s32_1(0.0f, 0.0f);
    test_s32_1 += mousse::Vector2<f32>(1.0f, 1.0f);

    Log::success("created engine");
    return engine;
}

std::expected<void, Error>
Engine::run()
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
        CHECK_EXPECTED(m_platform->milk_messages());
        CHECK_EXPECTED(m_input_system.update(m_platform->get_keyboard()));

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

std::expected<void, Error>
Engine::on_window_closed(WindowHandle window_handle_)
{
    if (window_handle_ == m_main_window)
    {
        m_is_running = false;
    }
    return {};
}

} // namespace mousse
