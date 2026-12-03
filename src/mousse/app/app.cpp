/// @copyright Copyright (c) 2026 Mousse. All Rights Reserved.
/// @file app.cpp
/// @brief
/// @author Matthias Stefan
/// @version 0.1
/// @date 2026-11-25

#include "mousse/app/app.hpp"

#include "mousse/log/log.hpp"


namespace mousse
{

std::expected<App, Error>
App::create(AppCreateInfo create_info_)
{
    if (create_info_.title.empty())
    {
        Log::error("title must not be empty");
        return std::unexpected(Error::CreationFailed);
    }

    App app(std::move(create_info_));
    Log::success("created app");
    return app;
}

App::App(AppCreateInfo create_info_)
    : m_create_info(std::move(create_info_))
{
}

} // namespace mousse
