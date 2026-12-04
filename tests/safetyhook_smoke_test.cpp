// SafetyHook smoke test (host-only).
//
// Proves that the vendored //third_party/safetyhook:safetyhook static library
// links and works in a normal host process. Duties: safetyhook owns
// function-entry (inline) and mid-function hooks; VMT/IAT stay with
// PolyHook (see polyhook_smoke_test.cpp).
//
//   inline: hook() an x64 entry point, redirect the call, call the original
//           through the trampoline, remove the hook, repeat the cycle.
//   mid:    hook the anchor call inside hook_smoke_target_twostep(),
//           observe the tag through SafetyHookContext (rcx on x64 Windows),
//           then remove the hook and verify the body runs untouched.
//
// The hook targets are functions defined in this very process
// (tests/hook_smoke_target.cpp). No game process is touched, and no
// hardcoded RVA/absolute address is used anywhere.

#include <cstdint>
#include <cstdio>

#include "safetyhook/inline_hook.hpp"
#include "safetyhook/mid_hook.hpp"

#include "hook_smoke_target.hpp"

namespace {

using AddFn = int (*)(int, int);

int g_hook_hits = 0;
int g_last_forwarded = 0;

// Inline-hook callback: forwards to the original code through the
// trampoline and scales the result so redirection is unambiguous.
int HOOK_SMOKE_NOINLINE smoke_inline_hook(int a, int b);

safetyhook::InlineHook g_inline;

int HOOK_SMOKE_NOINLINE smoke_inline_hook(int a, int b) {
  ++g_hook_hits;
  AddFn original = g_inline.original<AddFn>();
  if (original == nullptr) {
    return -1;
  }
  g_last_forwarded = original(a, b);
  return g_last_forwarded * 100;
}

int g_mid_hits = 0;
int g_mid_last_tag = -1;

// Mid-hook callback: runs at the anchor call site inside
// hook_smoke_target_twostep. Windows x64 passes the first integer argument
// in rcx, which we observe here without touching the body.
void HOOK_SMOKE_NOINLINE smoke_mid_hook(safetyhook::Context& ctx) {
  ++g_mid_hits;
  g_mid_last_tag = static_cast<int>(ctx.rcx);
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
  std::printf("SafetyHook smoke test (inline + mid, in-process)\n");

  // ---- inline -----------------------------------------------------------
  check(hook_smoke_target_add(2, 3) == 5, "baseline call returns 2 + 3 == 5");
  check(hook_smoke_target_calls() == 1,
        "baseline call executed the real body once");

  auto inline_hook = safetyhook::InlineHook::create(
      reinterpret_cast<void*>(&hook_smoke_target_add),
      reinterpret_cast<void*>(&smoke_inline_hook));
  check(static_cast<bool>(inline_hook), "InlineHook::create() succeeded");
  if (!inline_hook) {
    std::printf("RESULT: FAIL (inline hook did not install)\n");
    return 1;
  }
  g_inline = std::move(*inline_hook);
  check(static_cast<bool>(g_inline), "inline hook is valid");

  const int hooked = hook_smoke_target_add(2, 3);
  check(hooked == 500, "hooked call is redirected (returns (2 + 3) * 100)");
  check(g_hook_hits == 1, "callback ran exactly once");
  check(g_last_forwarded == 5,
        "callback reached the original code via the trampoline");
  check(hook_smoke_target_calls() == 2,
        "original body still executes behind the inline hook");

  g_inline.reset();
  check(!static_cast<bool>(g_inline), "inline hook reports itself as removed");
  check(hook_smoke_target_add(2, 3) == 5, "call is restored after reset()");
  check(g_hook_hits == 1, "callback no longer runs after reset()");

  // Second cycle: hooking must work after a clean reset.
  auto inline_hook2 = safetyhook::InlineHook::create(
      reinterpret_cast<void*>(&hook_smoke_target_add),
      reinterpret_cast<void*>(&smoke_inline_hook));
  check(static_cast<bool>(inline_hook2), "second InlineHook::create()");
  g_inline = std::move(*inline_hook2);
  check(hook_smoke_target_add(4, 5) == 900, "second redirection works");
  g_inline.reset();
  check(hook_smoke_target_add(4, 5) == 9,
        "original call restored after second cycle");

  // ---- mid --------------------------------------------------------------
  check(hook_smoke_target_twostep(7) == 7,
        "twostep baseline returns its tag");
  check(hook_smoke_target_counter_a() == 1, "twostep ran part A once");
  check(hook_smoke_target_counter_b() == 1, "twostep ran part B once");
  check(g_mid_hits == 0, "no mid callback before installing");

  auto mid_hook = safetyhook::MidHook::create(
      reinterpret_cast<void*>(&hook_smoke_anchor), &smoke_mid_hook);
  check(static_cast<bool>(mid_hook), "MidHook::create() succeeded");
  if (!mid_hook) {
    std::printf("RESULT: FAIL (mid hook did not install)\n");
    return 1;
  }
  safetyhook::MidHook g_mid = std::move(*mid_hook);

  check(hook_smoke_target_twostep(42) == 42,
        "twostep still returns its tag under the mid hook");
  check(g_mid_hits == 1, "mid callback ran exactly once");
  check(g_mid_last_tag == 42,
        "mid callback observed the tag through ctx.rcx");
  check(hook_smoke_target_counter_a() == 2, "part A ran under the mid hook");
  check(hook_smoke_target_counter_b() == 2, "part B ran under the mid hook");

  g_mid.reset();
  check(hook_smoke_target_twostep(9) == 9, "twostep works after mid reset()");
  check(g_mid_hits == 1, "mid callback no longer runs after reset()");

  if (g_failures != 0) {
    std::printf("RESULT: FAIL (%d check(s) failed)\n", g_failures);
    return 1;
  }

  std::printf("RESULT: PASS (inline + mid, 0 failures)\n");
  return 0;
}
