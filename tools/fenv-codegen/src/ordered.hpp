#pragma once
#ifndef FENTANYL_CODEGEN_ORDERED_HPP
#define FENTANYL_CODEGEN_ORDERED_HPP

// Deterministic ordering helpers.
//
// The loader preserves source order (JSON array/object order, VPK tree order),
// which is not stable enough for byte-identical manifests. Every table is
// sorted by an explicit key here. Exact duplicates are dropped and counted;
// *hash* collisions (different names, same FNV-1a 32) are never dropped -- the
// collision audit in normalize.cpp reports them.
//
// Keys are compared with the key type's operator<: std::tuple for multi-column
// keys and std::string for names. std::string compares bytes as unsigned char
// (char_traits<char> uses memcmp semantics), which equals code-point order for
// UTF-8 and matches Python ``sorted`` on the prototype's ASCII identifiers.

#include <algorithm>
#include <cstddef>
#include <iterator>
#include <string>
#include <vector>

namespace fentanyl::codegen {

// Sorts by `key` (stable, matching Python's sorted) then drops consecutive rows
// with an equal key (first wins). Returns the number of dropped duplicates.
template <class T, class Key>
std::size_t SortAndDedupe(std::vector<T> &rows, Key key) {
  std::stable_sort(
      rows.begin(), rows.end(),
      [&key](const T &lhs, const T &rhs) { return key(lhs) < key(rhs); });
  const auto unique_end =
      std::unique(rows.begin(), rows.end(), [&key](const T &lhs, const T &rhs) {
        return key(lhs) == key(rhs);
      });
  const auto duplicates =
      static_cast<std::size_t>(std::distance(unique_end, rows.end()));
  rows.erase(unique_end, rows.end());
  return duplicates;
}

// Sorts by `key` without dropping anything (used for nested tables whose
// duplicates are already reported by the flat table).
template <class T, class Key> void SortBy(std::vector<T> &rows, Key key) {
  std::stable_sort(
      rows.begin(), rows.end(),
      [&key](const T &lhs, const T &rhs) { return key(lhs) < key(rhs); });
}

inline void SortUniqueStrings(std::vector<std::string> &values) {
  std::sort(values.begin(), values.end());
  values.erase(std::unique(values.begin(), values.end()), values.end());
}

} // namespace fentanyl::codegen

#endif // FENTANYL_CODEGEN_ORDERED_HPP
