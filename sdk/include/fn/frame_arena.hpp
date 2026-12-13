#pragma once

// Per-tick double-buffered frame memory for COFF/.obj plugins (T1).
// Thin facade over the host frame arena (same verbs as fn::ScratchVec:
// Arena_Alloc / GameRules_GetTick / Arena_GetUsedBytes): bump allocation,
// no free, no heap, no exceptions/RTTI/TLS. Tick-N data allocated on the
// main thread stays readable through tick N+1 (host keeps two halves;
// rollback happens on tick entry). Worker-task allocations instead use a
// per-task scratch with no halves, so a span from a job dies with the job.
// Overflow returns an empty Option, never a crash.
// Lifetime guard: FrameSpan<T> is marked fn::is_frame_bound so the
// Plugin<T> task can reject it inside persistent plugin state. Raw
// pointers from data() and user wrappers holding a span are NOT detected
// by the trait; that check belongs to the Plugin<T> task.

#include "dota/detail/abi_autogen.hpp"
#include "fn/crt.hpp"
#include "fn/option.hpp"

#include <cstddef>
#include <cstdint>
#include <new>
#include <type_traits>

namespace fn {

template <typename T> class FrameSpan {
  T *ptr_ = nullptr;
  size_t n_ = 0;
  uint32_t tick_ = 0;

public:
  constexpr FrameSpan() noexcept = default;
  constexpr FrameSpan(T *ptr, size_t n, uint32_t tick) noexcept
      : ptr_((ptr != nullptr && n != 0) ? ptr : nullptr),
        n_((ptr != nullptr && n != 0) ? n : 0), tick_(tick) {}

  constexpr T *data() const noexcept { return ptr_; }
  constexpr size_t size() const noexcept { return n_; }
  constexpr uint32_t tick() const noexcept { return tick_; }
  constexpr bool empty() const noexcept { return n_ == 0; }
  constexpr explicit operator bool() const noexcept { return n_ != 0; }

  constexpr T &operator[](size_t i) const noexcept {
    FN_ASSERT(i < n_, "fn::FrameSpan index out of bounds");
    return ptr_[i];
  }
  constexpr T &front() const noexcept {
    FN_ASSERT(n_ != 0, "fn::FrameSpan::front on empty span");
    return ptr_[0];
  }
  constexpr T &back() const noexcept {
    FN_ASSERT(n_ != 0, "fn::FrameSpan::back on empty span");
    return ptr_[n_ - 1];
  }

  constexpr T *begin() const noexcept { return ptr_; }
  constexpr T *end() const noexcept {
    return ptr_ != nullptr ? ptr_ + n_ : nullptr;
  }

  constexpr bool operator==(const FrameSpan &) const noexcept = default;
};

static_assert(std::is_trivially_copyable_v<FrameSpan<int>>,
              "fn::FrameSpan must stay trivially copyable");

// Types that must never live in persistent plugin state (frame-grace
// lifetime only). The Plugin<T> check is a separate task; this trait is
// the opt-in mark it tests.
template <typename T> struct is_frame_bound : std::false_type {};
template <typename T>
struct is_frame_bound<FrameSpan<T>> : std::true_type {};
template <typename T>
inline constexpr bool is_frame_bound_v = is_frame_bound<T>::value;
template <typename T>
concept FrameBound = is_frame_bound_v<T>;

class FrameArena {
public:
  // Bump-allocate count default-constructed T on the current tick half.
  // Empty Option when the host arena is missing or the half is full.
  // T must be nothrow default-constructible and never need destruction:
  // the arena runs no destructors, and Alloc itself is noexcept, so a
  // throwing constructor would terminate instead of reporting.
  template <typename T>
  static Option<FrameSpan<T>> Alloc(size_t count) noexcept {
    static_assert(!std::is_void_v<T>,
                  "fn::FrameArena::Alloc requires an object type");
    static_assert(std::is_nothrow_default_constructible_v<T>,
                  "fn::FrameArena::Alloc requires a nothrow "
                  "default-constructible type");
    static_assert(std::is_trivially_destructible_v<T>,
                  "fn::FrameArena never runs destructors; T must be "
                  "trivially destructible");
    const ::dota::detail::CoreApiTable *api = ::dota::detail::g_Api;
    if (api == nullptr || api->Arena_Alloc == nullptr)
      return Option<FrameSpan<T>>{};
    const uint32_t tick = (api->GameRules_GetTick != nullptr)
                              ? api->GameRules_GetTick()
                              : 0;
    if (count == 0 || sizeof(T) == 0)
      // No storage needed: no host call, no quota charge. Valued empty
      // span, same convention as the zero-count case.
      return Option<FrameSpan<T>>{FrameSpan<T>{nullptr, 0, tick}};
    if (sizeof(T) != 0 && count > SIZE_MAX / sizeof(T))
      return Option<FrameSpan<T>>{};
    void *raw = api->Arena_Alloc(count * sizeof(T), alignof(T));
    if (raw == nullptr)
      return Option<FrameSpan<T>>{};
    T *ptr = static_cast<T *>(raw);
    for (size_t i = 0; i < count; ++i)
      ::new (ptr + i) T{};
    return Option<FrameSpan<T>>{FrameSpan<T>{ptr, count, tick}};
  }

  static uint32_t Tick() noexcept {
    const ::dota::detail::CoreApiTable *api = ::dota::detail::g_Api;
    return (api != nullptr && api->GameRules_GetTick != nullptr)
               ? api->GameRules_GetTick()
               : 0;
  }

  static size_t UsedBytes() noexcept {
    const ::dota::detail::CoreApiTable *api = ::dota::detail::g_Api;
    return (api != nullptr && api->Arena_GetUsedBytes != nullptr)
               ? api->Arena_GetUsedBytes()
               : 0;
  }
};

} // namespace fn

namespace fn::detail_smoke {

constexpr bool FrameSpanSmoke() {
  ::fn::FrameSpan<int> e;
  if (e || !e.empty() || e.size() != 0 || e.tick() != 0)
    return false;
  int buf[3]{1, 2, 3};
  ::fn::FrameSpan<int> s(buf, 3, 41);
  if (!s || s.size() != 3 || s.tick() != 41 || s[0] != 1 || s.back() != 3)
    return false;
  if (!(s == ::fn::FrameSpan<int>(buf, 3, 41)))
    return false;
  static_assert(::fn::is_frame_bound_v<::fn::FrameSpan<int>>,
                "FrameSpan must be frame-bound");
  static_assert(!::fn::is_frame_bound_v<int>,
                "plain types must not be frame-bound");
  static_assert(::fn::FrameBound<::fn::FrameSpan<int>>,
                "FrameBound concept must accept FrameSpan");
  return true;
}

} // namespace fn::detail_smoke

static_assert(::fn::detail_smoke::FrameSpanSmoke(),
              "fn::FrameSpan/is_frame_bound smoke");
