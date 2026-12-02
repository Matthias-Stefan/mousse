/// @copyright Copyright (c) 2026 Mousse. All Rights Reserved.
/// @file main.cpp
/// @brief
/// @author Matthias Stefan
/// @version 0.1
/// @date 2026-11-25

#include <expected>

#include "mousse/app/app.hpp"
#include "mousse/engine/engine.hpp"

int main()
{
    auto engine_result =
        Engine::create({.main_window = {.title = "Mousse Engine", .width = 960, .height = 540}});
    if (!engine_result)
    {
        return -1;
    }
    Engine engine = std::move(engine_result.value());

    auto app_result = App::create({.title = "Mousse Engine"});
    if (!app_result)
    {
        return -1;
    }
    App app = std::move(app_result.value());

    if (const auto engine_run_result = engine.run(); !engine_run_result)
    {
        return 1;
    }

    Log::success("Process exited with code 0.");
    return 0;
}
