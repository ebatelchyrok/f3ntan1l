#pragma once

// fn:: one-shot wall-clock deadlines over CrtApi::NanoTime (no <chrono>,
// no TLS, no allocations). Sleeper (fn/sleeper.hpp) is the game-time gate
// ("every N sec"); Deadline is the timeout check ("until T").
//
// Clock contract: reads require InitCrt with NanoTime; without it HasClock()
// is false and the readers FN_ASSERT (silent 0.0 would make After(60) never
// expire). At/ExpiredAt/RemainingAt are pure constexpr and need no host.

#include "fn/crt.hpp"

namespace fn {

// True when a usable wall clock is available: NanoTime bound AND answering >= 0.0.
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline bool HasClock() noexcept {
  const CrtApi* crt = detail::LoadCrt();
  if (!crt || !crt->NanoTime)
    return false;
  return crt->NanoTime() >= 0.0;
}

// Host wall-clock seconds. Aborts without a clock (missing clock != epoch).
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline double NowSeconds() noexcept {
  const CrtApi* crt = detail::LoadCrt();
  FN_ASSERT(crt && crt->NanoTime,
            "fn::CrtApi::NanoTime not initialized");
  const double now = crt->NanoTime();
  FN_ASSERT(now >= 0.0, "fn::CrtApi::NanoTime unavailable");
  return now;
}

// One-shot deadline: poll Expired()/Remaining(). At() is pure constexpr;
// only After() reads the clock.
class Deadline {
  double at_ = 0.0;

  constexpr explicit Deadline(double at) noexcept : at_(at) {}

public:
  constexpr Deadline() noexcept = default;

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  static Deadline After(double seconds) noexcept {
    return Deadline(NowSeconds() + seconds);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  static constexpr Deadline At(double at_seconds) noexcept {
    return Deadline(at_seconds);
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr bool ExpiredAt(double now) const noexcept { return now >= at_; }
  // Signed: negative after expiry (overshoot == lateness).
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr double RemainingAt(double now) const noexcept {
    return at_ - now;
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool Expired() const noexcept { return ExpiredAt(NowSeconds()); }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  double Remaining() const noexcept { return RemainingAt(NowSeconds()); }
};

static_assert(Deadline::At(10.0).RemainingAt(4.0) == 6.0,
              "fn::Deadline remaining math");
static_assert(!Deadline::At(10.0).ExpiredAt(9.9) &&
                  Deadline::At(10.0).ExpiredAt(10.0),
              "fn::Deadline expiry boundary is inclusive");

} // namespace fn
