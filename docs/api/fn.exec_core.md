# API: `sdk/include/fn/exec_core.hpp`

## `fn::exec::Just`

```cpp
inline constexpr detail::JustSender<void> Just() noexcept {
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

## `fn::exec::Just`

```cpp
template <typename T> constexpr auto Just(T&& val) noexcept {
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

## `fn::exec::Schedule`

```cpp
template <::fn::Executor Sched> constexpr auto Schedule(Sched sched) noexcept {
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

## `fn::exec::ContinuesOn`

```cpp
template <::fn::Executor Sched> constexpr auto ContinuesOn(Sched sched) noexcept {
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

## `fn::exec::ContinuesOn`

```cpp
template <typename Sender, ::fn::Executor Sched> requires detail::IsSender<std::remove_cvref_t<Sender>> constexpr auto ContinuesOn(Sender&& s, Sched sched) noexcept {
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

## `fn::exec::Then`

```cpp
template <typename Fn> constexpr auto Then(Fn&& fn) noexcept {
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

## `fn::exec::Then`

```cpp
template <typename Sender, typename Fn> requires detail::IsSender<std::remove_cvref_t<Sender>> constexpr auto Then(Sender&& s, Fn&& fn) noexcept {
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

## `fn::exec::SyncWait`

```cpp
template <typename Sender> requires detail::IsSender<std::remove_cvref_t<Sender>> inline auto SyncWait(Sender&& s) noexcept -> Result<typename std::remove_cvref_t<Sender>::value_type, typename detail::WireErrorOrExec< std::remove_cvref_t<Se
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

## `fn::exec::AsyncSlot::ReleaseState`

```cpp
void ReleaseState() noexcept {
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

## `fn::exec::AsyncSlot::Start`

```cpp
template <typename Sender> requires detail::IsSender<std::remove_cvref_t<Sender>> bool Start(Sender&& sender) noexcept {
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

## `fn::exec::AsyncSlot::Start`

```cpp
template <typename Sender> requires detail::IsSender<std::remove_cvref_t<Sender>> bool Start(Sender&& sender, detail::Env env) noexcept {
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

## `fn::exec::AsyncSlot::IsPending`

```cpp
bool IsPending() const noexcept {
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

## `fn::exec::AsyncSlot::IsReady`

```cpp
bool IsReady() const noexcept {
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

## `fn::exec::AsyncSlot::TakeResult`

```cpp
Option<Result<T, E>> TakeResult() noexcept {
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

## `fn::exec::AsyncSlot::Cancel`

```cpp
void Cancel() noexcept {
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

## `fn::exec::JustError`

```cpp
template <typename E> requires detail::IsWireError<E> inline constexpr auto JustError(E e) noexcept {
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

## `fn::exec::JustStopped`

```cpp
inline constexpr auto JustStopped() noexcept {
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

## `fn::exec::ReadEnv`

```cpp
template <typename Query> constexpr auto ReadEnv(Query&& q) noexcept {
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

## `fn::exec::UponError`

```cpp
template <typename Fn> constexpr auto UponError(Fn&& fn) noexcept {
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

## `fn::exec::UponError`

```cpp
template <typename Sender, typename Fn> requires detail::IsSender<std::remove_cvref_t<Sender>> constexpr auto UponError(Sender&& s, Fn&& fn) noexcept {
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

## `fn::exec::UponStopped`

```cpp
template <typename Fn> constexpr auto UponStopped(Fn&& fn) noexcept {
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

## `fn::exec::UponStopped`

```cpp
template <typename Sender, typename Fn> requires detail::IsSender<std::remove_cvref_t<Sender>> constexpr auto UponStopped(Sender&& s, Fn&& fn) noexcept {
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

## `fn::exec::LetValue`

```cpp
template <typename Fn> constexpr auto LetValue(Fn&& fn) noexcept {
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

## `fn::exec::LetValue`

```cpp
template <typename Sender, typename Fn> requires detail::IsSender<std::remove_cvref_t<Sender>> constexpr auto LetValue(Sender&& s, Fn&& fn) noexcept {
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

## `fn::exec::LetError`

```cpp
template <typename Fn> constexpr auto LetError(Fn&& fn) noexcept {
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

## `fn::exec::LetError`

```cpp
template <typename Sender, typename Fn> requires detail::IsSender<std::remove_cvref_t<Sender>> constexpr auto LetError(Sender&& s, Fn&& fn) noexcept {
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

## `fn::exec::LetStopped`

```cpp
template <typename Fn> constexpr auto LetStopped(Fn&& fn) noexcept {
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

## `fn::exec::LetStopped`

```cpp
template <typename Sender, typename Fn> requires detail::IsSender<std::remove_cvref_t<Sender>> constexpr auto LetStopped(Sender&& s, Fn&& fn) noexcept {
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

## `fn::exec::StartsOn`

```cpp
template <typename Sched> constexpr auto StartsOn(Sched sched) noexcept {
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

## `fn::exec::StartsOn`

```cpp
template <typename Sender, typename Sched> requires detail::IsSender<std::remove_cvref_t<Sender>> constexpr auto StartsOn(Sender&& s, Sched sched) noexcept {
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

## `fn::exec::StartsOn`

```cpp
template <typename Sched, typename Sender> requires detail::IsSender<std::remove_cvref_t<Sender>> constexpr auto StartsOn(Sched sched, Sender&& s) noexcept {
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

## `fn::exec::On`

```cpp
template <typename Sched, typename Sender> requires detail::IsSender<std::remove_cvref_t<Sender>> constexpr auto On(Sched sched, Sender&& s) noexcept {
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

## `fn::exec::WithDeadline`

```cpp
inline constexpr auto WithDeadline(dota::Duration d) noexcept {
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

## `fn::exec::WithDeadline`

```cpp
template <typename Sender> requires detail::IsSender<std::remove_cvref_t<Sender>> constexpr auto WithDeadline(Sender&& s, dota::Duration d) noexcept {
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

## `fn::exec::WithTickQuantum`

```cpp
inline auto WithTickQuantum(detail::TickQuantum& q) noexcept {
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

## `fn::exec::WithTickQuantum`

```cpp
template <typename Sender> requires detail::IsSender<std::remove_cvref_t<Sender>> constexpr auto WithTickQuantum(Sender&& s, detail::TickQuantum& q) noexcept {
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

## `fn::exec::StoppedAsError`

```cpp
inline constexpr auto StoppedAsError() noexcept {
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

## `fn::exec::StoppedAsError`

```cpp
template <typename Sender> requires detail::IsSender<std::remove_cvref_t<Sender>> constexpr auto StoppedAsError(Sender&& s) noexcept {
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

## `fn::exec::StoppedAsOptional`

```cpp
inline constexpr auto StoppedAsOptional() noexcept {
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

## `fn::exec::StoppedAsOptional`

```cpp
template <typename Sender> requires detail::IsSender<std::remove_cvref_t<Sender>> constexpr auto StoppedAsOptional(Sender&& s) noexcept {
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