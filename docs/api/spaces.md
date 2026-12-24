# API: `sdk/include/dota/spaces.hpp`

## `dota::Project::ToScreen`

```cpp
inline std::optional<ScreenPos> ToScreen(WorldPos wp) noexcept {
```

- **What:** What: проецирует мировую точку на экран (пусто, когда точка не видима).
- **Low-level:** Low-level: один Render_WorldToScreen verb; без API или верба — пусто.
- **Cost:** Cost: один верб, без аллокаций и блокировок.
- **Thread:** Thread: draw thread.

## `dota::Project::ToWorld`

```cpp
inline WorldPos ToWorld(MinimapPos mp) noexcept {
```

- **What:** What: переводит точку миникарты в мировые координаты.
- **Low-level:** Low-level: один Gui_MinimapToWorld verb; без API или верба — нулевая точка.
- **Cost:** Cost: один верб, без аллокаций и блокировок.
- **Thread:** Thread: draw thread.

## `dota::Project::ToMinimap`

```cpp
inline MinimapPos ToMinimap(WorldPos wp) noexcept {
```

- **What:** What: переводит мировую точку в координаты миникарты.
- **Low-level:** Low-level: один Gui_WorldToMinimap verb; без API или верба — нулевая точка.
- **Cost:** Cost: один верб, без аллокаций и блокировок.
- **Thread:** Thread: draw thread.
