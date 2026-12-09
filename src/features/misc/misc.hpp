#pragma once

#include <game/input/bindings.hpp>
#include <game/memory/memory_services.hpp>
#include <features/misc/input_lifecycle.hpp>
#include <atomic>
#include <chrono>
#include <cstdint>
#include <iosfwd>
#include <memory>
#include <string>
#include <string_view>
#include <unordered_map>
#include <foundation/math/vector.hpp>
#include <render/draw.hpp>
#include <vector>

namespace features::misc
{

class nade_helper_t
{
public:
    void on_render(render::draw::draw_list& draw_list);

private:
    struct lineup_view
    {
        const char* name{};
        const char* action{};
        foundation::vec3 position{};
        float pitch{};
        float yaw{};
        std::uint16_t actions{};
        std::uint16_t run_ticks{};
        std::uint8_t after_jump_ticks{};
        float throw_strength{};
        bool manual{};
        float distance{};
    };

    [[nodiscard]] bool collect(const foundation::vec3& player_pos, std::vector<lineup_view>& out) const;
    [[nodiscard]] static std::uint8_t resolve_kind(std::uintptr_t weapon_vdata);
    [[nodiscard]] static std::string throw_instruction(const lineup_view& lineup);

    void draw_text_plaque(render::draw::draw_list& draw_list, float center_x, float top_y, std::string_view title,
                          std::string_view subtitle, const render::draw::rgba& accent, float alpha) const;

    void draw_plaque(render::draw::draw_list& draw_list, const lineup_view& lineup,
                     const foundation::vec2& screen) const;
    void draw_stand_marker(render::draw::draw_list& draw_list, const lineup_view& lineup, bool standing) const;
    std::vector<lineup_view> m_render_scratch{};
};

class auto_accept_t
{
public:
    auto_accept_t();
    ~auto_accept_t();
    auto_accept_t(const auto_accept_t&) = delete;
    auto_accept_t& operator=(const auto_accept_t&) = delete;

    void tick();

private:
    enum class click_phase : std::uint8_t
    {
        idle,
        moved,
        pressed,
    };

public:
    struct scan_stats
    {
        std::uint32_t panels{}, ui_panels{}, buttons{}, accept_ids{}, accept_layout{};
        [[nodiscard]] bool operator==(const scan_stats&) const = default;
    };

    struct registry_scan
    {
        std::uint32_t cursor{};
        std::vector<std::uintptr_t> panels{};
        std::vector<std::uint32_t> generations{};
        std::unordered_map<std::uint32_t, std::chrono::steady_clock::time_point> young{};
        bool baseline_done{};
        std::uintptr_t best_panel{};
        std::uint32_t best_generation{};
        scan_stats stats{};
        scan_stats reported{};
    };

private:
    struct panorama;
    std::unique_ptr<panorama> m_panorama;
    std::uintptr_t m_signal_identity{};
    std::uintptr_t m_candidate_panel{};
    std::uintptr_t m_clicked_panel{};
    registry_scan m_scan{};
    std::chrono::steady_clock::time_point m_last_blocked_report{};
    click_phase m_click_phase{click_phase::idle};
    std::uintptr_t m_click_window{};
    std::uintptr_t m_click_panel{};
    std::int32_t m_saved_cursor_x{};
    std::int32_t m_saved_cursor_y{};
    std::int32_t m_click_x{};
    std::int32_t m_click_y{};
    bool m_saved_cursor_valid{};
    bool m_clicked_panel_hidden{};
};

class bhop_t
{
public:
    void tick();

private:
    [[nodiscard]] bool will_leave_ground(std::uintptr_t pawn, const foundation::vec3& origin,
                                         const foundation::vec3& velocity, bool require_current_support) const;

    int m_reported_jump_key{-1};
    std::uint16_t m_jump_key{};
    bool m_jump_down{false};
    std::uint16_t m_owned_jump_key{};
    bool m_gate_requested{};
    bool m_edge_was_on_ground{false};
    bool m_edge_armed{false};
    float m_last_bunny_simulation_time{-1.0f};
    std::uintptr_t m_bunny_pawn{};
    std::chrono::steady_clock::time_point m_last_bunny_tap{};
    std::chrono::steady_clock::time_point m_last_transition{};
};

inline nade_helper_t& nade_helper()
{
    static nade_helper_t value{};
    return value;
}
inline auto_accept_t& auto_accept()
{
    static auto_accept_t value{};
    return value;
}
inline bhop_t& bhop()
{
    static bhop_t value{};
    return value;
}

int auto_accept_report(std::ostream& out, const game::attach_status& attached);

}
