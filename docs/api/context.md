# API: `sdk/include/dota/context.hpp`

## `dota::ctx::Me`

```cpp
inline CHero Me() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::ctx::TempestDouble`

```cpp
inline CHero TempestDouble() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::ctx::Player`

```cpp
inline CPlayer Player() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::ctx::Courier`

```cpp
inline CCourier Courier() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::ctx::InGame`

```cpp
inline bool InGame() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::ctx::Time`

```cpp
inline float Time() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::ctx::DotaTime`

```cpp
inline float DotaTime(bool pregame = false, bool negative = false) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::ctx::Ping`

```cpp
inline float Ping() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::ctx::HalfPing`

```cpp
inline float HalfPing() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::ctx::IsDaytime`

```cpp
inline bool IsDaytime() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::ctx::Enemies`

```cpp
inline UnitStream<CHero, 32> Enemies() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::ctx::EnemiesAll`

```cpp
inline UnitStream<CHero, 32> EnemiesAll() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::ctx::EnemiesInRadius`

```cpp
inline UnitStream<CHero, 32> EnemiesInRadius(Distance radius, Vector center) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::ctx::EnemiesInRadius`

```cpp
inline UnitStream<CHero, 32> EnemiesInRadius(Distance radius) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::ctx::Allies`

```cpp
inline UnitStream<CHero, 32> Allies() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::ctx::AlliesInRadius`

```cpp
inline UnitStream<CHero, 32> AlliesInRadius(Distance radius, Vector center) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::ctx::AlliesInRadius`

```cpp
inline UnitStream<CHero, 32> AlliesInRadius(Distance radius) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::ctx::CreepsInRadius`

```cpp
inline UnitStream<CNPC, 64> CreepsInRadius(Distance radius, Vector center) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::ctx::CreepsInRadius`

```cpp
inline UnitStream<CNPC, 64> CreepsInRadius(Distance radius) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::ctx::EnemyCreepsInRadius`

```cpp
inline UnitStream<CNPC, 64> EnemyCreepsInRadius(Distance radius) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::ctx::AllyCreepsInRadius`

```cpp
inline UnitStream<CNPC, 64> AllyCreepsInRadius(Distance radius) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::ctx::SelectTarget`

```cpp
inline fn::Option<CHero> SelectTarget( Distance range, combat::TargetPriority prio = combat::TargetPriority::LowestEffectiveHp) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::ctx::Orders::Submit`

```cpp
inline bool Submit( const OrderEvent& ev, Enum::OrderPriority prio = Enum::OrderPriority::StandardCast, uint32_t ttl_ms = detail::kDefaultOrderTtlMs) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::ctx::Orders::MoveTo`

```cpp
inline bool MoveTo( Vector pos, Enum::OrderPriority prio = Enum::OrderPriority::Move, bool queue = false) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::ctx::Orders::AttackMove`

```cpp
inline bool AttackMove(Vector pos, bool queue = false) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::ctx::Orders::Attack`

```cpp
inline bool Attack( const CNPC& target, Enum::OrderPriority prio = Enum::OrderPriority::Patrol, bool queue = false) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::ctx::Orders::Hold`

```cpp
inline bool Hold(Enum::OrderPriority prio = Enum::OrderPriority::Hold, bool queue = false) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::ctx::Orders::CastNoTarget`

```cpp
inline bool CastNoTarget( const CAbility& ab, Enum::OrderPriority prio = Enum::OrderPriority::StandardCast, bool queue = false) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::ctx::Orders::CastPosition`

```cpp
inline bool CastPosition( const CAbility& ab, Vector pos, Enum::OrderPriority prio = Enum::OrderPriority::StandardCast, bool queue = false) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::ctx::Orders::CastTarget`

```cpp
inline bool CastTarget( const CAbility& ab, const CNPC& target, Enum::OrderPriority prio = Enum::OrderPriority::StandardCast, bool queue = false) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::ctx::Orders::CastSmart`

```cpp
inline bool CastSmart( const CAbility& ab, const CNPC& target, Enum::OrderPriority prio = Enum::OrderPriority::StandardCast, bool queue = false) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
