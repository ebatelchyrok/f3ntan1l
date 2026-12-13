#pragma once

// fn:: one-shot deadlines over the CrtApi wall clock (no <chrono>, no TLS,
// no allocations). Sleeper (fn/sleeper.hpp) is the game-time cooldown gate
// ("every N sec"); Deadline is the timeout/budget check ("until T").
// Wall seconds come from CrtApi::NanoTime; game-time deadlines live in
// Sleeper, never here.
//
// Clock contract: wall-clock reads require InitCrt with NanoTime. HasClock()
// probes availability (verb bound AND the host clock behind it answers >= 0.0);
// NowSeconds()/After()/Expired()/Remaining() FN_ASSERT without it
// (same loud contract as fn/math — a silent 0.0 would turn After(60) on a
// dead clock into At(60), which never expires). At/ExpiredAt/RemainingAt are
// pure constexpr and need no host. ExecNowSec instead returns a -1.0 sentinel
// (its call sites spin unbounded without a clock); time.hpp has no fallback.

#include "fn/crt.hpp"

namespace fn {

// True when a usable wall clock is available: the CrtApi table with a
// NanoTime verb is bound AND the host clock behind it answers >= 0.0
// (BoundNanoTime() returns -1.0 when Clock_GetRealTime is absent, which is
// "no clock", never the epoch).
inline bool HasClock() noexcept {
  const CrtApi* crt = detail::LoadCrt();
  if (!crt || !crt->NanoTime)
    return false;
  return crt->NanoTime() >= 0.0;
}

// Host wall-clock seconds. Aborts when the table, the NanoTime verb, or the
// host clock behind it is absent (missing clock != epoch).
inline double NowSeconds() noexcept {
  const CrtApi* crt = detail::LoadCrt();
  FN_ASSERT(crt && crt->NanoTime,
            "fn::CrtApi::NanoTime not initialized");
  const double now = crt->NanoTime();
  FN_ASSERT(now >= 0.0, "fn::CrtApi::NanoTime unavailable");
  return now;
}

// One-shot deadline: poll Expired()/Remaining() in the hot loop. At() is
// pure constexpr (unit-testable without a host); only After() reads the clock.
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
  // Signed: negative after expiry (overshoot == lateness, no clamp).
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
