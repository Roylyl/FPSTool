#include <stdafx.hpp>
#include <render/presentation.hpp>
#include <game/state/services.hpp>
#include <ui/presentation.hpp>
#include <features/visuals/visuals.hpp>
#include <render/text/localization.hpp>
#include <ui/overlay/hud.hpp>
#include <ui/overlay/overlay.hpp>
#include <imgui.h>

namespace ui::hud
{
namespace
{
constexpr ImU32 k_panel_bg = IM_COL32(30, 30, 33, 220);
constexpr ImU32 k_panel_border = IM_COL32(255, 255, 255, 18);
constexpr ImU32 k_panel_text = IM_COL32(245, 245, 247, 255);
constexpr ImU32 k_panel_muted = IM_COL32(195, 195, 202, 255);

[[nodiscard]] float overlay_dpi_scale()
{
    return ui::bound_overlay().ui_dpi_scale();
}

class screen_ui_space final
{
  public:
    screen_ui_space()
    {
        m_display = ImGui::GetIO().DisplaySize;
        const auto& overlay = ui::bound_overlay();
        if (!overlay.ui_uses_fullscreen_canvas() || overlay.ui_reference_width() == 0 ||
            overlay.ui_reference_height() == 0)
        {
            return;
        }
        m_position_scale = {m_display.x / std::max(1.0f, static_cast<float>(overlay.ui_reference_width())),
                            m_display.y / std::max(1.0f, static_cast<float>(overlay.ui_reference_height()))};
    }

    [[nodiscard]] ImVec2 display() const noexcept { return m_display; }
    [[nodiscard]] ImVec2 position_scale() const noexcept { return m_position_scale; }

  private:
    ImVec2 m_display{};
    ImVec2 m_position_scale{1.0f, 1.0f};
};

struct hud_font
{
    ImFont* font{};
    float size{};
};

[[nodiscard]] hud_font resolve_font(const render::draw::font* wrap, const float scale)
{
    if (wrap && wrap->im_font)
        return {wrap->im_font, wrap->font_size * scale};
    return {ImGui::GetFont(), ImGui::GetFontSize() * scale};
}

void draw_panel(ImDrawList* draw, ImVec2 min, ImVec2 max, float scale, ImU32 background)
{
    const float radius = 12.0f * scale;
    const float shadow = 2.0f * scale;
    draw->AddRectFilled({min.x, min.y + shadow}, {max.x, max.y + shadow}, IM_COL32(0, 0, 0, 35), radius);
    draw->AddRectFilled(min, max, background, radius);
    draw->AddRect(min, max, k_panel_border, radius, ImDrawFlags_None, std::max(1.0f, scale));
}

[[nodiscard]] ImVec2 resolve_screen_layout(const config::general_profile::screen_layout& layout,
                                           const ImVec2 panel_size, const ImVec2 display, const float dpi_scale,
                                           const ImVec2 position_scale)
{
    const auto x_offset = std::max(0.0f, layout.offset_x) * dpi_scale * position_scale.x;
    const auto y_offset = std::max(0.0f, layout.offset_y) * dpi_scale * position_scale.y;
    float x = x_offset;
    float y = y_offset;
    using anchor = config::general_profile::screen_anchor;
    if (layout.anchor == anchor::top_right || layout.anchor == anchor::bottom_right)
    {
        x = display.x - panel_size.x - x_offset;
    }
    if (layout.anchor == anchor::bottom_left || layout.anchor == anchor::bottom_right)
    {
        y = display.y - panel_size.y - y_offset;
    }
    return {std::clamp(x, 0.0f, std::max(0.0f, display.x - panel_size.x)),
            std::clamp(y, 0.0f, std::max(0.0f, display.y - panel_size.y))};
}

void capture_screen_layout(config::general_profile::screen_layout& layout, const ImVec2 position,
                           const ImVec2 panel_size, const ImVec2 display, const float dpi_scale,
                           const ImVec2 position_scale)
{
    using anchor = config::general_profile::screen_anchor;
    const bool right = position.x + panel_size.x * 0.5f > display.x * 0.5f;
    const bool bottom = position.y + panel_size.y * 0.5f > display.y * 0.5f;
    layout.anchor =
        bottom ? (right ? anchor::bottom_right : anchor::bottom_left) : (right ? anchor::top_right : anchor::top_left);
    const auto safe_x = std::max(0.01f, dpi_scale * position_scale.x);
    const auto safe_y = std::max(0.01f, dpi_scale * position_scale.y);
    layout.offset_x = std::max(0.0f, right ? display.x - position.x - panel_size.x : position.x) / safe_x;
    layout.offset_y = std::max(0.0f, bottom ? display.y - position.y - panel_size.y : position.y) / safe_y;
    layout.version = 1;
}

void migrate_screen_layout(config::general_profile::screen_layout& layout, const ImVec2 panel_size,
                           const ImVec2 display, const float dpi_scale, const ImVec2 position_scale)
{
    if (layout.version >= 1)
        return;
    capture_screen_layout(layout, {layout.legacy_position_x, layout.legacy_position_y}, panel_size, display, dpi_scale,
                          position_scale);
}

} // namespace

void draw_spectator_list()
{
    auto& cfg = config::general_settings.m_spectator_list;
    if (!cfg.enabled)
    {
        return;
    }

    const auto specs = game::world().spectators();

    const auto dpi_scale = overlay_dpi_scale();
    cfg.layout.scale = std::clamp(cfg.layout.scale, 0.55f, 2.0f);
    const auto user_scale = cfg.layout.scale;
    const auto metric_scale = dpi_scale * user_scale;
    const auto title_style = resolve_font(render::fonts().menu_semibold_13, user_scale);
    auto* title_font = title_style.font;
    const auto title_size = title_style.size;
    const auto text_style = resolve_font(render::fonts().menu_regular_12, user_scale);
    auto* text_font = text_style.font;
    const auto text_size = text_style.size;

    const auto measure = [](ImFont* font, float size, const char* text) {
        return font->CalcTextSizeA(size, FLT_MAX, 0.0f, text).x;
    };

    const char* title = render::localization::tr("Spectators");
    char count[24];
    std::snprintf(count, sizeof(count), "%zu", specs->size());
    const float count_width = measure(text_font, text_size, count);

    const float pad_x = 14.0f * metric_scale;
    const float pad_y = 10.0f * metric_scale;
    const float row_gap = 5.0f * metric_scale;
    const float title_gap = 8.0f * metric_scale;
    const float row_height = text_size;
    float inner_w = measure(title_font, title_size, title) + 20.0f * metric_scale + count_width;
    for (const auto& s : *specs)
    {
        const float w = measure(text_font, text_size, s.name.c_str());
        inner_w = std::max(inner_w, w);
    }
    inner_w = std::max(inner_w, 120.0f * metric_scale);

    const int row_count = static_cast<int>(specs->size());
    const float panel_w = inner_w + pad_x * 2.0f;
    const float panel_h = pad_y * 2.0f + title_size +
                          (row_count > 0 ? title_gap + row_count * row_height + (row_count - 1) * row_gap : 0.0f);

    const screen_ui_space ui_space{};
    const auto display = ui_space.display();
    const auto position_scale = ui_space.position_scale();
    const ImVec2 panel_size{panel_w, panel_h};
    migrate_screen_layout(cfg.layout, panel_size, display, dpi_scale, position_scale);
    const auto position = resolve_screen_layout(cfg.layout, panel_size, display, dpi_scale, position_scale);

    const ImVec2 draw_min = position;
    const ImVec2 draw_max{position.x + panel_w, position.y + panel_h};

    auto* draw = ImGui::GetForegroundDrawList();
    draw_panel(draw, draw_min, draw_max, metric_scale, k_panel_bg);

    draw->PushClipRect(draw_min, draw_max, true);
    float y = draw_min.y + pad_y;
    draw->AddText(title_font, title_size, {draw_min.x + pad_x, y}, k_panel_text, title);
    draw->AddText(text_font, text_size, {draw_max.x - pad_x - count_width, y}, k_panel_muted, count);
    if (!specs->empty())
    {
        const float divider_y = y + title_size + title_gap * 0.5f;
        draw->AddLine({draw_min.x + pad_x, divider_y}, {draw_max.x - pad_x, divider_y}, k_panel_border);
    }
    y += title_size + title_gap;
    for (const auto& s : *specs)
    {
        const auto name_x = draw_min.x + pad_x;
        const auto text_y = y + (row_height - text_size) * 0.5f;
        draw->AddText(text_font, text_size, {name_x, text_y}, k_panel_text, s.name.c_str());
        y += row_height + row_gap;
    }
    draw->PopClipRect();
}

void draw_bomb_info()
{
    auto& cfg = config::visual_settings.m_bomb;
    auto& layout = config::general_settings.m_bomb_info.layout;
    if (!cfg.enabled || !cfg.show_info_panel)
        return;

    const auto state = features::visuals::bomb().info_snapshot();
    if (!state.planted)
        return;

    const auto dpi_scale = overlay_dpi_scale();
    layout.scale = std::clamp(layout.scale, 0.55f, 2.0f);
    const auto user_scale = layout.scale;
    const auto metric_scale = dpi_scale * user_scale;
    const auto& fonts = render::fonts();
    const auto label = resolve_font(fonts.menu_regular_12, user_scale);
    const auto value_style = resolve_font(fonts.menu_semibold_13, user_scale);
    auto* icon_font = resolve_font(fonts.weapons_15, 1.0f).font;
    const auto icon_size = 18.0f * user_scale;
    const ImVec2 panel_size{238.0f * metric_scale, 86.0f * metric_scale};

    const screen_ui_space ui_space{};
    const auto display = ui_space.display();
    const auto position_scale = ui_space.position_scale();
    migrate_screen_layout(layout, panel_size, display, dpi_scale, position_scale);
    const auto position = resolve_screen_layout(layout, panel_size, display, dpi_scale, position_scale);

    const ImVec2 draw_min = position;
    const ImVec2 draw_max{position.x + panel_size.x, position.y + panel_size.y};
    auto* draw = ImGui::GetForegroundDrawList();
    const auto background =
        IM_COL32(cfg.panel_background.r, cfg.panel_background.g, cfg.panel_background.b, cfg.panel_background.a);
    draw_panel(draw, draw_min, draw_max, metric_scale, background);

    const auto bomb_color = cfg.bomb_color_t;
    const auto bomb_u32 = IM_COL32(bomb_color.r, bomb_color.g, bomb_color.b, bomb_color.a);
    const auto danger_amount = std::clamp(1.0f - state.time_remaining / 10.0f, 0.0f, 1.0f);
    const auto mix = [danger_amount](std::uint8_t from, std::uint8_t to) {
        return static_cast<int>(from + (to - from) * danger_amount);
    };
    const auto timer_color = IM_COL32(mix(cfg.timer_text_color.r, 238), mix(cfg.timer_text_color.g, 68),
                                      mix(cfg.timer_text_color.b, 68), cfg.timer_text_color.a);

    draw->PushClipRect(draw_min, draw_max, true);
    const auto center = ImVec2{draw_min.x + 43.0f * metric_scale, draw_min.y + panel_size.y * 0.5f};
    const auto bomb_fraction = std::clamp(state.time_remaining / std::max(1.0f, state.timer_length), 0.0f, 1.0f);
    const auto defuse_fraction =
        state.being_defused ? std::clamp(state.defuse_remaining / std::max(0.1f, state.defuse_length), 0.0f, 1.0f)
                            : 0.0f;
    const auto defuse_color = state.defuse_success ? IM_COL32(cfg.bomb_color_ct.r, cfg.bomb_color_ct.g,
                                                              cfg.bomb_color_ct.b, cfg.bomb_color_ct.a)
                                                   : IM_COL32(255, 92, 62, 255);
    const auto bomb_radius = 21.0f * metric_scale;
    const auto ring_width = std::max(1.6f, 2.2f * metric_scale);
    constexpr auto start = -std::numbers::pi_v<float> * 0.5f;
    draw->AddCircle(center, bomb_radius, IM_COL32(0, 0, 0, 145), 48, ring_width);
    if (bomb_fraction > 0.002f)
    {
        draw->PathArcTo(center, bomb_radius, start, start + 2.0f * std::numbers::pi_v<float> * bomb_fraction, 48);
        draw->PathStroke(timer_color, 0, ring_width);
    }
    if (state.being_defused && defuse_fraction > 0.002f)
    {
        draw->PathArcTo(center, bomb_radius, start, start + 2.0f * std::numbers::pi_v<float> * defuse_fraction, 48);
        draw->PathStroke(defuse_color, 0, ring_width * 1.35f);
    }

    const auto* icon = state.being_defused ? "r" : "o";
    const auto icon_color = state.being_defused ? defuse_color : bomb_u32;
    const auto icon_extent = icon_font->CalcTextSizeA(icon_size, FLT_MAX, 0.0f, icon);
    draw->AddText(icon_font, icon_size, {center.x - icon_extent.x * 0.5f, center.y - icon_extent.y * 0.5f}, icon_color,
                  icon);

    const auto divider_x = draw_min.x + 79.0f * metric_scale;
    draw->AddLine({divider_x, draw_min.y + 12.0f * metric_scale}, {divider_x, draw_max.y - 12.0f * metric_scale},
                  k_panel_border, std::max(1.0f, metric_scale));
    const auto text_x = divider_x + 14.0f * metric_scale;
    const auto line_height = 22.0f * metric_scale;
    const auto first_y = draw_min.y + 9.0f * metric_scale;
    const auto draw_row = [&](float y, const char* label_key, const std::string& value, ImU32 value_color) {
        const char* label_text = render::localization::tr(label_key);
        draw->AddText(label.font, label.size, {text_x, y}, k_panel_muted, label_text);
        const float width = value_style.font->CalcTextSizeA(value_style.size, FLT_MAX, 0.0f, value.c_str()).x;
        const float right = draw_max.x - 14.0f * metric_scale;
        draw->AddText(value_style.font, value_style.size, {right - width, y}, value_color, value.c_str());
    };

    const auto site_value = std::string(state.bomb_site == 1 ? "B" : "A");
    auto hp_value = std::string("--");
    auto hp_color = k_panel_muted;
    if (state.predicted_damage >= 0 && state.local_health > 0)
    {
        if (state.predicted_damage >= state.local_health)
        {
            hp_value = render::localization::tr("LETHAL");
            hp_color = IM_COL32(238, 68, 68, 255);
        }
        else
        {
            hp_value = std::to_string(std::max(0, state.local_health - state.predicted_damage));
            hp_color = IM_COL32(110, 225, 135, 255);
        }
    }
    const auto time_value = std::format("{:.1f}{}", state.time_remaining, render::localization::tr("sec"));
    draw_row(first_y, "Site:", site_value, bomb_u32);
    draw_row(first_y + line_height, "HP:", hp_value, hp_color);
    draw_row(first_y + line_height * 2.0f, "Time:", time_value, timer_color);
    draw->PopClipRect();
}

} // namespace ui::hud
