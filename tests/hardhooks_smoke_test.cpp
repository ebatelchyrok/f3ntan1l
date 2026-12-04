// Hard-hook smoke test: McDota's HardHooks pattern on the adopted stack.
//
// McDota resolves a byte pattern to an absolute address (Scanner.cpp),
// installs a subhook detour when the feature toggles on (Settings.cpp),
// and each callback does Remove() -> call the original through the raw
// address -> Install() again (Hard_BAsyncSendProto.cpp).
//
// This binary proves the same shape without the trade-offs:
//   * libhat resolves the anchor pattern (data-driven, exactly-once or
//     nullptr — never a stale address);
//   * host::hooks::HardHook (tests/hard_hooks.hpp) owns the safetyhook
//     patch, so the callback reaches the original through a real
//     trampoline instead of the remove/call/reinstall race;
//   * dropping the HardHook removes the patch (RAII unload contract).
//
// In-process only: the anchor lives in this binary's .rdata and the hook
// target is a local function. No game process, no hardcoded RVA.

#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <string>

#include <windows.h>

#include "hard_hooks.hpp"
#include "hook_smoke_target.hpp"

namespace {

// 16 unique bytes that appear exactly once in this image (checked below).
alignas(16) const std::uint8_t kAnchor[16] = {
    0xDE, 0xAD, 0xBE, 0xEF, 0xCA, 0xFE, 0xBA, 0xBE,
    0x13, 0x37, 0xF0, 0x0D, 0x55, 0xAA, 0x5A, 0xA5,
};

host::hooks::HardHook g_hook;
// The hook whose trampoline the callback forwards through. Mirrors real
// usage where each site owns its HardHook object (never two live patches
// on one target).
host::hooks::HardHook *g_current = nullptr;
int g_hits = 0;
int g_forwarded = 0;

int HardHookTarget(int a, int b);

int HardHookTarget(int a, int b) {
  ++g_hits;
  if (g_current == nullptr || !g_current->valid()) {
    // Honest fallback: proves the callback can observe a missing
    // trampoline instead of crashing through a null function pointer.
    return -1;
  }
  g_forwarded = g_current->CallOriginal<int>(a, b);
  return g_forwarded * 10;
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

const void *OwnModuleBase(std::size_t &size_out) {
  HMODULE self = ::GetModuleHandleW(nullptr);
  if (self == nullptr) {
    return nullptr;
  }
  auto *dos = reinterpret_cast<const IMAGE_DOS_HEADER *>(self);
  if (dos->e_magic != IMAGE_DOS_SIGNATURE) {
    return nullptr;
  }
  auto *nt = reinterpret_cast<const IMAGE_NT_HEADERS *>(
      reinterpret_cast<const std::uint8_t *>(self) + dos->e_lfanew);
  if (nt->Signature != IMAGE_NT_SIGNATURE) {
    return nullptr;
  }
  size_out = nt->OptionalHeader.SizeOfImage;
  return self;
}

} // namespace

int main() {
  std::printf("Hard-hook smoke test (libhat pattern + safetyhook, in-process)\n");

  // ---- pattern -> address (libhat over our own image) ----
  std::size_t image_size = 0;
  const void *image_base = OwnModuleBase(image_size);
  check(image_base != nullptr, "own module base resolves");

  char pattern[16 * 3 + 1]{};
  int written = 0;
  for (std::size_t i = 0; i < sizeof(kAnchor); ++i) {
    written += std::snprintf(pattern + written, sizeof(pattern) - written,
                             "%02X ", kAnchor[i]);
  }
  const void *anchor =
      host::hooks::FindUniquePattern(image_base, image_size, pattern);
  check(anchor == static_cast<const void *>(kAnchor),
        "pattern resolves to the embedded anchor");

  // Negative cases must fail closed, never fall back to a stale address.
  check(host::hooks::FindUniquePattern(image_base, image_size, "ZZ") ==
            nullptr,
        "malformed pattern yields nullptr");
  check(host::hooks::FindUniquePattern(image_base, image_size, "?? ??") ==
            nullptr,
        "all-wildcard pattern yields nullptr");
  check(host::hooks::FindUniquePattern(image_base, image_size, "00") ==
            nullptr,
        "ambiguous pattern yields nullptr");
  check(host::hooks::FindUniquePattern(nullptr, image_size, pattern) ==
            nullptr,
        "null base yields nullptr");

  // ---- pattern -> hook (safetyhook install/toggle/RAII) ----
  check(hook_smoke_target_add(2, 3) == 5,
        "baseline call returns 2 + 3 == 5");

  host::hooks::HardHook hook;
  check(hook.Install(reinterpret_cast<void *>(&hook_smoke_target_add),
                     reinterpret_cast<void *>(&HardHookTarget)),
        "HardHook::Install() succeeded");
  g_hook = std::move(hook);
  g_current = &g_hook;

  check(hook_smoke_target_add(2, 3) == 50,
        "hooked call is redirected (returns (2 + 3) * 10)");
  check(g_hits == 1, "callback ran exactly once");
  check(g_forwarded == 5,
        "callback reached the original through the trampoline");

  g_hook.Remove();
  g_current = nullptr;
  check(!g_hook.valid(), "Remove() drops the patch");
  check(hook_smoke_target_add(2, 3) == 5, "call is restored after Remove()");

  // Second cycle: toggle back on through the same object.
  check(g_hook.Install(reinterpret_cast<void *>(&hook_smoke_target_add),
                       reinterpret_cast<void *>(&HardHookTarget)),
        "re-install after Remove() works");
  g_current = &g_hook;
  check(hook_smoke_target_add(4, 5) == 90, "redirect works after re-install");
  check(g_hits == 2, "callback ran for both installed periods");

  // RAII: leaving the scope removes the patch without an explicit call.
  // (Toggle g_hook off first: two live patches on one target would stack.)
  g_hook.Remove();
  g_current = nullptr;
  check(hook_smoke_target_add(0, 0) == 0, "untouched while hooks are off");
  {
    host::hooks::HardHook scoped;
    check(scoped.Install(reinterpret_cast<void *>(&hook_smoke_target_add),
                         reinterpret_cast<void *>(&HardHookTarget)),
          "scoped hook installs");
    g_current = &scoped;
    check(hook_smoke_target_add(1, 1) == 20,
          "scoped hook redirects while alive");
    g_current = nullptr;
  }
  check(hook_smoke_target_add(1, 1) == 2,
        "scoped hook removed the patch on destruction");
  check(g_hits == 3, "no extra callbacks after scope exit");

  if (g_failures != 0) {
    std::printf("RESULT: FAIL (%d check(s) failed)\n", g_failures);
    return 1;
  }

  std::printf("RESULT: PASS (pattern resolve + hard hook, 0 failures)\n");
  return 0;
}
