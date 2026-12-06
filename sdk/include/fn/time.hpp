#pragma once

// fn:: one-shot deadlines over the CrtApi wall clock (no <chrono>, no TLS,
// no allocations). Sleeper (fn/sleeper.hpp) is the game-time cooldown gate
// ("every N sec"); Deadline is the timeout/budget check ("until T").
//
// Clocks: wall seconds from CrtApi::NanoTime (the host reports seconds).
// Game-time deadlines intentionally live in Sleeper, not here.

#include "fn/crt.hpp"

namespace fn {

// Seconds on the host wall clock; 0.0 when the CrtApi table is absent.
inline double NowSeconds() noexcept {
  return (detail::g_Crt && detail::g_Crt->NanoTime) ? detail::g_Crt->NanoTime()
                                                   : 0.0;
}

// One-shot deadline: poll Expired()/Remaining() in the hot loop. The At()
// constructors are pure and constexpr so budget math stays unit-testable
// without a host; only After() reads the clock.
class Deadline {
  double at_ = 0.0;

  constexpr explicit Deadline(double at) noexcept : at_(at) {}

public:
  constexpr Deadline() noexcept = default;

  static Deadline After(double seconds) noexcept {
    return Deadline(NowSeconds() + seconds);
  }
  static constexpr Deadline At(double at_seconds) noexcept {
    return Deadline(at_seconds);
  }

  constexpr bool ExpiredAt(double now) const noexcept { return now >= at_; }
  constexpr double RemainingAt(double now) const noexcept {
    return at_ - now;
  }

  bool Expired() const noexcept { return ExpiredAt(NowSeconds()); }
  double Remaining() const noexcept { return RemainingAt(NowSeconds()); }
};

static_assert(Deadline::At(10.0).RemainingAt(4.0) == 6.0,
              "fn::Deadline remaining math");
static_assert(!Deadline::At(10.0).ExpiredAt(9.9) &&
                  Deadline::At(10.0).ExpiredAt(10.0),
              "fn::Deadline expiry boundary is inclusive");

} // namespace fn
