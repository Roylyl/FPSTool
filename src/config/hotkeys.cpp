#include <config/hotkeys.hpp>
#include <windows.h>

namespace config
{
bool exit_shortcut_down() noexcept
{
    const auto down = [](int key) { return (::GetAsyncKeyState(key) & 0x8000) != 0; };
    return down(VK_SHIFT) && down(VK_MENU) && down(exit_key);
}

bool is_lifecycle_key(std::uint16_t key)
{
    return key == VK_ESCAPE;
}
}
