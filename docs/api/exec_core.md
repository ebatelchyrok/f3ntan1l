# API: `sdk/include/fn/exec_core.hpp`

## `fn::exec::Just`

```cpp
inline constexpr detail::JustSender<void> Just() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::exec::Just`

```cpp
template <typename T> constexpr auto Just(T&& val) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::exec::Schedule`

```cpp
template <detail::IsScheduler Sched> constexpr auto Schedule(Sched sched) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::exec::ContinuesOn`

```cpp
template <detail::IsScheduler Sched> constexpr auto ContinuesOn(Sched sched) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::exec::ContinuesOn`

```cpp
template <typename Sender, detail::IsScheduler Sched> requires detail::IsSender<std::remove_cvref_t<Sender>> constexpr auto ContinuesOn(Sender&& s, Sched sched) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::exec::Then`

```cpp
template <typename Fn> constexpr auto Then(Fn&& fn) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::exec::Then`

```cpp
template <typename Sender, typename Fn> requires detail::IsSender<std::remove_cvref_t<Sender>> constexpr auto Then(Sender&& s, Fn&& fn) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::exec::SyncWait`

```cpp
template <typename Sender> requires detail::IsSender<std::remove_cvref_t<Sender>> inline auto SyncWait(Sender&& s) noexcept -> Result<typename std::remove_cvref_t<Sender>::value_type, typename detail::WireErrorOrExec< std::remove_cvref_t<Se
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::exec::AsyncSlot::ReleaseState`

```cpp
void ReleaseState() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::exec::AsyncSlot::Start`

```cpp
template <typename Sender> requires detail::IsSender<std::remove_cvref_t<Sender>> bool Start(Sender&& sender) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::exec::AsyncSlot::Start`

```cpp
template <typename Sender> requires detail::IsSender<std::remove_cvref_t<Sender>> bool Start(Sender&& sender, detail::Env env) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::exec::AsyncSlot::IsPending`

```cpp
bool IsPending() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::exec::AsyncSlot::IsReady`

```cpp
bool IsReady() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::exec::AsyncSlot::TakeResult`

```cpp
Option<Result<T, E>> TakeResult() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::exec::AsyncSlot::Cancel`

```cpp
void Cancel() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
