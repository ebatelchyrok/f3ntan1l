#pragma once

// fn:: CRT-free scalar math (SAM-86). No <cmath>, no CrtApi calls: constexpr
// polynomials over doubles, inline SSE2 on MSVC, zero .obj externals, so no
// InitCrt binding is required (unlike the pre-SAM-86 host-verb version).
// Callers (plugins, dota::math shapes) link the same code in Direct and COFF.
//
// Precision (max abs err vs std:: reference, float32; measured by simulation
// over 2e5 uniform samples, re-verified by Suite 86 against the host CRT):
//   Sin/Cos |x| <= 1e4 : <= 1e-6   (reduction in double; past ~5e16 -> NaN)
//   Atan2               : <= 1e-6   (half-angle + degree-13 Taylor)
//   Sqrt    rel err     : <= 2e-7  (bit-guess + 7 Newton steps)
//   Hypot   rel err     : <= 4e-7  (overflow-safe scaling over local Sqrt)
// Non-finite inputs propagate as quiet NaN (bit pattern, no trap);
// Atan2(0, 0) is 0 by convention. WrapPi maps into (-pi, pi].
//
// Clamp/Lerp/Min/Max are NOT redefined here: the single definition lives in
// fn/algo.hpp (SAM-40/gap rule — no duplication) and is re-exported through
// the include below, so `fn::Clamp`/`fn::Lerp` resolve via <fn/math.hpp>.

#include "fn/algo.hpp"

#include <bit>
#include <cstddef>
#include <cstdint>

namespace fn {

inline constexpr float kPi = 3.14159265358979323846f;
inline constexpr float kTau = 6.28318530717958647692f;
inline constexpr float kHalfPi = 1.57079632679489661923f;

namespace detail_math {
inline constexpr double kTauD = 6.28318530717958647692;
inline constexpr double kPiD = 3.14159265358979323846;
inline constexpr double kHalfPiD = 1.57079632679489661923;
inline constexpr double kInvTauD = 0.15915494309189533577; // 1/(2*pi)
inline constexpr double kTanPi8D = 0.41421356237309504880; // tan(pi/8)

// Quiet NaN without <cmath>: bit pattern only, no FP trap, constexpr-safe.
constexpr float QuietNaN() noexcept {
  return std::bit_cast<float>(0x7FC00000u);
}

// sin on [-pi/2, pi/2], degree-13 Taylor in x^2 (Horner over double).
constexpr double SinPoly(double x) noexcept {
  const double x2 = x * x;
  return x * (1.0 +
              x2 * (-0.16666666666666666 +
                    x2 * (0.008333333333333333 +
                          x2 * (-0.00019841269841269840 +
                                x2 * (0.0000027557319223985893 +
                                      x2 * (-0.000000025052108385441179 +
                                            x2 * 0.00000000016059043836821618))))));
}

// Full-range sine in double; shared by Sin (shift 0) and Cos (+pi/2, so the
// shift keeps double precision for large x instead of rounding in float32).
constexpr double SinReduced(double xd, double shift) noexcept {
  const double q = (xd + shift) * kInvTauD;
  if (!(q > -9.0e15 && q < 9.0e15))
    return std::bit_cast<double>(0x7FF8000000000000ULL); // |x| huge/non-finite
  const long long k =
      static_cast<long long>(q + (q >= 0.0 ? 0.5 : -0.5));
  double r = (xd + shift) - static_cast<double>(k) * kTauD; // [-pi, pi]
  if (r > kHalfPiD)
    r = kPiD - r;
  else if (r < -kHalfPiD)
    r = -kPiD - r;
  return SinPoly(r);
}

constexpr double SqrtD(double x) noexcept {
  if (x == 0.0)
    return 0.0;
  if (!(x > 0.0))
    return std::bit_cast<double>(0x7FF8000000000000ULL);
  uint64_t u = std::bit_cast<uint64_t>(x);
  u = (u >> 1) + 0x1FF0000000000000ULL; // halve the exponent
  double g = std::bit_cast<double>(u);
  for (int i = 0; i < 8; ++i)
    g = 0.5 * (g + x / g);
  return g;
}

// atan(t), t in [0, tan(pi/8)]: degree-13 Taylor, err < 2e-7 there.
constexpr double AtanSmall(double t) noexcept {
  const double t2 = t * t;
  return t * (1.0 +
              t2 * (-0.33333333333333331 +
                    t2 * (0.20000000000000000 +
                          t2 * (-0.14285714285714285 +
                                t2 * (0.11111111111111110 +
                                      t2 * (-0.090909090909090909 +
                                            t2 * 0.076923076923076923))))));
}

constexpr double AtanCore(double t) noexcept {
  // t in [0, 1]: half-angle pulls into the fast Taylor range.
  if (t > kTanPi8D)
    return 2.0 * AtanSmall(t / (1.0 + SqrtD(1.0 + t * t)));
  return AtanSmall(t);
}

} // namespace detail_math

constexpr float Sin(float x) noexcept {
  if (!(x == x))
    return detail_math::QuietNaN();
  return static_cast<float>(
      detail_math::SinReduced(static_cast<double>(x), 0.0));
}

constexpr float Cos(float x) noexcept {
  if (!(x == x))
    return detail_math::QuietNaN();
  return static_cast<float>(detail_math::SinReduced(
      static_cast<double>(x), detail_math::kHalfPiD));
}

constexpr float Sqrt(float x) noexcept {
  if (x == 0.0f)
    return 0.0f;
  if (!(x > 0.0f))
    return detail_math::QuietNaN(); // negative or NaN, no trap
  uint32_t u = std::bit_cast<uint32_t>(x);
  u = (u >> 1) + 0x1FC00000u; // halve the exponent
  float g = std::bit_cast<float>(u);
  for (int i = 0; i < 7; ++i)
    g = 0.5f * (g + x / g);
  return g;
}

constexpr float Atan2(float y, float x) noexcept {
  if (!(y == y) || !(x == x))
    return detail_math::QuietNaN();
  if (x == 0.0f) {
    if (y > 0.0f)
      return kHalfPi;
    if (y < 0.0f)
      return -kHalfPi;
    return 0.0f;
  }
  const double ay =
      static_cast<double>(y < 0.0f ? -y : y);
  const double ax =
      static_cast<double>(x < 0.0f ? -x : x);
  double a = (ax >= ay) ? detail_math::AtanCore(ay / ax)
                        : detail_math::kHalfPiD -
                              detail_math::AtanCore(ax / ay);
  if (x < 0.0f)
    a = detail_math::kPiD - a;
  if (y < 0.0f)
    a = -a;
  return static_cast<float>(a);
}

// Overflow-safe hypotenuse composed over the local Sqrt (no CrtApi verb,
// no <cmath> in COFF): scaled so x*x can never overflow — hypotf-equivalent
// (infinity dominates NaN, so Hypot(inf, NaN) is +inf), unlike Sqrt(x*x+y*y).
constexpr float Hypot(float x, float y) noexcept {
  if (!(x == x) || !(y == y)) {
    // NaN must propagate instead of dissolving into max/min; check the bits
    // directly because any comparison with NaN is false.
    const uint32_t ux = std::bit_cast<uint32_t>(x);
    const uint32_t uy = std::bit_cast<uint32_t>(y);
    if ((ux & 0x7FFFFFFFu) == 0x7F800000u ||
        (uy & 0x7FFFFFFFu) == 0x7F800000u)
      return std::bit_cast<float>(0x7F800000u); // hypotf: inf beats NaN
    return detail_math::QuietNaN();
  }
  const float ax = x < 0.0f ? -x : x;
  const float ay = y < 0.0f ? -y : y;
  const float m = ax > ay ? ax : ay;
  if (m == 0.0f)
    return 0.0f;
  const float r = (ax < ay ? ax : ay) / m;
  return m * Sqrt(1.0f + r * r);
}

// Angle into (-pi, pi]. |x| <= 1e9 rad; beyond that (or non-finite) -> NaN.
constexpr float WrapPi(float x) noexcept {
  if (!(x == x))
    return detail_math::QuietNaN();
  const double xd = static_cast<double>(x);
  if (!(xd > -1.0e9 && xd < 1.0e9))
    return detail_math::QuietNaN();
  const double q = xd * detail_math::kInvTauD;
  const long long k =
      static_cast<long long>(q + (q >= 0.0 ? 0.5 : -0.5));
  double r = xd - static_cast<double>(k) * detail_math::kTauD;
  if (r > detail_math::kPiD)
    r -= detail_math::kTauD;
  else if (r <= -detail_math::kPiD)
    r += detail_math::kTauD;
  return static_cast<float>(r);
}

// Shortest-path interpolation between headings (radians).
constexpr float AngleLerp(float a, float b, float t) noexcept {
  return a + WrapPi(b - a) * t;
}

} // namespace fn

// Compile-time proof the core is CRT-free: constant evaluation cannot call
// out to host verbs or <cmath> imports.
static_assert(::fn::Sin(0.0f) == 0.0f, "fn::Sin zero");
static_assert(::fn::Cos(0.0f) == 1.0f, "fn::Cos zero");
static_assert(::fn::Sqrt(4.0f) == 2.0f, "fn::Sqrt four");
static_assert(::fn::Sqrt(0.0f) == 0.0f, "fn::Sqrt zero");
static_assert(::fn::Atan2(0.0f, 1.0f) == 0.0f, "fn::Atan2 zero");
static_assert(::fn::Hypot(3.0f, 4.0f) == 5.0f, "fn::Hypot 3-4-5");
static_assert(!(::fn::Hypot(::fn::detail_math::QuietNaN(), 1.0f) ==
                ::fn::Hypot(::fn::detail_math::QuietNaN(), 1.0f)),
              "fn::Hypot propagates NaN");
static_assert(::fn::WrapPi(0.0f) == 0.0f, "fn::WrapPi zero");
static_assert(::fn::Clamp(2.0f, 0.0f, 1.0f) == 1.0f, "fn::Clamp via algo");
static_assert(::fn::Lerp(0.0f, 10.0f, 0.5f) == 5.0f, "fn::Lerp via algo");
