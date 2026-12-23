# API: `sdk/include/fn/sync.hpp`

## `fn::OnWorker`

```cpp
inline WorkerTag OnWorker() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `fn::Mutex::CurrentTask`

```cpp
static uint64_t CurrentTask() noexcept {
```

- **What:** What: handle текущей задачи пула (0 вне пула/без верба) для holder_task_.
- **Low-level:** Low-level: один верб Jobs_CurrentTask (чтение TLS хоста), своих TLS/externals нет.
- **Cost:** Cost: один предикат + верб при захвате/освобождении, без локов и аллокаций.
- **Thread:** Thread: воркер пула внутри Lock/TryLock/Unlock; вне пула возвращает 0.
- **Unit:** uint64_t (тип возврата)
- **Thread level:** Any
- **Phase:** —
- **Price:** один предикат + верб при захвате/освобождении, без локов и аллокаций.
- **Source:** —
- **Since:** build 11300839

## `fn::Mutex::Lock`

```cpp
void Lock(WorkerTag) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** void (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `fn::Mutex::TryLock`

```cpp
bool TryLock() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** bool (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `fn::Mutex::Unlock`

```cpp
void Unlock() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** void (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `fn::Mutex::YieldCount`

```cpp
uint64_t YieldCount() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** uint64_t (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `fn::AtomicCell::Load`

```cpp
T Load() const noexcept {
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
- **Since:** build 11300839

## `fn::AtomicCell::Store`

```cpp
void Store(T v) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** void (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `fn::AtomicCell::CompareExchange`

```cpp
bool CompareExchange(T& expected, T desired) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** bool (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `fn::AtomicCell::WideDst`

```cpp
private: volatile int64_t* WideDst() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** int64_t (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `fn::AtomicCell::WideDst128`

```cpp
__int128* WideDst128() const noexcept {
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
- **Since:** build 11300839

## `fn::Once::CallOnce`

```cpp
template <typename Fn> bool CallOnce(Fn&& fn) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** bool (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `fn::Once::TryCallOnce`

```cpp
template <typename Fn> bool TryCallOnce(Fn&& fn) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** bool (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `fn::Once::IsDone`

```cpp
bool IsDone() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** bool (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../paradigms.md) · изменения (`python tools/changelog.py --docs-out docs/api/CHANGES.md`). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).*