# API: `sdk/include/dota/spaces.hpp`

## `dota::Project::ToScreen`

```cpp
inline std::optional<ScreenPos> ToScreen(WorldPos wp) noexcept {
```

- **What:** проецирует мировую точку на экран (пусто, когда точка не видима).
- **Low-level:** один Render_WorldToScreen verb; без API или верба — пусто.
- **Cost:** один верб, без аллокаций и блокировок.
- **Thread:** draw thread.
- **Unit:** —
- **Thread level:** Draw
- **Phase:** —
- **Price:** Cheap — один верб, без аллокаций и блокировок.
- **Source:** —
- **Since:** —

## `dota::Project::ToWorld`

```cpp
inline WorldPos ToWorld(MinimapPos mp) noexcept {
```

- **What:** переводит точку миникарты в мировые координаты.
- **Low-level:** один Gui_MinimapToWorld verb; без API или верба — нулевая точка.
- **Cost:** один верб, без аллокаций и блокировок.
- **Thread:** draw thread.
- **Unit:** —
- **Thread level:** Draw
- **Phase:** —
- **Price:** Cheap — один верб, без аллокаций и блокировок.
- **Source:** —
- **Since:** —

## `dota::Project::ToMinimap`

```cpp
inline MinimapPos ToMinimap(WorldPos wp) noexcept {
```

- **What:** переводит мировую точку в координаты миникарты.
- **Low-level:** один Gui_WorldToMinimap verb; без API или верба — нулевая точка.
- **Cost:** один верб, без аллокаций и блокировок.
- **Thread:** draw thread.
- **Unit:** —
- **Thread level:** Draw
- **Phase:** —
- **Price:** Cheap — один верб, без аллокаций и блокировок.
- **Source:** —
- **Since:** —

## `dota::WorldVec::Dot`

```cpp
constexpr float Dot(WorldVec o) const noexcept {
```

- **What:** скалярное произведение в плоскости карты (2D: Dot(v,v) == LengthSqr(v); 3D — Dot3D).
- **Low-level:** чистое чтение полей, ни во что не lowers.
- **Cost:** без аллокаций; регистры.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — без аллокаций; регистры.
- **Source:** —
- **Since:** —

## `dota::WorldVec::Dot3D`

```cpp
constexpr float Dot3D(WorldVec o) const noexcept {
```

- **What:** полное 3D скалярное произведение (с учётом высоты).
- **Low-level:** чистое чтение полей, ни во что не lowers.
- **Cost:** без аллокаций; регистры.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — без аллокаций; регистры.
- **Source:** —
- **Since:** —

## `dota::WorldVec::LengthSqr`

```cpp
constexpr float LengthSqr() const noexcept { return x * x + y * y; }
```

- **What:** квадрат плоской 2D-длины (для сравнений без корня; LengthSqr == Length()² при любом z; 3D-квадрат — LengthSqr3D).
- **Low-level:** чистое чтение полей, ни во что не lowers.
- **Cost:** без аллокаций; регистры.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — без аллокаций; регистры.
- **Source:** —
- **Since:** —

## `dota::WorldVec::LengthSqr3D`

```cpp
constexpr float LengthSqr3D() const noexcept {
```

- **What:** квадрат полной 3D-длины (с учётом высоты; LengthSqr3D == Length3D()²; для игровых дистанций используйте LengthSqr).
- **Low-level:** чистое чтение полей, ни во что не lowers.
- **Cost:** без аллокаций; регистры.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — без аллокаций; регистры.
- **Source:** —
- **Since:** —

## `dota::WorldVec::Length`

```cpp
Distance Length() const noexcept {
```

- **What:** длина смещения в юнитах карты (плоская 2D: игровые дистанции плоские, как Dist; Delta(a, b).Length() == Dist(a, b) при любом z).
- **Low-level:** std::hypot, ни во что не lowers.
- **Cost:** без аллокаций; один корень.
- **Thread:** any.
- **Unit:** Distance (тип возврата)
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — без аллокаций; один корень.
- **Source:** —
- **Since:** —

## `dota::WorldVec::Length2D`

```cpp
Distance Length2D() const noexcept { return Length(); }
```

- **What:** 2D-длина смещения в юнитах карты (игровые дистанции плоские).
- **Low-level:** std::hypot, ни во что не lowers.
- **Cost:** без аллокаций; один корень.
- **Thread:** any.
- **Unit:** Distance (тип возврата)
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — без аллокаций; один корень.
- **Source:** —
- **Since:** —

## `dota::WorldVec::Length3D`

```cpp
Distance Length3D() const noexcept {
```

- **What:** полная 3D-длина смещения (с учётом высоты; для игровых дистанций используйте Length()).
- **Low-level:** std::hypot, ни во что не lowers.
- **Cost:** без аллокаций; один корень.
- **Thread:** any.
- **Unit:** Distance (тип возврата)
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — без аллокаций; один корень.
- **Source:** —
- **Since:** —

## `dota::Delta`

```cpp
inline WorldVec Delta(WorldPos a, WorldPos b) noexcept {
```

- **What:** смещение от a к b (точка минус точка даёт вектор).
- **Low-level:** чистая арифметика, ни во что не lowers.
- **Cost:** без аллокаций; регистры.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — без аллокаций; регистры.
- **Source:** —
- **Since:** —

## `dota::Dist`

```cpp
inline Distance Dist(WorldPos a, WorldPos b) noexcept {
```

- **What:** игровая дистанция между точками в юнитах (2D, как Dist2D).
- **Low-level:** std::hypot, ни во что не lowers.
- **Cost:** без аллокаций; один корень.
- **Thread:** any.
- **Unit:** Distance (тип возврата)
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — без аллокаций; один корень.
- **Source:** —
- **Since:** —

## `dota::DistToSegment`

```cpp
inline Distance DistToSegment(WorldPos p, WorldPos a, WorldPos b) noexcept {
```

- **What:** дистанция от точки до отрезка [a, b] в юнитах (2D).
- **Low-level:** проекция detail_geom::ClosestOnSegment + Dist, ни во что не lowers.
- **Cost:** без аллокаций; арифметика и один корень.
- **Thread:** any.
- **Unit:** Distance (тип возврата)
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — без аллокаций; арифметика и один корень.
- **Source:** —
- **Since:** —

## `dota::DistToPath`

```cpp
inline Distance DistToPath(WorldPos p, std::span<const WorldPos> path) noexcept {
```

- **What:** дистанция от точки до ломаного пути в юнитах (минимум по сегментам; пустой путь — Distance{-1} «неизвестно/недостижимо», как CalcDistanceBetweenEntityOBB без геометрии; одна точка — Dist до неё).
- **Low-level:** цикл по сегментам поверх DistToSegment, ни во что не lowers.
- **Cost:** без аллокаций; O(n) корней по числу сегментов.
- **Thread:** any.
- **Unit:** Distance (тип возврата)
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — без аллокаций; O(n) корней по числу сегментов.
- **Source:** —
- **Since:** —

## `dota::FnFormat`

```cpp
template <typename S> requires ::fn::FmtSink<S> void FnFormat(S &sb, int, const WorldPos &p) {
```

- **What:** checked-format output (стиль units.hpp): "{}" печатает "(x, y, z)".
- **Low-level:** Append/AppendFloatFmt на fn::FmtSink; без вербов и аллокаций.
- **Cost:** без аллокаций; только форматирование чисел.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — без аллокаций; только форматирование чисел.
- **Source:** —
- **Since:** —

## `dota::FnFormat`

```cpp
template <typename S> requires ::fn::FmtSink<S> void FnFormat(S &sb, int, const WorldVec &v) {
```

- **What:** checked-format output вектора (тот же вид "(x, y, z)", что у WorldPos).
- **Low-level:** Append/AppendFloatFmt на fn::FmtSink; без вербов и аллокаций.
- **Cost:** без аллокаций; только форматирование чисел.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — без аллокаций; только форматирование чисел.
- **Source:** —
- **Since:** —

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../choose-style.md) · [изменения](CHANGES.md). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).