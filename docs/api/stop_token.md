# API: `sdk/include/fn/stop_token.hpp`

## `fn::StopToken::stop_requested`

```cpp
bool stop_requested() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::StopSource::request_stop`

```cpp
void request_stop() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::StopSource::reset`

```cpp
void reset() noexcept { flag_.store(false, std::memory_order_release); }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::StopSource::stop_requested`

```cpp
bool stop_requested() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::StopSource::token`

```cpp
StopToken token() const noexcept { return StopToken{&flag_}; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
