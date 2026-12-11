# API: `sdk/include/dota/monitors.hpp`

## `dota::monitors::CCamp::Tier`

```cpp
constexpr Enum::CampTier Tier() const noexcept { return static_cast<Enum::CampTier>(tier); }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::monitors::CCamp::IsSmall`

```cpp
constexpr bool IsSmall() const noexcept { return Tier() == Enum::CampTier::Small; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::monitors::CCamp::IsMedium`

```cpp
constexpr bool IsMedium() const noexcept { return Tier() == Enum::CampTier::Medium; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::monitors::CCamp::IsLarge`

```cpp
constexpr bool IsLarge() const noexcept { return Tier() == Enum::CampTier::Large; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::monitors::CCamp::IsAncient`

```cpp
constexpr bool IsAncient() const noexcept { return Tier() == Enum::CampTier::Ancient; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::monitors::CCamp::DistanceTo`

```cpp
Distance DistanceTo(Vector pt) const noexcept { return Distance{pos.Dist2D(pt)}; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::monitors::CCamp::DistanceTo`

```cpp
Distance DistanceTo(CEntity ent) const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::monitors::TeleportInfo::Remaining`

```cpp
float Remaining() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::monitors::GetRoshanStatus`

```cpp
inline RoshanStatus GetRoshanStatus() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::monitors::GetActiveTeleportsInto`

```cpp
inline size_t GetActiveTeleportsInto(std::span<TeleportInfo> out) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::monitors::GetActiveTeleportsStream`

```cpp
inline fn::Vec<TeleportInfo, 16> GetActiveTeleportsStream() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::monitors::deprecated`

```cpp
[[deprecated( )]] inline std::span<const TeleportInfo> GetActiveTeleports() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::monitors::GetNeutralCampsInto`

```cpp
inline size_t GetNeutralCampsInto(std::span<CCamp> out) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::monitors::GetNeutralCampsStream`

```cpp
inline fn::Vec<CCamp, 32> GetNeutralCampsStream() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::monitors::deprecated`

```cpp
[[deprecated( )]] inline std::span<const CCamp> GetNeutralCamps() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
