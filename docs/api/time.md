# API: `sdk/include/fn/time.hpp`

## `fn::HasClock`

```cpp
inline bool HasClock() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::NowSeconds`

```cpp
inline double NowSeconds() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Deadline::After`

```cpp
static Deadline After(double seconds) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Deadline::At`

```cpp
static constexpr Deadline At(double at_seconds) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Deadline::ExpiredAt`

```cpp
constexpr bool ExpiredAt(double now) const noexcept { return now >= at_; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Deadline::RemainingAt`

```cpp
constexpr double RemainingAt(double now) const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Deadline::Expired`

```cpp
bool Expired() const noexcept { return ExpiredAt(NowSeconds()); }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Deadline::Remaining`

```cpp
double Remaining() const noexcept { return RemainingAt(NowSeconds()); }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
