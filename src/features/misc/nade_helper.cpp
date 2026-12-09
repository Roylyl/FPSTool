#include <stdafx.hpp>
#include <foundation/identity.hpp>
#include <game/state/constants.hpp>
#include <platform/windows/input.hpp>
#include <render/presentation.hpp>
#include <config/settings.hpp>
#include <config/misc.hpp>
#include <game/state/pose.hpp>
#include <game/state/services.hpp>
#include <game/memory/bound_services.hpp>
#include <features/misc/misc.hpp>
#include <game/state/level.hpp>
#include <render/text/localization.hpp>
#include <resources/nades/nade_data.hpp>

#include <string>
#include <string_view>

namespace features::misc
{

namespace
{

namespace nd = resources::nades;

[[nodiscard]] std::string_view normalize_map(std::string_view raw)
{
    if (const auto slash = raw.find_last_of("/\\"); slash != std::string_view::npos)
    {
        raw.remove_prefix(slash + 1);
    }

    if (const auto dot = raw.find('.'); dot != std::string_view::npos)
    {
        raw = raw.substr(0, dot);
    }

    return raw;
}

[[nodiscard]] const nd::map_entries* find_map(std::string_view name)
{
    for (const auto& candidate : nd::k_maps)
    {
        if (name == candidate.map)
        {
            return &candidate;
        }
    }

    return nullptr;
}

[[nodiscard]] float angle_error(const foundation::vec3& view_angles, float pitch, float yaw)
{
    const auto dx = pitch - view_angles.x;
    const auto dy = foundation::wrap_yaw(yaw - view_angles.y);
    return std::sqrt(dx * dx + dy * dy);
}

[[nodiscard]] const char* button_name(const float strength)
{
    if (strength <= 0.25f)
        return render::localization::tr("RMB");
    if (strength < 0.75f)
        return render::localization::tr("LMB+RMB");
    return render::localization::tr("LMB");
}

[[nodiscard]] std::string translate_action(std::string_view action)
{
    if (action.empty())
    {
        return {};
    }

    const auto whole = render::localization::tr(action);
    if (whole != action)
    {
        return std::string{whole};
    }

    std::string out{};
    std::size_t start{0};
    while (start <= action.size())
    {
        const auto plus = action.find('+', start);
        const auto token = action.substr(start, plus == std::string_view::npos ? std::string_view::npos : plus - start);

        if (!out.empty())
        {
            out += '+';
        }
        out += render::localization::tr(token);

        if (plus == std::string_view::npos)
        {
            break;
        }
        start = plus + 1;
    }

    return out;
}

[[nodiscard]] foundation::vec3 local_origin(std::uintptr_t pawn)
{
    const auto node =
        game::bound_memory().process.load<std::uintptr_t>(pawn + SCHEMA("C_BaseEntity", "m_pGameSceneNode"_id));
    return node ? game::bound_memory().process.load<foundation::vec3>(node +
                                                                      SCHEMA("CGameSceneNode", "m_vecAbsOrigin"_id))
                : foundation::vec3{};
}

[[nodiscard]] bool game_has_input_focus()
{
    const auto foreground = ::GetForegroundWindow();
    const auto root = foreground ? ::GetAncestor(foreground, GA_ROOT) : nullptr;
    DWORD process_id{};
    if (root)
        ::GetWindowThreadProcessId(root, &process_id);
    return process_id != 0 && process_id == game::bound_memory().process.process_id();
}


}

std::uint8_t nade_helper_t::resolve_kind(std::uintptr_t weapon_vdata)
{
    constexpr auto unknown = static_cast<std::uint8_t>(0xff);
    if (!weapon_vdata)
    {
        return unknown;
    }

    const auto name_ptr =
        game::bound_memory().process.load<std::uintptr_t>(weapon_vdata + SCHEMA("CCSWeaponBaseVData", "m_szName"_id));
    if (!name_ptr)
    {
        return unknown;
    }

    char name[64]{};
    if (!game::bound_memory().process.copy(name_ptr, name, sizeof(name) - 1))
    {
        return unknown;
    }

    switch (foundation::identity::of(name))
    {
        case "weapon_smokegrenade"_id:
            return static_cast<std::uint8_t>(nd::kind::smoke);
        case "weapon_flashbang"_id:
            return static_cast<std::uint8_t>(nd::kind::flash);
        case "weapon_molotov"_id:
        case "weapon_incgrenade"_id:
            return static_cast<std::uint8_t>(nd::kind::molotov);
        case "weapon_hegrenade"_id:
            return static_cast<std::uint8_t>(nd::kind::he);
        case "weapon_decoy"_id:
            return static_cast<std::uint8_t>(nd::kind::decoy);
        default:
            return unknown;
    }
}

std::string nade_helper_t::throw_instruction(const lineup_view& lineup)
{
    std::string keys{};

    const auto append = [&keys](const char* name)
    {
        if (!keys.empty())
        {
            keys += '+';
        }

        keys += render::localization::tr(name);
    };

    if (lineup.actions & nd::action_crouch)
    {
        append("Crouch");
    }

    if (lineup.actions & nd::action_walk)
    {
        append("Walk");
    }

    if (lineup.actions & nd::action_run)
    {
        append("Forward");
    }

    if (lineup.actions & nd::action_jump)
    {
        append("Jump");
    }

    const std::string button{button_name(lineup.throw_strength)};

    if (keys.empty())
    {
        return std::vformat(render::localization::tr("Hold {}, release"), std::make_format_args(button));
    }

    return std::vformat(render::localization::tr("Hold {}, {}, release"), std::make_format_args(button, keys));
}

bool nade_helper_t::collect(const foundation::vec3& player_pos, std::vector<lineup_view>& out) const
{
    const auto runtime_settings = config::get_runtime_snapshot();
    out.clear();

    const auto kind = resolve_kind(game::local_player().weapon_vdata());
    if (kind == 0xff)
    {
        return false;
    }

    const auto map_name = game::level().name();
    const auto map = map_name ? find_map(normalize_map(*map_name)) : nullptr;
    if (!map)
    {
        return false;
    }

    const auto& cfg = runtime_settings->general.m_nade_helper;
    const auto max_distance_sqr = cfg.draw_distance * cfg.draw_distance;

    for (std::uint32_t i = 0; i < map->count; ++i)
    {
        const auto& entry = map->data[i];
        if (static_cast<std::uint8_t>(entry.type) != kind)
        {
            continue;
        }

        const foundation::vec3 position{entry.x, entry.y, entry.z};
        const auto distance_sqr = position.distance_sqr(player_pos);
        if (distance_sqr > max_distance_sqr)
        {
            continue;
        }

        out.push_back(lineup_view{
            .name = entry.name,
            .action = entry.action,
            .position = position,
            .pitch = entry.pitch,
            .yaw = entry.yaw,
            .actions = entry.actions,
            .run_ticks = entry.run_ticks,
            .after_jump_ticks = entry.after_jump_ticks,
            .throw_strength = entry.throw_strength,
            .manual = entry.manual,
            .distance = std::sqrt(distance_sqr),
        });
    }

    std::sort(out.begin(), out.end(),
              [](const lineup_view& a, const lineup_view& b) { return a.distance > b.distance; });

    return !out.empty();
}

void nade_helper_t::on_render(render::draw::draw_list& draw_list)
{
    const auto runtime_settings = config::get_runtime_snapshot();
    const auto& cfg = runtime_settings->general.m_nade_helper;
    if (!cfg.enabled || !game::local_player().alive())
    {
        return;
    }

    const auto pawn = game::local_player().pawn();
    if (!pawn)
    {
        return;
    }

    const auto player_pos = local_origin(pawn);
    if (!collect(player_pos, m_render_scratch))
    {
        return;
    }

    for (const auto& lineup : m_render_scratch)
    {
        if (lineup.distance <= cfg.stand_radius)
        {
            draw_stand_marker(draw_list, lineup, true);
            continue;
        }
        if (lineup.distance <= cfg.stand_distance)
        {
            draw_stand_marker(draw_list, lineup, false);
        }

        const auto screen = game::camera().project(lineup.position + foundation::vec3{0.0f, 0.0f, 16.0f});
        if (game::camera().projection_valid(screen))
        {
            draw_plaque(draw_list, lineup, screen);
        }
    }
}

void nade_helper_t::draw_text_plaque(render::draw::draw_list& draw_list, float center_x, float top_y,
                                     std::string_view title, std::string_view subtitle,
                                     const render::draw::rgba& accent, float alpha) const
{
    const auto runtime_settings = config::get_runtime_snapshot();
    const auto& cfg = runtime_settings->general.m_nade_helper;
    const auto& fonts = render::fonts();
    const auto* title_font = fonts.menu_semibold_13;
    const auto* sub_font = fonts.menu_regular_12;

    if (!title_font || alpha <= 0.01f)
    {
        return;
    }

    const auto scale_alpha = [alpha](const render::draw::rgba& color)
    {
        return render::draw::rgba{
            color.r, color.g, color.b,
            static_cast<std::uint8_t>(std::clamp(static_cast<float>(color.a) * alpha, 0.0f, 255.0f))};
    };

    const auto [title_w, title_h] = render::draw::measure_text(title, title_font);
    auto sub_w{0.0f};
    auto sub_h{0.0f};
    if (!subtitle.empty() && sub_font)
    {
        const auto measured = render::draw::measure_text(subtitle, sub_font);
        sub_w = measured.first;
        sub_h = measured.second;
    }

    constexpr auto pad_x{8.0f};
    constexpr auto pad_y{5.0f};
    constexpr auto gap{1.0f};

    const auto content_w = std::max(title_w, sub_w);
    const auto content_h = title_h + (sub_h > 0.0f ? gap + sub_h : 0.0f);
    const auto box_w = content_w + pad_x * 2.0f;
    const auto box_h = content_h + pad_y * 2.0f;
    const auto x = center_x - box_w * 0.5f;
    const auto y = top_y;

    if (auto* im = draw_list.m_im_draw_list)
    {
        im->AddRectFilled({x, y}, {x + box_w, y + box_h},
                          render::draw::draw_list::to_im_color(scale_alpha(cfg.plaque_background)), 4.0f);

        im->AddLine({x, y + 3.0f}, {x, y + box_h - 3.0f}, render::draw::draw_list::to_im_color(scale_alpha(accent)),
                    2.0f);
    }

    draw_list.add_text(x + pad_x, y + pad_y, title, title_font, scale_alpha(cfg.plaque_text));

    if (!subtitle.empty() && sub_font)
    {
        const render::draw::rgba dimmed{cfg.plaque_text.r, cfg.plaque_text.g, cfg.plaque_text.b,
                                        static_cast<std::uint8_t>(cfg.plaque_text.a * 0.62f)};
        draw_list.add_text(x + pad_x, y + pad_y + title_h + gap, subtitle, sub_font, scale_alpha(dimmed));
    }
}

void nade_helper_t::draw_plaque(render::draw::draw_list& draw_list, const lineup_view& lineup,
                                const foundation::vec2& screen) const
{
    const auto runtime_settings = config::get_runtime_snapshot();
    const auto& cfg = runtime_settings->general.m_nade_helper;

    std::string subtitle{};
    if (cfg.show_action)
    {
        subtitle = translate_action(lineup.action);
    }

    if (cfg.show_distance)
    {
        if (!subtitle.empty())
        {
            subtitle += "  ";
        }

        subtitle += std::format("{:.0f}{}", lineup.distance / 52.0f, render::localization::tr("m"));
    }

    const auto fade_start = cfg.draw_distance * 0.66f;
    const auto fade =
        lineup.distance <= fade_start
            ? 1.0f
            : std::clamp(1.0f - (lineup.distance - fade_start) / std::max(cfg.draw_distance - fade_start, 1.0f), 0.0f,
                         1.0f);

    const auto [_, title_h] = render::draw::measure_text(lineup.name, render::fonts().menu_semibold_13);
    draw_text_plaque(draw_list, screen.x, screen.y - (title_h + 26.0f), lineup.name, subtitle, cfg.plaque_accent, fade);
}

void nade_helper_t::draw_stand_marker(render::draw::draw_list& draw_list, const lineup_view& lineup,
                                      bool standing) const
{
    const auto runtime_settings = config::get_runtime_snapshot();
    const auto& cfg = runtime_settings->general.m_nade_helper;
    const auto color = standing ? cfg.stand_marker_active : cfg.stand_marker;

    constexpr auto segments{28};
    std::vector<float> points{};
    points.reserve(segments * 2);

    for (int i = 0; i < segments; ++i)
    {
        const auto theta = (static_cast<float>(i) / static_cast<float>(segments)) * 2.0f * std::numbers::pi_v<float>;
        const foundation::vec3 world{
            lineup.position.x + std::cos(theta) * cfg.stand_radius,
            lineup.position.y + std::sin(theta) * cfg.stand_radius,
            lineup.position.z + 1.0f,
        };

        const auto screen = game::camera().project(world);
        if (!game::camera().projection_valid(screen))
        {
            return;
        }

        points.push_back(screen.x);
        points.push_back(screen.y);
    }

    draw_list.add_polyline(points, color, true, standing ? 2.0f : 1.4f);

    const auto center = game::camera().project(lineup.position + foundation::vec3{0.0f, 0.0f, 1.0f});
    if (game::camera().projection_valid(center))
    {
        draw_list.add_circle_filled(center.x, center.y, standing ? 2.5f : 1.8f, color, 10);
    }
}

}
