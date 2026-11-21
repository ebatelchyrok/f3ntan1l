// PolyHook 2.0 smoke test (host-only).
//
// Proves that the vendored //third_party/PolyHook_2_0:polyhook2 static library
// links and works in a normal host process:
//
//   1. baseline call returns the untransformed result;
//   2. hook() installs an x64 inline detour and redirects the call;
//   3. the callback can call through the trampoline (original prologue);
//   4. unHook() restores the original bytes;
//   5. a second hook/unhook cycle still works.
//
// The hook target is a function defined in this very process
// (tests/polyhook_smoke_target.cpp). No game process is touched, and no
// hardcoded RVA/absolute address is used anywhere.

#include <cstdint>
#include <cstdio>

#include "polyhook2/Detour/x64Detour.hpp"

#include "polyhook_smoke_target.hpp"

namespace {

using AddFn = int (*)(int, int);

// PolyHook writes the trampoline address into the user-supplied slot, which
// must have static storage duration and outlive the detour.
std::uint64_t g_trampoline = 0;

int g_hook_hits = 0;
int g_last_forwarded = 0;

// Detour callback: forwards to the original code through the trampoline and
// scales the result so redirection is unambiguous.
int PH_SMOKE_NOINLINE smoke_hook(int a, int b) {
  ++g_hook_hits;

  AddFn original =
      reinterpret_cast<AddFn>(static_cast<std::uintptr_t>(g_trampoline));
  if (original == nullptr) {
    return -1;
  }

  g_last_forwarded = original(a, b);
  return g_last_forwarded * 100;
}

int g_failures = 0;

void check(bool condition, const char *what) {
  if (condition) {
    std::printf("  PASS  %s\n", what);
  } else {
    std::printf("  FAIL  %s\n", what);
    ++g_failures;
  }
}

} // namespace

int main() {
  std::printf("PolyHook smoke test (in-process detour)\n");

  check(ph_smoke_target_add(2, 3) == 5, "baseline call returns 2 + 3 == 5");
  check(ph_smoke_target_calls() == 1,
        "baseline call executed the real body once");

  PLH::x64Detour detour(reinterpret_cast<std::uint64_t>(&ph_smoke_target_add),
                        reinterpret_cast<std::uint64_t>(&smoke_hook),
                        &g_trampoline);

  check(detour.hook(), "x64Detour::hook() succeeded");
  check(detour.isHooked(), "detour reports itself as installed");
  check(g_trampoline != 0, "trampoline pointer was published by PolyHook");

  const int hooked = ph_smoke_target_add(2, 3);
  check(hooked == 500, "hooked call is redirected (returns (2 + 3) * 100)");
  check(g_hook_hits == 1, "callback ran exactly once");
  check(g_last_forwarded == 5,
        "callback reached the original code via the trampoline");
  check(ph_smoke_target_calls() == 2,
        "original body still executes behind the detour");

  check(detour.unHook(), "x64Detour::unHook() succeeded");
  check(!detour.isHooked(), "detour reports itself as removed");
  check(ph_smoke_target_add(2, 3) == 5, "call is restored after unHook()");
  check(g_hook_hits == 1, "callback no longer runs after unHook()");

  // Second cycle: hooking must work after a clean unhook (no leaked
  // trampoline/patch state).
  check(detour.hook(), "second hook() succeeded");
  check(ph_smoke_target_add(4, 5) == 900, "second redirection works");
  check(detour.unHook(), "second unHook() succeeded");
  check(ph_smoke_target_add(4, 5) == 9,
        "original call restored after second cycle");

  if (g_failures != 0) {
    std::printf("RESULT: FAIL (%d check(s) failed)\n", g_failures);
    return 1;
  }

  std::printf("RESULT: PASS (%d hook/unhook cycles, 0 failures)\n", 2);
  return 0;
}
