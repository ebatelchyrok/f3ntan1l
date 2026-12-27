#pragma once

// Minimal cooperative cancellation: plugin-owned source, non-owning token.
//
// A StopSource lives wherever the plugin lives (member, HotState slot, or
// quota allocation) and is never transferred to a job. Jobs receive a
// StopToken snapshot (a single POD pointer) and poll stop_requested() at
// safe points. No TLS, no heap, no imports: COFF-safe by construction.

#include <atomic>
#include <type_traits>

#include "fn/crt.hpp"

namespace fn {

class StopToken {
  const std::atomic<bool> *flag_ = nullptr;

public:
  constexpr StopToken() noexcept = default;
  constexpr explicit StopToken(const std::atomic<bool> *flag) noexcept
      : flag_(flag) {}

  constexpr bool stop_possible() const noexcept { return flag_ != nullptr; }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool stop_requested() const noexcept {
    return flag_ != nullptr && flag_->load(std::memory_order_acquire);
  }

  constexpr explicit operator bool() const noexcept {
    return stop_possible();
  }
};

static_assert(std::is_trivially_copyable_v<StopToken>,
              "fn::StopToken must stay a POD snapshot");
static_assert(sizeof(StopToken) == sizeof(void *),
              "fn::StopToken must stay pointer-sized");

class StopSource {
  std::atomic<bool> flag_{false};

public:
  StopSource() noexcept = default;
  StopSource(const StopSource &) = delete;
  StopSource &operator=(const StopSource &) = delete;
  // Move copies the flag value. Moves exist only for reflect arity
  // probing (unevaluated, never runs) and pre-publish setup: a moved-from
  // source keeps its address, so tokens issued before the move keep watching
  // the old flag. Never move while tokens are outstanding or armed — moving
  // armed state silently drops the cancellation for old observers.
  StopSource(StopSource &&o) noexcept
      : flag_(o.flag_.load(std::memory_order_relaxed)) {
    FN_ASSERT(!o.stop_requested(),
              "fn::StopSource: moving an armed source orphans its tokens");
  }
  StopSource &operator=(StopSource &&o) noexcept {
    FN_ASSERT(!o.stop_requested() && !stop_requested(),
              "fn::StopSource: moving an armed source orphans its tokens");
    flag_.store(o.flag_.load(std::memory_order_relaxed),
                std::memory_order_relaxed);
    return *this;
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void request_stop() noexcept {
    flag_.store(true, std::memory_order_release);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void reset() noexcept { flag_.store(false, std::memory_order_release); }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool stop_requested() const noexcept {
    return flag_.load(std::memory_order_acquire);
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  StopToken token() const noexcept { return StopToken{&flag_}; }
};

} // namespace fn
