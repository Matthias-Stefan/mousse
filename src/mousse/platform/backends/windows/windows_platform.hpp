/// @copyright Copyright (c) 2026 Mousse. All Rights Reserved.
/// @file windows_platform.hpp
/// @brief Windows implementation of the platform layer.
/// @author Matthias Stefan
/// @version 0.1
/// @date 2026-11-30

#pragma once

#include "mousse/core/platform_detect.hpp"
#if defined(MOUSSE_PLATFORM_WINDOWS)

#include <windows.h>

#include "mousse/platform/platform.hpp"


namespace mousse
{

/// @brief Platform layer backed by the Win32 API.
class WindowsPlatform final : public Platform
{
public:
    /// @brief Creates the Windows platform layer.
    /// @param create_info_ is the @ref PlatformCreateInfo for the platform layer.
    /// @return The platform on success, otherwise an @ref Error.
    [[nodiscard]] static std::expected<std::unique_ptr<Platform>, Error>
    create(PlatformCreateInfo create_info_);

    ~WindowsPlatform() override;

    [[nodiscard]] std::expected<void, Error> pump_messages() override;

protected:
    [[nodiscard]] std::expected<std::unique_ptr<Window>, Error>
    make_window(const WindowCreateInfo& create_info_) override;

private:
    /// @brief Initializes the platform state from the create info.
    explicit WindowsPlatform(PlatformCreateInfo create_info_);

    /// @brief Registers the Win32 window class shared by all windows.
    [[nodiscard]] std::expected<void, Error> register_window_class();

private:
    /// @brief Module handle of the executable, owner of the window class.
    HINSTANCE m_instance = nullptr;

    /// @brief @c true after the window class was registered, so the destructor unregisters it.
    bool m_window_class_registered = false;
};

} // namespace mousse

#endif // defined(MOUSSE_PLATFORM_WINDOWS)
