#pragma once
// Negative fixture for G15: a raw Hash32-keyed read on a domain type must fail.
struct FakeEntity {
  template <typename T>
  T ReadSchemaField(unsigned field_hash, T fallback = T{}) const noexcept {
    return fallback;
  }
};
