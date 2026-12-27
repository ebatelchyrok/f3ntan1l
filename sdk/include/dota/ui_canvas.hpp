#pragma once

// SAM-207 [plan v3 B3-11]: UI on tokens, one-API canvases, React-style hooks,
// typed hotkeys with a cross-plugin conflict board, draw middlewares.
//
// A plugin draws the same way on all three surfaces (world, screen,
// minimap); sizes travel in density-independent points (dp) and colors carry
// meaning (Ink), so the host DPI and theme stay in one place. Conflict and
// streamer state live in shared host HotState cells, therefore every loaded
// plugin sees the same board with zero new ABI verbs (all lowers below reuse
// existing Render_*/Gui_*/Input_*/HotState_*/Menu_* verbs).
//
// Draw canon (human.hpp §10) still holds: Render.* draws, Draw::Text texts,
// MiniMap::* maps. This header only tokenizes the arguments.
//
// Invariants (AGENTS.md): no macros, no exceptions/RTTI, no CRT STL
// containers, COFF-safe (no function-local statics: caches are HotState
// cells), RAII subscribe/unsubscribe (Hotkey unregisters on destruction).

#include "dota/awareness.hpp"
#include "dota/detail/abi_autogen.hpp"
#include "dota/hud_ui.hpp"
#include "dota/services.hpp"
#include "dota/types.hpp"
#include "dota/units.hpp"
#include "fn/fixed_string.hpp"
#include "fn/math.hpp"
#include "fn/settings.hpp"

#include <concepts>
#include <cstddef>
#include <cstdint>
#include <source_location>
#include <string_view>
#include <type_traits>
#include <utility>

namespace dota::ui {

// What: spacing tokens in dp (1 dp = 1 px at 1080p, scaled by DpiScale).
// Low-level: pure constants; scaled at use sites via Dp().
// Cost: none.
// Thread: any.
struct Spacing {
  static constexpr float S = 4.0f;
  static constexpr float M = 8.0f;
  static constexpr float L = 16.0f;
  static constexpr float XL = 32.0f;
};

// What: scale a dp/device-independent size to physical pixels.
// Low-level: hud_ui::DpiScale (Render_ScreenSize verb, 1.0 without host).
// Cost: one verb when the host is present, else pure arithmetic.
// Thread: any (draw thread for real sizes).
// Unit: —
// Thread level: Draw
// Phase: —
// Price: Cheap — one verb when the host is present, else pure arithmetic.
// Source: —
// Since: —
inline float Dp(float dp) noexcept { return dp * DpiScale(); }

// What: body/mono font handles, loaded once per module, reload-persistent.
// Low-level: Render_LoadFont/Render_LoadSystemFont verbs; the handle cache
// is a HotState<int32_t> cell (no function-local statics, COFF-safe).
// Cost: one verb per first call, cached afterwards.
// Thread: any; 0 without host (Render_Text treats 0 as default font).
struct Font {
  // What: proportional UI font for labels and panels.
  // Low-level: Render_LoadSystemFont(MuseoSansEx), cached in HotState.
  // Cost: one verb on first call, cached afterwards.
  // Thread: any; 0 without host.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — one verb on first call, cached afterwards.
  // Source: —
  // Since: —
  static Render::FontHandle Body() noexcept;
  // What: monospace font for numbers, timers and debug readouts.
  // Low-level: Render_LoadFont("Consolas"), cached in HotState.
  // Cost: one verb on first call, cached afterwards.
  // Thread: any; 0 without host.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — one verb on first call, cached afterwards.
  // Source: —
  // Since: —
  static Render::FontHandle Mono() noexcept;
};

// What: semantic palette — what the color means, not its channels.
// Low-level: pure constexpr constructors, no verbs.
// Cost: none.
// Thread: any.
struct Color {
  // What: enemy action / failure (kill window, incoming damage).
  // Low-level: pure constexpr, no verbs.
  // Cost: none.
  // Thread: any.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: none.
  // Source: —
  // Since: —
  static constexpr dota::Color Danger() noexcept { return {255, 60, 70, 255}; }
  // What: allied / safe action.
  // Low-level: pure constexpr, no verbs.
  // Cost: none.
  // Thread: any.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: none.
  // Source: —
  // Since: —
  static constexpr dota::Color Ally() noexcept { return {90, 220, 130, 255}; }
  // What: enemy unit or hostile intent marker.
  // Low-level: pure constexpr, no verbs.
  // Cost: none.
  // Thread: any.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: none.
  // Source: —
  // Since: —
  static constexpr dota::Color Enemy() noexcept { return {255, 90, 90, 255}; }
  // What: mana values and mana bars.
  // Low-level: pure constexpr, no verbs.
  // Cost: none.
  // Thread: any.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: none.
  // Source: —
  // Since: —
  static constexpr dota::Color Mana() noexcept { return {90, 160, 255, 255}; }
  // What: health values and health bars.
  // Low-level: pure constexpr, no verbs.
  // Cost: none.
  // Thread: any.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: none.
  // Source: —
  // Since: —
  static constexpr dota::Color Hp() noexcept { return {90, 220, 110, 255}; }
  // What: range rings and reachable-zone outlines.
  // Low-level: pure constexpr, no verbs.
  // Cost: none.
  // Thread: any.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: none.
  // Source: —
  // Since: —
  static constexpr dota::Color Range() noexcept { return {120, 200, 255, 200}; }
  // What: gold / economy readouts.
  // Low-level: pure constexpr, no verbs.
  // Cost: none.
  // Thread: any.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: none.
  // Source: —
  // Since: —
  static constexpr dota::Color Gold() noexcept { return {255, 215, 0, 255}; }
  // What: primary text on panels.
  // Low-level: pure constexpr, no verbs.
  // Cost: none.
  // Thread: any.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: none.
  // Source: —
  // Since: —
  static constexpr dota::Color Text() noexcept { return {235, 235, 235, 255}; }
  // What: secondary / dimmed text.
  // Low-level: pure constexpr, no verbs.
  // Cost: none.
  // Thread: any.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: none.
  // Source: —
  // Since: —
  static constexpr dota::Color TextDim() noexcept {
    return {150, 150, 150, 255};
  }
  // What: panel background fill.
  // Low-level: pure constexpr, no verbs.
  // Cost: none.
  // Thread: any.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: none.
  // Source: —
  // Since: —
  static constexpr dota::Color PanelBg() noexcept {
    return {12, 14, 20, 220};
  }
  // What: empty part of a bar behind the fill.
  // Low-level: pure constexpr, no verbs.
  // Cost: none.
  // Thread: any.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: none.
  // Source: —
  // Since: —
  static constexpr dota::Color BarBg() noexcept { return {0, 0, 0, 160}; }
};

// What: load-once Body handle (definition; declared in ui::Font above).
// Low-level: HotState<int32_t> cache + Render_LoadSystemFont verb on miss.
// Cost: one verb on first call, cached afterwards.
// Thread: any; 0 without host.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — one verb on first call, cached afterwards.
// Source: —
// Since: —
inline Render::FontHandle Font::Body() noexcept {
  HotState<int32_t> cell("fentanyl.ui.font.body", 0);
  if (cell.Get() == 0 && detail::g_Api) {
    cell.Get() = Render::LoadSystemFont(Enum::FontFamily::MuseoSansEx,
                                        Enum::FontCreate::AntiAlias,
                                        Enum::FontWeight::Regular);
  }
  return cell.Get();
}

// What: load-once Mono handle (definition; declared in ui::Font above).
// Low-level: HotState<int32_t> cache + Render_LoadFont verb on miss.
// Cost: one verb on first call, cached afterwards.
// Thread: any; 0 without host.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — one verb on first call, cached afterwards.
// Source: —
// Since: —
inline Render::FontHandle Font::Mono() noexcept {
  HotState<int32_t> cell("fentanyl.ui.font.mono", 0);
  if (cell.Get() == 0 && detail::g_Api) {
    cell.Get() =
        Render::LoadFont("Consolas", Enum::FontCreate::AntiAlias, 400);
  }
  return cell.Get();
}

} // namespace dota::ui

namespace dota {

// What: the three draw surfaces sharing one Canvas API (plan v3 A-14).
// Low-level: tag only; lowering is per-function below.
// Cost: none.
// Thread: any.
enum class CanvasSurface : uint8_t { World = 0, Screen = 1, Minimap = 2 };

// What: a draw target — world, screen or minimap — with one API.
// Low-level: tag only; CanvasDot/Text/Circle/Line lower per surface.
// Cost: none.
// Thread: draw thread.
struct Canvas {
  CanvasSurface surface = CanvasSurface::Screen;
};

// What: project a world point to surface pixels (false when not drawable).
// Low-level: WorldToScreen verb (World/Screen passthrough), Gui_WorldToMinimap.
// Cost: one verb.
// Thread: draw thread.
// Unit: —
// Thread level: Draw
// Phase: —
// Price: Cheap — one verb.
// Source: —
// Since: —
inline bool CanvasProject(Canvas c, Vec3 world, Vec2 &out) noexcept {
  switch (c.surface) {
  case CanvasSurface::World:
  case CanvasSurface::Screen: {
    if (!detail::g_Api || !detail::g_Api->Render_WorldToScreen)
      return false;
    const ScreenPoint sp = detail::g_Api->Render_WorldToScreen(world);
    if (!sp.visible)
      return false;
    out = sp.pos;
    return true;
  }
  case CanvasSurface::Minimap: {
    if (!detail::g_Api || !detail::g_Api->Gui_WorldToMinimap)
      return false;
    out = detail::g_Api->Gui_WorldToMinimap(world);
    return true;
  }
  }
  return false;
}

// What: filled dot at a world point (all surfaces, size in dp).
// Low-level: CanvasProject + Render_Circle2D (Screen passthrough keeps x/y).
// Cost: one project verb + one draw verb.
// Thread: draw thread.
// Unit: —
// Thread level: Draw
// Phase: —
// Price: Cheap — one project verb + one draw verb.
// Source: —
// Since: —
inline void CanvasDot(Canvas c, Vec3 world, Color col, float size_dp) noexcept {
  Vec2 p{};
  if (c.surface == CanvasSurface::Screen) {
    p = Vec2{world.x, world.y};
  } else if (!CanvasProject(c, world, p)) {
    return;
  }
  const float ds = ui::DpiScale();
  Render::Circle(p, size_dp * ds, col, size_dp * ds);
}

// What: text label at a world point (all surfaces, size in dp).
// Low-level: CanvasProject + Render_Text with the Body font.
// Cost: one project verb + one draw verb.
// Thread: draw thread.
// Unit: —
// Thread level: Draw
// Phase: —
// Price: Cheap — one project verb + one draw verb.
// Source: —
// Since: —
inline void CanvasText(Canvas c, Vec3 world, std::string_view text, Color col,
                       float size_dp) noexcept {
  Vec2 p{};
  if (c.surface == CanvasSurface::Screen) {
    p = Vec2{world.x, world.y};
  } else if (!CanvasProject(c, world, p)) {
    return;
  }
  Render::Text(ui::Font::Body(), ui::Dp(size_dp), text, p, col);
}

// What: circle of game radius (all surfaces, thickness in dp).
// Low-level: Render_Circle3D on World; projected two-point radius + Circle2D
// on Screen/Minimap.
// Cost: up to two project verbs + one draw verb.
// Thread: draw thread.
// Unit: —
// Thread level: Draw
// Phase: —
// Price: Cheap — up to two project verbs + one draw verb.
// Source: —
// Since: —
inline void CanvasCircle(Canvas c, Vec3 center, Distance radius, Color col,
                         float thickness_dp) noexcept {
  if (c.surface == CanvasSurface::World) {
    Render::Circle3D(center, radius, col, ui::Dp(thickness_dp));
    return;
  }
  Vec2 p0{};
  if (c.surface == CanvasSurface::Screen) {
    p0 = Vec2{center.x, center.y};
  } else if (!CanvasProject(c, center, p0)) {
    return;
  }
  Vec2 p1{};
  const Vec3 edge{center.x + radius.units, center.y, center.z};
  if (c.surface == CanvasSurface::Screen) {
    p1 = Vec2{edge.x, edge.y};
  } else if (!CanvasProject(c, edge, p1)) {
    return;
  }
  const float dx = p1.x - p0.x;
  const float dy = p1.y - p0.y;
  Render::Circle(p0,
                 dx * dx + dy * dy > 0.0f ? fn::Sqrt(dx * dx + dy * dy) : 0.0f,
                 col, ui::Dp(thickness_dp));
}

// What: segment between two world points (all surfaces, thickness in dp).
// Low-level: Render_Line3D on World; projected Render_Line2D otherwise.
// Cost: up to two project verbs + one draw verb.
// Thread: draw thread.
// Unit: —
// Thread level: Draw
// Phase: —
// Price: Cheap — up to two project verbs + one draw verb.
// Source: —
// Since: —
inline void CanvasLine(Canvas c, Vec3 a, Vec3 b, Color col,
                       float thickness_dp) noexcept {
  if (c.surface == CanvasSurface::World) {
    Render::Line3D(a, b, col, ui::Dp(thickness_dp));
    return;
  }
  Vec2 pa{};
  Vec2 pb{};
  if (c.surface == CanvasSurface::Screen) {
    pa = Vec2{a.x, a.y};
    pb = Vec2{b.x, b.y};
  } else {
    if (!CanvasProject(c, a, pa) || !CanvasProject(c, b, pb))
      return;
  }
  Render::Line2D(pa, pb, col, ui::Dp(thickness_dp));
}

// ---- Golden-testable components (all geometry in dp, Ink colors) ----

// What: titled panel: background fill plus a title line (golden component 1).
// Low-level: Render_FilledRect + Render_Text with the Body font; the DPI
// scale is read once and reused, so N dp values cost one ScreenSize verb.
// Cost: one ScreenSize verb + two draw verbs.
// Thread: draw thread.
// Unit: —
// Thread level: Draw
// Phase: —
// Price: Cheap — one ScreenSize verb + two draw verbs.
// Source: —
// Since: —
inline void Panel(Vec2 pos_dp, Vec2 size_dp, std::string_view title,
                  Color bg) noexcept {
  const float ds = ui::DpiScale();
  const Vec2 p0{pos_dp.x * ds, pos_dp.y * ds};
  const Vec2 p1{(pos_dp.x + size_dp.x) * ds, (pos_dp.y + size_dp.y) * ds};
  Render::FilledRect(p0, p1, bg, ui::Spacing::S * ds);
  Render::Text(ui::Font::Body(), ui::Spacing::M * ds, title,
               Vec2{p0.x + ui::Spacing::S * ds, p0.y + 2.0f * ds}, ui::Color::Text());
}

// What: horizontal fraction bar with background (golden component 2).
// Low-level: two Render_FilledRect verbs (bg, then clamped fill); the DPI
// scale is read once and reused.
// Cost: one ScreenSize verb + two draw verbs.
// Thread: draw thread.
// Unit: —
// Thread level: Draw
// Phase: —
// Price: Cheap — one ScreenSize verb + two draw verbs.
// Source: —
// Since: —
inline void Bar(Vec2 pos_dp, float width_dp, float frac_0_to_1, Color fill,
                Color bg) noexcept {
  const float frac = frac_0_to_1 < 0.0f ? 0.0f : (frac_0_to_1 > 1.0f ? 1.0f : frac_0_to_1);
  const float ds = ui::DpiScale();
  const float h = ui::Spacing::S * ds;
  const Vec2 p0{pos_dp.x * ds, pos_dp.y * ds};
  const Vec2 p1{(pos_dp.x + width_dp) * ds, p0.y + h};
  Render::FilledRect(p0, p1, bg, 0.0f);
  Render::FilledRect(p0, Vec2{p0.x + (p1.x - p0.x) * frac, p1.y}, fill, 0.0f);
}

// What: screen-space text label (golden component 3).
// Low-level: Render_Text with the Body font; the DPI scale is read once.
// Cost: one ScreenSize verb + one draw verb.
// Thread: draw thread.
// Unit: —
// Thread level: Draw
// Phase: —
// Price: Cheap — one ScreenSize verb + one draw verb.
// Source: —
// Since: —
inline void Label(Vec2 pos_dp, std::string_view text, Color col,
                  float size_dp) noexcept {
  const float ds = ui::DpiScale();
  Render::Text(ui::Font::Body(), size_dp * ds, text,
               Vec2{pos_dp.x * ds, pos_dp.y * ds}, col);
}

// What: range ring around a world point (golden component 4).
// Low-level: Render_Circle3D with token thickness; the DPI scale is read once.
// Cost: one ScreenSize verb + one draw verb.
// Thread: draw thread.
// Unit: —
// Thread level: Draw
// Phase: —
// Price: Cheap — one ScreenSize verb + one draw verb.
// Source: —
// Since: —
inline void WorldRange(Vec3 center, Distance radius, Color col) noexcept {
  Render::Circle3D(center, radius, col, 1.5f * ui::DpiScale());
}

// What: minimap dot for a world point (golden component 5).
// Low-level: Gui_WorldToMinimap + Render_Circle2D with token diameter; the
// DPI scale is read once and reused.
// Cost: one ScreenSize verb + one map verb + one draw verb.
// Thread: draw thread.
// Unit: —
// Thread level: Draw
// Phase: —
// Price: Cheap — one ScreenSize verb + one map verb + one draw verb.
// Source: —
// Since: —
inline void MinimapDot(Vec3 world, Color col, float size_dp) noexcept {
  if (!detail::g_Api || !detail::g_Api->Gui_WorldToMinimap)
    return;
  const float ds = ui::DpiScale();
  const Vec2 p = detail::g_Api->Gui_WorldToMinimap(world);
  Render::Circle(p, size_dp * ds, col, size_dp * ds);
}

namespace ui {

// What: FNV-1a over raw bytes (Effect dependency hashing).
// Low-level: pure loop, no verbs.
// Cost: O(n) over the dependency snapshot.
// Thread: any.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Free — O(n) over the dependency snapshot.
// Source: —
// Since: —
inline uint64_t HashBytes(const void *p, size_t n) noexcept {
  uint64_t h = 1469598103934665603ULL;
  const auto *b = static_cast<const uint8_t *>(p);
  for (size_t i = 0; i < n; ++i) {
    h ^= b[i];
    h *= 1099511628211ULL;
  }
  return h;
}

// What: writable half of a State pair (call it to store a new value).
// Low-level: HotState cell write, no menu verbs.
// Cost: one HotState bind on first use, then a plain store.
// Thread: any (draw thread for frame UI state).
template <typename T> struct StateSetter {
  HotState<T> cell;
  // What: store a new value into the shared cell.
  // Low-level: HotState store, no verbs beyond the cell bind.
  // Cost: plain store after the first bind.
  // Thread: any.
  void operator()(T v) noexcept { cell.Get() = v; }
};

// What: React-style frame state: snapshot value plus setter, persistent
// across frames and hot reloads (plan v3 A-14).
// Low-level: HotState<T> cell keyed by the caller site (source_location) or
// an explicit key; no menu verbs.
// Cost: one HotState bind per call, then plain loads/stores.
// Thread: any (draw thread for frame UI state).
template <typename T> std::pair<T, StateSetter<T>> State(std::string_view key, T initial = T{}) {
  static_assert(std::is_trivially_copyable_v<T>,
                "ui::State<T> requires trivially copyable T (HotState cell)");
  StateSetter<T> setter{HotState<T>(key, initial)};
  return {setter.cell.Get(), setter};
}

// What: keyless State: the storage key derives from the call site, so
// `auto [open, set_open] = ui::State(false);` just works (plan v3 A-14).
// Low-level: file/line folded into a HotState key; same cell as State().
// Cost: one HotState bind per call, then plain loads/stores.
// Thread: any (draw thread for frame UI state).
template <typename T>
  requires(!std::convertible_to<T, std::string_view>)
std::pair<T, StateSetter<T>> State(T initial,
                                  std::source_location loc = std::source_location::current()) {
  static_assert(std::is_trivially_copyable_v<T>,
                "ui::State<T> requires trivially copyable T (HotState cell)");
  char buf[160]{};
  size_t n = 0;
  const char *file = loc.file_name();
  for (size_t i = 0; file[i] != '\0' && n + 1 < sizeof(buf); ++i)
    buf[n++] = file[i];
  buf[n++] = ':';
  uint32_t line = loc.line();
  char digits[12]{};
  size_t nd = 0;
  do {
    digits[nd++] = static_cast<char>('0' + line % 10);
    line /= 10;
  } while (line > 0 && nd < sizeof(digits));
  for (size_t i = 0; i < nd && n + 1 < sizeof(buf); ++i)
    buf[n++] = digits[nd - 1 - i];
  return State(std::string_view{buf, n}, initial);
}

// What: run fn once per dependency change, like a React effect (plan v3 A-14).
// Low-level: FNV of the trivially-copyable Deps bytes vs a HotState<uint64_t>
// slot; fn runs only on mismatch. No exceptions: Fn must be noexcept.
// Cost: one hash + one HotState bind; fn cost only on change.
// Thread: any (draw thread for frame UI state).
// Unit: —
// Thread level: Draw
// Phase: —
// Price: one hash + one HotState bind; fn cost only on change.
// Source: —
// Since: —
template <typename Deps, typename Fn>
void Effect(std::string_view key, const Deps &deps, Fn &&fn) {
  static_assert(std::is_trivially_copyable_v<Deps>,
                "ui::Effect Deps must be trivially copyable (hashed by bytes)");
  static_assert(std::has_unique_object_representations_v<Deps>,
                "ui::Effect Deps must have no padding bytes (raw-byte hash "
                "would flap on indeterminate padding): reorder fields or "
                "pass a scalar");
  static_assert(noexcept(fn()),
                "ui::Effect body must be noexcept (AGENTS.md: no exceptions)");
  char buf[192] = "fentanyl.ui.effect.";
  size_t n = 19;
  for (size_t i = 0; i < key.size() && n + 1 < sizeof(buf); ++i)
    buf[n++] = key[i];
  HotState<uint64_t> slot(std::string_view{buf, n}, 0);
  const uint64_t h = HashBytes(&deps, sizeof(Deps));
  if (slot.Get() != h) {
    slot.Get() = h;
    fn();
  }
}

// What: keyless Effect keyed by the call site, so `ui::Effect(deps, fn)`
// just works (plan v3 A-14); same cell as the keyed form.
// Low-level: file/line folded into the key, then the keyed Effect above.
// Cost: one hash + one HotState bind; fn cost only on change.
// Thread: any (draw thread for frame UI state).
template <typename Deps, typename Fn>
  requires(!std::convertible_to<Deps, std::string_view>)
void Effect(const Deps &deps, Fn &&fn,
            std::source_location loc = std::source_location::current()) {
  static_assert(std::is_trivially_copyable_v<Deps>,
                "ui::Effect Deps must be trivially copyable (hashed by bytes)");
  static_assert(std::has_unique_object_representations_v<Deps>,
                "ui::Effect Deps must have no padding bytes (raw-byte hash "
                "would flap on indeterminate padding): reorder fields or "
                "pass a scalar");
  static_assert(noexcept(fn()),
                "ui::Effect body must be noexcept (AGENTS.md: no exceptions)");
  char buf[192] = "fentanyl.ui.effect.";
  size_t n = 19;
  const char *file = loc.file_name();
  for (size_t i = 0; file[i] != '\0' && n + 1 < sizeof(buf); ++i)
    buf[n++] = file[i];
  buf[n++] = ':';
  uint32_t line = loc.line();
  char digits[12]{};
  size_t nd = 0;
  do {
    digits[nd++] = static_cast<char>('0' + line % 10);
    line /= 10;
  } while (line > 0 && nd < sizeof(digits));
  for (size_t i = 0; i < nd && n + 1 < sizeof(buf); ++i)
    buf[n++] = digits[nd - 1 - i];
  Effect(std::string_view{buf, n}, deps, static_cast<Fn &&>(fn));
}

} // namespace dota::ui

} // namespace dota

namespace dota::hotkey {

// What: press behavior of a binding (menu widget kind 4 stores the same).
// Low-level: tag only; Held/Pressed lower to Input verbs.
// Cost: none.
// Thread: any.
enum class Mode : uint8_t { Hold = 0, Toggle = 1 };

// What: one row of the shared binding board (trivially copyable host cell).
// Low-level: plain POD in a HotState<Board> cell, no verbs.
// Cost: none.
// Thread: any.
struct Slot {
  uint64_t owner = 0;
  uint32_t name = 0;
  int32_t vk = 0;
  uint8_t mode = 0;
  uint8_t used = 0;
  uint8_t reserved[2] = {};
};

// What: fixed-capacity registry every plugin registers into, so all of them
// see the same conflicts (plan v3 A-15/M-17).
// Low-level: plain POD in a HotState cell, no verbs.
// Cost: none.
// Thread: any.
struct Board {
  static constexpr uint32_t kCap = 24;
  Slot slots[kCap]{};
};

// What: hash a hotkey name at compile time (FNV-1a, matches dota::Hash).
// Low-level: pure constexpr loop, no verbs.
// Cost: compile time only.
// Thread: any.
// Unit: —
// Thread level: Any
// Phase: —
// Price: compile time only.
// Source: —
// Since: —
template <fn::FixedString Name> constexpr uint32_t NameHash() noexcept {
  uint32_t h = 2166136261u;
  for (size_t i = 0; i < Name.size(); ++i)
    h = (h ^ static_cast<uint32_t>(Name.data()[i])) * 16777619u;
  return h;
}

// What: open the shared board cell (one bind per call).
// Low-level: HotState<Board> over "fentanyl.hotkey_board.v1".
// Cost: one HotState bind per call.
// Thread: any.
// Unit: —
// Thread level: Any
// Phase: —
// Price: one HotState bind per call.
// Source: —
// Since: —
inline HotState<Board> SharedBoard() {
  return HotState<Board>("fentanyl.hotkey_board.v1", Board{});
}

// What: owner id for board rows, stable across InitCompatHost.
// Low-level: the host token when set; before InitCompatHost (token is 0 for
// every module) the address of the per-module token itself — the same scheme
// InitCompatHost installs, so a pre-init registration lands on the same owner
// row as a post-init one, and two modules never share owner 0.
// Cost: none.
// Thread: any.
// Unit: —
// Thread level: Any
// Phase: —
// Price: none.
// Source: —
// Since: —
inline uint64_t OwnerToken() noexcept {
  const uint64_t t = detail::g_PluginOwnerToken;
  return t != 0 ? t
                : reinterpret_cast<uint64_t>(&detail::g_PluginOwnerToken);
}

// What: publish (owner, name) -> (vk, mode); re-registration updates in place.
// Returns the slot index, or Board::kCap when the 24-slot board is full —
// the binding is then NOT visible to ConflictsInto/ConflictCount (Held/Pressed
// keep polling the key directly). Callers must check for kCap (Hotkey keeps
// the outcome in Registered() and retries on Rebind).
// Low-level: linear scan of the 24 shared slots, no verbs beyond the bind.
// Cost: one bind + O(24) scan.
// Thread: any.
// Unit: —
// Thread level: Any
// Phase: —
// Price: one bind + O(24) scan.
// Source: —
// Since: —
inline uint32_t Register(uint64_t owner, uint32_t name, int32_t vk,
                         uint8_t mode) noexcept {
  HotState<Board> cell = SharedBoard();
  Board &b = cell.Get();
  for (uint32_t i = 0; i < Board::kCap; ++i) {
    if (b.slots[i].used && b.slots[i].owner == owner && b.slots[i].name == name) {
      b.slots[i].vk = vk;
      b.slots[i].mode = mode;
      return i;
    }
  }
  for (uint32_t i = 0; i < Board::kCap; ++i) {
    if (!b.slots[i].used) {
      b.slots[i].owner = owner;
      b.slots[i].name = name;
      b.slots[i].vk = vk;
      b.slots[i].mode = mode;
      b.slots[i].used = 1;
      return i;
    }
  }
  return Board::kCap;
}

// What: withdraw a binding (RAII Hotkey dtor, plugin unload path).
// Low-level: linear scan of the 24 shared slots, no verbs beyond the bind.
// Cost: one bind + O(24) scan.
// Thread: any.
// Unit: —
// Thread level: Any
// Phase: —
// Price: one bind + O(24) scan.
// Source: —
// Since: —
inline void Unregister(uint64_t owner, uint32_t name) noexcept {
  HotState<Board> cell = SharedBoard();
  Board &b = cell.Get();
  for (uint32_t i = 0; i < Board::kCap; ++i) {
    if (b.slots[i].used && b.slots[i].owner == owner && b.slots[i].name == name) {
      b.slots[i].used = 0;
      b.slots[i].vk = 0;
      return;
    }
  }
}

// What: copy every binding on vk into caller storage (conflict = >1 row, or
// a row owned by someone else).
// Low-level: linear scan of the 24 shared slots, no verbs beyond the bind.
// Cost: one bind + O(24) scan.
// Thread: any.
// Unit: —
// Thread level: Any
// Phase: —
// Price: one bind + O(24) scan.
// Source: —
// Since: —
inline uint32_t ConflictsInto(int32_t vk, Slot *out, uint32_t cap) noexcept {
  if (!out || cap == 0)
    return 0;
  HotState<Board> cell = SharedBoard();
  const Board &b = cell.Get();
  uint32_t n = 0;
  for (uint32_t i = 0; i < Board::kCap && n < cap; ++i) {
    if (b.slots[i].used && b.slots[i].vk == vk)
      out[n++] = b.slots[i];
  }
  return n;
}

// What: how many bindings claim vk (0/1 = free, >=2 = conflict to resolve in
// the menu, plan v3 A-16).
// Low-level: full scan of the 24 shared slots, no verbs beyond the bind.
// Cost: one bind + O(24) scan.
// Thread: any.
// Unit: —
// Thread level: Any
// Phase: —
// Price: one bind + O(24) scan.
// Source: —
// Since: —
inline uint32_t ConflictCount(int32_t vk) noexcept {
  HotState<Board> cell = SharedBoard();
  const Board &b = cell.Get();
  uint32_t total = 0;
  for (uint32_t i = 0; i < Board::kCap; ++i) {
    if (b.slots[i].used && b.slots[i].vk == vk)
      ++total;
  }
  return total;
}

} // namespace dota::hotkey

namespace dota {

// What: typed, remappable hotkey (plan v3 A-15): name hashed at compile
// time, default key/mode from the type, live value rebound from the menu.
// Registers into the shared board on construction, unregisters on
// destruction (RAII unload rule), so two plugins on one key both observe the
// conflict via hotkey::ConflictsInto and the user resolves it by rebinding.
// Low-level: Input_IsKeyDown / Input_WasKeyPressed; board via HotState.
// Cost: one bind + O(24) scan on (re)register; one verb per poll.
// Thread: any (poll on game/draw tick; construct on load).
template <fn::FixedString Name, Enum::KeyCode DefaultKey,
          hotkey::Mode DefaultMode = hotkey::Mode::Hold>
class Hotkey {
public:
  // What: publish the default binding into the shared board.
  // Low-level: hotkey::Register with OwnerToken(), no draw verbs.
  // Cost: one bind + O(24) scan.
  // Thread: any (usually OnLoad).
  Hotkey() noexcept
      : vk_(static_cast<int32_t>(DefaultKey)),
        mode_(static_cast<uint8_t>(DefaultMode)) {
    registered_ = hotkey::Register(hotkey::OwnerToken(),
                                   hotkey::NameHash<Name>(), vk_,
                                   mode_) != hotkey::Board::kCap;
  }
  Hotkey(const Hotkey &) = delete;
  Hotkey &operator=(const Hotkey &) = delete;
  // What: withdraw the binding so no ghost row outlives the plugin.
  // Low-level: hotkey::Unregister, no verbs beyond the board bind.
  // Cost: one bind + O(24) scan.
  // Thread: any (usually OnUnload via member destruction).
  ~Hotkey() noexcept {
    if (registered_)
      hotkey::Unregister(hotkey::OwnerToken(), hotkey::NameHash<Name>());
  }
  // What: true while the binding owns a visible row on the shared board.
  // A false here after construction means the board was full (Register hit
  // kCap): Held/Pressed still poll the key, but ConflictsInto cannot see it
  // until a Rebind republishes.
  // Low-level: plain field, no verbs.
  // Cost: none.
  // Thread: any.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: none.
  // Source: —
  // Since: —
  bool Registered() const noexcept { return registered_; }
  // What: true while the key is physically down.
  // Low-level: Input_IsKeyDown verb.
  // Cost: one verb.
  // Thread: game/draw tick.
  // Unit: —
  // Thread level: Any
  // Phase: game/draw tick.
  // Price: Cheap — one verb.
  // Source: —
  // Since: —
  bool Held() const noexcept {
    return detail::g_Api && detail::g_Api->Input_IsKeyDown
               ? detail::g_Api->Input_IsKeyDown(static_cast<uint32_t>(vk_))
               : false;
  }
  // What: true on the tick the key went down (edge).
  // Low-level: Input_WasKeyPressed verb.
  // Cost: one verb.
  // Thread: game/draw tick.
  // Unit: —
  // Thread level: Any
  // Phase: game/draw tick.
  // Price: Cheap — one verb.
  // Source: —
  // Since: —
  bool Pressed() const noexcept {
    return detail::g_Api && detail::g_Api->Input_WasKeyPressed
               ? detail::g_Api->Input_WasKeyPressed(static_cast<uint32_t>(vk_))
               : false;
  }
  // What: live virtual-key code (menu remap target).
  // Low-level: plain field, no verbs.
  // Cost: none.
  // Thread: any.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: none.
  // Source: —
  // Since: —
  int32_t Vk() const noexcept { return vk_; }
  // What: live behavior kind (0 hold, 1 toggle).
  // Low-level: plain field, no verbs.
  // Cost: none.
  // Thread: any.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: none.
  // Source: —
  // Since: —
  uint8_t Mode() const noexcept { return mode_; }
  // What: rebind to another key/mode and republish (user resolution path for
  // a conflict the board surfaced; also retries a construction-time publish
  // that hit a full board).
  // Low-level: hotkey::Register (in-place update), no draw verbs.
  // Cost: one bind + O(24) scan.
  // Thread: any.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: one bind + O(24) scan.
  // Source: —
  // Since: —
  void Rebind(int32_t vk, uint8_t mode) noexcept {
    vk_ = vk;
    mode_ = mode;
    registered_ = hotkey::Register(hotkey::OwnerToken(),
                                   hotkey::NameHash<Name>(), vk_,
                                   mode_) != hotkey::Board::kCap;
  }
  // What: pull the live value from a menu hotkey Setting (kind 4 widget) and
  // republish when it changed (keys are settings, plan v3 A-16).
  // Low-level: Setting::Get (Menu_GetHotkeyVk/Mode when built) + Register.
  // Cost: up to two menu verbs + one bind + O(24) scan.
  // Thread: any (poll on tick after BuildMenu).
  // Unit: —
  // Thread level: Any
  // Phase: any (poll on tick after BuildMenu).
  // Price: Cheap — up to two menu verbs + one bind + O(24) scan.
  // Source: —
  // Since: —
  void Refresh(const fn::settings::Setting<fn::settings::Hotkey> &s) noexcept {
    const fn::settings::Hotkey live = s.Get();
    if (live.vk != vk_ || live.mode != mode_)
      Rebind(live.vk, live.mode);
  }

private:
  int32_t vk_;
  uint8_t mode_;
  bool registered_ = false;
};

namespace ui {

// What: draw layers the streamer mode can hide independently (plan v3 M-15).
// Low-level: tag only; StreamerState mask bit per layer.
// Cost: none.
// Thread: any.
enum class Layer : uint8_t { Panel = 0, Range = 1, Text = 2, Icon = 3, Debug = 4 };

// What: shared streamer-mode cell (global transparency is Render alpha;
// this hides whole layers, e.g. debug overlays, from capture).
// Low-level: plain POD in a HotState cell, no verbs.
// Cost: none.
// Thread: any.
struct StreamerState {
  uint8_t enabled = 0;
  uint8_t hidden_mask = 0;
};

// What: open the shared streamer cell (one bind per call).
// Low-level: HotState<StreamerState> over "fentanyl.streamer.v1".
// Cost: one HotState bind per call.
// Thread: any.
// Unit: —
// Thread level: Any
// Phase: —
// Price: one HotState bind per call.
// Source: —
// Since: —
inline HotState<StreamerState> StreamerCell() {
  return HotState<StreamerState>("fentanyl.streamer.v1", StreamerState{});
}

// What: true while streamer mode hides selected layers (M-15).
// Low-level: HotState cell read, no draw verbs.
// Cost: one bind.
// Thread: any.
// Unit: —
// Thread level: Any
// Phase: —
// Price: one bind.
// Source: —
// Since: —
inline bool StreamerEnabled() noexcept { return StreamerCell().Get().enabled != 0; }

// What: switch streamer mode on/off (menu toggle target).
// Low-level: HotState cell write, no draw verbs.
// Cost: one bind + plain store.
// Thread: any.
// Unit: —
// Thread level: Any
// Phase: —
// Price: one bind + plain store.
// Source: —
// Since: —
inline void SetStreamerEnabled(bool on) noexcept {
  StreamerCell().Get().enabled = on ? 1 : 0;
}

// What: true while the layer is hidden by streamer mode.
// Low-level: one HotState cell bind (no draw verbs); same one-bind-per-call
// pattern as ui::State/ui::Effect, so the toggle applies instantly.
// Cost: one bind.
// Thread: draw thread (checked inside LayerScope).
// Unit: —
// Thread level: Draw
// Phase: —
// Price: one bind.
// Source: —
// Since: —
inline bool LayerHidden(Layer l) noexcept {
  const StreamerState s = StreamerCell().Get();
  if (!s.enabled)
    return false;
  return (s.hidden_mask & static_cast<uint8_t>(1u << static_cast<uint8_t>(l))) != 0;
}

// What: hide/show one layer under streamer mode (menu toggle target).
// Low-level: HotState cell read-modify-write, no draw verbs.
// Cost: one bind.
// Thread: any.
// Unit: —
// Thread level: Any
// Phase: —
// Price: one bind.
// Source: —
// Since: —
inline void SetLayerHidden(Layer l, bool hidden) noexcept {
  StreamerState &s = StreamerCell().Get();
  const uint8_t bit = static_cast<uint8_t>(1u << static_cast<uint8_t>(l));
  s.hidden_mask = hidden ? static_cast<uint8_t>(s.hidden_mask | bit)
                         : static_cast<uint8_t>(s.hidden_mask & ~bit);
}

// What: draw body unless streamer mode hides the layer (M-15 middleware:
// clip via Render::ClipGuard and alpha via Render::AlphaGuard wrap the call
// site, the streamer decision wraps the layer).
// Low-level: LayerHidden check (one HotState bind, no draw verbs), then fn;
// fn and its draw verbs are skipped entirely when hidden.
// Cost: one bind per call; fn cost only when drawn.
// Thread: draw thread.
// Unit: —
// Thread level: Draw
// Phase: —
// Price: one bind per call; fn cost only when drawn.
// Source: —
// Since: —
template <typename Fn> void LayerScope(Layer l, Fn &&fn) {
  static_assert(noexcept(fn()),
                "ui::LayerScope body must be noexcept (AGENTS.md: no exceptions)");
  if (!LayerHidden(l))
    fn();
}

} // namespace dota::ui
} // namespace dota
