# API: `sdk/include/fn/sleeper.hpp`

## `fn::Sleeper::Sleeping`

```cpp
bool Sleeping() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Sleeper::Ready`

```cpp
bool Ready() const noexcept { return !Sleeping(); }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Sleeper::Sleep`

```cpp
void Sleep(float seconds) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Sleeper::Sleep`

```cpp
void Sleep(DurT d) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Sleeper::Reset`

```cpp
void Reset() noexcept { wake_time_ = 0.0f; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Sleeper::TryAcquire`

```cpp
bool TryAcquire(float cooldown_sec) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Sleeper::TryAcquire`

```cpp
bool TryAcquire(DurT d) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Interval::Every`

```cpp
bool Every(float sec) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Interval::Every`

```cpp
bool Every(DurT d) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Interval::Ready`

```cpp
bool Ready() const noexcept { return sleeper_.Ready(); }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Interval::Reset`

```cpp
void Reset() noexcept { sleeper_.Reset(); }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
