#pragma once

// Structured concurrency over the existing Jobs_* ABI: this Scope IS the
// §3 async_scope, spelled with the primitives this tree actually has.
//
// - async_scope + Jobs_ScopeEnter/Exit: no such verbs exist in the ABI
//   (see fn::par::Scope below), so scope entry IS AsyncSlot ownership —
//   Entry/Block owns one AsyncSlot<T> per spawned sender (the scope body),
//   and the plugin owner token captured by the exec schedulers is the
//   owner linkage in place of an enter/exit call.
// - start_detached(just_from(fn) | continues_on(WorkerPool())): that exact
//   pipeline IS fn::spawn below (Just() | ContinuesOn(WorkerPool()) |
//   Then(fn)) with AsyncSlot::Start as the detached start; Scope::Spawn
//   is the same detached start for caller-built senders, gated by the
//   scope StopSource (Spawn-after-stop returns false, nothing starts).
// - sync_wait(when_all(...)): JoinAll()/PollReady() IS that barrier over
//   the live slots (WhenAll/SyncWaitTimeout cover the fixed-arity and
//   single-sender cases; the scope barrier generalizes it to N entries).
// Cancellation mirrors async_scope: one shared StopSource whose Token()
// jobs poll at safe points; CancelAll() requests stop and cancels every
// in-flight slot, mirroring stop on scope exit.
//
// JoinHandle<T> owns one AsyncSlot<T>: spawn it with any sender, then
// join() (bounded blocking) or try_join() (non-blocking). Scope owns up to
// 16 type-erased handles: spawn barriers with JoinAll(), cancel everything
// with CancelAll(), and release without blocking in the destructor.
//
// Rules inherited from the ABI layer:
// - Join()/JoinAll() must not run on the main thread (they spin; the game
//   thread must keep pumping Tick). Violations trip FN_ASSERT.
// - GameTick senders are allowed (drained by host.Tick) but Join() on them
//   only makes sense off the main thread with a Tick pump running.
// - Cancel() is run-to-completion for already-running jobs: the job body
//   finishes, its result is dropped. Destroying a Scope with running jobs
//   is safe (AsyncSlot refcounting) and never blocks.
// - No new ABI, no TLS, no std::thread/mutex in these headers: allocation
//   goes through fn::exec quota helpers, waiting through _mm_pause.

#include "dota/detail/abi_autogen.hpp"
#include "dota/units.hpp"
#include "fn/crt.hpp"
#include "fn/exec.hpp"
#include "fn/option.hpp"
#include "fn/result.hpp"
#include "fn/stop_token.hpp"

#include <atomic>
#include <cstddef>
#include <cstdint>
#include <emmintrin.h>
#include <type_traits>
#include <utility>

namespace fn {

inline void AssertNotMainThread(const char *op) noexcept {
  if (::dota::detail::g_Api && ::dota::detail::g_Api->Jobs_IsMainThread &&
      ::dota::detail::g_Api->Jobs_IsMainThread()) {
    FN_ASSERT(false, op);
  }
}

template <typename T = void> class JoinHandle {
  exec::AsyncSlot<T> slot_{};
  bool started_ = false;
  bool cancelled_ = false;

public:
  constexpr JoinHandle() noexcept = default;
  JoinHandle(const JoinHandle &) = delete;
  JoinHandle &operator=(const JoinHandle &) = delete;
  JoinHandle(JoinHandle &&) noexcept = default;
  JoinHandle &operator=(JoinHandle &&) noexcept = default;
  ~JoinHandle() noexcept = default;

  template <typename Sender>
    requires exec::detail::IsSender<std::remove_cvref_t<Sender>>
  bool Start(Sender &&sender) noexcept {
    if (!slot_.Start(std::forward<Sender>(sender)))
      return false;
    started_ = true;
    cancelled_ = false;
    return true;
  }

  bool IsStarted() const noexcept { return started_; }
  bool IsPending() const noexcept { return started_ && slot_.IsPending(); }
  bool IsReady() const noexcept { return started_ && slot_.IsReady(); }

  void Cancel() noexcept {
    cancelled_ = true;
    slot_.Cancel();
  }

  Option<Result<T, exec::ExecError>> TryJoin() noexcept {
    if (!started_)
      return {};
    if (cancelled_) {
      return Option<Result<T, exec::ExecError>>(
          Result<T, exec::ExecError>::MakeErr(exec::ExecError::Cancelled));
    }
    return slot_.TakeResult();
  }

  Result<T, exec::ExecError> Join(dota::Duration timeout) noexcept {
    if (!started_)
      return Result<T, exec::ExecError>::MakeErr(exec::ExecError::Failed);
    if (cancelled_) {
      return Result<T, exec::ExecError>::MakeErr(exec::ExecError::Cancelled);
    }
    AssertNotMainThread("fn::JoinHandle::Join must not run on main thread");
    const double t0 = exec::detail::ExecNowSec();
    const double budget =
        timeout.seconds >= 0.0f ? static_cast<double>(timeout.seconds) : -1.0;
    for (;;) {
      if (auto ready = slot_.TakeResult(); ready.HasValue()) {
        return std::move(ready.Value());
      }
      if (t0 >= 0.0 && budget >= 0.0) {
        if (exec::detail::ExecNowSec() - t0 >= budget) {
          return Result<T, exec::ExecError>::MakeErr(exec::ExecError::Timeout);
        }
      }
      _mm_pause();
    }
  }

  Result<T, exec::ExecError> Join() noexcept {
    return Join(dota::Duration{30.0f});
  }
};

template <typename Fn> auto spawn(Fn &&fn) noexcept {
  auto sender = exec::Just() | exec::ContinuesOn(exec::WorkerPool()) |
                exec::Then(std::forward<Fn>(fn));
  using R = typename std::remove_cvref_t<decltype(sender)>::value_type;
  JoinHandle<R> handle;
  handle.Start(std::move(sender));
  return handle;
}

class Scope {
  struct Entry {
    void *ctx = nullptr;
    size_t bytes = 0;
    size_t align = 0;
    uint8_t kind = 0;
    bool cancelled = false;
    bool (*ready)(void *) noexcept = nullptr;
    void (*cancel)(void *) noexcept = nullptr;
    void (*destroy)(void *, size_t, size_t, uint8_t) noexcept = nullptr;
  };

  template <typename T> struct Block {
    exec::AsyncSlot<T> slot{};
    static bool Ready(void *p) noexcept {
      return static_cast<Block *>(p)->slot.IsReady();
    }
    static void Cancel(void *p) noexcept {
      static_cast<Block *>(p)->slot.Cancel();
    }
    static void Destroy(void *p, size_t bytes, size_t align,
                        uint8_t kind) noexcept {
      auto *self = static_cast<Block *>(p);
      self->~Block();
      exec::detail::ExecFree(self, bytes, align, kind);
    }
  };

  Entry entries_[16]{};
  uint8_t count_ = 0;
  // SAM-59: the single cancellation mechanism. The owner calls Stop() on
  // unload/hot reload; spawned jobs poll Token() at safe points. Receivers
  // do not consume it automatically (poll it where the job can stop).
  StopSource stop_{};

  void DestroyAt(uint8_t idx) noexcept {
    Entry &e = entries_[idx];
    if (e.ctx && e.destroy) {
      e.destroy(e.ctx, e.bytes, e.align, e.kind);
    }
    e = Entry{};
  }

public:
  static constexpr uint8_t kMaxEntries = 16;

  Scope() noexcept = default;
  Scope(const Scope &) = delete;
  Scope &operator=(const Scope &) = delete;

  ~Scope() noexcept { Clear(); }

  uint8_t ActiveCount() const noexcept { return count_; }

  size_t PendingCount() const noexcept {
    size_t n = 0;
    for (uint8_t i = 0; i < count_; ++i) {
      if (!entries_[i].cancelled && entries_[i].ready &&
          !entries_[i].ready(entries_[i].ctx)) {
        ++n;
      }
    }
    return n;
  }

  template <typename Sender>
    requires exec::detail::IsSender<std::remove_cvref_t<Sender>>
  bool Spawn(Sender &&sender) noexcept {
    using S = std::remove_cvref_t<Sender>;
    // async_scope binding: the scope StopSource is the senders' stop token.
    // Spawn-after-stop is rejected (nothing starts, no slot is consumed);
    // in-flight entries observe CancelAll via AsyncSlot::Cancel, and the
    // detached-sender rule holds: pool work goes through senders that carry
    // the plugin owner token, never as bare detached threads.
    if (stop_.stop_requested())
      return false;
    if (count_ >= kMaxEntries)
      return false;
    using T = typename S::value_type;
    using B = Block<T>;
    uint8_t kind = 0;
    void *raw = exec::detail::ExecAlloc(sizeof(B), alignof(B), kind);
    if (!raw)
      return false;
    auto *block = ::new (raw) B{};
    if (!block->slot.Start(std::forward<Sender>(sender))) {
      block->~B();
      exec::detail::ExecFree(raw, sizeof(B), alignof(B), kind);
      return false;
    }
    entries_[count_++] = Entry{block, sizeof(B), alignof(B), kind,
                               false, &B::Ready, &B::Cancel, &B::Destroy};
    return true;
  }

  StopToken Token() const noexcept { return stop_.token(); }
  StopSource &Stop() noexcept { return stop_; }

  void CancelAll() noexcept {
    stop_.request_stop();
    for (uint8_t i = 0; i < count_; ++i) {
      if (entries_[i].cancel && !entries_[i].cancelled) {
        entries_[i].cancel(entries_[i].ctx);
        entries_[i].cancelled = true;
      }
    }
  }

  // Non-blocking barrier: true when every non-cancelled entry is ready.
  // Never waits: callers poll it or pair it with a Tick pump.
  bool PollReady() const noexcept { return PendingCount() == 0; }

  bool JoinAll(dota::Duration timeout) noexcept {
    AssertNotMainThread("fn::Scope::JoinAll must not run on main thread");
    const double t0 = exec::detail::ExecNowSec();
    const double budget =
        timeout.seconds >= 0.0f ? static_cast<double>(timeout.seconds) : -1.0;
    for (;;) {
      if (PollReady())
        return true;
      if (t0 >= 0.0 && budget >= 0.0) {
        if (exec::detail::ExecNowSec() - t0 >= budget)
          return false;
      }
      _mm_pause();
    }
  }

  bool JoinAll() noexcept { return JoinAll(dota::Duration{30.0f}); }

  // Cancel everything and release all entries. Non-blocking with respect
  // to running jobs: their results are dropped on completion. Resets the
  // stop flag so the Scope is reusable after Clear (CancelAll alone stays
  // stopped until Clear).
  void Clear() noexcept {
    CancelAll();
    stop_.reset();
    for (uint8_t i = 0; i < count_; ++i) {
      DestroyAt(i);
    }
    count_ = 0;
  }
};

namespace par {

// Structured scope (rayon-style): the only permitted "bare" parallelism
// outside senders. All scope.Spawn(...) senders are joined (or cancelled) on
// scope exit. Quarantine caveat (SAM-57 §6.4 Р7): if the host reports
// ScopeExit/CancelByOwner false, live tasks OUTLIVE the exit call — unload
// safety comes from the module staying loaded (unload is forbidden until
// they drain), not from task absence. Never unload on false; retry JoinAll
// or let CancelByOwner finish the scope.
// Joining blocks: call from a worker/thread, never from the game thread
// (AssertNotMainThread trips otherwise). Host Jobs_ScopeEnter/Exit verbs link
// the scope to the owner token when present (SAM-57).
class Scope {
public:
    // SAM-57: structured scope поверх Jobs_ScopeEnter/Exit: хост гарантирует,
    // что unload/reload ждёт или отменяет все задачи scope. Без вербов —
    // прежний fn::Scope + owner-токен (совместимость).
    explicit Scope(uint64_t owner) noexcept : owner_(owner) {
        if (auto* api = ::dota::detail::g_Api; api && api->Jobs_ScopeEnter)
            scope_ = api->Jobs_ScopeEnter(owner);
    }

    Scope(const Scope&) = delete;
    Scope& operator=(const Scope&) = delete;

    // Деструктор НЕ трогает хост: Jobs_ScopeExit дренирует до таймаута хоста
    // (10с), скрытый блок в noexcept-деструкторе запрещён — контракт
    // «never blocks», как у dota::jobs::Scope без магии в деструкторе.
    // Незакрытый scope подбирает CancelByOwner при unload (host стирает
    // запись scope и стек owner_scopes_); результат карантина (false) и
    // повторный выход — только через явный JoinAll.
    ~Scope() noexcept = default;

    template <typename Sender>
    requires exec::detail::IsSender<std::remove_cvref_t<Sender>>
    bool Spawn(Sender&& sender) noexcept {
        return inner_.Spawn(std::forward<Sender>(sender));
    }

    void CancelAll() noexcept { inner_.CancelAll(); }
    bool PollReady() const noexcept { return inner_.PollReady(); }

    // false = карантин хоста (задачи scope живы): unload запрещён, повторный
    // JoinAll или CancelByOwner при unload добьёт scope.
    bool JoinAll(dota::Duration timeout) noexcept {
        AssertNotMainThread("fn::par::Scope::JoinAll must not run on main thread");
        const bool ok = inner_.JoinAll(timeout);
        const bool host_ok = ExitHostScope(); // дренирует scope хоста (до 10с)
        return ok && host_ok;
    }

    bool JoinAll() noexcept { return JoinAll(dota::Duration{30.0f}); }

    uint64_t Owner() const noexcept { return owner_; }
    uint64_t HostScope() const noexcept { return scope_; }

private:
    bool ExitHostScope() noexcept {
        if (scope_ == 0)
            return true;
        bool ok = true;
        if (auto* api = ::dota::detail::g_Api; api && api->Jobs_ScopeExit)
            ok = api->Jobs_ScopeExit(scope_);
        if (ok)
            scope_ = 0; // карантин: scope_ сохранён для повтора
        return ok;
    }

    uint64_t owner_ = 0;
    uint64_t scope_ = 0;
    ::fn::Scope inner_{};
};

// Structured fork-join: f receives a Scope&, all spawned work completes (or
// is cancelled with timeout) before scope() returns. Returns true when every
// spawned sender finished.
template <typename Fn>
requires std::invocable<Fn&, Scope&>
inline bool scope(uint64_t owner, Fn&& f,
                  dota::Duration timeout = dota::Duration{30.0f}) noexcept {
    Scope s(owner);
    f(s);
    return s.JoinAll(timeout);
}

} // namespace par

} // namespace fn
