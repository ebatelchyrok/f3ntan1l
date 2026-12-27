#pragma once

// fn::coro — синхронный Generator<T> и однопоточный Stream<T> (план v3 F-16).
//
// Task с симметричной передачей живёт в dota/async.hpp (алиас fn::Task):
// этот заголовок не дублирует его, только даёт AsyncFrame (узел
// асинхронного стека R-16: родитель + место co_await, 24 байта) и два
// типа без планировщика: Generator для ленивых обходов и Stream для
// pull-потоков вида `while (auto e = co_await s.Next())`.

#include "fn/crt.hpp"
#include "fn/mem.hpp"
#include "fn/option.hpp"

#include <coroutine>
#include <cstddef>
#include <cstdint>
#include <new>
#include <string_view>
#include <type_traits>
#include <utility>

namespace fn {

// Асинхронный стек R-16: один узел на кадр корутины.
struct AsyncFrame {
  const AsyncFrame *parent = nullptr;
  const char *file = nullptr;
  uint32_t line = 0;
};
static_assert(sizeof(AsyncFrame) <= 24,
              "fn::AsyncFrame must stay within 16-24 bytes per frame (R-16)");
static_assert(std::is_trivially_copyable_v<AsyncFrame>,
              "fn::AsyncFrame must stay trivially copyable");

// What: длина цепочки родителей от кадра (включая его самого).
// Low-level: проход по указателям, ни во что не lowers.
// Cost: O(глубина), без аллокаций и блокировок.
// Thread: owning thread; кадр должен быть жив.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — O(глубина), без аллокаций и блокировок.
// Source: —
// Since: —
inline size_t AsyncDepth(const AsyncFrame *f) noexcept {
  size_t n = 0;
  while (f != nullptr) {
    ++n;
    f = f->parent;
  }
  return n;
}

// What: файл co_await, создавшего кадр (view в статику вызывающего).
// Low-level: чтение поля, ни во что не lowers.
// Cost: O(1), без аллокаций.
// Thread: any.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — O(1), без аллокаций.
// Source: —
// Since: —
inline std::string_view AsyncFile(const AsyncFrame &f) noexcept {
  return f.file != nullptr ? std::string_view{f.file} : std::string_view{};
}

// What: строка co_await, создавшего кадр.
// Low-level: чтение поля, ни во что не lowers.
// Cost: O(1), без аллокаций.
// Thread: any.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — O(1), без аллокаций.
// Source: —
// Since: —
inline uint32_t AsyncLine(const AsyncFrame &f) noexcept { return f.line; }

// What: выгрузить цепочку async-стека в буферы вызывающего (для инспектора,
// план v3 U-03: «на чём ждёт задача»). Кадр 0 — самый внутренний (текущий),
// дальше — наружу по parent. Возвращает число записанных кадров
// (min(глубина, cap)); полную глубину даёт AsyncDepth.
// Low-level: проход по указателям, ни во что не lowers.
// Cost: O(min(глубина, cap)), без аллокаций и блокировок.
// Thread: owning thread; кадры должны быть живы.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — O(min(глубина, cap)), без аллокаций и блокировок.
// Source: —
// Since: —
inline size_t AsyncStackTrace(const AsyncFrame *f, const char **files,
                              uint32_t *lines, size_t cap) noexcept {
  size_t n = 0;
  while (f != nullptr && n < cap) {
    if (files != nullptr)
      files[n] = f->file;
    if (lines != nullptr)
      lines[n] = f->line;
    ++n;
    f = f->parent;
  }
  return n;
}

// Ленивый синхронный генератор: `co_yield v;`, обход через Next()/range-for.
// Кадр — из fn::detail::CoroFrameAlloc (куча плагина, переживает тик);
// аллокации внутри значений — дело вызывающего, не генератора.
template <typename T> class Generator {
public:
  struct promise_type {
    alignas(T) unsigned char buf_[sizeof(T)]{};
    const T *current_ = nullptr;
    bool has_ = false;

    // What: адрес слота текущего значения (без проверок).
    // Low-level: арифметика указателей, ни во что не lowers.
    // Cost: O(1).
    // Thread: consuming thread.
    T *Slot() noexcept { return reinterpret_cast<T *>(buf_); }

    // What: уничтожить текущее значение генератора.
    // Low-level: явный вызов деструктора T, ни во что не lowers.
    // Cost: деструктор T.
    // Thread: consuming/destroying thread.
    void Drop() noexcept {
      if (has_) {
        Slot()->~T();
        has_ = false;
        current_ = nullptr;
      }
    }

    ~promise_type() noexcept { Drop(); }

    // What: кадр генератора из аллокатора плагина (переживает тик).
    // Low-level: fn::detail::CoroFrameAlloc, ни во что не lowers.
    // Cost: одна аллокация на генератор; освобождение в destroy().
    // Thread: creating thread.
    static void *operator new(size_t sz) noexcept {
      return detail::CoroFrameAlloc(sz, alignof(std::max_align_t), false);
    }
    // What: кадр генератора с явным выравниванием.
    // Low-level: тот же CoroFrameAlloc с align, ни во что не lowers.
    // Cost: одна аллокация; OOM возвращает nullptr (пустой генератор).
    // Thread: creating thread.
    static void *operator new(size_t sz, std::align_val_t al) noexcept {
      return detail::CoroFrameAlloc(sz, static_cast<size_t>(al), false);
    }
    // What: возврат кадра в аллокатор плагина.
    // Low-level: fn::detail::CoroFrameFree, ни во что не lowers.
    // Cost: O(1), без блокировок (квота хоста).
    // Thread: destroying thread.
    static void operator delete(void *p, size_t sz) noexcept {
      detail::CoroFrameFree(p, sz, alignof(std::max_align_t));
    }
    // What: возврат кадра с явным выравниванием.
    // Low-level: тот же CoroFrameFree, ни во что не lowers.
    // Cost: O(1).
    // Thread: destroying thread.
    static void operator delete(void *p, size_t sz,
                                std::align_val_t al) noexcept {
      detail::CoroFrameFree(p, sz, static_cast<size_t>(al));
    }
    // What: пустой генератор при OOM кадра (fail-closed, без падения).
    // Low-level: дефолтный Generator, ни во что не lowers.
    // Cost: O(1).
    // Thread: any.
    static Generator get_return_object_on_allocation_failure() noexcept {
      return Generator{};
    }
    // What: объект-генератор из промисса (ленивый, не запущен).
    // Low-level: from_promise, ни во что не lowers.
    // Cost: O(1).
    // Thread: creating thread.
    Generator get_return_object() noexcept {
      return Generator{
          std::coroutine_handle<promise_type>::from_promise(*this)};
    }
    // What: ленивый старт (первый Next/resume запускает тело).
    // Low-level: suspend_always, ни во что не lowers.
    // Cost: O(1).
    // Thread: any.
    std::suspend_always initial_suspend() noexcept { return {}; }
    // What: кадр висит до destroy() (итератор видит конец).
    // Low-level: suspend_always, ни во что не lowers.
    // Cost: O(1).
    // Thread: any.
    std::suspend_always final_suspend() noexcept { return {}; }
    // What: отдать значение вызывающему (копия в кадр).
    // Low-level: копия T в stored_, ни во что не lowers.
    // Cost: одна копия T; suspend (ждёт Next()).
    // Thread: consuming thread.
    std::suspend_always yield_value(const T &v) noexcept(
        std::is_nothrow_copy_constructible_v<T>) {
      ::new (static_cast<void *>(buf_)) T(v);
      current_ = reinterpret_cast<const T *>(buf_);
      has_ = true;
      return {};
    }
    // What: отдать временное значение вызывающему (перемещение в кадр).
    // Low-level: move в stored_, ни во что не lowers.
    // Cost: один move T; suspend.
    // Thread: consuming thread.
    std::suspend_always yield_value(T &&v) noexcept(
        std::is_nothrow_move_constructible_v<T>) {
      ::new (static_cast<void *>(buf_)) T(std::move(v));
      current_ = reinterpret_cast<const T *>(buf_);
      has_ = true;
      return {};
    }
    // What: генератор без co_yield (пустая последовательность).
    // Low-level: noop, ни во что не lowers.
    // Cost: O(1).
    // Thread: any.
    void return_void() noexcept {}
    // What: конец при исключении невозможен (всё noexcept); шов для компилятора.
    // Low-level: noop, ни во что не lowers (COFF без unwind).
    // Cost: O(1).
    // Thread: any.
    void unhandled_exception() noexcept {}
  };

  using Handle = std::coroutine_handle<promise_type>;

  // What: пустой (завершённый/OOM) генератор.
  // Low-level: нулевой handle, ни во что не lowers.
  // Cost: O(1).
  // Thread: any.
  constexpr Generator() noexcept = default;
  // What: владение кадром генератора.
  // Low-level: захват handle, ни во что не lowers.
  // Cost: O(1).
  // Thread: creating thread.
  explicit Generator(Handle h) noexcept : h_(h) {}
  // What: запрет копирования (кадр один).
  // Low-level: deleted, ни во что не lowers.
  // Cost: compile-time.
  // Thread: any.
  Generator(const Generator &) = delete;
  // What: запрет копирующего присваивания.
  // Low-level: deleted, ни во что не lowers.
  // Cost: compile-time.
  // Thread: any.
  Generator &operator=(const Generator &) = delete;
  // What: перемещение владения кадром.
  // Low-level: обмен handle, ни во что не lowers.
  // Cost: O(1).
  // Thread: any.
  Generator(Generator &&o) noexcept : h_(o.h_) { o.h_ = {}; }
  // What: перемещающее присваивание с уничтожением старого кадра.
  // Low-level: destroy + обмен, ни во что не lowers.
  // Cost: O(1) + destroy.
  // Thread: any.
  Generator &operator=(Generator &&o) noexcept {
    if (this != &o) {
      Reset();
      h_ = o.h_;
      o.h_ = {};
    }
    return *this;
  }
  // What: уничтожить кадр генератора.
  // Low-level: handle.destroy, ни во что не lowers.
  // Cost: destroy кадра.
  // Thread: destroying thread.
  ~Generator() noexcept { Reset(); }

  // What: есть ли живой кадр.
  // Low-level: сравнение handle, ни во что не lowers.
  // Cost: O(1).
  // Thread: any.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: O(1).
  // Source: —
  // Since: —
  bool HasFrame() const noexcept { return static_cast<bool>(h_); }
  // What: шагнуть к следующему co_yield (false = конец).
  // Low-level: resume кадра, ни во что не lowers.
  // Cost: тело до следующего yield.
  // Thread: consuming thread (один потребитель).
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: тело до следующего yield.
  // Source: —
  // Since: —
  bool MoveNext() noexcept {
    if (!h_ || h_.done())
      return false;
    h_.promise().Drop();
    h_.resume();
    return !h_.done() && h_.promise().has_;
  }
  // What: есть ли текущее значение (только после удачного MoveNext).
  // Low-level: проверка handle/done/флага промисса, ни во что не lowers.
  // Cost: O(1).
  // Thread: consuming thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: O(1).
  // Source: —
  // Since: —
  bool HasValue() const noexcept {
    return static_cast<bool>(h_) && !h_.done() && h_.promise().has_;
  }
  // What: текущее значение после удачного MoveNext (null когда его нет).
  // Low-level: чтение указателя кадра, ни во что не lowers.
  // Cost: O(1).
  // Thread: consuming thread (valid only after MoveNext true; fail-closed
  // null otherwise — never dereference without a check or begin()).
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: O(1).
  // Source: —
  // Since: —
  const T *Current() const noexcept {
    if (!HasValue())
      return nullptr;
    return h_.promise().current_;
  }

  struct End {};
  struct Iter {
    Generator *g_ = nullptr;
    // What: разыменовать текущее значение генератора.
    // Low-level: чтение кадра, ни во что не lowers.
    // Cost: O(1).
    // Thread: consuming thread (valid only between a true MoveNext and
    // the next one; begin() guarantees it).
    const T &operator*() const noexcept { return *g_->Current(); }
    // What: шаг итератора к следующему значению.
    // Low-level: MoveNext, ни во что не lowers.
    // Cost: тело до следующего yield.
    // Thread: consuming thread.
    Iter &operator++() noexcept {
      if (!g_->MoveNext())
        g_ = nullptr;
      return *this;
    }
    // What: сравнение с концом последовательности.
    // Low-level: сравнение указателя, ни во что не lowers.
    // Cost: O(1).
    // Thread: any.
    bool operator==(End) const noexcept { return g_ == nullptr; }
  };
  // What: начало range-for (первый MoveNext внутри).
  // Low-level: один resume, ни во что не lowers.
  // Cost: тело до первого yield.
  // Thread: consuming thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: тело до первого yield.
  // Source: —
  // Since: —
  Iter begin() noexcept {
    if (!MoveNext())
      return {nullptr};
    return {this};
  }
  // What: конец range-for.
  // Low-level: sentinel, ни во что не lowers.
  // Cost: O(1).
  // Thread: any.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: O(1).
  // Source: —
  // Since: —
  End end() noexcept { return {}; }

private:
  Handle h_{};

  // What: освободить кадр генератора.
  // Low-level: handle.destroy, ни во что не lowers.
  // Cost: destroy кадра.
  // Thread: destroying thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: destroy кадра.
  // Source: —
  // Since: —
  void Reset() noexcept {
    if (h_) {
      h_.destroy();
      h_ = {};
    }
  }
};

// Однослотовый pull-поток для `while (auto e = co_await s.Next())`.
// Производитель кладёт Push()/Close(), потребитель забирает Next() из
// любой корутины (dota::Task, fn Result/Option-корутина): готовое значение
// отдаётся сразу, иначе потребитель паркуется до Push/Close. Контракт:
// один потребитель за раз (второй одновременный Next сразу пуст), Push в
// полный слот или после Close возвращает false: старое значение в слоте
// сохраняется, а переданный аргумент (параметр по значению) отбрасывается.
// Припаркованный потребитель помечает свой промис (await_parked, когда он
// есть — семейство dota::Task): Task::Step/Scheduler::TickAll пропускают
// такой кадр, будит его только Push/Close. Промисы без флага (синхронные
// fn-корутины) никто не Step-ит, для них поведение прежнее — голый handle.
template <typename T> class Stream {
public:
  struct NextAwaiter {
    Stream *s_ = nullptr;
    std::coroutine_handle<> self_{};

    explicit NextAwaiter(Stream *s) noexcept : s_(s) {}
    NextAwaiter(const NextAwaiter &) = delete;
    NextAwaiter &operator=(const NextAwaiter &) = delete;
    NextAwaiter(NextAwaiter &&o) noexcept : s_(o.s_), self_(o.self_) {
      o.s_ = nullptr;
      o.self_ = {};
    }
    NextAwaiter &operator=(NextAwaiter &&) = delete;
    // What: отцепить висящий waiter при разрушении кадра потребителя.
    // Low-level: сравнение handle, ни во что не lowers.
    // Cost: O(1).
    // Thread: destroying thread (Cancel потребителя во время парковки:
    // поздний Push/Close не должен резюмить мёртвый кадр).
    ~NextAwaiter() noexcept {
      if (s_ != nullptr && self_ && s_->waiter_ == self_) {
        s_->waiter_ = {};
        s_->parked_flag_ = nullptr;
      }
    }
    // What: готов ли слот без подвеса (значение, Close или занятость).
    // Low-level: чтение трёх флагов, ни во что не lowers.
    // Cost: O(1).
    // Thread: consuming coroutine (второй одновременный потребитель тоже
    // готов сразу — см. await_resume: один потребитель за раз, fail-closed).
    bool await_ready() const noexcept {
      return s_->has_ || s_->closed_ || s_->waiter_;
    }
    // What: припарковать потребителя до Push/Close.
    // Low-level: сохранить handle + пометить промис, ни во что не lowers.
    // Cost: O(1).
    // Thread: consuming coroutine (сюда попадаем только когда слот пуст,
    // поток открыт и никто не припаркован — см. await_ready).
    template <typename Promise>
    void await_suspend(std::coroutine_handle<Promise> h) noexcept {
      s_->waiter_ = h;
      self_ = h;
      if constexpr (requires(Promise &p) { p.await_parked; }) {
        h.promise().await_parked = true;
        s_->parked_flag_ = &h.promise().await_parked;
      } else {
        s_->parked_flag_ = nullptr;
      }
    }
    // What: забрать значение (пусто после Close или при занятом слоте).
    // Low-level: move из слота + сброс, ни во что не lowers.
    // Cost: один move T при наличии.
    // Thread: consuming coroutine.
    Option<T> await_resume() noexcept {
      if (s_->has_ && !s_->waiter_) {
        Option<T> out{std::move(*s_->Slot())};
        s_->Slot()->~T();
        s_->has_ = false;
        return out;
      }
      return {};
    }
  };
  // What: закрыть поток и разбудить припаркованного потребителя.
  // Low-level: флаг + resume waiter (он увидит closed и завершится),
  // затем сброс значения, ни во что не lowers.
  // Cost: O(1) + деструктор T при наличии.
  // Thread: destroying thread (потребитель не должен висеть: resume идёт
  // до разрушения членов; повторный Next после этого сразу пуст).
  ~Stream() noexcept {
    if (has_)
      Slot()->~T();
    has_ = false;
    closed_ = true;
    Wake();
  }

  Stream() noexcept = default;
  Stream(const Stream &) = delete;
  Stream &operator=(const Stream &) = delete;

  // What: положить значение; будит припаркованного потребителя.
  // Low-level: move в слот + resume waiter, ни во что не lowers.
  // Cost: один move T; один resume при ожидании.
  // Thread: producing thread (один производитель; полный слот или закрытый
  // поток — false: слот не тронут (старое значение ждёт Next), переданный
  // аргумент отброшен вместе с вызовом).
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: один move T; один resume при ожидании.
  // Source: —
  // Since: —
  bool Push(T v) noexcept(std::is_nothrow_move_constructible_v<T>) {
    if (has_ || closed_)
      return false;
    ::new (static_cast<void *>(buf_)) T(std::move(v));
    has_ = true;
    Wake();
    return true;
  }
  // What: закрыть поток (потребитель получит пусто).
  // Low-level: флаг + resume waiter, ни во что не lowers.
  // Cost: O(1).
  // Thread: producing thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: O(1).
  // Source: —
  // Since: —
  void Close() noexcept {
    closed_ = true;
    Wake();
  }
  // What: следующее значение потока (пусто = закрыт и пуст).
  // Low-level: слот или парковка, ни во что не lowers.
  // Cost: O(1) при готовности, иначе до Push/Close.
  // Thread: consuming coroutine.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: O(1) при готовности, иначе до Push/Close.
  // Source: —
  // Since: —
  NextAwaiter Next() noexcept { return NextAwaiter{this}; }
  // What: есть ли непрочитанное значение в слоте.
  // Low-level: чтение флага, ни во что не lowers.
  // Cost: O(1).
  // Thread: any.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: O(1).
  // Source: —
  // Since: —
  bool HasValue() const noexcept { return has_; }
  // What: закрыт ли поток производителем.
  // Low-level: чтение флага, ни во что не lowers.
  // Cost: O(1).
  // Thread: any.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: O(1).
  // Source: —
  // Since: —
  bool IsClosed() const noexcept { return closed_; }

private:
  alignas(T) unsigned char buf_[sizeof(T)]{};
  bool has_ = false;
  bool closed_ = false;
  std::coroutine_handle<> waiter_{};
  // Флаг await_parked припаркованного потребителя (чужой — промис владеет):
  // сбрасывается до resume, чтобы поздний Step снова видел кадр живым.
  bool *parked_flag_ = nullptr;

  // What: разбудить припаркованного потребителя (Push/Close/dtor).
  // Low-level: сброс флага промисса + resume, ни во что не lowers.
  // Cost: O(1).
  // Thread: producing/destroying thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: O(1).
  // Source: —
  // Since: —
  void Wake() noexcept {
    if (waiter_) {
      if (parked_flag_ != nullptr) {
        *parked_flag_ = false;
        parked_flag_ = nullptr;
      }
      auto w = waiter_;
      waiter_ = {};
      w.resume();
    }
  }

  // What: адрес слота потока (без проверок).
  // Low-level: арифметика указателей, ни во что не lowers.
  // Cost: O(1).
  // Thread: producing/consuming thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: O(1).
  // Source: —
  // Since: —
  T *Slot() noexcept { return reinterpret_cast<T *>(buf_); }
  // What: адрес слота потока, const-вид.
  // Low-level: арифметика указателей, ни во что не lowers.
  // Cost: O(1).
  // Thread: any.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: O(1).
  // Source: —
  // Since: —
  const T *Slot() const noexcept {
    return reinterpret_cast<const T *>(buf_);
  }
};

} // namespace fn
