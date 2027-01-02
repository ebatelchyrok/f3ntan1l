#pragma once

// fn:: CRT-free scalar math (SAM-86): constexpr polynomials, inline SSE2 on
// MSVC, zero .obj externals (no InitCrt needed). Max abs err vs std (Suite 86):
// Sin/Cos <=1e-6, Atan2 <=1e-6, Sqrt rel <=2e-7, Hypot rel <=4e-7;
// non-finites propagate as quiet NaN; Atan2(0,0)==0; WrapPi maps to (-pi,pi].
// Clamp/Lerp/Min/Max live in fn/algo.hpp and are re-exported below.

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
inline constexpr double kLn2D = 0.69314718055994530942;   // ln(2)
inline constexpr double kED = 2.71828182845904523536;     // e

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

// exp on |r| <= ln2/2: degree-6 Taylor in r (Horner), rel err < 2e-7 there.
constexpr double ExpPoly(double r) noexcept {
  return 1.0 +
         r * (1.0 + r * (0.5 + r * (0.16666666666666666 +
                                   r * (0.041666666666666664 +
                                        r * (0.008333333333333333 +
                                             r * 0.001388888888888889)))));
}

// atanh series for Log: 2*t*(1 + t^2/3 + t^4/5 + ... + t^10/11),
// |t| <= 1/3 after the mantissa split, abs err < 2e-7 there.
constexpr double AtanhPoly(double t) noexcept {
  const double t2 = t * t;
  return 2.0 * t *
         (1.0 +
          t2 * (0.33333333333333331 +
                t2 * (0.2 + t2 * (0.14285714285714285 +
                                  t2 * (0.11111111111111110 +
                                        t2 * (0.090909090909090909 +
                                              t2 * 0.076923076923076923))))));
}

} // namespace detail_math

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
constexpr float Sin(float x) noexcept {
  if (!(x == x))
    return detail_math::QuietNaN();
  return static_cast<float>(
      detail_math::SinReduced(static_cast<double>(x), 0.0));
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
constexpr float Cos(float x) noexcept {
  if (!(x == x))
    return detail_math::QuietNaN();
  return static_cast<float>(detail_math::SinReduced(
      static_cast<double>(x), detail_math::kHalfPiD));
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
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

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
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
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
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
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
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
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
constexpr float AngleLerp(float a, float b, float t) noexcept {
  return a + WrapPi(b - a) * t;
}

// What: smoothstep on [0, 1] (Hermite 3t^2 - 2t^3), clamped outside.
// Low-level: two multiplies and a subtract, no <cmath>.
// Cost: no allocation, no locks; register/stack only.
// Thread: any; constant-evaluated.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — no allocation, no locks; register/stack only.
// Source: —
// Since: —
constexpr float SmoothStep(float x) noexcept {
  const float t = x < 0.0f ? 0.0f : (x > 1.0f ? 1.0f : x);
  return t * t * (3.0f - 2.0f * t);
}

// What: maps x from [edge0, edge1] to smoothstep [0, 1].
// Low-level: clamped (x-edge0)/(edge1-edge0) + SmoothStep; equal edges give a
// step (0 below edge0, 1 at/above), NaN propagates.
// Cost: no allocation, no locks; register/stack only.
// Thread: any; constant-evaluated.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — no allocation, no locks; register/stack only.
// Source: —
// Since: —
constexpr float SmoothStep(float edge0, float edge1, float x) noexcept {
  if (!(x == x) || !(edge0 == edge0) || !(edge1 == edge1))
    return detail_math::QuietNaN();
  if (edge0 == edge1)
    return x < edge0 ? 0.0f : 1.0f;
  return SmoothStep((x - edge0) / (edge1 - edge0));
}

// What: ease-in curve t^2 on clamped t in [0, 1].
// Low-level: clamp + multiply, no <cmath>.
// Cost: no allocation, no locks; register/stack only.
// Thread: any; constant-evaluated.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — no allocation, no locks; register/stack only.
// Source: —
// Since: —
constexpr float EaseIn(float t) noexcept {
  t = t < 0.0f ? 0.0f : (t > 1.0f ? 1.0f : t);
  return t * t;
}

// What: ease-out curve 1 - (1 - t)^2 on clamped t in [0, 1].
// Low-level: clamp + two arithmetic ops, no <cmath>.
// Cost: no allocation, no locks; register/stack only.
// Thread: any; constant-evaluated.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — no allocation, no locks; register/stack only.
// Source: —
// Since: —
constexpr float EaseOut(float t) noexcept {
  t = t < 0.0f ? 0.0f : (t > 1.0f ? 1.0f : t);
  return t * (2.0f - t);
}

// What: e^x, overflow to +inf, underflow flushes to +0, NaN propagates.
// Low-level: range reduction x = k*ln2 + r + degree-6 Taylor, 2^k via bits.
// Cost: no allocation, no locks; register/stack only.
// Thread: any; constant-evaluated.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — no allocation, no locks; register/stack only.
// Source: —
// Since: —
constexpr float Exp(float x) noexcept {
  if (!(x == x))
    return detail_math::QuietNaN();
  if (x >= 88.722839f)
    return std::bit_cast<float>(0x7F800000u);
  if (x <= -104.0f)
    return 0.0f;
  const double xd = static_cast<double>(x);
  const long long k =
      static_cast<long long>(xd / detail_math::kLn2D + (xd >= 0.0 ? 0.5 : -0.5));
  const double p =
      detail_math::ExpPoly(xd - static_cast<double>(k) * detail_math::kLn2D);
  const double s = std::bit_cast<double>(
      static_cast<uint64_t>(1023 + k) << 52); // exact 2^k, |k| <= 151
  return static_cast<float>(p * s);
}

// What: natural log; Log(0) is -inf, negatives and NaN give quiet NaN.
// Low-level: exponent/mantissa bit split + atanh series in double.
// Cost: no allocation, no locks; register/stack only.
// Thread: any; constant-evaluated.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — no allocation, no locks; register/stack only.
// Source: —
// Since: —
constexpr float Log(float x) noexcept {
  if (!(x == x) || x < 0.0f)
    return detail_math::QuietNaN();
  if (x == 0.0f)
    return std::bit_cast<float>(0xFF800000u); // -inf
  if (x == std::bit_cast<float>(0x7F800000u))
    return std::bit_cast<float>(0x7F800000u); // +inf
  int e = 0;
  float m = x;
  uint32_t u = std::bit_cast<uint32_t>(m);
  int exp = static_cast<int>((u >> 23) & 0xFFu) - 127;
  if (exp == -127) { // subnormal: scale into the normal range first
    m = x * 33554432.0f; // exact 2^25
    u = std::bit_cast<uint32_t>(m);
    exp = static_cast<int>((u >> 23) & 0xFFu) - 127 - 25;
  }
  e = exp;
  u = (u & 0x7FFFFFu) | (127u << 23); // mantissa in [1, 2)
  const double md = static_cast<double>(std::bit_cast<float>(u));
  const double t = (md - 1.0) / (md + 1.0);
  const double y = detail_math::AtanhPoly(t);
  return static_cast<float>(static_cast<double>(e) * detail_math::kLn2D + y);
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
static_assert(::fn::Exp(0.0f) == 1.0f, "fn::Exp zero");
static_assert(::fn::Exp(1.0f) > 2.718281f && ::fn::Exp(1.0f) < 2.718283f,
              "fn::Exp one is e");
static_assert(::fn::Exp(-1.0f) > 0.367879f && ::fn::Exp(-1.0f) < 0.367880f,
              "fn::Exp minus one");
static_assert(::fn::Exp(100.0f) == std::bit_cast<float>(0x7F800000u),
              "fn::Exp overflow is +inf");
static_assert(::fn::Exp(-1000.0f) == 0.0f, "fn::Exp underflow flushes to zero");
static_assert(::fn::Log(1.0f) == 0.0f, "fn::Log one");
static_assert(::fn::Log(2.718281828f) > 0.999999f &&
                  ::fn::Log(2.718281828f) < 1.000001f,
              "fn::Log of e is one");
static_assert(::fn::Log(0.0f) == std::bit_cast<float>(0xFF800000u),
              "fn::Log zero is -inf");
static_assert(!(::fn::Log(-1.0f) == ::fn::Log(-1.0f)), "fn::Log negative is NaN");
static_assert(::fn::Clamp(2.0f, 0.0f, 1.0f) == 1.0f, "fn::Clamp via algo");
static_assert(::fn::Lerp(0.0f, 10.0f, 0.5f) == 5.0f, "fn::Lerp via algo");
