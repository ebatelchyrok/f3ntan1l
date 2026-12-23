# API: `sdk/include/fn/coro.hpp`

## `fn::AsyncDepth`

```cpp
inline size_t AsyncDepth(const AsyncFrame *f) noexcept {
```

- **What:** What: длина цепочки родителей от кадра (включая его самого).
- **Low-level:** Low-level: проход по указателям, ни во что не lowers.
- **Cost:** Cost: O(глубина), без аллокаций и блокировок.
- **Thread:** Thread: owning thread; кадр должен быть жив. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(глубина), без аллокаций и блокировок.
- **Source:** —
- **Since:** build 11300839

## `fn::AsyncFile`

```cpp
inline std::string_view AsyncFile(const AsyncFrame &f) noexcept {
```

- **What:** What: файл co_await, создавшего кадр (view в статику вызывающего).
- **Low-level:** Low-level: чтение поля, ни во что не lowers.
- **Cost:** Cost: O(1), без аллокаций.
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1), без аллокаций.
- **Source:** —
- **Since:** build 11300839

## `fn::AsyncLine`

```cpp
inline uint32_t AsyncLine(const AsyncFrame &f) noexcept { return f.line; }
```

- **What:** What: строка co_await, создавшего кадр.
- **Low-level:** Low-level: чтение поля, ни во что не lowers.
- **Cost:** Cost: O(1), без аллокаций.
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1), без аллокаций.
- **Source:** —
- **Since:** build 11300839

## `fn::Generator::HasFrame`

```cpp
bool HasFrame() const noexcept { return static_cast<bool>(h_); }
```

- **What:** What: есть ли живой кадр.
- **Low-level:** Low-level: сравнение handle, ни во что не lowers.
- **Cost:** Cost: O(1).
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1).
- **Source:** —
- **Since:** build 11300839

## `fn::Generator::MoveNext`

```cpp
bool MoveNext() noexcept {
```

- **What:** What: шагнуть к следующему co_yield (false = конец).
- **Low-level:** Low-level: resume кадра, ни во что не lowers.
- **Cost:** Cost: тело до следующего yield.
- **Thread:** Thread: consuming thread (один потребитель). Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** тело до следующего yield.
- **Source:** —
- **Since:** build 11300839

## `fn::Generator::HasValue`

```cpp
bool HasValue() const noexcept {
```

- **What:** What: есть ли текущее значение (только после удачного MoveNext).
- **Low-level:** Low-level: проверка handle/done/флага промисса, ни во что не lowers.
- **Cost:** Cost: O(1).
- **Thread:** Thread: consuming thread. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1).
- **Source:** —
- **Since:** build 11300839

## `fn::Generator::Current`

```cpp
const T *Current() const noexcept {
```

- **What:** What: текущее значение после удачного MoveNext (null когда его нет).
- **Low-level:** Low-level: чтение указателя кадра, ни во что не lowers.
- **Cost:** Cost: O(1).
- **Thread:** Thread: consuming thread (valid only after MoveNext true; fail-closed Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1).
- **Source:** —
- **Since:** build 11300839

## `fn::Generator::begin`

```cpp
Iter begin() noexcept {
```

- **What:** What: начало range-for (первый MoveNext внутри).
- **Low-level:** Low-level: один resume, ни во что не lowers.
- **Cost:** Cost: тело до первого yield.
- **Thread:** Thread: consuming thread. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** тело до первого yield.
- **Source:** —
- **Since:** build 11300839

## `fn::Generator::end`

```cpp
End end() noexcept { return {}; }
```

- **What:** What: конец range-for.
- **Low-level:** Low-level: sentinel, ни во что не lowers.
- **Cost:** Cost: O(1).
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1).
- **Source:** —
- **Since:** build 11300839

## `fn::Generator::Reset`

```cpp
void Reset() noexcept {
```

- **What:** What: освободить кадр генератора.
- **Low-level:** Low-level: handle.destroy, ни во что не lowers.
- **Cost:** Cost: destroy кадра.
- **Thread:** Thread: destroying thread. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** destroy кадра.
- **Source:** —
- **Since:** build 11300839

## `fn::Stream::Push`

```cpp
bool Push(T v) noexcept(std::is_nothrow_move_constructible_v<T>) {
```

- **What:** What: положить значение; будит припаркованного потребителя.
- **Low-level:** Low-level: move в слот + resume waiter, ни во что не lowers.
- **Cost:** Cost: один move T; один resume при ожидании.
- **Thread:** Thread: producing thread (один производитель; полный слот или закрытый Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** один move T; один resume при ожидании.
- **Source:** —
- **Since:** build 11300839

## `fn::Stream::Close`

```cpp
void Close() noexcept {
```

- **What:** What: закрыть поток (потребитель получит пусто).
- **Low-level:** Low-level: флаг + resume waiter, ни во что не lowers.
- **Cost:** Cost: O(1).
- **Thread:** Thread: producing thread. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1).
- **Source:** —
- **Since:** build 11300839

## `fn::Stream::Next`

```cpp
NextAwaiter Next() noexcept { return NextAwaiter{this}; }
```

- **What:** What: следующее значение потока (пусто = закрыт и пуст).
- **Low-level:** Low-level: слот или парковка, ни во что не lowers.
- **Cost:** Cost: O(1) при готовности, иначе до Push/Close.
- **Thread:** Thread: consuming coroutine. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1) при готовности, иначе до Push/Close.
- **Source:** —
- **Since:** build 11300839

## `fn::Stream::HasValue`

```cpp
bool HasValue() const noexcept { return has_; }
```

- **What:** What: есть ли непрочитанное значение в слоте.
- **Low-level:** Low-level: чтение флага, ни во что не lowers.
- **Cost:** Cost: O(1).
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1).
- **Source:** —
- **Since:** build 11300839

## `fn::Stream::IsClosed`

```cpp
bool IsClosed() const noexcept { return closed_; }
```

- **What:** What: закрыт ли поток производителем.
- **Low-level:** Low-level: чтение флага, ни во что не lowers.
- **Cost:** Cost: O(1).
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1).
- **Source:** —
- **Since:** build 11300839

## `fn::Stream::Wake`

```cpp
void Wake() noexcept {
```

- **What:** What: разбудить припаркованного потребителя (Push/Close/dtor).
- **Low-level:** Low-level: сброс флага промисса + resume, ни во что не lowers.
- **Cost:** Cost: O(1).
- **Thread:** Thread: producing/destroying thread. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1).
- **Source:** —
- **Since:** build 11300839

## `fn::Stream::Slot`

```cpp
T *Slot() noexcept { return reinterpret_cast<T *>(buf_); }
```

- **What:** What: адрес слота потока (без проверок).
- **Low-level:** Low-level: арифметика указателей, ни во что не lowers.
- **Cost:** Cost: O(1).
- **Thread:** Thread: producing/consuming thread. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1).
- **Source:** —
- **Since:** build 11300839

## `fn::Stream::Slot`

```cpp
const T *Slot() const noexcept {
```

- **What:** What: адрес слота потока, const-вид.
- **Low-level:** Low-level: арифметика указателей, ни во что не lowers.
- **Cost:** Cost: O(1).
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1).
- **Source:** —
- **Since:** build 11300839

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../paradigms.md) · [изменения](CHANGES.md). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).