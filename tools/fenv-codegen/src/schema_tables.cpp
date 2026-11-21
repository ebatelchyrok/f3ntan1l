#include "fentanyl/codegen/emit_schema.hpp"

// Resolution of the four schema registries from the normalized DumpIR.
//
// The rules are the reference generator's (tools/gen_domain_sdk.py) applied to
// dump spellings instead of FIELD comments:
//   * the dump spelling's head (first token, `*` stripped) decides string/KV
//     carriers and blob kinds;
//   * the canonical type table decides the SDK value type, with Vec3 emitted
//     as WorldPos for scalar fields while arrays keep Vec3 elements;
//   * names that appear with several shapes collapse to the most frequent one
//     (deterministic tie-break), and the collision is reported.
//
// No input order leaks into the result: every table is keyed by a sorted map.

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <map>
#include <set>
#include <string>
#include <string_view>
#include <tuple>
#include <utility>
#include <vector>

#include "fentanyl/codegen/text_io.hpp"
#include "fnv.hpp"
#include "schema_render.hpp"

namespace fentanyl::codegen {
namespace {

// ---------------------------------------------------------------------------
// Identifier + spelling helpers
// ---------------------------------------------------------------------------

// The reference generator's CPP_KEYWORDS_AND_MACROS set: an engine field whose
// spelling is one of these gets a trailing underscore, never a rename.
constexpr std::string_view kCppKeywords[] = {
    "alignas",       "alignof",     "and",
    "and_eq",        "asm",         "auto",
    "bitand",        "bitor",       "bool",
    "break",         "case",        "catch",
    "char",          "char8_t",     "char16_t",
    "char32_t",      "class",       "compl",
    "concept",       "const",       "consteval",
    "constexpr",     "constinit",   "const_cast",
    "continue",      "co_await",    "co_return",
    "co_yield",      "decltype",    "default",
    "delete",        "do",          "double",
    "dynamic_cast",  "else",        "enum",
    "explicit",      "export",      "extern",
    "false",         "float",       "for",
    "friend",        "goto",        "if",
    "inline",        "int",         "long",
    "mutable",       "namespace",   "new",
    "noexcept",      "not",         "not_eq",
    "nullptr",       "operator",    "or",
    "or_eq",         "private",     "protected",
    "public",        "register",    "reinterpret_cast",
    "requires",      "return",      "short",
    "signed",        "sizeof",      "static",
    "static_assert", "static_cast", "struct",
    "switch",        "template",    "this",
    "thread_local",  "throw",       "true",
    "try",           "typedef",     "typeid",
    "typename",      "union",       "unsigned",
    "using",         "virtual",     "void",
    "volatile",      "wchar_t",     "while",
    "xor",           "xor_eq",      "min",
    "max",           "near",        "far",
    "interface",     "IN",          "OUT",
    "DELETE",        "VOID",        "Yield",
    "small",         "relative",    "absolute",
    "ignore",        "ERROR",       "NULL",
};

bool IsCppKeyword(std::string_view name) {
  for (const std::string_view keyword : kCppKeywords) {
    if (keyword == name) {
      return true;
    }
  }
  return false;
}

bool IsIdentifierChar(char c) {
  return (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') ||
         (c >= '0' && c <= '9') || c == '_';
}

bool IsValidIdentifier(std::string_view text) {
  if (text.empty()) {
    return false;
  }
  const char first = text.front();
  if (!((first >= 'A' && first <= 'Z') || (first >= 'a' && first <= 'z') ||
        first == '_')) {
    return false;
  }
  for (const char c : text) {
    if (!IsIdentifierChar(c)) {
      return false;
    }
  }
  return true;
}

// schema_field_ident(): the dump spelling, `_`-suffixed on a keyword clash.
std::string SchemaFieldIdent(std::string_view name) {
  std::string ident(name);
  if (IsCppKeyword(name)) {
    ident.push_back('_');
  }
  return ident;
}

std::string_view TrimAscii(std::string_view text) {
  std::size_t begin = 0;
  std::size_t end = text.size();
  const auto is_space = [](char c) {
    return c == ' ' || c == '\t' || c == '\n' || c == '\r' || c == '\f' ||
           c == '\v';
  };
  while (begin < end && is_space(text[begin])) {
    ++begin;
  }
  while (end > begin && is_space(text[end - 1])) {
    --end;
  }
  return text.substr(begin, end - begin);
}

// _comment_head(): first token of the dump spelling, `*` stripped.
std::string_view TypeHead(std::string_view type) {
  const std::string_view trimmed = TrimAscii(type);
  std::size_t end = 0;
  while (end < trimmed.size() && trimmed[end] != ' ' && trimmed[end] != '\t' &&
         trimmed[end] != '(' && trimmed[end] != '<') {
    ++end;
  }
  std::string_view head = trimmed.substr(0, end);
  while (!head.empty() && head.back() == '*') {
    head.remove_suffix(1);
  }
  return head;
}

// ---------------------------------------------------------------------------
// Canonical type tables
// ---------------------------------------------------------------------------

struct ScalarMapping {
  std::string_view dump;
  std::string_view cpp;
  std::int32_t size;
};
constexpr ScalarMapping kRichScalars[] = {
    {"Vector", "WorldPos", 12}, {"VectorWS", "WorldPos", 12},
    {"Vector2D", "Vec2", 8},    {"Vector4D", "Vec4", 16},
    {"QAngle", "QAngle", 12},   {"Color", "Color", 4},
};

// Fixed-array element widths (wire stride). Handle is added separately: its
// wire stride is the 4-byte CHandle while the element type is 8-byte Handle.
constexpr ScalarMapping kArrayElements[] = {
    {"bool", "bool", 1},       {"char", "char", 1},
    {"int8_t", "int8_t", 1},   {"uint8_t", "uint8_t", 1},
    {"int16_t", "int16_t", 2}, {"uint16_t", "uint16_t", 2},
    {"int32_t", "int32_t", 4}, {"uint32_t", "uint32_t", 4},
    {"int64_t", "int64_t", 8}, {"uint64_t", "uint64_t", 8},
    {"float", "float", 4},     {"double", "double", 8},
    {"Vec2", "Vec2", 8},       {"Vec3", "Vec3", 12},
    {"Vec4", "Vec4", 16},      {"QAngle", "QAngle", 12},
    {"Color", "Color", 4},     {"uintptr_t", "uintptr_t", 8},
};

struct StringMapping {
  std::string_view head;
  std::string_view kind;
};

// Engine string/KV carriers (dump spelling head -> StringKind enumerator).
constexpr StringMapping kStringKinds[] = {
    {"CUtlString", "UtlString"},
    {"CBufferString", "UtlString"},
    {"CGameSoundEventName", "UtlString"},
    {"CPanoramaImageName", "UtlString"},
    {"CUtlSymbolLarge", "UtlSymbolLarge"},
    {"CGlobalSymbol", "UtlSymbolLarge"},
    {"CUtlSymbol", "UtlSymbolSmall"},
    {"CUtlStringToken", "Token"},
    {"KeyValues", "KeyValues"},
    {"KeyValues3", "KeyValues"},
};

struct AliasMapping {
  std::string_view alias;
  std::string_view cpp;
};

// Engine aliases whose `_t` suffix looks enum-ish but which are scalar
// typedefs. Mirror of SCHEMA_SCALAR_ALIAS_TYPES in the reference generator.
constexpr AliasMapping kScalarAliases[] = {
    {"GameTime_t", "float"},
    {"GameTick_t", "int32_t"},
    {"HeroID_t", "int32_t"},
    {"AttachmentHandle_t", "uint8_t"},
    {"WorldGroupId_t", "int32_t"},
    {"ModelConfigHandle_t", "uint16_t"},
    {"PulseDocNodeID_t", "int32_t"},
    {"PulseRuntimeChunkIndex_t", "int32_t"},
    {"DOTALevelingAbilityBonus_t", "uintptr_t"},
    {"DOTASpecialAbilityBonus_t", "uintptr_t"},
    {"DOTASpecialAbility_t", "uintptr_t"},
    {"DebugSnapshotBaseStructuredData_t", "uintptr_t"},
};

// Engine container layout (bytes). The dump reports the *field* extent, which
// for arrays of containers is the whole array, while the reference generator
// pins the carrier size; both agree on these ABI constants (the same layout
// dota::schema::UtlVectorHeader decodes). Container heads whose size the
// reference treats as unknown are deliberately absent, so the dump extent is
// kept for them.
struct ContainerSize {
  std::string_view head;
  std::int32_t size;
};

constexpr ContainerSize kContainerSizes[] = {
    {"CUtlVector", 24},
    {"CNetworkUtlVectorBase", 24},
    {"C_NetworkUtlVectorBase", 24},
    {"CUtlVectorEmbeddedNetworkVar", 24},
    {"CUtlLeanVector", 16},
    {"CUtlOrderedMap", 40},
    {"CUtlHashtable", 40},
    {"CEmbeddedSubclass", 16},
    {"CStrongHandle", 8},
    {"CWeakHandle", 8},
    {"CStrongHandleCopyable", 8},
    {"CSmartPtr", 8},
    {"CSmartPropPtr", 8},
    {"CSubclassNameBase", 16},
};

const ScalarMapping *FindScalar(const ScalarMapping (&table)[], std::size_t n,
                                std::string_view name) {
  for (std::size_t i = 0; i < n; ++i) {
    if (table[i].dump == name) {
      return &table[i];
    }
  }
  return nullptr;
}

template <std::size_t N>
const ScalarMapping *FindScalar(const ScalarMapping (&table)[N],
                                std::string_view name) {
  return FindScalar(table, N, name);
}

std::string_view StringKindOfHead(std::string_view head) {
  for (const StringMapping &mapping : kStringKinds) {
    if (mapping.head == head) {
      return mapping.kind;
    }
  }
  return {};
}

const std::int32_t *ContainerSizeOfHead(std::string_view head) {
  for (const ContainerSize &entry : kContainerSizes) {
    if (entry.head == head) {
      return &entry.size;
    }
  }
  return nullptr;
}

// FIELD_BLOB widths that the reference generator exposes as typed integer
// FieldTraits instead of opaque byte overlays (BLOB_CPP_TYPE_BY_SIZE).
const char *BlobScalarType(std::int32_t size) {
  switch (size) {
  case 1:
    return "uint8_t";
  case 2:
    return "uint16_t";
  case 4:
    return "int32_t";
  case 8:
    return "uint64_t";
  default:
    break;
  }
  return nullptr;
}

std::string BlobKindOfHead(std::string_view head) {
  if (head == "CUtlVector" || head == "CNetworkUtlVectorBase") {
    return "UtlVector";
  }
  if (!StringKindOfHead(head).empty()) {
    return "String";
  }
  if (head.starts_with("KeyValues")) {
    return "KeyValues";
  }
  return "Opaque";
}

std::string_view AliasTypeFor(std::string_view alias) {
  for (const AliasMapping &mapping : kScalarAliases) {
    if (mapping.alias == alias) {
      return mapping.cpp;
    }
  }
  return {};
}

std::string EnumWidthFor(std::int32_t size) {
  switch (size) {
  case 1:
    return "uint8_t";
  case 2:
    return "int16_t";
  case 4:
    return "int32_t";
  case 8:
    return "int64_t";
  default:
    break;
  }
  return "uint32_t";
}

// Canonical scalar emission. `field.canonical` already classified the spelling;
// this only maps it to the SDK's gameplay-facing type.
bool CanonicalScalarFor(const FieldIR &field, std::string &value_type,
                        std::int32_t &sdk_size) {
  const CanonicalType &type = field.canonical;
  switch (type.kind) {
  case TypeKind::Primitive:
  case TypeKind::Alias:
  case TypeKind::Enum:
    if (type.cpp.empty() || type.size <= 0) {
      return false;
    }
    value_type = type.cpp;
    sdk_size = type.size;
    return true;
  case TypeKind::Rich: {
    const std::string_view spelling = TrimAscii(field.type_name);
    if (const ScalarMapping *mapping = FindScalar(kRichScalars, spelling)) {
      value_type = mapping->cpp;
      sdk_size = mapping->size;
      return true;
    }
    return false;
  }
  case TypeKind::Handle:
    value_type = "Handle";
    sdk_size = 8;
    return true;
  case TypeKind::Pointer:
    value_type = "uintptr_t";
    sdk_size = 8;
    return true;
  case TypeKind::Empty:
  case TypeKind::Bitfield:
  case TypeKind::Array:
  case TypeKind::Template:
  case TypeKind::Unknown:
    break;
  }
  return false;
}

// Fixed-array element emission. Handle arrays keep a 4-byte wire stride.
bool ArrayElementFor(const CanonicalType &element, std::string &out_cpp,
                     std::int32_t &stride, bool &is_char, bool &is_handle) {
  is_char = false;
  is_handle = false;
  if (element.kind == TypeKind::Handle) {
    out_cpp = "Handle";
    stride = 4;
    is_handle = true;
    return true;
  }
  if (element.kind == TypeKind::Array || element.kind == TypeKind::Template ||
      element.kind == TypeKind::Bitfield || element.kind == TypeKind::Empty ||
      element.cpp.empty()) {
    return false;
  }
  const ScalarMapping *mapping = FindScalar(kArrayElements, element.cpp);
  if (mapping == nullptr) {
    return false;
  }
  out_cpp = mapping->cpp;
  stride = mapping->size;
  is_char = out_cpp == "char";
  return true;
}

// ---------------------------------------------------------------------------
// Candidate collapsing
// ---------------------------------------------------------------------------

struct ScalarVariant {
  std::string value_type;
  std::string raw_type;
  std::string raw_width;
  std::string alias_name;
  std::string string_kind;
  std::uint32_t alias_hash = 0;
  std::int32_t dump_size = -1;
  bool is_enum = false;
  bool assertable = false;

  bool operator<(const ScalarVariant &rhs) const {
    return std::tie(value_type, raw_type, raw_width, alias_name, string_kind,
                    alias_hash, dump_size, is_enum, assertable) <
           std::tie(rhs.value_type, rhs.raw_type, rhs.raw_width, rhs.alias_name,
                    rhs.string_kind, rhs.alias_hash, rhs.dump_size, rhs.is_enum,
                    rhs.assertable);
  }
};

struct ArrayVariant {
  std::string element;
  std::int32_t count = 0;
  std::int32_t stride = 0;
  std::int32_t dump_bytes = 0;
  bool is_char = false;
  bool handle = false;

  bool operator<(const ArrayVariant &rhs) const {
    return std::tie(element, count, stride, dump_bytes, is_char, handle) <
           std::tie(rhs.element, rhs.count, rhs.stride, rhs.dump_bytes,
                    rhs.is_char, rhs.handle);
  }
};

struct BlobVariant {
  std::int32_t size = 0;
  std::string kind;
  std::string string_kind;

  bool operator<(const BlobVariant &rhs) const {
    return std::tie(size, kind, string_kind) <
           std::tie(rhs.size, rhs.kind, rhs.string_kind);
  }
};

template <class Variant>
const Variant *PickRepresentative(const std::map<Variant, std::int64_t> &rows,
                                  std::int64_t &count, bool &ambiguous) {
  const Variant *best = nullptr;
  count = 0;
  ambiguous = rows.size() > 1;
  for (const auto &[variant, occurrences] : rows) {
    if (best == nullptr || occurrences > count) {
      best = &variant;
      count = occurrences;
    }
  }
  return best;
}

struct SkipCounter {
  std::map<std::string, std::int64_t> counts;

  void Bump(std::string_view key, std::int64_t amount = 1) {
    if (amount == 0) {
      return;
    }
    counts[std::string(key)] += amount;
  }
};

// Enum name -> module stems that declare it (with their widths).
struct EnumIndexEntry {
  std::map<std::string, std::int32_t> by_module;
};

std::map<std::string, EnumIndexEntry> BuildEnumIndex(const DumpIR &ir,
                                                     SkipCounter &skips) {
  std::map<std::string, EnumIndexEntry> index;
  for (const EnumIR &enum_ir : ir.enums) {
    if (enum_ir.name.empty()) {
      continue;
    }
    const std::string module = ModuleStem(enum_ir.module);
    if (module.empty() || !IsValidIdentifier(module)) {
      skips.Bump("schema_enum_module_invalid");
      continue;
    }
    auto &entry = index[enum_ir.name];
    const auto it = entry.by_module.find(module);
    if (it == entry.by_module.end()) {
      entry.by_module[module] = enum_ir.size;
    } else if (it->second != enum_ir.size) {
      it->second = -1; // conflicting widths: never bind this enum
      skips.Bump("schema_enum_size_conflict");
    }
  }
  return index;
}

} // namespace

// ---------------------------------------------------------------------------
// BuildSchemaTables
// ---------------------------------------------------------------------------

SchemaTables BuildSchemaTables(const DumpIR &ir) {
  SchemaTables tables;
  SkipCounter skips;

  const std::map<std::string, EnumIndexEntry> enum_index =
      BuildEnumIndex(ir, skips);

  std::map<std::string, std::map<ScalarVariant, std::int64_t>> scalar_rows;
  std::map<std::string, std::map<ArrayVariant, std::int64_t>> array_rows;
  std::map<std::string, std::map<BlobVariant, std::int64_t>> blob_rows;
  // Every string/KV carrier spelling observed per field name, across roles.
  // More than one kind means the dump name is reused by unrelated carriers;
  // the string entry is then ambiguous (excluded from parity).
  std::map<std::string, std::set<std::string>> observed_string_kinds;

  std::int64_t static_fields = 0;
  std::int64_t instance_fields = 0;

  const auto add_opaque = [&](const FieldIR &field,
                              std::string_view string_kind) {
    const std::string_view head = TypeHead(field.type_name);
    std::int32_t size = field.wire_size;
    if (const std::int32_t *container = ContainerSizeOfHead(head)) {
      size = *container;
    }
    if (size <= 0) {
      skips.Bump("schema_blob_size_unknown");
      return;
    }
    // `CUtlString` / `CUtlSymbolLarge` are the engine handles the reference
    // SDK resolves to void*; only those become uintptr_t carriers. Other
    // 8-byte handles (CGlobalSymbol, CGameSoundEventName) stay opaque widths.
    if (size == 8 && (head == "CUtlString" || head == "CUtlSymbolLarge")) {
      ScalarVariant variant;
      variant.value_type = "uintptr_t";
      variant.raw_type = "uintptr_t";
      variant.dump_size = size;
      variant.assertable = true;
      variant.string_kind = std::string(string_kind);
      ++scalar_rows[field.name][variant];
      return;
    }
    // Native widths are exposed as typed integer fields, not byte overlays.
    if (const char *scalar_type = BlobScalarType(size)) {
      ScalarVariant variant;
      variant.value_type = scalar_type;
      variant.raw_type = scalar_type;
      variant.dump_size = size;
      variant.assertable = true;
      ++scalar_rows[field.name][variant];
      return;
    }
    BlobVariant variant;
    variant.size = size;
    variant.kind = BlobKindOfHead(head);
    variant.string_kind = std::string(string_kind);
    ++blob_rows[field.name][variant];
  };

  for (const FieldIR &field : ir.fields) {
    if (field.name.empty()) {
      skips.Bump("schema_field_unnamed");
      continue;
    }
    if (field.is_static) {
      ++static_fields;
      continue;
    }
    ++instance_fields;

    const std::string_view observed_kind =
        StringKindOfHead(TypeHead(field.type_name));
    if (!observed_kind.empty()) {
      observed_string_kinds[field.name].insert(std::string(observed_kind));
    }

    const CanonicalType &type = field.canonical;
    switch (type.kind) {
    case TypeKind::Empty:
      skips.Bump("schema_field_empty_type");
      continue;
    case TypeKind::Bitfield:
      skips.Bump("schema_field_bitfield");
      continue;
    case TypeKind::Array: {
      if (type.elements.empty() || type.count <= 0) {
        skips.Bump("schema_array_shape_unknown");
        add_opaque(field, {});
        continue;
      }
      ArrayVariant variant;
      bool is_char = false;
      bool is_handle = false;
      if (!ArrayElementFor(type.elements.front(), variant.element,
                           variant.stride, is_char, is_handle)) {
        // Unknown array base: the dumper emits it as an opaque blob.
        skips.Bump("schema_array_element_unsupported");
        add_opaque(field, {});
        continue;
      }
      variant.count = type.count;
      variant.is_char = is_char;
      variant.handle = is_handle;
      variant.dump_bytes = field.wire_size;
      if (variant.dump_bytes <= 0) {
        skips.Bump("schema_array_size_unknown");
        variant.dump_bytes = variant.count * variant.stride;
      } else if (variant.dump_bytes != variant.count * variant.stride) {
        skips.Bump("schema_array_size_mismatch");
        continue;
      }
      ++array_rows[field.name][variant];
      continue;
    }
    case TypeKind::Template:
    case TypeKind::Unknown: {
      add_opaque(field, observed_kind);
      continue;
    }
    case TypeKind::Primitive:
    case TypeKind::Rich:
    case TypeKind::Alias:
    case TypeKind::Handle:
    case TypeKind::Pointer:
    case TypeKind::Enum:
      break;
    }

    std::string value_type;
    std::int32_t sdk_size = 0;
    if (!CanonicalScalarFor(field, value_type, sdk_size)) {
      skips.Bump("schema_scalar_unmapped");
      add_opaque(field, observed_kind);
      continue;
    }

    ScalarVariant variant;
    variant.value_type = value_type;
    variant.raw_type = value_type;
    variant.dump_size = field.wire_size > 0 ? field.wire_size : -1;
    variant.assertable =
        variant.dump_size >= 0 &&
        ((value_type == "Handle" && variant.dump_size == 4) ||
         (value_type != "Handle" && variant.dump_size == sdk_size));

    if (type.kind == TypeKind::Enum) {
      const std::string enum_name(TrimAscii(field.type_name));
      const auto enum_it = enum_index.find(enum_name);
      if (enum_it != enum_index.end() &&
          enum_it->second.by_module.size() == 1) {
        const auto &[module, width] = *enum_it->second.by_module.begin();
        const std::string ident = SchemaFieldIdent(enum_name);
        if (width == type.size && IsValidIdentifier(ident)) {
          variant.is_enum = true;
          variant.raw_type = "dota::schema_enum::" + module + "::" + ident;
          variant.raw_width = EnumWidthFor(width);
        } else {
          skips.Bump("schema_enum_binding_invalid");
        }
      } else {
        skips.Bump("schema_enum_binding_ambiguous");
      }
    } else {
      const std::string_view head = TypeHead(field.type_name);
      const std::string_view alias_cpp = AliasTypeFor(head);
      if (!alias_cpp.empty() && alias_cpp == value_type) {
        variant.alias_name = std::string(head);
        variant.alias_hash = Fnv1a32(head);
      }
    }
    variant.string_kind =
        std::string(StringKindOfHead(TypeHead(field.type_name)));
    ++scalar_rows[field.name][variant];
  }

  // ---- scalar registry ----
  std::set<std::string> used_scalar_idents;
  std::set<std::uint32_t> used_scalar_hashes;
  tables.scalars.reserve(scalar_rows.size());
  for (const auto &[name, rows] : scalar_rows) {
    const ScalarVariant *best = nullptr;
    std::int64_t best_count = 0;
    for (const auto &[variant, occurrences] : rows) {
      // Most frequent shape wins; a carrier spelling wins an exact tie so a
      // reused field name still keeps its string identity.
      if (best == nullptr || occurrences > best_count ||
          (occurrences == best_count && best->string_kind.empty() &&
           !variant.string_kind.empty())) {
        best = &variant;
        best_count = occurrences;
      }
    }
    const bool ambiguous = rows.size() > 1;
    if (best == nullptr) {
      continue;
    }
    std::string ident = SchemaFieldIdent(name);
    if (!IsValidIdentifier(ident)) {
      skips.Bump("schema_field_ident_invalid");
      continue;
    }
    if (!used_scalar_idents.insert(ident).second) {
      skips.Bump("schema_field_ident_collision");
      continue;
    }
    SchemaScalarField entry;
    entry.name = name;
    entry.ident = std::move(ident);
    entry.hash = Fnv1a32(name);
    if (!used_scalar_hashes.insert(entry.hash).second) {
      skips.Bump("schema_field_hash_collision");
    }
    entry.value_type = best->value_type;
    entry.raw_type = best->raw_type;
    entry.raw_width = best->raw_width;
    entry.is_enum = best->is_enum;
    entry.string_kind = best->string_kind;
    entry.dump_size = best->dump_size;
    entry.dump_size_assertable = best->assertable;
    entry.alias_name = best->alias_name;
    entry.alias_hash = best->alias_hash;
    entry.ambiguous = ambiguous;
    tables.scalars.push_back(std::move(entry));
  }

  // ---- enum forward declarations ----
  {
    std::map<std::string, std::set<std::pair<std::string, std::string>>>
        forwards;
    for (const SchemaScalarField &field : tables.scalars) {
      if (!field.is_enum) {
        continue;
      }
      const std::string &fqn = field.raw_type;
      const std::size_t module_at = fqn.find("dota::schema_enum::");
      const std::size_t name_at = fqn.rfind("::");
      if (module_at == std::string::npos || name_at == std::string::npos ||
          name_at <= module_at) {
        continue;
      }
      const std::size_t module_begin =
          module_at + std::string_view("dota::schema_enum::").size();
      if (module_begin >= name_at) {
        continue;
      }
      const std::string module =
          fqn.substr(module_begin, name_at - module_begin);
      const std::string name = fqn.substr(name_at + 2);
      forwards[module].insert({name, field.raw_width});
    }
    for (const auto &[module, rows] : forwards) {
      for (const auto &[name, width] : rows) {
        tables.enum_forwards.push_back({module, name, width});
      }
    }
  }

  // ---- fixed array registry ----
  std::set<std::string> used_array_idents;
  std::set<std::uint32_t> used_array_hashes;
  std::int32_t probe = 2048;
  tables.arrays.reserve(array_rows.size());
  for (const auto &[name, rows] : array_rows) {
    std::int64_t occurrences = 0;
    bool ambiguous = false;
    const ArrayVariant *best = PickRepresentative(rows, occurrences, ambiguous);
    if (best == nullptr) {
      continue;
    }
    std::string ident = SchemaFieldIdent(name);
    if (!IsValidIdentifier(ident)) {
      skips.Bump("schema_array_ident_invalid");
      continue;
    }
    const std::string base = ident;
    int suffix = 2;
    while (!used_array_idents.insert(ident).second) {
      ident = base + "_" + std::to_string(suffix);
      ++suffix;
    }
    SchemaArrayField entry;
    entry.name = name;
    entry.ident = std::move(ident);
    entry.element = best->element;
    entry.hash = Fnv1a32(name);
    if (!used_array_hashes.insert(entry.hash).second) {
      skips.Bump("schema_array_hash_collision");
      used_array_idents.erase(entry.ident);
      continue;
    }
    entry.count = best->count;
    entry.stride = best->stride;
    entry.dump_bytes = best->dump_bytes;
    entry.is_char_array = best->is_char;
    entry.handle_wire = best->handle;
    entry.ambiguous = ambiguous;
    probe = std::max(probe, entry.count * entry.stride);
    tables.arrays.push_back(std::move(entry));
  }
  tables.array_probe_bytes = probe;

  // ---- opaque blob registry ----
  {
    std::set<std::string> scalar_idents;
    for (const SchemaScalarField &field : tables.scalars) {
      scalar_idents.insert(field.ident);
    }
    std::set<std::string> used_blob_idents;
    tables.blobs.reserve(blob_rows.size());
    for (const auto &[name, rows] : blob_rows) {
      std::int64_t occurrences = 0;
      bool ambiguous = false;
      const BlobVariant *best =
          PickRepresentative(rows, occurrences, ambiguous);
      if (best == nullptr) {
        continue;
      }
      std::string ident = SchemaFieldIdent(name);
      if (!IsValidIdentifier(ident)) {
        skips.Bump("schema_blob_ident_invalid");
        continue;
      }
      if (scalar_idents.find(ident) != scalar_idents.end()) {
        // The name already has a typed FieldTrait; the blob constant would
        // collide with it in schema::blob (reference generator rule).
        skips.Bump("schema_blob_scalar_overlap");
        continue;
      }
      if (!used_blob_idents.insert(ident).second) {
        skips.Bump("schema_blob_ident_collision");
        continue;
      }
      SchemaBlobField entry;
      entry.name = name;
      entry.ident = std::move(ident);
      entry.kind = best->kind;
      entry.hash = Fnv1a32(name);
      entry.size = best->size;
      entry.ambiguous = ambiguous;
      tables.blobs.push_back(std::move(entry));
    }
  }

  // ---- string/KV identity ----
  {
    std::map<std::uint32_t, std::size_t> by_hash; // hash -> strings index
    const auto mixed_carriers =
        [&observed_string_kinds](const std::string &name) {
          const auto it = observed_string_kinds.find(name);
          return it != observed_string_kinds.end() && it->second.size() > 1;
        };
    const auto add = [&](std::uint32_t hash, std::string kind,
                         std::int32_t capacity, bool in_line, std::string name,
                         bool ambiguous) {
      const auto it = by_hash.find(hash);
      if (it != by_hash.end()) {
        if (tables.strings[it->second].name != name) {
          skips.Bump("schema_string_hash_collision");
        }
        return;
      }
      SchemaStringField entry;
      entry.name = std::move(name);
      entry.kind = std::move(kind);
      entry.hash = hash;
      entry.capacity = capacity;
      entry.in_line = in_line;
      entry.ambiguous = ambiguous;
      by_hash.emplace(hash, tables.strings.size());
      tables.strings.push_back(std::move(entry));
    };

    for (const SchemaArrayField &array : tables.arrays) {
      if (array.is_char_array) {
        add(array.hash, "CharArray", array.count, true, array.ident,
            mixed_carriers(array.name));
      }
    }
    for (const auto &[name, rows] : blob_rows) {
      std::int64_t occurrences = 0;
      bool ambiguous = false;
      const BlobVariant *best =
          PickRepresentative(rows, occurrences, ambiguous);
      if (best == nullptr || best->string_kind.empty()) {
        continue;
      }
      const std::string ident = SchemaFieldIdent(name);
      if (!IsValidIdentifier(ident)) {
        continue;
      }
      add(Fnv1a32(name), best->string_kind, best->size, false, ident,
          ambiguous || mixed_carriers(name));
    }
    for (const SchemaScalarField &field : tables.scalars) {
      if (field.string_kind.empty()) {
        continue;
      }
      // Pointer/token carriers: the dump only observes the carrier, not the
      // dereferenced string, so the capacity stays 0 (informational).
      add(field.hash, field.string_kind, 0, false, field.ident,
          field.ambiguous || mixed_carriers(field.name));
    }
    std::sort(tables.strings.begin(), tables.strings.end(),
              [](const SchemaStringField &lhs, const SchemaStringField &rhs) {
                return lhs.hash < rhs.hash;
              });
  }

  tables.counts["schema_fields"] =
      static_cast<std::int64_t>(tables.scalars.size());
  tables.counts["schema_arrays"] =
      static_cast<std::int64_t>(tables.arrays.size());
  tables.counts["schema_blobs"] =
      static_cast<std::int64_t>(tables.blobs.size());
  tables.counts["schema_strings"] =
      static_cast<std::int64_t>(tables.strings.size());
  tables.counts["schema_enum_forwards"] =
      static_cast<std::int64_t>(tables.enum_forwards.size());
  tables.counts["schema_fields_ir"] = instance_fields;
  skips.Bump("schema_static_fields_skipped", static_fields);

  tables.skips = std::move(skips.counts);
  return tables;
}

// ---------------------------------------------------------------------------
// Small shared helpers used by the family renderers
// ---------------------------------------------------------------------------

const char *ToString(SchemaFamily family) noexcept {
  switch (family) {
  case SchemaFamily::Fields:
    return "fields";
  case SchemaFamily::Arrays:
    return "arrays";
  case SchemaFamily::Blobs:
    return "blobs";
  case SchemaFamily::Strings:
    break;
  }
  return "strings";
}

const char *SchemaFamilyFlag(SchemaFamily family) noexcept {
  switch (family) {
  case SchemaFamily::Fields:
    return "schema-fields";
  case SchemaFamily::Arrays:
    return "schema-arrays";
  case SchemaFamily::Blobs:
    return "schema-blobs";
  case SchemaFamily::Strings:
    break;
  }
  return "schema-strings";
}

const char *SchemaArtifactName(SchemaFamily family) noexcept {
  switch (family) {
  case SchemaFamily::Fields:
    return "schema_fields.gen.hpp";
  case SchemaFamily::Arrays:
    return "schema_arrays.gen.hpp";
  case SchemaFamily::Blobs:
    return "schema_blobs.gen.hpp";
  case SchemaFamily::Strings:
    break;
  }
  return "schema_strings.gen.hpp";
}

bool ParseSchemaFamily(std::string_view name, SchemaFamily &out) noexcept {
  if (name == "schema-fields") {
    out = SchemaFamily::Fields;
    return true;
  }
  if (name == "schema-arrays") {
    out = SchemaFamily::Arrays;
    return true;
  }
  if (name == "schema-blobs") {
    out = SchemaFamily::Blobs;
    return true;
  }
  if (name == "schema-strings") {
    out = SchemaFamily::Strings;
    return true;
  }
  return false;
}

std::size_t SchemaParity::Compared() const noexcept {
  return fields.compared + arrays.compared + blobs.compared + strings.compared;
}

std::size_t SchemaParity::Matched() const noexcept {
  return fields.matched + arrays.matched + blobs.matched + strings.matched;
}

std::size_t SchemaParity::Mismatched() const noexcept {
  return fields.mismatched + arrays.mismatched + blobs.mismatched +
         strings.mismatched;
}

std::size_t SchemaParity::Missing() const noexcept {
  return fields.missing + arrays.missing + blobs.missing + strings.missing;
}

std::size_t SchemaParity::Extra() const noexcept {
  return fields.extra + arrays.extra + blobs.extra + strings.extra;
}

// ---------------------------------------------------------------------------
// Rendering + artifact writing
// ---------------------------------------------------------------------------

bool RenderSchema(SchemaFamily family, const SchemaTables &tables,
                  std::string &out, std::string &error) {
  switch (family) {
  case SchemaFamily::Fields:
    return RenderSchemaFields(tables, out, error);
  case SchemaFamily::Arrays:
    return RenderSchemaArrays(tables, out, error);
  case SchemaFamily::Blobs:
    return RenderSchemaBlobs(tables, out, error);
  case SchemaFamily::Strings:
    break;
  }
  return RenderSchemaStrings(tables, out, error);
}

bool WriteSchemaArtifact(SchemaFamily family, const SchemaTables &tables,
                         const fs::path &out_dir, std::size_t &bytes_written,
                         std::string &error) {
  std::string text;
  if (!RenderSchema(family, tables, text, error)) {
    return false;
  }
  const fs::path path = out_dir / SchemaArtifactName(family);
  if (!WriteFileBytes(path, text, error)) {
    return false;
  }
  bytes_written = text.size();
  return true;
}

} // namespace fentanyl::codegen
