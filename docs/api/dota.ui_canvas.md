# API: `sdk/include/dota/ui_canvas.hpp`

## `dota::ui::Dp`

```cpp
inline float Dp(float dp) noexcept { return dp * DpiScale(); }
```

- **What:** What: scale a dp/device-independent size to physical pixels.
- **Low-level:** Low-level: hud_ui::DpiScale (Render_ScreenSize verb, 1.0 without host).
- **Cost:** Cost: one verb when the host is present, else pure arithmetic.
- **Thread:** Thread: any (draw thread for real sizes). Thread level: Draw
- **Unit:** —
- **Thread level:** Draw
- **Phase:** —
- **Price:** one verb when the host is present, else pure arithmetic.
- **Source:** —
- **Since:** build 11300839

## `dota::ui::Font::Body`

```cpp
static Render::FontHandle Body() noexcept;
```

- **What:** What: proportional UI font for labels and panels.
- **Low-level:** Low-level: Render_LoadSystemFont(MuseoSansEx), cached in HotState.
- **Cost:** Cost: one verb on first call, cached afterwards.
- **Thread:** Thread: any; 0 without host. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** one verb on first call, cached afterwards.
- **Source:** —
- **Since:** build 11300839

## `dota::ui::Font::Mono`

```cpp
static Render::FontHandle Mono() noexcept;
```

- **What:** What: monospace font for numbers, timers and debug readouts.
- **Low-level:** Low-level: Render_LoadFont("Consolas"), cached in HotState.
- **Cost:** Cost: one verb on first call, cached afterwards.
- **Thread:** Thread: any; 0 without host. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** one verb on first call, cached afterwards.
- **Source:** —
- **Since:** build 11300839

## `dota::ui::Color::Danger`

```cpp
static constexpr dota::Color Danger() noexcept { return {255, 60, 70, 255}; }
```

- **What:** What: enemy action / failure (kill window, incoming damage).
- **Low-level:** Low-level: pure constexpr, no verbs.
- **Cost:** Cost: none.
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** none.
- **Source:** —
- **Since:** build 11300839

## `dota::ui::Color::Ally`

```cpp
static constexpr dota::Color Ally() noexcept { return {90, 220, 130, 255}; }
```

- **What:** What: allied / safe action.
- **Low-level:** Low-level: pure constexpr, no verbs.
- **Cost:** Cost: none.
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** none.
- **Source:** —
- **Since:** build 11300839

## `dota::ui::Color::Enemy`

```cpp
static constexpr dota::Color Enemy() noexcept { return {255, 90, 90, 255}; }
```

- **What:** What: enemy unit or hostile intent marker.
- **Low-level:** Low-level: pure constexpr, no verbs.
- **Cost:** Cost: none.
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** none.
- **Source:** —
- **Since:** build 11300839

## `dota::ui::Color::Mana`

```cpp
static constexpr dota::Color Mana() noexcept { return {90, 160, 255, 255}; }
```

- **What:** What: mana values and mana bars.
- **Low-level:** Low-level: pure constexpr, no verbs.
- **Cost:** Cost: none.
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** none.
- **Source:** —
- **Since:** build 11300839

## `dota::ui::Color::Hp`

```cpp
static constexpr dota::Color Hp() noexcept { return {90, 220, 110, 255}; }
```

- **What:** What: health values and health bars.
- **Low-level:** Low-level: pure constexpr, no verbs.
- **Cost:** Cost: none.
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** none.
- **Source:** —
- **Since:** build 11300839

## `dota::ui::Color::Range`

```cpp
static constexpr dota::Color Range() noexcept { return {120, 200, 255, 200}; }
```

- **What:** What: range rings and reachable-zone outlines.
- **Low-level:** Low-level: pure constexpr, no verbs.
- **Cost:** Cost: none.
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** none.
- **Source:** —
- **Since:** build 11300839

## `dota::ui::Color::Gold`

```cpp
static constexpr dota::Color Gold() noexcept { return {255, 215, 0, 255}; }
```

- **What:** What: gold / economy readouts.
- **Low-level:** Low-level: pure constexpr, no verbs.
- **Cost:** Cost: none.
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** none.
- **Source:** —
- **Since:** build 11300839

## `dota::ui::Color::Text`

```cpp
static constexpr dota::Color Text() noexcept { return {235, 235, 235, 255}; }
```

- **What:** What: primary text on panels.
- **Low-level:** Low-level: pure constexpr, no verbs.
- **Cost:** Cost: none.
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** none.
- **Source:** —
- **Since:** build 11300839

## `dota::ui::Color::TextDim`

```cpp
static constexpr dota::Color TextDim() noexcept {
```

- **What:** What: secondary / dimmed text.
- **Low-level:** Low-level: pure constexpr, no verbs.
- **Cost:** Cost: none.
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** none.
- **Source:** —
- **Since:** build 11300839

## `dota::ui::Color::PanelBg`

```cpp
static constexpr dota::Color PanelBg() noexcept {
```

- **What:** What: panel background fill.
- **Low-level:** Low-level: pure constexpr, no verbs.
- **Cost:** Cost: none.
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** none.
- **Source:** —
- **Since:** build 11300839

## `dota::ui::Color::BarBg`

```cpp
static constexpr dota::Color BarBg() noexcept { return {0, 0, 0, 160}; }
```

- **What:** What: empty part of a bar behind the fill.
- **Low-level:** Low-level: pure constexpr, no verbs.
- **Cost:** Cost: none.
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** none.
- **Source:** —
- **Since:** build 11300839

## `dota::ui::Body`

```cpp
inline Render::FontHandle Font::Body() noexcept {
```

- **What:** What: load-once Body handle (definition; declared in ui::Font above).
- **Low-level:** Low-level: HotState<int32_t> cache + Render_LoadSystemFont verb on miss.
- **Cost:** Cost: one verb on first call, cached afterwards.
- **Thread:** Thread: any; 0 without host. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** one verb on first call, cached afterwards.
- **Source:** —
- **Since:** build 11300839

## `dota::ui::Mono`

```cpp
inline Render::FontHandle Font::Mono() noexcept {
```

- **What:** What: load-once Mono handle (definition; declared in ui::Font above).
- **Low-level:** Low-level: HotState<int32_t> cache + Render_LoadFont verb on miss.
- **Cost:** Cost: one verb on first call, cached afterwards.
- **Thread:** Thread: any; 0 without host. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** one verb on first call, cached afterwards.
- **Source:** —
- **Since:** build 11300839

## `dota::ui::CanvasProject`

```cpp
inline bool CanvasProject(Canvas c, Vec3 world, Vec2 &out) noexcept {
```

- **What:** What: project a world point to surface pixels (false when not drawable).
- **Low-level:** Low-level: WorldToScreen verb (World/Screen passthrough), Gui_WorldToMinimap.
- **Cost:** Cost: one verb.
- **Thread:** Thread: draw thread. Thread level: Draw
- **Unit:** —
- **Thread level:** Draw
- **Phase:** —
- **Price:** one verb.
- **Source:** —
- **Since:** build 11300839

## `dota::ui::CanvasDot`

```cpp
inline void CanvasDot(Canvas c, Vec3 world, Color col, float size_dp) noexcept {
```

- **What:** What: filled dot at a world point (all surfaces, size in dp).
- **Low-level:** Low-level: CanvasProject + Render_Circle2D (Screen passthrough keeps x/y).
- **Cost:** Cost: one project verb + one draw verb.
- **Thread:** Thread: draw thread. Thread level: Draw
- **Unit:** —
- **Thread level:** Draw
- **Phase:** —
- **Price:** one project verb + one draw verb.
- **Source:** —
- **Since:** build 11300839

## `dota::ui::CanvasText`

```cpp
inline void CanvasText(Canvas c, Vec3 world, std::string_view text, Color col, float size_dp) noexcept {
```

- **What:** What: text label at a world point (all surfaces, size in dp).
- **Low-level:** Low-level: CanvasProject + Render_Text with the Body font.
- **Cost:** Cost: one project verb + one draw verb.
- **Thread:** Thread: draw thread. Thread level: Draw
- **Unit:** —
- **Thread level:** Draw
- **Phase:** —
- **Price:** one project verb + one draw verb.
- **Source:** —
- **Since:** build 11300839

## `dota::ui::CanvasCircle`

```cpp
inline void CanvasCircle(Canvas c, Vec3 center, Distance radius, Color col, float thickness_dp) noexcept {
```

- **What:** What: circle of game radius (all surfaces, thickness in dp).
- **Low-level:** Low-level: Render_Circle3D on World; projected two-point radius + Circle2D
- **Cost:** Cost: up to two project verbs + one draw verb.
- **Thread:** Thread: draw thread. Thread level: Draw
- **Unit:** —
- **Thread level:** Draw
- **Phase:** —
- **Price:** up to two project verbs + one draw verb.
- **Source:** —
- **Since:** build 11300839

## `dota::ui::CanvasLine`

```cpp
inline void CanvasLine(Canvas c, Vec3 a, Vec3 b, Color col, float thickness_dp) noexcept {
```

- **What:** What: segment between two world points (all surfaces, thickness in dp).
- **Low-level:** Low-level: Render_Line3D on World; projected Render_Line2D otherwise.
- **Cost:** Cost: up to two project verbs + one draw verb.
- **Thread:** Thread: draw thread. Thread level: Draw
- **Unit:** —
- **Thread level:** Draw
- **Phase:** —
- **Price:** up to two project verbs + one draw verb.
- **Source:** —
- **Since:** build 11300839

## `dota::ui::Panel`

```cpp
inline void Panel(Vec2 pos_dp, Vec2 size_dp, std::string_view title, Color bg) noexcept {
```

- **What:** What: titled panel: background fill plus a title line (golden component 1).
- **Low-level:** Low-level: Render_FilledRect + Render_Text with the Body font; the DPI
- **Cost:** scale is read once and reused, so N dp values cost one ScreenSize verb. Cost: one ScreenSize verb + two draw verbs.
- **Thread:** Thread: draw thread. Thread level: Draw
- **Unit:** —
- **Thread level:** Draw
- **Phase:** —
- **Price:** one ScreenSize verb + two draw verbs.
- **Source:** —
- **Since:** build 11300839

## `dota::ui::Bar`

```cpp
inline void Bar(Vec2 pos_dp, float width_dp, float frac_0_to_1, Color fill, Color bg) noexcept {
```

- **What:** What: horizontal fraction bar with background (golden component 2).
- **Low-level:** Low-level: two Render_FilledRect verbs (bg, then clamped fill); the DPI
- **Cost:** Cost: one ScreenSize verb + two draw verbs.
- **Thread:** Thread: draw thread. Thread level: Draw
- **Unit:** —
- **Thread level:** Draw
- **Phase:** —
- **Price:** one ScreenSize verb + two draw verbs.
- **Source:** —
- **Since:** build 11300839

## `dota::ui::Label`

```cpp
inline void Label(Vec2 pos_dp, std::string_view text, Color col, float size_dp) noexcept {
```

- **What:** What: screen-space text label (golden component 3).
- **Low-level:** Low-level: Render_Text with the Body font; the DPI scale is read once.
- **Cost:** Cost: one ScreenSize verb + one draw verb.
- **Thread:** Thread: draw thread. Thread level: Draw
- **Unit:** —
- **Thread level:** Draw
- **Phase:** —
- **Price:** one ScreenSize verb + one draw verb.
- **Source:** —
- **Since:** build 11300839

## `dota::ui::WorldRange`

```cpp
inline void WorldRange(Vec3 center, Distance radius, Color col) noexcept {
```

- **What:** What: range ring around a world point (golden component 4).
- **Low-level:** Low-level: Render_Circle3D with token thickness; the DPI scale is read once.
- **Cost:** Cost: one ScreenSize verb + one draw verb.
- **Thread:** Thread: draw thread. Thread level: Draw
- **Unit:** —
- **Thread level:** Draw
- **Phase:** —
- **Price:** one ScreenSize verb + one draw verb.
- **Source:** —
- **Since:** build 11300839

## `dota::ui::MinimapDot`

```cpp
inline void MinimapDot(Vec3 world, Color col, float size_dp) noexcept {
```

- **What:** What: minimap dot for a world point (golden component 5).
- **Low-level:** Low-level: Gui_WorldToMinimap + Render_Circle2D with token diameter; the
- **Cost:** Cost: one ScreenSize verb + one map verb + one draw verb.
- **Thread:** Thread: draw thread. Thread level: Draw
- **Unit:** —
- **Thread level:** Draw
- **Phase:** —
- **Price:** one ScreenSize verb + one map verb + one draw verb.
- **Source:** —
- **Since:** build 11300839

## `dota::ui::ui::HashBytes`

```cpp
inline uint64_t HashBytes(const void *p, size_t n) noexcept {
```

- **What:** What: FNV-1a over raw bytes (Effect dependency hashing).
- **Low-level:** Low-level: pure loop, no verbs.
- **Cost:** Cost: O(n) over the dependency snapshot.
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(n) over the dependency snapshot.
- **Source:** —
- **Since:** build 11300839

## `dota::ui::ui::Effect`

```cpp
template <typename Deps, typename Fn> void Effect(std::string_view key, const Deps &deps, Fn &&fn) {
```

- **What:** What: run fn once per dependency change, like a React effect (plan v3 A-14).
- **Low-level:** Low-level: FNV of the trivially-copyable Deps bytes vs a HotState<uint64_t>
- **Cost:** Cost: one hash + one HotState bind; fn cost only on change. Price: one hash + one HotState bind; fn cost only on change.
- **Thread:** Thread: any (draw thread for frame UI state). Thread level: Draw
- **Unit:** —
- **Thread level:** Draw
- **Phase:** —
- **Price:** one hash + one HotState bind; fn cost only on change.
- **Source:** —
- **Since:** build 11300839

## `dota::ui::NameHash`

```cpp
template <fn::FixedString Name> constexpr uint32_t NameHash() noexcept {
```

- **What:** What: hash a hotkey name at compile time (FNV-1a, matches dota::Hash).
- **Low-level:** Low-level: pure constexpr loop, no verbs.
- **Cost:** Cost: compile time only.
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** compile time only.
- **Source:** —
- **Since:** build 11300839

## `dota::ui::SharedBoard`

```cpp
inline HotState<Board> SharedBoard() {
```

- **What:** What: open the shared board cell (one bind per call).
- **Low-level:** Low-level: HotState<Board> over "fentanyl.hotkey_board.v1".
- **Cost:** Cost: one HotState bind per call.
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** one HotState bind per call.
- **Source:** —
- **Since:** build 11300839

## `dota::ui::OwnerToken`

```cpp
inline uint64_t OwnerToken() noexcept {
```

- **What:** What: owner id for board rows, stable across InitCompatHost.
- **Low-level:** Low-level: the host token when set; before InitCompatHost (token is 0 for
- **Cost:** Cost: none.
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** none.
- **Source:** —
- **Since:** build 11300839

## `dota::ui::Register`

```cpp
inline uint32_t Register(uint64_t owner, uint32_t name, int32_t vk, uint8_t mode) noexcept {
```

- **What:** What: publish (owner, name) -> (vk, mode); re-registration updates in place.
- **Low-level:** Low-level: linear scan of the 24 shared slots, no verbs beyond the bind.
- **Cost:** Cost: one bind + O(24) scan.
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** one bind + O(24) scan.
- **Source:** —
- **Since:** build 11300839

## `dota::ui::Unregister`

```cpp
inline void Unregister(uint64_t owner, uint32_t name) noexcept {
```

- **What:** What: withdraw a binding (RAII Hotkey dtor, plugin unload path).
- **Low-level:** Low-level: linear scan of the 24 shared slots, no verbs beyond the bind.
- **Cost:** Cost: one bind + O(24) scan.
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** one bind + O(24) scan.
- **Source:** —
- **Since:** build 11300839

## `dota::ui::ConflictsInto`

```cpp
inline uint32_t ConflictsInto(int32_t vk, Slot *out, uint32_t cap) noexcept {
```

- **What:** What: copy every binding on vk into caller storage (conflict = >1 row, or
- **Low-level:** Low-level: linear scan of the 24 shared slots, no verbs beyond the bind.
- **Cost:** Cost: one bind + O(24) scan.
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** one bind + O(24) scan.
- **Source:** —
- **Since:** build 11300839

## `dota::ui::ConflictCount`

```cpp
inline uint32_t ConflictCount(int32_t vk) noexcept {
```

- **What:** What: how many bindings claim vk (0/1 = free, >=2 = conflict to resolve in
- **Low-level:** Low-level: full scan of the 24 shared slots, no verbs beyond the bind.
- **Cost:** Cost: one bind + O(24) scan.
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** one bind + O(24) scan.
- **Source:** —
- **Since:** build 11300839

## `dota::ui::ui::StreamerCell`

```cpp
inline HotState<StreamerState> StreamerCell() {
```

- **What:** What: open the shared streamer cell (one bind per call).
- **Low-level:** Low-level: HotState<StreamerState> over "fentanyl.streamer.v1".
- **Cost:** Cost: one HotState bind per call.
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** one HotState bind per call.
- **Source:** —
- **Since:** build 11300839

## `dota::ui::ui::StreamerEnabled`

```cpp
inline bool StreamerEnabled() noexcept { return StreamerCell().Get().enabled != 0; }
```

- **What:** What: true while streamer mode hides selected layers (M-15).
- **Low-level:** Low-level: HotState cell read, no draw verbs.
- **Cost:** Cost: one bind.
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** one bind.
- **Source:** —
- **Since:** build 11300839

## `dota::ui::ui::SetStreamerEnabled`

```cpp
inline void SetStreamerEnabled(bool on) noexcept {
```

- **What:** What: switch streamer mode on/off (menu toggle target).
- **Low-level:** Low-level: HotState cell write, no draw verbs.
- **Cost:** Cost: one bind + plain store.
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** one bind + plain store.
- **Source:** —
- **Since:** build 11300839

## `dota::ui::ui::LayerHidden`

```cpp
inline bool LayerHidden(Layer l) noexcept {
```

- **What:** What: true while the layer is hidden by streamer mode.
- **Low-level:** Low-level: one HotState cell bind (no draw verbs); same one-bind-per-call
- **Cost:** Cost: one bind.
- **Thread:** Thread: draw thread (checked inside LayerScope). Thread level: Draw
- **Unit:** —
- **Thread level:** Draw
- **Phase:** —
- **Price:** one bind.
- **Source:** —
- **Since:** build 11300839

## `dota::ui::ui::SetLayerHidden`

```cpp
inline void SetLayerHidden(Layer l, bool hidden) noexcept {
```

- **What:** What: hide/show one layer under streamer mode (menu toggle target).
- **Low-level:** Low-level: HotState cell read-modify-write, no draw verbs.
- **Cost:** Cost: one bind.
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** one bind.
- **Source:** —
- **Since:** build 11300839

## `dota::ui::ui::LayerScope`

```cpp
template <typename Fn> void LayerScope(Layer l, Fn &&fn) {
```

- **What:** What: draw body unless streamer mode hides the layer (M-15 middleware:
- **Low-level:** Low-level: LayerHidden check (one HotState bind, no draw verbs), then fn;
- **Cost:** Cost: one bind per call; fn cost only when drawn. Price: one bind per call; fn cost only when drawn.
- **Thread:** Thread: draw thread. Thread level: Draw
- **Unit:** —
- **Thread level:** Draw
- **Phase:** —
- **Price:** one bind per call; fn cost only when drawn.
- **Source:** —
- **Since:** build 11300839

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../paradigms.md) · [изменения](CHANGES.md). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).