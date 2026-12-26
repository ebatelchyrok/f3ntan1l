# API: `sdk/include/dota/ui_canvas.hpp`

## `dota::ui::Dp`

```cpp
inline float Dp(float dp) noexcept { return dp * DpiScale(); }
```

- **What:** scale a dp/device-independent size to physical pixels.
- **Low-level:** 
- **Cost:** one verb when the host is present, else pure arithmetic.
- **Thread:** any (draw thread for real sizes).
- **Unit:** —
- **Thread level:** Draw
- **Phase:** —
- **Price:** Cheap — one verb when the host is present, else pure arithmetic.
- **Source:** —
- **Since:** —

## `dota::ui::Font::Body`

```cpp
static Render::FontHandle Body() noexcept;
```

- **What:** proportional UI font for labels and panels.
- **Low-level:** 
- **Cost:** one verb on first call, cached afterwards.
- **Thread:** any; 0 without host.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — one verb on first call, cached afterwards.
- **Source:** —
- **Since:** —

## `dota::ui::Font::Mono`

```cpp
static Render::FontHandle Mono() noexcept;
```

- **What:** monospace font for numbers, timers and debug readouts.
- **Low-level:** 
- **Cost:** one verb on first call, cached afterwards.
- **Thread:** any; 0 without host.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — one verb on first call, cached afterwards.
- **Source:** —
- **Since:** —

## `dota::ui::Color::Danger`

```cpp
static constexpr dota::Color Danger() noexcept { return {255, 60, 70, 255}; }
```

- **What:** enemy action / failure (kill window, incoming damage).
- **Low-level:** 
- **Cost:** none.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** none.
- **Source:** —
- **Since:** —

## `dota::ui::Color::Ally`

```cpp
static constexpr dota::Color Ally() noexcept { return {90, 220, 130, 255}; }
```

- **What:** allied / safe action.
- **Low-level:** 
- **Cost:** none.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** none.
- **Source:** —
- **Since:** —

## `dota::ui::Color::Enemy`

```cpp
static constexpr dota::Color Enemy() noexcept { return {255, 90, 90, 255}; }
```

- **What:** enemy unit or hostile intent marker.
- **Low-level:** 
- **Cost:** none.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** none.
- **Source:** —
- **Since:** —

## `dota::ui::Color::Mana`

```cpp
static constexpr dota::Color Mana() noexcept { return {90, 160, 255, 255}; }
```

- **What:** mana values and mana bars.
- **Low-level:** 
- **Cost:** none.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** none.
- **Source:** —
- **Since:** —

## `dota::ui::Color::Hp`

```cpp
static constexpr dota::Color Hp() noexcept { return {90, 220, 110, 255}; }
```

- **What:** health values and health bars.
- **Low-level:** 
- **Cost:** none.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** none.
- **Source:** —
- **Since:** —

## `dota::ui::Color::Range`

```cpp
static constexpr dota::Color Range() noexcept { return {120, 200, 255, 200}; }
```

- **What:** range rings and reachable-zone outlines.
- **Low-level:** 
- **Cost:** none.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** none.
- **Source:** —
- **Since:** —

## `dota::ui::Color::Gold`

```cpp
static constexpr dota::Color Gold() noexcept { return {255, 215, 0, 255}; }
```

- **What:** gold / economy readouts.
- **Low-level:** 
- **Cost:** none.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** none.
- **Source:** —
- **Since:** —

## `dota::ui::Color::Text`

```cpp
static constexpr dota::Color Text() noexcept { return {235, 235, 235, 255}; }
```

- **What:** primary text on panels.
- **Low-level:** 
- **Cost:** none.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** none.
- **Source:** —
- **Since:** —

## `dota::ui::Color::TextDim`

```cpp
static constexpr dota::Color TextDim() noexcept {
```

- **What:** secondary / dimmed text.
- **Low-level:** 
- **Cost:** none.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** none.
- **Source:** —
- **Since:** —

## `dota::ui::Color::PanelBg`

```cpp
static constexpr dota::Color PanelBg() noexcept {
```

- **What:** panel background fill.
- **Low-level:** 
- **Cost:** none.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** none.
- **Source:** —
- **Since:** —

## `dota::ui::Color::BarBg`

```cpp
static constexpr dota::Color BarBg() noexcept { return {0, 0, 0, 160}; }
```

- **What:** empty part of a bar behind the fill.
- **Low-level:** 
- **Cost:** none.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** none.
- **Source:** —
- **Since:** —

## `dota::ui::Body`

```cpp
inline Render::FontHandle Font::Body() noexcept {
```

- **What:** load-once Body handle (definition; declared in ui::Font above).
- **Low-level:** 
- **Cost:** one verb on first call, cached afterwards.
- **Thread:** any; 0 without host.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — one verb on first call, cached afterwards.
- **Source:** —
- **Since:** —

## `dota::ui::Mono`

```cpp
inline Render::FontHandle Font::Mono() noexcept {
```

- **What:** load-once Mono handle (definition; declared in ui::Font above).
- **Low-level:** 
- **Cost:** one verb on first call, cached afterwards.
- **Thread:** any; 0 without host.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — one verb on first call, cached afterwards.
- **Source:** —
- **Since:** —

## `dota::CanvasProject`

```cpp
inline bool CanvasProject(Canvas c, Vec3 world, Vec2 &out) noexcept {
```

- **What:** project a world point to surface pixels (false when not drawable).
- **Low-level:** 
- **Cost:** one verb.
- **Thread:** draw thread.
- **Unit:** —
- **Thread level:** Draw
- **Phase:** —
- **Price:** Cheap — one verb.
- **Source:** —
- **Since:** —

## `dota::CanvasDot`

```cpp
inline void CanvasDot(Canvas c, Vec3 world, Color col, float size_dp) noexcept {
```

- **What:** filled dot at a world point (all surfaces, size in dp).
- **Low-level:** 
- **Cost:** one project verb + one draw verb.
- **Thread:** draw thread.
- **Unit:** —
- **Thread level:** Draw
- **Phase:** —
- **Price:** Cheap — one project verb + one draw verb.
- **Source:** —
- **Since:** —

## `dota::CanvasText`

```cpp
inline void CanvasText(Canvas c, Vec3 world, std::string_view text, Color col, float size_dp) noexcept {
```

- **What:** text label at a world point (all surfaces, size in dp).
- **Low-level:** 
- **Cost:** one project verb + one draw verb.
- **Thread:** draw thread.
- **Unit:** —
- **Thread level:** Draw
- **Phase:** —
- **Price:** Cheap — one project verb + one draw verb.
- **Source:** —
- **Since:** —

## `dota::CanvasCircle`

```cpp
inline void CanvasCircle(Canvas c, Vec3 center, Distance radius, Color col, float thickness_dp) noexcept {
```

- **What:** circle of game radius (all surfaces, thickness in dp).
- **Low-level:** 
- **Cost:** up to two project verbs + one draw verb.
- **Thread:** draw thread.
- **Unit:** —
- **Thread level:** Draw
- **Phase:** —
- **Price:** Cheap — up to two project verbs + one draw verb.
- **Source:** —
- **Since:** —

## `dota::CanvasLine`

```cpp
inline void CanvasLine(Canvas c, Vec3 a, Vec3 b, Color col, float thickness_dp) noexcept {
```

- **What:** segment between two world points (all surfaces, thickness in dp).
- **Low-level:** 
- **Cost:** up to two project verbs + one draw verb.
- **Thread:** draw thread.
- **Unit:** —
- **Thread level:** Draw
- **Phase:** —
- **Price:** Cheap — up to two project verbs + one draw verb.
- **Source:** —
- **Since:** —

## `dota::Panel`

```cpp
inline void Panel(Vec2 pos_dp, Vec2 size_dp, std::string_view title, Color bg) noexcept {
```

- **What:** titled panel: background fill plus a title line (golden component 1).
- **Low-level:** 
- **Cost:** one ScreenSize verb + two draw verbs.
- **Thread:** draw thread.
- **Unit:** —
- **Thread level:** Draw
- **Phase:** —
- **Price:** Cheap — one ScreenSize verb + two draw verbs.
- **Source:** —
- **Since:** —

## `dota::Bar`

```cpp
inline void Bar(Vec2 pos_dp, float width_dp, float frac_0_to_1, Color fill, Color bg) noexcept {
```

- **What:** horizontal fraction bar with background (golden component 2).
- **Low-level:** 
- **Cost:** one ScreenSize verb + two draw verbs.
- **Thread:** draw thread.
- **Unit:** —
- **Thread level:** Draw
- **Phase:** —
- **Price:** Cheap — one ScreenSize verb + two draw verbs.
- **Source:** —
- **Since:** —

## `dota::Label`

```cpp
inline void Label(Vec2 pos_dp, std::string_view text, Color col, float size_dp) noexcept {
```

- **What:** screen-space text label (golden component 3).
- **Low-level:** 
- **Cost:** one ScreenSize verb + one draw verb.
- **Thread:** draw thread.
- **Unit:** —
- **Thread level:** Draw
- **Phase:** —
- **Price:** Cheap — one ScreenSize verb + one draw verb.
- **Source:** —
- **Since:** —

## `dota::WorldRange`

```cpp
inline void WorldRange(Vec3 center, Distance radius, Color col) noexcept {
```

- **What:** range ring around a world point (golden component 4).
- **Low-level:** 
- **Cost:** one ScreenSize verb + one draw verb.
- **Thread:** draw thread.
- **Unit:** —
- **Thread level:** Draw
- **Phase:** —
- **Price:** Cheap — one ScreenSize verb + one draw verb.
- **Source:** —
- **Since:** —

## `dota::MinimapDot`

```cpp
inline void MinimapDot(Vec3 world, Color col, float size_dp) noexcept {
```

- **What:** minimap dot for a world point (golden component 5).
- **Low-level:** 
- **Cost:** one ScreenSize verb + one map verb + one draw verb.
- **Thread:** draw thread.
- **Unit:** —
- **Thread level:** Draw
- **Phase:** —
- **Price:** Cheap — one ScreenSize verb + one map verb + one draw verb.
- **Source:** —
- **Since:** —

## `dota::ui::HashBytes`

```cpp
inline uint64_t HashBytes(const void *p, size_t n) noexcept {
```

- **What:** FNV-1a over raw bytes (Effect dependency hashing).
- **Low-level:** 
- **Cost:** O(n) over the dependency snapshot.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Free — O(n) over the dependency snapshot.
- **Source:** —
- **Since:** —

## `dota::ui::Effect`

```cpp
template <typename Deps, typename Fn> void Effect(std::string_view key, const Deps &deps, Fn &&fn) {
```

- **What:** run fn once per dependency change, like a React effect (plan v3 A-14).
- **Low-level:** 
- **Cost:** one hash + one HotState bind; fn cost only on change.
- **Thread:** any (draw thread for frame UI state).
- **Unit:** —
- **Thread level:** Draw
- **Phase:** —
- **Price:** one hash + one HotState bind; fn cost only on change.
- **Source:** —
- **Since:** —

## `dota::hotkey::NameHash`

```cpp
template <fn::FixedString Name> constexpr uint32_t NameHash() noexcept {
```

- **What:** hash a hotkey name at compile time (FNV-1a, matches dota::Hash).
- **Low-level:** 
- **Cost:** compile time only.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** compile time only.
- **Source:** —
- **Since:** —

## `dota::hotkey::SharedBoard`

```cpp
inline HotState<Board> SharedBoard() {
```

- **What:** open the shared board cell (one bind per call).
- **Low-level:** 
- **Cost:** one HotState bind per call.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** one HotState bind per call.
- **Source:** —
- **Since:** —

## `dota::hotkey::OwnerToken`

```cpp
inline uint64_t OwnerToken() noexcept {
```

- **What:** owner id for board rows, stable across InitCompatHost.
- **Low-level:** 
- **Cost:** none.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** none.
- **Source:** —
- **Since:** —

## `dota::hotkey::Register`

```cpp
inline uint32_t Register(uint64_t owner, uint32_t name, int32_t vk, uint8_t mode) noexcept {
```

- **What:** publish (owner, name) -> (vk, mode); re-registration updates in place. Returns the slot index, or Board::kCap when the 24-slot board is full — the binding is then NOT visible to ConflictsInto/ConflictCount (Held/Pressed keep polling the key directly). Callers must check for kCap (Hotkey keeps the outcome in Registered() and retries on Rebind).
- **Low-level:** 
- **Cost:** one bind + O(24) scan.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** one bind + O(24) scan.
- **Source:** —
- **Since:** —

## `dota::hotkey::Unregister`

```cpp
inline void Unregister(uint64_t owner, uint32_t name) noexcept {
```

- **What:** withdraw a binding (RAII Hotkey dtor, plugin unload path).
- **Low-level:** 
- **Cost:** one bind + O(24) scan.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** one bind + O(24) scan.
- **Source:** —
- **Since:** —

## `dota::hotkey::ConflictsInto`

```cpp
inline uint32_t ConflictsInto(int32_t vk, Slot *out, uint32_t cap) noexcept {
```

- **What:** copy every binding on vk into caller storage (conflict = >1 row, or a row owned by someone else).
- **Low-level:** 
- **Cost:** one bind + O(24) scan.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** one bind + O(24) scan.
- **Source:** —
- **Since:** —

## `dota::hotkey::ConflictCount`

```cpp
inline uint32_t ConflictCount(int32_t vk) noexcept {
```

- **What:** how many bindings claim vk (0/1 = free, >=2 = conflict to resolve in the menu, plan v3 A-16).
- **Low-level:** 
- **Cost:** one bind + O(24) scan.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** one bind + O(24) scan.
- **Source:** —
- **Since:** —

## `dota::Hotkey::Registered`

```cpp
bool Registered() const noexcept { return registered_; }
```

- **What:** true while the binding owns a visible row on the shared board. A false here after construction means the board was full (Register hit kCap): Held/Pressed still poll the key, but ConflictsInto cannot see it until a Rebind republishes.
- **Low-level:** 
- **Cost:** none.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** none.
- **Source:** —
- **Since:** —

## `dota::Hotkey::Held`

```cpp
bool Held() const noexcept {
```

- **What:** true while the key is physically down.
- **Low-level:** 
- **Cost:** one verb.
- **Thread:** game/draw tick.
- **Unit:** —
- **Thread level:** Any
- **Phase:** game/draw tick.
- **Price:** Cheap — one verb.
- **Source:** —
- **Since:** —

## `dota::Hotkey::Pressed`

```cpp
bool Pressed() const noexcept {
```

- **What:** true on the tick the key went down (edge).
- **Low-level:** 
- **Cost:** one verb.
- **Thread:** game/draw tick.
- **Unit:** —
- **Thread level:** Any
- **Phase:** game/draw tick.
- **Price:** Cheap — one verb.
- **Source:** —
- **Since:** —

## `dota::Hotkey::Vk`

```cpp
int32_t Vk() const noexcept { return vk_; }
```

- **What:** live virtual-key code (menu remap target).
- **Low-level:** 
- **Cost:** none.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** none.
- **Source:** —
- **Since:** —

## `dota::Hotkey::Mode`

```cpp
uint8_t Mode() const noexcept { return mode_; }
```

- **What:** live behavior kind (0 hold, 1 toggle).
- **Low-level:** 
- **Cost:** none.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** none.
- **Source:** —
- **Since:** —

## `dota::Hotkey::Rebind`

```cpp
void Rebind(int32_t vk, uint8_t mode) noexcept {
```

- **What:** rebind to another key/mode and republish (user resolution path for a conflict the board surfaced; also retries a construction-time publish that hit a full board).
- **Low-level:** 
- **Cost:** one bind + O(24) scan.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** one bind + O(24) scan.
- **Source:** —
- **Since:** —

## `dota::Hotkey::Refresh`

```cpp
void Refresh(const fn::settings::Setting<fn::settings::Hotkey> &s) noexcept {
```

- **What:** pull the live value from a menu hotkey Setting (kind 4 widget) and republish when it changed (keys are settings, plan v3 A-16).
- **Low-level:** 
- **Cost:** up to two menu verbs + one bind + O(24) scan.
- **Thread:** any (poll on tick after BuildMenu).
- **Unit:** —
- **Thread level:** Any
- **Phase:** any (poll on tick after BuildMenu).
- **Price:** Cheap — up to two menu verbs + one bind + O(24) scan.
- **Source:** —
- **Since:** —

## `dota::ui::StreamerCell`

```cpp
inline HotState<StreamerState> StreamerCell() {
```

- **What:** open the shared streamer cell (one bind per call).
- **Low-level:** 
- **Cost:** one HotState bind per call.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** one HotState bind per call.
- **Source:** —
- **Since:** —

## `dota::ui::StreamerEnabled`

```cpp
inline bool StreamerEnabled() noexcept { return StreamerCell().Get().enabled != 0; }
```

- **What:** true while streamer mode hides selected layers (M-15).
- **Low-level:** 
- **Cost:** one bind.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** one bind.
- **Source:** —
- **Since:** —

## `dota::ui::SetStreamerEnabled`

```cpp
inline void SetStreamerEnabled(bool on) noexcept {
```

- **What:** switch streamer mode on/off (menu toggle target).
- **Low-level:** 
- **Cost:** one bind + plain store.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** one bind + plain store.
- **Source:** —
- **Since:** —

## `dota::ui::LayerHidden`

```cpp
inline bool LayerHidden(Layer l) noexcept {
```

- **What:** true while the layer is hidden by streamer mode.
- **Low-level:** 
- **Cost:** one bind.
- **Thread:** draw thread (checked inside LayerScope).
- **Unit:** —
- **Thread level:** Draw
- **Phase:** —
- **Price:** one bind.
- **Source:** —
- **Since:** —

## `dota::ui::SetLayerHidden`

```cpp
inline void SetLayerHidden(Layer l, bool hidden) noexcept {
```

- **What:** hide/show one layer under streamer mode (menu toggle target).
- **Low-level:** 
- **Cost:** one bind.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** one bind.
- **Source:** —
- **Since:** —

## `dota::ui::LayerScope`

```cpp
template <typename Fn> void LayerScope(Layer l, Fn &&fn) {
```

- **What:** draw body unless streamer mode hides the layer (M-15 middleware:
- **Low-level:** 
- **Cost:** one bind per call; fn cost only when drawn.
- **Thread:** draw thread.
- **Unit:** —
- **Thread level:** Draw
- **Phase:** —
- **Price:** one bind per call; fn cost only when drawn.
- **Source:** —
- **Since:** —

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../choose-style.md) · [изменения](CHANGES.md). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).