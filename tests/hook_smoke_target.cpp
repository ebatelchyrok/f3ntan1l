// Target translation unit for the hook smoke tests.
//
// Every function lives in its own TU with external linkage and noinline so
// the optimizer cannot inline or constant-fold the call away at the call
// site (this build does not use /GL, so there is no cross-TU folding
// either).

#include "hook_smoke_target.hpp"

namespace {

// volatile: the counters must not be cached in a register across the hooked
// calls, and the reads must happen after the (patched) call returns.
volatile int g_calls = 0;
volatile int g_counter_a = 0;
volatile int g_counter_b = 0;

} // namespace

extern "C" HOOK_SMOKE_NOINLINE int hook_smoke_target_add(int a, int b) {
  g_calls = g_calls + 1;
  return a + b;
}

extern "C" int hook_smoke_target_calls() { return g_calls; }

// Deliberately roomy body (volatile chain): a mid-function hook needs
// several patchable bytes at the target, and volatile defeats any
// constant-folding of the unused result at the call site.
extern "C" HOOK_SMOKE_NOINLINE int hook_smoke_anchor(int tag) {
  volatile int x = tag;
  x = x * 3 + 1;
  x = x ^ (x >> 4);
  x = x + (x << 2);
  return x & 0xFF;
}

extern "C" HOOK_SMOKE_NOINLINE int hook_smoke_target_twostep(int tag) {
  g_counter_a = g_counter_a + 1;
  hook_smoke_anchor(tag);
  g_counter_b = g_counter_b + 1;
  return tag;
}

extern "C" int hook_smoke_target_counter_a() { return g_counter_a; }
extern "C" int hook_smoke_target_counter_b() { return g_counter_b; }

int HookSmokeWidget::scale(int x) {
  ++calls;
  return x * 2;
}

HookSmokeWidget* hook_smoke_widget_new() { return new HookSmokeWidget(); }
void hook_smoke_widget_delete(HookSmokeWidget* w) { delete w; }
