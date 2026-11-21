// Host-only PolyHook smoke test support.
//
// Hooks a function that lives in this test process only. Never touches Dota 2,
// any other process, or any absolute address/RVA - the target is resolved from
// the address of a local symbol.

#ifndef FENTANYL_TESTS_POLYHOOK_SMOKE_TARGET_HPP
#define FENTANYL_TESTS_POLYHOOK_SMOKE_TARGET_HPP

#if defined(_MSC_VER)
#define PH_SMOKE_NOINLINE __declspec(noinline)
#else
#define PH_SMOKE_NOINLINE __attribute__((noinline))
#endif

// Trivial arithmetic target; the detour is verified by observing a different
// return value while the hook is installed.
extern "C" PH_SMOKE_NOINLINE int ph_smoke_target_add(int a, int b);

// Number of times the real (unhooked) body has executed.
extern "C" int ph_smoke_target_calls();

#endif // FENTANYL_TESTS_POLYHOOK_SMOKE_TARGET_HPP
