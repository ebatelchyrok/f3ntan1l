#include "fentanyl/codegen/emit_schema.hpp"

// Read-only parity between the dump-derived tables and the committed
// registries in sdk/include/dota/generated/. This is evidence, not a copy: the
// parser understands exactly the emitted line shapes and compares the values
// that define the wire contract (count/hash/type/stride).
//
// Entries whose dump spelling resolves to more than one shape are skipped:
// the reference generator resolves those through internal-sdk struct tiers,
// which a dump-only pipeline cannot reproduce. They are counted (`ambiguous`)
// so the skipped set stays visible.

#include <cstddef>
#include <cstdint>
#include <map>
#include <set>
#include <string>
#include <string_view>
#include <type_traits>
#include <utility>
#include <vector>

#include "fentanyl/codegen/text_io.hpp"

namespace fentanyl::codegen {
namespace {

constexpr std::string_view kFieldTraitPrefix =
    "template <> struct FieldTrait<FieldId::";
constexpr std::string_view kArrayTraitPrefix =
    "template <> struct FieldArrayTrait<FieldArrayId::";
constexpr std::string_view kBlobTraitPrefix =
    "template <> struct BlobTrait<blob::";
constexpr std::string_view kStringTraitPrefix =
    "template <> struct StringFieldTrait<";
constexpr std::string_view kBlobConstPrefix = "inline constexpr Hash32 ";

bool StartsWith(std::string_view text, std::string_view prefix) {
  return text.size() >= prefix.size() &&
         text.substr(0, prefix.size()) == prefix;
}

std::string_view TrimLine(std::string_view line) {
  while (!line.empty() && (line.back() == '\r' || line.back() == '\n')) {
    line.remove_suffix(1);
  }
  return line;
}

bool ParseHex8(std::string_view text, std::size_t at, std::uint32_t &out) {
  if (at + 2 > text.size() || text[at] != '0' ||
      (text[at + 1] != 'x' && text[at + 1] != 'X')) {
    return false;
  }
  std::uint32_t value = 0;
  std::size_t digits = 0;
  std::size_t index = at + 2;
  while (index < text.size() && digits < 8) {
    const char c = text[index];
    std::uint32_t nibble = 0;
    if (c >= '0' && c <= '9') {
      nibble = static_cast<std::uint32_t>(c - '0');
    } else if (c >= 'a' && c <= 'f') {
      nibble = static_cast<std::uint32_t>(c - 'a' + 10);
    } else if (c >= 'A' && c <= 'F') {
      nibble = static_cast<std::uint32_t>(c - 'A' + 10);
    } else {
      break;
    }
    value = value * 16 + nibble;
    ++index;
    ++digits;
  }
  if (digits == 0) {
    return false;
  }
  out = value;
  return true;
}

bool ParseUInt(std::string_view text, std::size_t at, std::int32_t &out) {
  std::uint64_t value = 0;
  std::size_t digits = 0;
  for (std::size_t index = at;
       index < text.size() && text[index] >= '0' && text[index] <= '9';
       ++index) {
    value = value * 10 + static_cast<std::uint64_t>(text[index] - '0');
    ++digits;
  }
  if (digits == 0 || value > 0x7FFFFFFF) {
    return false;
  }
  out = static_cast<std::int32_t>(value);
  return true;
}

// Returns the slice between `begin` and the next occurrence of `delimiter`.
std::string_view SliceTo(std::string_view text, std::size_t begin,
                         std::string_view delimiter) {
  const std::size_t end = text.find(delimiter, begin);
  if (end == std::string_view::npos) {
    return {};
  }
  return text.substr(begin, end - begin);
}

bool FindAfter(std::string_view text, std::string_view needle,
               std::string_view &slice) {
  const std::size_t at = text.find(needle);
  if (at == std::string_view::npos) {
    return false;
  }
  slice = text.substr(at + needle.size());
  return true;
}

struct Committed {
  struct Scalar {
    std::string value_type;
    std::uint32_t hash = 0;
    std::int32_t dump_size = -1;
  };
  struct Array {
    std::string element;
    std::uint32_t hash = 0;
    std::int32_t count = 0;
    std::int32_t stride = 0;
    std::int32_t dump_bytes = 0;
  };
  struct Blob {
    std::string kind;
    std::uint32_t hash = 0;
    bool has_hash = false;
    std::int32_t size = 0;
  };
  struct String {
    std::string kind;
    bool in_line = false;
  };

  std::map<std::string, Scalar> scalars;
  std::map<std::string, Array> arrays;
  std::map<std::string, Blob> blobs;
  std::map<std::uint32_t, String> strings;
};

void ParseLine(std::string_view line, Committed &out) {
  if (StartsWith(line, kFieldTraitPrefix)) {
    const std::size_t ident_begin = kFieldTraitPrefix.size();
    const std::string_view ident = SliceTo(line, ident_begin, ">");
    if (ident.empty()) {
      return;
    }
    std::string_view rest;
    Committed::Scalar scalar;
    if (FindAfter(line, "using ValueType = ", rest)) {
      scalar.value_type = std::string(SliceTo(rest, 0, ";"));
    }
    if (FindAfter(line, "kHash = ", rest)) {
      ParseHex8(rest, 0, scalar.hash);
    }
    if (FindAfter(line, "kDumpSize = ", rest)) {
      ParseUInt(rest, 0, scalar.dump_size);
    }
    out.scalars[std::string(ident)] = std::move(scalar);
    return;
  }
  if (StartsWith(line, kArrayTraitPrefix)) {
    const std::size_t ident_begin = kArrayTraitPrefix.size();
    const std::string_view ident = SliceTo(line, ident_begin, ">");
    if (ident.empty()) {
      return;
    }
    Committed::Array array;
    std::string_view rest;
    if (FindAfter(line, "using Element = ", rest)) {
      array.element = std::string(SliceTo(rest, 0, ";"));
    }
    if (FindAfter(line, "kCount = ", rest)) {
      ParseUInt(rest, 0, array.count);
    }
    if (FindAfter(line, "kStride = ", rest)) {
      ParseUInt(rest, 0, array.stride);
    }
    if (FindAfter(line, "kDumpBytes = ", rest)) {
      ParseUInt(rest, 0, array.dump_bytes);
    }
    if (FindAfter(line, "kHash = ", rest)) {
      ParseHex8(rest, 0, array.hash);
    }
    out.arrays[std::string(ident)] = std::move(array);
    return;
  }
  if (StartsWith(line, kBlobTraitPrefix)) {
    const std::string_view ident = SliceTo(line, kBlobTraitPrefix.size(), ">");
    if (ident.empty()) {
      return;
    }
    Committed::Blob blob;
    std::string_view rest;
    if (FindAfter(line, "kSize = ", rest)) {
      ParseUInt(rest, 0, blob.size);
    }
    if (FindAfter(line, "BlobKind::", rest)) {
      blob.kind = std::string(SliceTo(rest, 0, ";"));
    }
    auto it = out.blobs.find(std::string(ident));
    if (it != out.blobs.end()) {
      const bool has_hash = it->second.has_hash;
      const std::uint32_t hash = it->second.hash;
      it->second = std::move(blob);
      it->second.has_hash = has_hash;
      it->second.hash = hash;
    } else {
      out.blobs.emplace(std::string(ident), std::move(blob));
    }
    return;
  }
  if (StartsWith(line, kStringTraitPrefix)) {
    std::uint32_t hash = 0;
    if (!ParseHex8(line, kStringTraitPrefix.size(), hash)) {
      return;
    }
    Committed::String entry;
    std::string_view rest;
    if (FindAfter(line, "StringKind::", rest)) {
      entry.kind = std::string(SliceTo(rest, 0, ";"));
    }
    if (FindAfter(line, "kInline = ", rest)) {
      entry.in_line = StartsWith(rest, "true");
    }
    out.strings[hash] = std::move(entry);
    return;
  }
  if (StartsWith(line, kBlobConstPrefix)) {
    const std::string_view ident = SliceTo(line, kBlobConstPrefix.size(), " =");
    if (ident.empty()) {
      return;
    }
    std::uint32_t hash = 0;
    std::string_view rest;
    if (FindAfter(line, " = ", rest)) {
      ParseHex8(rest, 0, hash);
    }
    auto it = out.blobs.find(std::string(ident));
    if (it == out.blobs.end()) {
      Committed::Blob blob;
      blob.hash = hash;
      blob.has_hash = true;
      out.blobs.emplace(std::string(ident), std::move(blob));
    } else {
      it->second.hash = hash;
      it->second.has_hash = true;
    }
  }
}

bool LoadCommitted(const std::filesystem::path &path, Committed &out,
                   std::string &error) {
  std::string text;
  if (!ReadTextFileUtf8(path, text, error)) {
    return false;
  }
  std::size_t at = 0;
  while (at <= text.size()) {
    const std::size_t end = text.find('\n', at);
    const std::size_t line_end = end == std::string::npos ? text.size() : end;
    ParseLine(TrimLine(std::string_view(text).substr(at, line_end - at)), out);
    if (end == std::string::npos) {
      break;
    }
    at = end + 1;
  }
  return true;
}

void AppendMismatch(SchemaParityFamily &family, std::string row) {
  ++family.mismatched;
  if (family.mismatches.size() < 12) {
    family.mismatches.push_back(std::move(row));
  }
}

// Counts rows that exist on one side only, so "matched == compared" can no
// longer hide a table that simply lost rows. Emitted-side idents are tracked
// while comparing to avoid a second pass over the emitted tables.
template <typename Key>
void CountRowSets(SchemaParityFamily &family,
                  const std::set<Key> &committed_keys,
                  const std::vector<Key> &emitted_keys) {
  constexpr std::size_t kNameCap = 8; // capped names for diagnostics
  for (const Key &key : emitted_keys) {
    if (committed_keys.count(key) == 0) {
      ++family.extra;
      if (family.extra_names.size() < kNameCap) {
        if constexpr (std::is_convertible_v<Key, std::string>) {
          family.extra_names.emplace_back(key);
        } else {
          family.extra_names.push_back(std::to_string(key));
        }
      }
    }
  }
  std::set<Key> emitted_set(emitted_keys.begin(), emitted_keys.end());
  for (const Key &key : committed_keys) {
    if (emitted_set.count(key) == 0) {
      ++family.missing;
      if (family.missing_names.size() < kNameCap) {
        if constexpr (std::is_convertible_v<Key, std::string>) {
          family.missing_names.emplace_back(key);
        } else {
          family.missing_names.push_back(std::to_string(key));
        }
      }
    }
  }
}

std::string Describe(std::string_view ident, std::string_view what,
                     std::string_view ours, std::string_view committed) {
  std::string row(ident);
  row += ": ";
  row += what;
  row += " mismatch (dump=";
  row += ours;
  row += ", committed=";
  row += committed;
  row += ")";
  return row;
}

std::string Num(std::int64_t value) { return std::to_string(value); }

} // namespace

SchemaParity
CheckCommittedSchemaParity(const SchemaTables &tables,
                           const std::filesystem::path &committed_dir) {
  SchemaParity parity;
  Committed committed;
  const struct {
    const char *name;
  } files[] = {
      {"schema_fields.gen.hpp"},
      {"schema_arrays.gen.hpp"},
      {"schema_blobs.gen.hpp"},
      {"schema_strings.gen.hpp"},
  };
  for (const auto &file : files) {
    std::string error;
    const std::filesystem::path path = committed_dir / file.name;
    if (!LoadCommitted(path, committed, error)) {
      parity.available = false;
      parity.reason = "cannot read committed " + PathForLog(path);
      return parity;
    }
  }
  parity.available = true;

  parity.fields.committed = committed.scalars.size();
  parity.fields.emitted = tables.scalars.size();
  {
    std::set<std::string> committed_keys;
    std::vector<std::string> emitted_keys;
    emitted_keys.reserve(tables.scalars.size());
    for (const auto &[ident, row] : committed.scalars) {
      (void)row;
      committed_keys.insert(ident);
    }
    for (const SchemaScalarField &field : tables.scalars) {
      emitted_keys.push_back(field.ident);
    }
    CountRowSets(parity.fields, committed_keys, emitted_keys);
  }
  for (const SchemaScalarField &field : tables.scalars) {
    const auto it = committed.scalars.find(field.ident);
    if (it == committed.scalars.end()) {
      continue;
    }
    if (field.ambiguous) {
      ++parity.fields.ambiguous;
      continue;
    }
    ++parity.fields.compared;
    bool ok = it->second.hash == field.hash &&
              it->second.value_type == field.value_type;
    if (ok && it->second.dump_size >= 0) {
      ok = it->second.dump_size == field.dump_size;
    }
    if (ok) {
      ++parity.fields.matched;
      continue;
    }
    if (it->second.value_type != field.value_type) {
      AppendMismatch(parity.fields,
                     Describe(field.ident, "ValueType", field.value_type,
                              it->second.value_type));
    } else if (it->second.hash != field.hash) {
      AppendMismatch(parity.fields,
                     Describe(field.ident, "kHash", std::to_string(field.hash),
                              std::to_string(it->second.hash)));
    } else {
      AppendMismatch(parity.fields,
                     Describe(field.ident, "kDumpSize", Num(field.dump_size),
                              Num(it->second.dump_size)));
    }
  }

  parity.arrays.committed = committed.arrays.size();
  parity.arrays.emitted = tables.arrays.size();
  {
    std::set<std::string> committed_keys;
    std::vector<std::string> emitted_keys;
    emitted_keys.reserve(tables.arrays.size());
    for (const auto &[ident, row] : committed.arrays) {
      (void)row;
      committed_keys.insert(ident);
    }
    for (const SchemaArrayField &array : tables.arrays) {
      emitted_keys.push_back(array.ident);
    }
    CountRowSets(parity.arrays, committed_keys, emitted_keys);
  }
  for (const SchemaArrayField &array : tables.arrays) {
    const auto it = committed.arrays.find(array.ident);
    if (it == committed.arrays.end()) {
      continue;
    }
    if (array.ambiguous) {
      ++parity.arrays.ambiguous;
      continue;
    }
    ++parity.arrays.compared;
    const bool ok =
        it->second.hash == array.hash && it->second.element == array.element &&
        it->second.count == array.count && it->second.stride == array.stride &&
        it->second.dump_bytes == array.dump_bytes;
    if (ok) {
      ++parity.arrays.matched;
      continue;
    }
    if (it->second.element != array.element) {
      AppendMismatch(
          parity.arrays,
          Describe(array.ident, "Element", array.element, it->second.element));
    } else if (it->second.count != array.count) {
      AppendMismatch(parity.arrays,
                     Describe(array.ident, "kCount", Num(array.count),
                              Num(it->second.count)));
    } else if (it->second.stride != array.stride) {
      AppendMismatch(parity.arrays,
                     Describe(array.ident, "kStride", Num(array.stride),
                              Num(it->second.stride)));
    } else if (it->second.dump_bytes != array.dump_bytes) {
      AppendMismatch(parity.arrays,
                     Describe(array.ident, "kDumpBytes", Num(array.dump_bytes),
                              Num(it->second.dump_bytes)));
    } else {
      AppendMismatch(parity.arrays,
                     Describe(array.ident, "kHash", std::to_string(array.hash),
                              std::to_string(it->second.hash)));
    }
  }

  parity.blobs.committed = committed.blobs.size();
  parity.blobs.emitted = tables.blobs.size();
  {
    std::set<std::string> committed_keys;
    std::vector<std::string> emitted_keys;
    emitted_keys.reserve(tables.blobs.size());
    for (const auto &[ident, row] : committed.blobs) {
      (void)row;
      committed_keys.insert(ident);
    }
    for (const SchemaBlobField &blob : tables.blobs) {
      emitted_keys.push_back(blob.ident);
    }
    CountRowSets(parity.blobs, committed_keys, emitted_keys);
  }
  for (const SchemaBlobField &blob : tables.blobs) {
    const auto it = committed.blobs.find(blob.ident);
    if (it == committed.blobs.end()) {
      continue;
    }
    if (blob.ambiguous) {
      ++parity.blobs.ambiguous;
      continue;
    }
    ++parity.blobs.compared;
    const bool hash_ok = !it->second.has_hash || it->second.hash == blob.hash;
    const bool ok =
        hash_ok && it->second.size == blob.size && it->second.kind == blob.kind;
    if (ok) {
      ++parity.blobs.matched;
      continue;
    }
    if (!hash_ok) {
      AppendMismatch(parity.blobs,
                     Describe(blob.ident, "kHash", std::to_string(blob.hash),
                              std::to_string(it->second.hash)));
    } else if (it->second.size != blob.size) {
      AppendMismatch(parity.blobs, Describe(blob.ident, "kSize", Num(blob.size),
                                            Num(it->second.size)));
    } else {
      AppendMismatch(parity.blobs,
                     Describe(blob.ident, "kKind", blob.kind, it->second.kind));
    }
  }

  parity.strings.committed = committed.strings.size();
  parity.strings.emitted = tables.strings.size();
  {
    std::set<std::uint32_t> committed_keys;
    std::vector<std::uint32_t> emitted_keys;
    emitted_keys.reserve(tables.strings.size());
    for (const auto &[hash, row] : committed.strings) {
      (void)row;
      committed_keys.insert(hash);
    }
    for (const SchemaStringField &field : tables.strings) {
      emitted_keys.push_back(field.hash);
    }
    CountRowSets(parity.strings, committed_keys, emitted_keys);
  }
  for (const SchemaStringField &field : tables.strings) {
    const auto it = committed.strings.find(field.hash);
    if (it == committed.strings.end()) {
      continue;
    }
    if (field.ambiguous) {
      ++parity.strings.ambiguous;
      continue;
    }
    ++parity.strings.compared;
    if (it->second.kind == field.kind && it->second.in_line == field.in_line) {
      ++parity.strings.matched;
      continue;
    }
    if (it->second.kind != field.kind) {
      AppendMismatch(parity.strings, Describe(field.name, "StringKind",
                                              field.kind, it->second.kind));
    } else {
      AppendMismatch(parity.strings,
                     Describe(field.name, "kInline",
                              field.in_line ? "true" : "false",
                              it->second.in_line ? "true" : "false"));
    }
  }

  return parity;
}

} // namespace fentanyl::codegen
