# API: `sdk/include/fn/coro.hpp`

## `fn::AsyncDepth`

```cpp
inline size_t AsyncDepth(const AsyncFrame *f) noexcept {
```

- **What:** длина цепочки родителей от кадра (включая его самого).
- **Low-level:** проход по указателям, ни во что не lowers.
- **Cost:** O(глубина), без аллокаций и блокировок.
- **Thread:** owning thread; кадр должен быть жив.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(глубина), без аллокаций и блокировок.
- **Source:** —
- **Since:** —

## `fn::AsyncFile`

```cpp
inline std::string_view AsyncFile(const AsyncFrame &f) noexcept {
```

- **What:** файл co_await, создавшего кадр (view в статику вызывающего).
- **Low-level:** чтение поля, ни во что не lowers.
- **Cost:** O(1), без аллокаций.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1), без аллокаций.
- **Source:** —
- **Since:** —

## `fn::AsyncLine`

```cpp
inline uint32_t AsyncLine(const AsyncFrame &f) noexcept { return f.line; }
```

- **What:** строка co_await, создавшего кадр.
- **Low-level:** чтение поля, ни во что не lowers.
- **Cost:** O(1), без аллокаций.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1), без аллокаций.
- **Source:** —
- **Since:** —

## `fn::AsyncStackTrace`

```cpp
inline size_t AsyncStackTrace(const AsyncFrame *f, const char **files, uint32_t *lines, size_t cap) noexcept {
```

- **What:** выгрузить цепочку async-стека в буферы вызывающего (для инспектора,
- **Low-level:** проход по указателям, ни во что не lowers.
- **Cost:** O(min(глубина, cap)), без аллокаций и блокировок.
- **Thread:** owning thread; кадры должны быть живы.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(min(глубина, cap)), без аллокаций и блокировок.
- **Source:** —
- **Since:** —

## `fn::Generator::HasFrame`

```cpp
bool HasFrame() const noexcept { return static_cast<bool>(h_); }
```

- **What:** есть ли живой кадр.
- **Low-level:** сравнение handle, ни во что не lowers.
- **Cost:** O(1).
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1).
- **Source:** —
- **Since:** —

## `fn::Generator::MoveNext`

```cpp
bool MoveNext() noexcept {
```

- **What:** шагнуть к следующему co_yield (false = конец).
- **Low-level:** resume кадра, ни во что не lowers.
- **Cost:** тело до следующего yield.
- **Thread:** consuming thread (один потребитель).
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** тело до следующего yield.
- **Source:** —
- **Since:** —

## `fn::Generator::HasValue`

```cpp
bool HasValue() const noexcept {
```

- **What:** есть ли текущее значение (только после удачного MoveNext).
- **Low-level:** проверка handle/done/флага промисса, ни во что не lowers.
- **Cost:** O(1).
- **Thread:** consuming thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1).
- **Source:** —
- **Since:** —

## `fn::Generator::Current`

```cpp
const T *Current() const noexcept {
```

- **What:** текущее значение после удачного MoveNext (null когда его нет).
- **Low-level:** чтение указателя кадра, ни во что не lowers.
- **Cost:** O(1).
- **Thread:** consuming thread (valid only after MoveNext true; fail-closed null otherwise — never dereference without a check or begin()).
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1).
- **Source:** —
- **Since:** —

## `fn::Generator::begin`

```cpp
Iter begin() noexcept {
```

- **What:** начало range-for (первый MoveNext внутри).
- **Low-level:** один resume, ни во что не lowers.
- **Cost:** тело до первого yield.
- **Thread:** consuming thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** тело до первого yield.
- **Source:** —
- **Since:** —

## `fn::Generator::end`

```cpp
End end() noexcept { return {}; }
```

- **What:** конец range-for.
- **Low-level:** sentinel, ни во что не lowers.
- **Cost:** O(1).
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1).
- **Source:** —
- **Since:** —

## `fn::Generator::Reset`

```cpp
void Reset() noexcept {
```

- **What:** освободить кадр генератора.
- **Low-level:** handle.destroy, ни во что не lowers.
- **Cost:** destroy кадра.
- **Thread:** destroying thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** destroy кадра.
- **Source:** —
- **Since:** —

## `fn::Stream::Push`

```cpp
bool Push(T v) noexcept(std::is_nothrow_move_constructible_v<T>) {
```

- **What:** положить значение; будит припаркованного потребителя.
- **Low-level:** move в слот + resume waiter, ни во что не lowers.
- **Cost:** один move T; один resume при ожидании.
- **Thread:** producing thread (один производитель; полный слот или закрытый поток — false: слот не тронут (старое значение ждёт Next), переданный аргумент отброшен вместе с вызовом).
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** один move T; один resume при ожидании.
- **Source:** —
- **Since:** —

## `fn::Stream::Close`

```cpp
void Close() noexcept {
```

- **What:** закрыть поток (потребитель получит пусто).
- **Low-level:** флаг + resume waiter, ни во что не lowers.
- **Cost:** O(1).
- **Thread:** producing thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1).
- **Source:** —
- **Since:** —

## `fn::Stream::Next`

```cpp
NextAwaiter Next() noexcept { return NextAwaiter{this}; }
```

- **What:** следующее значение потока (пусто = закрыт и пуст).
- **Low-level:** слот или парковка, ни во что не lowers.
- **Cost:** O(1) при готовности, иначе до Push/Close.
- **Thread:** consuming coroutine.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1) при готовности, иначе до Push/Close.
- **Source:** —
- **Since:** —

## `fn::Stream::HasValue`

```cpp
bool HasValue() const noexcept { return has_; }
```

- **What:** есть ли непрочитанное значение в слоте.
- **Low-level:** чтение флага, ни во что не lowers.
- **Cost:** O(1).
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1).
- **Source:** —
- **Since:** —

## `fn::Stream::IsClosed`

```cpp
bool IsClosed() const noexcept { return closed_; }
```

- **What:** закрыт ли поток производителем.
- **Low-level:** чтение флага, ни во что не lowers.
- **Cost:** O(1).
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1).
- **Source:** —
- **Since:** —

## `fn::Stream::Wake`

```cpp
void Wake() noexcept {
```

- **What:** разбудить припаркованного потребителя (Push/Close/dtor).
- **Low-level:** сброс флага промисса + resume, ни во что не lowers.
- **Cost:** O(1).
- **Thread:** producing/destroying thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1).
- **Source:** —
- **Since:** —

## `fn::Stream::Slot`

```cpp
T *Slot() noexcept { return reinterpret_cast<T *>(buf_); }
```

- **What:** адрес слота потока (без проверок).
- **Low-level:** арифметика указателей, ни во что не lowers.
- **Cost:** O(1).
- **Thread:** producing/consuming thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1).
- **Source:** —
- **Since:** —

## `fn::Stream::Slot`

```cpp
const T *Slot() const noexcept {
```

- **What:** адрес слота потока, const-вид.
- **Low-level:** арифметика указателей, ни во что не lowers.
- **Cost:** O(1).
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1).
- **Source:** —
- **Since:** —

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../choose-style.md) · [изменения](CHANGES.md). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).