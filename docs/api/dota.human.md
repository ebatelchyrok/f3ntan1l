# API: `sdk/include/dota/human.hpp`

## `dota::human::ReadyOrWhy`

```cpp
template <typename SpellT> inline CastError ReadyOrWhy(const SpellT &spell, const CNPC &caster, const CNPC &target) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::human::CanCastOn`

```cpp
template <typename SpellT> inline fn::Result<bool, CastError> CanCastOn(const SpellT &spell, const CNPC &caster, const CNPC &target) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::human::BestByOption`

```cpp
template <typename T, size_t Cap, typename ScoreFn> inline fn::Option<T> BestByOption(const UnitStream<T, Cap> &stream, ScoreFn &&score) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::human::BestByOption`

```cpp
template <typename T, size_t Cap, typename ScoreFn> inline fn::Option<T> BestByOption(const ObjectStream<T, Cap> &stream, ScoreFn &&score) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::human::InRangeOf`

```cpp
inline bool InRangeOf(const CNPC &me, Vector pos, Distance range) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::human::InRangeOf`

```cpp
inline bool InRangeOf(const CNPC &me, const CEntity &other, Distance range) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::human::ExactScoreOf`

```cpp
inline fn::Option<int32_t> ExactScoreOf(Enum::TeamNum team) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::human::ExactScoreOf`

```cpp
inline fn::Option<int32_t> ExactScoreOf(const Team &team) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::human::ExactHeroKillsOf`

```cpp
inline fn::Option<int32_t> ExactHeroKillsOf(Enum::TeamNum team) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::human::ExactTowerKillsOf`

```cpp
inline fn::Option<int32_t> ExactTowerKillsOf(Enum::TeamNum team) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::human::ExactBarracksKillsOf`

```cpp
inline fn::Option<int32_t> ExactBarracksKillsOf(Enum::TeamNum team) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::human::BreakShield`

```cpp
inline play::CastStep BreakShield(CHero me, const CNPC &target, Enum::OrderPriority prio = Enum::OrderPriority::ComboCast) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::human::OrbwalkTick`

```cpp
inline combat::Orbwalker::Action OrbwalkTick(OrbwalkerState &walker, CHero hero, CNPC target, WorldPos kite_pos) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::human::DirectAttack`

```cpp
inline void DirectAttack(CNPC me, const CNPC &target, Enum::OrderPriority prio = Enum::OrderPriority::StandardCast) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::human::DirectMove`

```cpp
inline void DirectMove(CNPC me, Vector pos, Enum::OrderPriority prio = Enum::OrderPriority::Move) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::human::ArbitratedAttack`

```cpp
inline bool ArbitratedAttack(CEntity issuer, CEntity target, Hash32 tag = 0) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::human::ArbitratedMove`

```cpp
inline bool ArbitratedMove(CEntity issuer, Vector pos, Hash32 tag = 0) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::human::WorldCircle`

```cpp
inline void WorldCircle(Vector center, Distance radius, Color col, float thickness = 1.5f) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::human::WorldLine`

```cpp
inline void WorldLine(Vector a, Vector b, Color col, float thickness = 1.5f) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::human::ScreenText`

```cpp
inline void ScreenText(Vec2 pos, std::string_view text, Color col, float size = 14.0f) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::human::ScreenPosOf`

```cpp
inline fn::Option<Vec2> ScreenPosOf(Vector world) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::human::MinimapLine`

```cpp
inline void MinimapLine(Vector from, Vector to, Color col, float thickness = 2.0f) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::human::MinimapDot`

```cpp
inline void MinimapDot(Vector at, Color col, float size = 6.0f) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::human::HeroesInto`

```cpp
inline size_t HeroesInto(std::span<CHero> out) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::human::HeroesValue`

```cpp
inline UnitStream<CHero, 32> HeroesValue() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::human::EnemiesInto`

```cpp
inline size_t EnemiesInto(CNPC me, std::span<CNPC> out, Distance radius) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::Humanizer::IsInServerCameraBounds`

```cpp
inline bool IsInServerCameraBounds(Vector pos) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::Humanizer::GetServerCameraPos`

```cpp
inline Vector GetServerCameraPos() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::Humanizer::GetServerCursorPos`

```cpp
inline Vector GetServerCursorPos() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::Humanizer::IsSafeTarget`

```cpp
inline bool IsSafeTarget(CEntity ent) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::Humanizer::IsSafeToCastOrder`

```cpp
inline bool IsSafeToCastOrder() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::Humanizer::OrdersCanBeCastedThisTick`

```cpp
inline int32_t OrdersCanBeCastedThisTick() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../choose-style.md) · [изменения](CHANGES.md). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).