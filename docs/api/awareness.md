# API: `sdk/include/dota/awareness.hpp`

## `dota::awareness::LastSeenInfo::TimeSinceSeen`

```cpp
constexpr Duration TimeSinceSeen() const noexcept { return Duration{fow_duration}; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::awareness::LastSeenInfo::MaxPossibleRadius`

```cpp
constexpr Distance MaxPossibleRadius() const noexcept { return Distance{max_reach_radius}; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::awareness::LastSeenInfo::Hero`

```cpp
constexpr CHero Hero() const noexcept { return CHero(hero); }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::awareness::LastSeen`

```cpp
inline fn::Option<LastSeenInfo> LastSeen(CEntity hero) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::awareness::EstimatedCooldown`

```cpp
inline Duration EstimatedCooldown(CAbility abil) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::awareness::IsConfirmedRealHero`

```cpp
inline bool IsConfirmedRealHero(CEntity hero) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::awareness::IsSuspectedIllusion`

```cpp
inline bool IsSuspectedIllusion(CEntity hero) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
