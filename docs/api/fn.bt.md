# API: `sdk/include/fn/bt.hpp`

## `fn::bt::BrickStatus`

```cpp
using LeafFn = BrickStatus (*)(void *ctx, float now_sec, float dt_sec) noexcept;
```

- **What:** What: действие листа (вызывается из Tick вызывающего).
- **Low-level:** Low-level: указатель плагина, без вербов хоста.
- **Cost:** Cost: вызов плагина, без аллокаций.
- **Thread:** Thread: поток Tick (Game или Worker — где тикает вызывающий). Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** поток Tick (Game или Worker — где тикает вызывающий).
- **Price:** вызов плагина, без аллокаций.
- **Source:** —
- **Since:** build 11300839

## `fn::bt::TypeKey`

```cpp
template <typename Tag, typename T> constexpr Key<T> TypeKey() noexcept {
```

- **What:** What: ключ из типа-тэга (ид без строк: TypeId<Tag>()).
- **Low-level:** Low-level: TypeId, без вербов.
- **Cost:** Cost: нет.
- **Thread:** Thread: любой. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** build 11300839

## `fn::bt::Board::Get`

```cpp
template <typename T> fn::Option<T> Get(Key<T> key) const noexcept {
```

- **What:** What: прочитать слот (пусто — ключа нет).
- **Low-level:** Low-level: линейный скан id, без вербов.
- **Cost:** Cost: O(слоты), без аллокаций.
- **Thread:** Thread: owning thread доски. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(слоты), без аллокаций.
- **Source:** —
- **Since:** build 11300839

## `fn::bt::Board::Set`

```cpp
template <typename T> bool Set(Key<T> key, T value) noexcept {
```

- **What:** What: записать слот (false — нет места; старое значение затирается).
- **Low-level:** Low-level: скан + Push/перезапись, без вербов.
- **Cost:** Cost: O(слоты), без аллокаций.
- **Thread:** Thread: owning thread доски. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(слоты), без аллокаций.
- **Source:** —
- **Since:** build 11300839

## `fn::bt::Board::Clear`

```cpp
void Clear() noexcept {
```

- **What:** What: сбросить все слоты (дерево начинает с чистой доски).
- **Low-level:** Low-level: Clear трёх векторов, без вербов.
- **Cost:** Cost: O(слоты).
- **Thread:** Thread: owning thread доски. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(слоты).
- **Source:** —
- **Since:** build 11300839

## `fn::bt::Board::Size`

```cpp
uint32_t Size() const noexcept {
```

- **What:** What: число занятых слотов (диагностика переполнения доской).
- **Low-level:** Low-level: сумма Size, без вербов.
- **Cost:** Cost: нет.
- **Thread:** Thread: owning thread доски. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** build 11300839

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../paradigms.md) · [изменения](CHANGES.md). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).