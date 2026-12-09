#pragma once

#include <cstdint>
#include <windows.h>

namespace config
{
inline constexpr std::uint16_t exit_key = 'E';
inline constexpr const char* pause_shortcut = "Shift+Alt+W";
inline constexpr const char* exit_shortcut = "Shift+Alt+E";
[[nodiscard]] bool exit_shortcut_down() noexcept;
[[nodiscard]] bool is_lifecycle_key(std::uint16_t key);
}
