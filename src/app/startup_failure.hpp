#pragma once

#include <array>
#include <cstdint>
#include <string_view>

namespace app
{
enum class startup_failure : std::uint8_t
{
    game_connection,
    input_unavailable,
    modules_not_found,
    addresses_failed,
    schema_failed,
    count
};

struct failure_text
{
    std::wstring_view what, action;
};

[[nodiscard]] constexpr failure_text describe(startup_failure failure) noexcept
{
    switch (failure)
    {
        case startup_failure::game_connection:
            return {L"CS2尚未运行。", L"请先启动CS2，再打开FPSTool。"};
        case startup_failure::input_unavailable:
            return {L"输入设备初始化失败。",
                    L"请关闭占用键盘或鼠标的工具，然后重新启动FPSTool。"};
        case startup_failure::modules_not_found:
            return {L"CS2仍在加载。", L"请等到CS2进入主菜单后再启动FPSTool。"};
        case startup_failure::addresses_failed:
            return {L"当前版本的FPSTool不支持此版本的CS2。",
                    L"请检查是否有新版FPSTool。"};
        case startup_failure::schema_failed:
            return {L"当前版本的FPSTool无法读取此版本的CS2游戏数据。",
                    L"请检查是否有新版FPSTool。"};
        case startup_failure::count:
            break;
    }
    return {};
}
}
