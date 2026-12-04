// PolyHook 2.0 smoke test (host-only): VMT hooks.
//
// Proves that the vendored //third_party/PolyHook_2_0:polyhook2 static
// library links and works in a normal host process. Duties: PolyHook owns
// VMT and IAT hooks only (see polyhook_iat_smoke_test.cpp); function-entry
// (inline) and mid-function hooks belong to safetyhook
// (see safetyhook_smoke_test.cpp).
//
//   1. baseline virtual call returns the untransformed result;
//   2. VTableSwapHook swaps the vtable and redirects the call;
//   3. the callback forwards through the saved original slot;
//   4. unHook() restores the original vtable pointer.
//
// The hook target is an object that lives in this very process
// (tests/hook_smoke_target.cpp). No game process is touched, and no
// hardcoded RVA/absolute address is used anywhere.

#include <cstdint>
#include <cstdio>

#include "polyhook2/Virtuals/VTableSwapHook.hpp"

#include "hook_smoke_target.hpp"

namespace {

int g_hook_hits = 0;
int g_last_forwarded = 0;

using ScaleFn = int (*)(HookSmokeWidget*, int);

// VMT-hook callback: forwards to the original vtable slot and scales the
// result so redirection is unambiguous.
PLH::VFuncMap g_vmt_orig;

int HOOK_SMOKE_NOINLINE smoke_vmt_hook(HookSmokeWidget* self, int x) {
  ++g_hook_hits;
  auto it = g_vmt_orig.find(0);
  if (it == g_vmt_orig.end()) {
    return -1;
  }
  ScaleFn original = reinterpret_cast<ScaleFn>(it->second);
  g_last_forwarded = original(self, x);
  return g_last_forwarded * 100;
}

int g_failures = 0;

void check(bool condition, const char* what) {
  if (condition) {
    std::printf("  PASS  %s\n", what);
  } else {
    std::printf("  FAIL  %s\n", what);
    ++g_failures;
  }
}

} // namespace

int main() {
  std::printf("PolyHook smoke test (in-process VMT swap)\n");

  // Calls go through a pointer from another TU so the compiler cannot
  // devirtualize them (a direct call on a concrete object would bypass
  // the vtable entirely and prove nothing).
  HookSmokeWidget* widget = hook_smoke_widget_new();
  check(widget->scale(21) == 42, "baseline virtual call returns 21 * 2");
  check(widget->calls == 1, "baseline call executed the real body once");

  PLH::VFuncMap redirect;
  redirect[0] = reinterpret_cast<std::uint64_t>(&smoke_vmt_hook);
  PLH::VTableSwapHook vmt_hook(reinterpret_cast<std::uint64_t>(widget),
                               redirect, &g_vmt_orig);

  check(vmt_hook.hook(), "VTableSwapHook::hook() succeeded");
  check(g_vmt_orig.count(0) == 1, "original slot was published by PolyHook");

  const int hooked = widget->scale(21);
  check(hooked == 4200, "hooked call is redirected (returns 42 * 100)");
  check(g_hook_hits == 1, "callback ran exactly once");
  check(g_last_forwarded == 42,
        "callback reached the original vtable slot");
  check(widget->calls == 2,
        "original body still executes behind the vtable swap");

  check(vmt_hook.unHook(), "VTableSwapHook::unHook() succeeded");
  check(widget->scale(21) == 42, "call is restored after unHook()");
  check(g_hook_hits == 1, "callback no longer runs after unHook()");
  hook_smoke_widget_delete(widget);

  if (g_failures != 0) {
    std::printf("RESULT: FAIL (%d check(s) failed)\n", g_failures);
    return 1;
  }

  std::printf("RESULT: PASS (vtable swap, 0 failures)\n");
  return 0;
}
