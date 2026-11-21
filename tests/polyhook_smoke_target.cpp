// Target translation unit for the PolyHook smoke test.
//
// The function lives in its own TU with external linkage and noinline so the
// optimizer cannot inline or constant-fold the call away at the call site
// (this build does not use /GL, so there is no cross-TU folding either).

#include "polyhook_smoke_target.hpp"

namespace {

// volatile: the counter must not be cached in a register across the detour
// calls, and the reads must happen after the (patched) call returns.
volatile int g_calls = 0;

} // namespace

extern "C" PH_SMOKE_NOINLINE int ph_smoke_target_add(int a, int b) {
  g_calls = g_calls + 1;
  return a + b;
}

extern "C" int ph_smoke_target_calls() { return g_calls; }
