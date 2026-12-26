#pragma once


#include "dota/units.hpp"
#include "fn/crt.hpp"

#include <type_traits>

namespace fn {

namespace temporal_detail {

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline float Now() noexcept {
  const CrtApi* crt = detail::LoadCrt();
  return (crt && crt->GameTime) ? crt->GameTime() : 0.0f;
}

} // namespace temporal_detail

class Edge {
  bool armed_ = false;
  bool prev_ = false;

public:
  constexpr Edge() noexcept = default;

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool Rising(bool v) noexcept {
    if (!armed_) {
      armed_ = true;
      prev_ = v;
      return false;
    }
    const bool edge = v && !prev_;
    prev_ = v;
    return edge;
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool Falling(bool v) noexcept {
    if (!armed_) {
      armed_ = true;
      prev_ = v;
      return false;
    }
    const bool edge = !v && prev_;
    prev_ = v;
    return edge;
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool Changed(bool v) noexcept {
    if (!armed_) {
      armed_ = true;
      prev_ = v;
      return false;
    }
    const bool edge = v != prev_;
    prev_ = v;
    return edge;
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void Reset() noexcept {
    armed_ = false;
    prev_ = false;
  }
};

template <typename T> struct Hysteresis {
  T enter_{};
  T exit_{};
  bool active_ = false;

  constexpr Hysteresis() noexcept = default;
  constexpr Hysteresis(T enter, T exit) noexcept : enter_(enter), exit_(exit) {}

  bool Update(T v) noexcept {
    if (!active_) {
            const bool low_band = !(exit_ < enter_);
      active_ = low_band ? !(enter_ < v) : !(v < enter_);
    } else {
            const bool low_band = !(exit_ < enter_);
      if (low_band ? !(v < exit_) : !(exit_ < v)) {
        active_ = false;
      }
    }
    return active_;
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void Reset() noexcept { active_ = false; }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool IsActive() const noexcept { return active_; }
  constexpr explicit operator bool() const noexcept { return active_; }
};

// Latch<T>: держит значение Duration, пока предикат истинен, иначе перезахват.
template <typename T> struct Latch {
  T value_{};
  dota::Duration window_{};
  float hold_until_ = 0.0f;
  bool has_ = false;

  constexpr Latch() noexcept = default;
  constexpr explicit Latch(dota::Duration window) noexcept : window_(window) {}

  template <typename Pred> T Hold(const T &candidate, Pred &&pred) noexcept {
    const float now = temporal_detail::Now();
    if (has_ && now < hold_until_ && static_cast<bool>(pred(value_))) {
      return value_;
    }
    if (static_cast<bool>(pred(candidate))) {
      value_ = candidate;
      hold_until_ = now + window_.seconds;
      has_ = true;
      return value_;
    }
    has_ = false;
    return candidate;
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void Release() noexcept { has_ = false; }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool Has() const noexcept { return has_; }
  constexpr explicit operator bool() const noexcept { return has_; }
};

struct StableFor {
  dota::Duration need_{};
  float since_ = 0.0f;
  bool running_ = false;

  constexpr StableFor() noexcept = default;
  constexpr explicit StableFor(dota::Duration need) noexcept : need_(need) {}

  bool Update(bool ok) noexcept {
    const float now = temporal_detail::Now();
    if (!ok) {
      running_ = false;
      return false;
    }
    if (!running_) {
      running_ = true;
      since_ = now;
    }
    return (now - since_) >= need_.seconds;
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void Reset() noexcept { running_ = false; }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool Running() const noexcept { return running_; }
};

enum class ConfirmState : uint8_t { Waiting = 0, Ready = 1, Expired = 2 };

class Confirm {
  float due_ = 0.0f;
  bool armed_ = false;

public:
  constexpr Confirm() noexcept = default;

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void Arm(dota::Duration window) noexcept {
    due_ = temporal_detail::Now() + window.seconds;
    armed_ = true;
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  template <typename Pred>
  ConfirmState Poll(Pred &&verify) noexcept(std::is_nothrow_invocable_v<Pred>) {
    if (!armed_) {
      return ConfirmState::Expired;
    }
    if (static_cast<bool>(verify())) {
      armed_ = false;
      return ConfirmState::Ready;
    }
    if (temporal_detail::Now() >= due_) {
      armed_ = false;
      return ConfirmState::Expired;
    }
    return ConfirmState::Waiting;
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void Reset() noexcept { armed_ = false; }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool Armed() const noexcept { return armed_; }
  constexpr explicit operator bool() const noexcept { return armed_; }
};

} // namespace fn
