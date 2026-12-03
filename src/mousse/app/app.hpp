/// @copyright Copyright (c) 2026 Mousse. All Rights Reserved.
/// @file app.hpp
/// @brief
/// @author Matthias Stefan
/// @version 0.1
/// @date 2026-11-25

#pragma once

#include <expected>
#include <type_traits>

#include "mousse/app/app_create_info.hpp"
#include "mousse/core/error.hpp"

namespace mousse
{

class App
{
public:
    [[nodiscard]] static std::expected<App, Error> create(AppCreateInfo create_info_);

    App(App&&) noexcept = default;
    App& operator=(App&&) noexcept = default;

private:
    explicit App(AppCreateInfo create_info_);

private:
    AppCreateInfo m_create_info;
};

static_assert(std::is_nothrow_move_constructible_v<App>);
static_assert(std::is_nothrow_move_assignable_v<App>);
static_assert(!std::is_copy_constructible_v<App>);
static_assert(!std::is_copy_assignable_v<App>);

} // namespace mousse
