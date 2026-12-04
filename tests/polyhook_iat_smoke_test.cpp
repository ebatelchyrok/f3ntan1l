// PolyHook 2.0 smoke test (host-only): IAT hook.
//
// Proves the vendored //third_party/PolyHook_2_0:polyhook2 IAT path works
// in a normal host process. Duties: PolyHook owns VMT and IAT hooks only;
// function-entry (inline) and mid-function hooks belong to safetyhook
// (see safetyhook_smoke_test.cpp).
//
//   1. baseline GetTickCount64() returns a live value;
//   2. IatHook swaps our own exe's IAT slot and redirects the call;
//   3. the callback can call through to the saved original;
//   4. unHook() restores the original IAT slot.
//
// Only our own module's IAT is touched (resolved by our own exe file name,
// never a hardcoded address). No game process is touched.

#include <cstdint>
#include <cstdio>
#include <string>

#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>

#include "polyhook2/PE/IatHook.hpp"

namespace {

using TickFn = ULONGLONG(WINAPI*)();

std::uint64_t g_iat_orig = 0;

int g_hook_hits = 0;
ULONGLONG g_last_forwarded = 0;

// IAT-hook callback: forwards to the saved original, then reports a fixed
// sentinel so redirection is unambiguous.
ULONGLONG WINAPI smoke_iat_hook() {
  ++g_hook_hits;
  TickFn original = reinterpret_cast<TickFn>(g_iat_orig);
  if (original != nullptr) {
    g_last_forwarded = original();
  }
  return 0x12345678ULL;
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

std::wstring OwnExeFileName() {
  wchar_t path[MAX_PATH]{};
  const DWORD n = GetModuleFileNameW(nullptr, path, MAX_PATH);
  std::wstring full(path, n);
  const size_t slash = full.find_last_of(L"\\/");
  return slash == std::wstring::npos ? full : full.substr(slash + 1);
}

} // namespace

int main() {
  std::printf("PolyHook smoke test (own-exe IAT slot)\n");

  const ULONGLONG baseline = GetTickCount64();
  check(baseline != 0, "baseline GetTickCount64() returns a live value");

  PLH::IatHook iat_hook("kernel32.dll", "GetTickCount64",
                        reinterpret_cast<std::uint64_t>(&smoke_iat_hook),
                        &g_iat_orig, OwnExeFileName());

  check(iat_hook.hook(), "IatHook::hook() succeeded");
  check(g_iat_orig != 0, "original IAT slot was published by PolyHook");

  const ULONGLONG hooked = GetTickCount64();
  check(hooked == 0x12345678ULL, "hooked call is redirected (sentinel)");
  check(g_hook_hits == 1, "callback ran exactly once");
  check(g_last_forwarded != 0 && g_last_forwarded != 0x12345678ULL,
        "callback reached the original import");

  check(iat_hook.unHook(), "IatHook::unHook() succeeded");
  const ULONGLONG restored = GetTickCount64();
  check(restored != 0x12345678ULL && restored >= baseline,
        "call is restored after unHook()");
  check(g_hook_hits == 1, "callback no longer runs after unHook()");

  if (g_failures != 0) {
    std::printf("RESULT: FAIL (%d check(s) failed)\n", g_failures);
    return 1;
  }

  std::printf("RESULT: PASS (IAT slot swap, 0 failures)\n");
  return 0;
}
