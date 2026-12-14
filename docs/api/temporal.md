# API: `sdk/include/fn/temporal.hpp`

## `fn::temporal_detail::Now`

```cpp
inline float Now() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::temporal_detail::Rising`

```cpp
bool Rising(bool v) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::temporal_detail::Falling`

```cpp
bool Falling(bool v) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::temporal_detail::Changed`

```cpp
bool Changed(bool v) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::temporal_detail::Reset`

```cpp
void Reset() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Hysteresis::Reset`

```cpp
void Reset() noexcept { active_ = false; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Hysteresis::IsActive`

```cpp
bool IsActive() const noexcept { return active_; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Latch::Release`

```cpp
void Release() noexcept { has_ = false; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Latch::Has`

```cpp
bool Has() const noexcept { return has_; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::StableFor::Reset`

```cpp
void Reset() noexcept { running_ = false; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::StableFor::Running`

```cpp
bool Running() const noexcept { return running_; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Confirm::Arm`

```cpp
void Arm(dota::Duration window) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Confirm::Poll`

```cpp
template <typename Pred> ConfirmState Poll(Pred &&verify) noexcept(std::is_nothrow_invocable_v<Pred>) {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Confirm::Reset`

```cpp
void Reset() noexcept { armed_ = false; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Confirm::Armed`

```cpp
bool Armed() const noexcept { return armed_; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
