#pragma once

// fn:: typed plugin state (SAM-86): FNV-1a keys, schema versioning, no host,
// no allocations, no CRT. A per-plugin in-memory Store for settings/state;
// disk sync stays on the existing host verbs (dota::Storage::GetT/SetT,
// dota::Config::Read/Write) keyed by the same PersistKey, so the on-disk
// layout never depends on this header.
//
// Versioning rule: Get succeeds only when key, schema version, value size,
// AND value type (TypeTag, hashed from the substituted type) all match the
// stored record. A version bump — or a type change at the same version, even
// at the same size — turns old bytes into a clean miss: the caller falls back
// to defaults instead of reinterpreting stale layouts. No migration
// framework: plugin state is small, defaults + re-learn beats version
// adapters (YAGNI).

#include "fn/hash.hpp"

#include <array>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <string_view>
#include <type_traits>

namespace fn {

// Stable setting/state key: FNV-1a over the dotted name, e.g.
// fn::PersistKey("sam68.stacker.enabled"). Same function as dota::Hash for
// 32-bit ids, so keys stay interchangeable with dota::Storage call sites.
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
constexpr uint32_t PersistKey(std::string_view name) noexcept {
  return Fnv1a32(name);
}

// Compile-time identity of the stored VALUE type: FNV-1a over the compiler's
// substituted signature, so same-size type changes hash differently. Only
// compared within one binary (Store never touches disk), so spelling
// differences across compilers do not matter.
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <typename T> constexpr uint32_t TypeTag() noexcept {
#if defined(_MSC_VER)
  constexpr std::string_view sig = __FUNCSIG__;
#else
  constexpr std::string_view sig = __PRETTY_FUNCTION__;
#endif
  return Fnv1a32(sig);
}

template <size_t Capacity, size_t MaxRecord = 64>
class Store {
  static_assert(Capacity > 0, "fn::Store needs at least one slot");
  static_assert(MaxRecord > 0, "fn::Store records must hold a byte");

  struct Entry {
    uint32_t key = 0;
    uint32_t version = 0;
    uint32_t size = 0;
    uint32_t tag = 0; // TypeTag<T> of the stored value, 0 = untyped raw Put
    bool used = false;
    uint8_t data[MaxRecord] = {};
  };

  Entry slots_[Capacity] = {};
  size_t count_ = 0;

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr const Entry *Find(uint32_t key) const noexcept {
    for (size_t i = 0; i < Capacity; ++i) {
      if (slots_[i].used && slots_[i].key == key)
        return &slots_[i];
    }
    return nullptr;
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr Entry *Find(uint32_t key) noexcept {
    return const_cast<Entry *>(
        static_cast<const Store *>(this)->Find(key));
  }

public:
  constexpr Store() noexcept = default;

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr size_t Size() const noexcept { return count_; }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  static constexpr size_t MaxSize() noexcept { return Capacity; }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr void Clear() noexcept {
    for (size_t i = 0; i < Capacity; ++i)
      slots_[i].used = false;
    count_ = 0;
  }

  // Raw put: replaces the record under key, or claims a free slot.
  // False when size exceeds MaxRecord or the store is full (old record kept).
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr bool Put(uint32_t key, uint32_t version, const void *data,
                     size_t size) noexcept {
    if (size > MaxRecord || (data == nullptr && size > 0))
      return false;
    Entry *slot = Find(key);
    if (slot == nullptr) {
      for (size_t i = 0; i < Capacity; ++i) {
        if (!slots_[i].used) {
          slot = &slots_[i];
          slot->used = true;
          ++count_;
          break;
        }
      }
      if (slot == nullptr)
        return false;
    }
    slot->key = key;
    slot->version = version;
    slot->size = static_cast<uint32_t>(size);
    slot->tag = 0; // raw Put is untyped: typed Get treats it as a miss
    const auto *bytes = static_cast<const uint8_t *>(data);
    for (size_t i = 0; i < size; ++i)
      slot->data[i] = bytes[i]; // manual loop: no memcpy external in COFF
    return true;
  }

  // Raw get: true only on key + version + size match; out untouched else.
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr bool Get(uint32_t key, uint32_t version, void *out,
                     size_t size) const noexcept {
    const Entry *slot = Find(key);
    if (slot == nullptr || slot->version != version || slot->size != size ||
        (out == nullptr && size > 0))
      return false;
    auto *bytes = static_cast<uint8_t *>(out);
    for (size_t i = 0; i < size; ++i)
      bytes[i] = slot->data[i];
    return true;
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  template <typename T>
  constexpr bool Put(uint32_t key, uint32_t version, const T &value) noexcept {
    static_assert(std::is_trivially_copyable_v<T>,
                  "fn::Store values must be trivially copyable");
    static_assert(sizeof(T) <= MaxRecord,
                  "fn::Store value exceeds MaxRecord — bump the Store");
    Entry *slot = Find(key);
    if (slot == nullptr) {
      for (size_t i = 0; i < Capacity; ++i) {
        if (!slots_[i].used) {
          slot = &slots_[i];
          slot->used = true;
          ++count_;
          break;
        }
      }
      if (slot == nullptr)
        return false; // full: old records kept
    }
    slot->key = key;
    slot->version = version;
    slot->size = static_cast<uint32_t>(sizeof(T));
    slot->tag = TypeTag<T>(); // same-size type change still misses in Get
    // Object bytes through bit_cast, not void*: the array copy is the
    // constexpr-safe half of what the raw Put does with a manual loop.
    const auto bytes = std::bit_cast<std::array<uint8_t, sizeof(T)>>(value);
    for (size_t i = 0; i < sizeof(T); ++i)
      slot->data[i] = bytes[i];
    return true;
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  template <typename T>
  constexpr bool Get(uint32_t key, uint32_t version, T &out) const noexcept {
    static_assert(std::is_trivially_copyable_v<T>,
                  "fn::Store values must be trivially copyable");
    static_assert(sizeof(T) <= MaxRecord,
                  "fn::Store value exceeds MaxRecord — bump the Store");
    const Entry *slot = Find(key);
    if (slot == nullptr || slot->tag != TypeTag<T>())
      return false; // unknown key, or type changed at the same version+size
    if (slot->version != version || slot->size != sizeof(T))
      return false; // version bump: clean miss, out untouched
    auto bytes = std::array<uint8_t, sizeof(T)>{};
    for (size_t i = 0; i < sizeof(T); ++i)
      bytes[i] = slot->data[i];
    out = std::bit_cast<T>(bytes);
    return true;
  }

  // Miss-tolerant read: record on version/size mismatch, fallback otherwise.
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  template <typename T>
  constexpr T LoadOr(uint32_t key, uint32_t version,
                     const T &fallback) const noexcept {
    T out{};
    if (!Get(key, version, out))
      out = fallback;
    return out;
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr bool Remove(uint32_t key) noexcept {
    Entry *slot = Find(key);
    if (slot == nullptr)
      return false;
    slot->used = false;
    --count_;
    return true;
  }
};

} // namespace fn

// Compile-time proof the store is host/CRT-free: constant evaluation cannot
// touch CrtApi, <cmath>, or a single external.
static_assert(::fn::PersistKey("sam86.probe") == ::fn::Fnv1a32("sam86.probe"),
              "fn::PersistKey is FNV-1a");
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
constexpr bool FnPersistRoundtrip() {
  ::fn::Store<4, 32> s;
  const uint32_t k = ::fn::PersistKey("sam86.probe");
  if (!s.Put(k, 2u, 0.5f))
    return false;
  float v = 0.0f;
  if (!s.Get(k, 2u, v) || v != 0.5f)
    return false;
  int32_t w = 0; // same size (4B), different type: clean miss, out untouched
  if (s.Get(k, 2u, w) || w != 0)
    return false;
  if (s.Get(k, 3u, v))
    return false; // version bump invalidates the old record
  if (s.LoadOr(k, 3u, 1.0f) != 1.0f)
    return false; // ...and falls back to defaults
  if (!s.Remove(k) || s.Size() != 0)
    return false;
  return true;
}
static_assert(FnPersistRoundtrip(), "fn::Store constexpr roundtrip");
