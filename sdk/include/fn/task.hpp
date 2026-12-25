#pragma once

// Structured concurrency over the Jobs ABI.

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

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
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

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  template <typename Sender>
    requires exec::detail::IsSender<std::remove_cvref_t<Sender>>
  bool Start(Sender &&sender) noexcept {
    if (!slot_.Start(std::forward<Sender>(sender)))
      return false;
    started_ = true;
    cancelled_ = false;
    return true;
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool IsStarted() const noexcept { return started_; }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool IsPending() const noexcept { return started_ && slot_.IsPending(); }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool IsReady() const noexcept { return started_ && slot_.IsReady(); }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void Cancel() noexcept {
    cancelled_ = true;
    slot_.Cancel();
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  Option<Result<T, exec::ExecError>> TryJoin() noexcept {
    if (!started_)
      return {};
    if (cancelled_) {
      return Option<Result<T, exec::ExecError>>(
          Result<T, exec::ExecError>::MakeErr(exec::ExecError::Cancelled));
    }
    return slot_.TakeResult();
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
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
    // SAM-163 (R-03): helping вместо чистого _mm_pause — ждущий воркер
    // исполняет чужие задачи пула (та же донация трудом, что в host-Join2;
    // handle цели слот не хранит, поэтому донация приоритетом невозможна —
    // помогаем исполнением). Контракт stop — как у SpinLock: true гасит
    // помощь навсегда, ожидание продолжается до готовности/таймаута.
    bool stop_seen = false;
    for (;;) {
      if (auto ready = slot_.TakeResult(); ready.HasValue()) {
        return std::move(ready.Value());
      }
      if (t0 >= 0.0 && budget >= 0.0) {
        if (exec::detail::ExecNowSec() - t0 >= budget) {
          return Result<T, exec::ExecError>::MakeErr(exec::ExecError::Timeout);
        }
      }
      if (!stop_seen && ::dota::detail::g_Api &&
          ::dota::detail::g_Api->Jobs_YieldNow) {
        if (::dota::detail::g_Api->Jobs_YieldNow())
          stop_seen = true;
      } else {
        _mm_pause();
      }
    }
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  Result<T, exec::ExecError> Join() noexcept {
    return Join(dota::Duration{30.0f});
  }
};

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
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
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    static bool Ready(void *p) noexcept {
      return static_cast<Block *>(p)->slot.IsReady();
    }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    static void Cancel(void *p) noexcept {
      static_cast<Block *>(p)->slot.Cancel();
    }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    static void Destroy(void *p, size_t bytes, size_t align,
                        uint8_t kind) noexcept {
      auto *self = static_cast<Block *>(p);
      self->~Block();
      exec::detail::ExecFree(self, bytes, align, kind);
    }
  };

  Entry entries_[16]{};
  uint8_t count_ = 0;
  // SAM-59: single cancellation mechanism — owner calls Stop() on unload;
  // jobs poll Token() at safe points.
  StopSource stop_{};

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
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

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  uint8_t ActiveCount() const noexcept { return count_; }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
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

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  template <typename Sender>
    requires exec::detail::IsSender<std::remove_cvref_t<Sender>>
  bool Spawn(Sender &&sender) noexcept {
    using S = std::remove_cvref_t<Sender>;
    // Spawn-after-stop is rejected; pool work only via senders with owner token.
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

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  StopToken Token() const noexcept { return stop_.token(); }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  StopSource &Stop() noexcept { return stop_; }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void CancelAll() noexcept {
    stop_.request_stop();
    for (uint8_t i = 0; i < count_; ++i) {
      if (entries_[i].cancel && !entries_[i].cancelled) {
        entries_[i].cancel(entries_[i].ctx);
        entries_[i].cancelled = true;
      }
    }
  }

  // Non-blocking barrier: no wait, poll or pair with a Tick pump.
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool PollReady() const noexcept { return PendingCount() == 0; }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool JoinAll(dota::Duration timeout) noexcept {
    AssertNotMainThread("fn::Scope::JoinAll must not run on main thread");
    const double t0 = exec::detail::ExecNowSec();
    const double budget =
        timeout.seconds >= 0.0f ? static_cast<double>(timeout.seconds) : -1.0;
    // SAM-163 (R-03): helping как в JoinHandle::Join выше.
    bool stop_seen = false;
    for (;;) {
      if (PollReady())
        return true;
      if (t0 >= 0.0 && budget >= 0.0) {
        if (exec::detail::ExecNowSec() - t0 >= budget)
          return false;
      }
      if (!stop_seen && ::dota::detail::g_Api &&
          ::dota::detail::g_Api->Jobs_YieldNow) {
        if (::dota::detail::g_Api->Jobs_YieldNow())
          stop_seen = true;
      } else {
        _mm_pause();
      }
    }
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool JoinAll() noexcept { return JoinAll(dota::Duration{30.0f}); }

  // Cancel everything, drop results, reset the stop flag (reusable Scope).
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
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

// Structured scope: all Spawn(...) senders joined/cancelled on scope exit.
// Quarantine (SAM-57 §6.4): on host false tasks OUTLIVE the exit — never
// unload, retry JoinAll or let CancelByOwner finish; never join on game thread.
class Scope {
public:
    // SAM-57: хост ждёт/отменяет задачи scope при unload; без вербов — fn::Scope.
    explicit Scope(uint64_t owner) noexcept : owner_(owner) {
        if (auto* api = ::dota::detail::g_Api; api && api->Jobs_ScopeEnter)
            scope_ = api->Jobs_ScopeEnter(owner);
    }

    Scope(const Scope&) = delete;
    Scope& operator=(const Scope&) = delete;

    // Деструктор НЕ трогает хост («never blocks»); незакрытый scope
    // подбирает CancelByOwner при unload, повторный выход — через JoinAll.
    ~Scope() noexcept = default;

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    template <typename Sender>
    requires exec::detail::IsSender<std::remove_cvref_t<Sender>>
    bool Spawn(Sender&& sender) noexcept {
        return inner_.Spawn(std::forward<Sender>(sender));
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    void CancelAll() noexcept { inner_.CancelAll(); }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    bool PollReady() const noexcept { return inner_.PollReady(); }

    // false = карантин хоста: unload запрещён, добей JoinAll/CancelByOwner.
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    bool JoinAll(dota::Duration timeout) noexcept {
        AssertNotMainThread("fn::par::Scope::JoinAll must not run on main thread");
        const bool ok = inner_.JoinAll(timeout);
        const bool host_ok = ExitHostScope(); // дренирует scope хоста (до 10с)
        return ok && host_ok;
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    bool JoinAll() noexcept { return JoinAll(dota::Duration{30.0f}); }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    uint64_t Owner() const noexcept { return owner_; }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    uint64_t HostScope() const noexcept { return scope_; }

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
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

// Structured fork-join: all spawned work completes (or is cancelled) before return.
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
