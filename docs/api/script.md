# API: `sdk/include/dota/script.hpp`

## `dota::script::Playing`

```cpp
inline bool Playing() noexcept { return Engine::IsInGame(); }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::script::Me`

```cpp
inline CHero Me() noexcept { return ::dota::Heroes::GetLocal(); }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::script::Time`

```cpp
inline float Time() noexcept { return GameRules::GetDOTATime(false, true); }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::script::Ping`

```cpp
inline Duration Ping() noexcept { return Duration{GameRules::GetPing()}; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::script::Tick`

```cpp
inline uint32_t Tick() noexcept { return GameRules::GetTick(); }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::script::EnemyHeroesNear`

```cpp
inline size_t EnemyHeroesNear(const CEntity &me, Distance radius) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::script::CastIfReady`

```cpp
template <class Spell, class Target> bool CastIfReady( const Spell &spell, const Target &target, Enum::OrderPriority prio = Enum::OrderPriority::ComboCast) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::script::CastAtIfReady`

```cpp
template <class Spell> bool CastAtIfReady( const Spell &spell, WorldPos pos, Enum::OrderPriority prio = Enum::OrderPriority::ComboCast) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::script::TriggerIfReady`

```cpp
template <class Spell> bool TriggerIfReady(const Spell &spell) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
