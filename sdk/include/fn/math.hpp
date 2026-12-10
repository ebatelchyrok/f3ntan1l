#pragma once

// fn:: scalar math 1:1 over the CrtApi whitelist (no <cmath> in COFF:
// <cmath> lowers to host-CRT calls on some configs, which the .obj audit
// rejects as externals outside the whitelist). Thin wrappers, no hidden
// state — the low-level layer is the CrtApi table call itself.
//
// Binding contract: InitCrt with the Math verb required; unbound calls
// FN_ASSERT (no COFF math imports outside the whitelist; fn_runtime.md §1).

#include "fn/crt.hpp"

namespace fn {

inline float Sqrt(float v) noexcept {
  FN_ASSERT(detail::g_Crt && detail::g_Crt->Sqrt,
            "fn::CrtApi::Sqrt not initialized");
  return detail::g_Crt->Sqrt(v);
}

inline float Sin(float v) noexcept {
  FN_ASSERT(detail::g_Crt && detail::g_Crt->Sin,
            "fn::CrtApi::Sin not initialized");
  return detail::g_Crt->Sin(v);
}

inline float Cos(float v) noexcept {
  FN_ASSERT(detail::g_Crt && detail::g_Crt->Cos,
            "fn::CrtApi::Cos not initialized");
  return detail::g_Crt->Cos(v);
}

inline float Atan2(float y, float x) noexcept {
  FN_ASSERT(detail::g_Crt && detail::g_Crt->Atan2,
            "fn::CrtApi::Atan2 not initialized");
  return detail::g_Crt->Atan2(y, x);
}

// Overflow-safe hypotenuse composed over the Sqrt verb (CrtApi has no Hypot
// verb, and <cmath> is banned in COFF): scaled so x*x can never overflow —
// hypotf-equivalent for finite inputs, unlike Sqrt(x*x + y*y).
inline float Hypot(float x, float y) noexcept {
  FN_ASSERT(detail::g_Crt && detail::g_Crt->Sqrt,
            "fn::CrtApi::Sqrt not initialized");
  float ax = x < 0.0f ? -x : x;
  float ay = y < 0.0f ? -y : y;
  float m = ax > ay ? ax : ay;
  if (m == 0.0f) return 0.0f;
  float r = (ax < ay ? ax : ay) / m;
  return m * detail::g_Crt->Sqrt(1.0f + r * r);
}

} // namespace fn
