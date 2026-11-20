#pragma once

// Minimal structured concurrency over the existing Jobs_* ABI.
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
#include "fn/core_stl.hpp"
#include "fn/exec.hpp"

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

  void CancelAll() noexcept {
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
  // to running jobs: their results are dropped on completion.
  void Clear() noexcept {
    CancelAll();
    for (uint8_t i = 0; i < count_; ++i) {
      DestroyAt(i);
    }
    count_ = 0;
  }
};

} // namespace fn
