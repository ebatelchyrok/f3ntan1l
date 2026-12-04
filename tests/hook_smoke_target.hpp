// Hook smoke-test support (host-only, in-process).
//
// Everything hooked lives in the test process itself: no game process, no
// other process, no absolute address/RVA - targets resolve from the address
// of a local symbol. Shared by the safetyhook (inline/mid) and PolyHook
// (VMT/IAT) smoke binaries.

#ifndef FENTANYL_TESTS_HOOK_SMOKE_TARGET_HPP
#define FENTANYL_TESTS_HOOK_SMOKE_TARGET_HPP

#if defined(_MSC_VER)
#define HOOK_SMOKE_NOINLINE __declspec(noinline)
#else
#define HOOK_SMOKE_NOINLINE __attribute__((noinline))
#endif

// Trivial arithmetic target; a hook is verified by observing a different
// return value while the hook is installed.
extern "C" HOOK_SMOKE_NOINLINE int hook_smoke_target_add(int a, int b);

// Number of times the real (unhooked) body has executed.
extern "C" int hook_smoke_target_calls();

// Two-step target for the mid-function hook: counter_a runs before the
// anchor call, counter_b after. The mid hook lands on the anchor call, so
// it observes (and may skip) the second half without touching the first.
extern "C" HOOK_SMOKE_NOINLINE int hook_smoke_anchor(int tag);
extern "C" HOOK_SMOKE_NOINLINE int hook_smoke_target_twostep(int tag);
extern "C" int hook_smoke_target_counter_a();
extern "C" int hook_smoke_target_counter_b();

// Small polymorphic target for the VMT hook: scale() is the single virtual
// method (index 0 in the vtable), so the redirect index is deterministic.
struct HookSmokeWidget {
  virtual int scale(int x);
  int calls = 0;
};

// Factory in the target TU: forces every call through a true virtual
// dispatch (the compiler must not devirtualize a pointer whose dynamic
// type is invisible at the call site).
HookSmokeWidget* hook_smoke_widget_new();
void hook_smoke_widget_delete(HookSmokeWidget* w);

#endif // FENTANYL_TESTS_HOOK_SMOKE_TARGET_HPP
