#pragma once

namespace ui
{
class overlay_t;

void bind_presentation(overlay_t& overlay) noexcept;
[[nodiscard]] overlay_t& bound_overlay() noexcept;
}
