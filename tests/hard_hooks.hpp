// Hard inline hooks, McDota-style, without McDota's trade-offs.
//
// McDota's HardHooks (Utils/subhook + Scanner.cpp + Settings.cpp) work like
// this: resolve a byte pattern to an absolute address, Install() the hook
// when the feature toggles on, and in every callback do Remove() -> call the
// original through the raw address -> Install() again.
//
// This header reproduces that shape on the adopted stack:
//   * address resolution stays data-driven (libhat over caller-provided
//     memory; no hardcoded RVA, exactly-once match or nullptr);
//   * safetyhook owns the patch, so the callback reaches the original
//     through a real trampoline - no remove/reinstall race on re-entry;
//   * lifetime is RAII: dropping the HardHook removes the patch, which is
//     what the plugin OnUnload path requires.
//
// Currently exercised by //tests:hardhooks_smoke_test. When the first
// production consumer lands (GC protobuf interception, see the packet
// surface notes), move this file verbatim to host/src/ as a host-internal
// helper. Including translation units must build with /std:c++latest:
// safetyhook's public headers require C++23 (std::expected).

#pragma once

#include <cstddef>
#include <cstdint>
#include <string_view>

#include <libhat/scanner.hpp>
#include <libhat/signature.hpp>
#include <safetyhook/inline_hook.hpp>

namespace host::hooks {

// Resolves `pattern` ("48 8B ?? ...", same spelling as the probe tables)
// to exactly one address in [base, base + size). Returns nullptr when the
// pattern is malformed, matches zero times, or matches more than once -
// callers must treat nullptr as "probe unavailable", never fall back to a
// stale address.
[[nodiscard]] inline const void *FindUniquePattern(const void *base,
                                                  std::size_t size,
                                                  const char *pattern) noexcept {
  if (base == nullptr || size == 0 || pattern == nullptr) {
    return nullptr;
  }
  const auto parsed = hat::parse_signature(pattern);
  if (!parsed.has_value() || parsed.value().empty()) {
    return nullptr;
  }
  const hat::signature_view view{parsed.value().data(),
                                 parsed.value().size()};
  const auto *first = reinterpret_cast<const std::byte *>(base);
  const auto *end = first + size;
  const auto found = hat::find_pattern(first, end, view);
  if (!found.has_result()) {
    return nullptr;
  }
  const std::byte *hit = found.get();
  // Exactly-once rule: a second match anywhere invalidates the anchor.
  const auto second = hat::find_pattern(hit + 1, end, view);
  if (second.has_result()) {
    return nullptr;
  }
  return static_cast<const void *>(hit);
}

// RAII function-entry (inline) hook. Install() patches `target` so calls
// land in `destination`; the original bytes stay reachable through
// original<T>() for the whole lifetime. The destructor removes the patch,
// so owning this object is sufficient for clean unload.
class HardHook {
 public:
  HardHook() = default;
  HardHook(const HardHook &) = delete;
  HardHook &operator=(const HardHook &) = delete;
  HardHook(HardHook &&) = default;
  HardHook &operator=(HardHook &&) = default;
  ~HardHook() = default;  // safetyhook::InlineHook removes itself.

  // Installs the hook; false leaves *this empty (check with valid()).
  [[nodiscard]] bool Install(void *target, void *destination) noexcept {
    auto hook = safetyhook::InlineHook::create(target, destination);
    if (!hook) {
      return false;
    }
    hook_ = std::move(*hook);
    return true;
  }

  void Remove() noexcept { hook_.reset(); }

  [[nodiscard]] bool valid() const noexcept {
    return static_cast<bool>(hook_);
  }

  // Calls through to the original bytes. Mirrors safetyhook's call().
  template <typename RetT, typename... Args>
  RetT CallOriginal(Args... args) {
    return hook_.template call<RetT, Args...>(args...);
  }

  [[nodiscard]] safetyhook::InlineHook &native() noexcept { return hook_; }

 private:
  safetyhook::InlineHook hook_;
};

}  // namespace host::hooks
