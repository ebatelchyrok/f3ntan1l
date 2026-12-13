#pragma once
// Negative fixture for G15: raw members on a domain type must fail —
// ReadSchemaField, Hash32-keyed Get/SetClient, engine-pointer Raw/RawSchema.
#include <cstdint>
using Hash32 = uint32_t;
struct FakeEntity {
  template <typename T>
  T ReadSchemaField(unsigned field_hash, T fallback = T{}) const noexcept {
    return fallback;
  }
  template <typename T> T Get(Hash32 single_field) const noexcept {
    return T{};
  }
  template <typename T> bool SetClient(Hash32 single_field, const T &v) const noexcept {
    return false;
  }
  void *Raw() const noexcept { return nullptr; }
  template <typename X> X *RawSchema() const noexcept { return nullptr; }
};
