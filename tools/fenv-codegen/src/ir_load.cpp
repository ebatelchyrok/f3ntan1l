#include "fentanyl/codegen/ir_load.hpp"

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <fstream>
#include <iterator>
#include <limits>
#include <map>
#include <memory>
#include <optional>
#include <set>
#include <string>
#include <string_view>
#include <tuple>
#include <utility>
#include <vector>

#include "fentanyl/codegen/json_io.hpp"
#include "fentanyl/codegen/kv.hpp"
#include "fentanyl/codegen/text_io.hpp"
#include "fentanyl/codegen/utf8.hpp"

namespace fentanyl::codegen {
namespace {

constexpr std::string_view kAllModulesJson = "_all-modules.json";
constexpr std::string_view kFenvIrJson = "fenv-ir.json";

constexpr std::string_view kLocLocalizationFiles[] = {
    "resource/localization/abilities_english.txt",
    "resource/localization/dota_english.txt",
};

constexpr std::string_view kScriptFiles[] = {
    "scripts/npc/items.txt",           "scripts/npc/npc_abilities.txt",
    "scripts/npc/npc_heroes.txt",      "scripts/npc/npc_units.txt",
    "scripts/npc/npc_ability_ids.txt",
};

constexpr std::string_view kHeroPrefix = "scripts/npc/heroes/npc_dota_hero_";
constexpr std::string_view kGameEventsFile = "resource/game.gameevents";

constexpr std::string_view kLocPrefixes[] = {
    "DOTA_Tooltip_ability_",       "DOTA_Tooltip_Ability_",
    "DOTA_Tooltip_item_",          "DOTA_Tooltip_Ability_item_",
    "DOTA_Tooltip_npc_dota_hero_", "npc_dota_hero_",
};

// ---------------------------------------------------------------------------
// Skip counters (additive; only non-zero counters reach the manifest)
// ---------------------------------------------------------------------------

struct Skips {
  std::map<std::string, std::int64_t> counts;

  void Bump(std::string_view key, std::int64_t count = 1) {
    if (count == 0) {
      return;
    }
    counts[std::string(key)] += count;
  }
};

// ---------------------------------------------------------------------------
// Schema bundle (part of the final DumpIR)
// ---------------------------------------------------------------------------

struct SchemaBundle {
  std::vector<ModuleIR> modules;
  std::vector<ClassIR> classes;
  std::vector<FieldIR> fields;
  std::vector<EnumIR> enums;
  std::vector<GlobalIR> globals;
  std::vector<NetPropIR> netprops;
  std::vector<fenv::NetpropIR> serializer_netprops;
  std::vector<SlotIR> slots;
  std::vector<StaticAccessorIR> static_accessors;
  std::vector<ConVarIR> convars;
  std::vector<GameEventExIR> gameevents_ex;
  std::vector<ResourceIR> resources;
  std::vector<HudIR> huds;
  MetaIR meta;
  std::string source = "none";
  // Module label -> interface names. Populated only by the fenv DumpIR path.
  std::map<std::string, std::vector<std::string>> interfaces_by_module;
};

// ---------------------------------------------------------------------------
// Tolerant JSON helpers (the prototype never fails on one bad row)
// ---------------------------------------------------------------------------

const Json &NullJson() {
  static const Json kNull;
  return kNull;
}

const Json &Member(const Json &object, std::string_view key) {
  if (!object.is_object()) {
    return NullJson();
  }
  const auto it = object.find(std::string(key));
  return it == object.end() ? NullJson() : *it;
}

bool Truthy(const Json &value) {
  if (value.is_null()) {
    return false;
  }
  if (value.is_boolean()) {
    return value.get<bool>();
  }
  if (value.is_number()) {
    return value.get<double>() != 0.0;
  }
  if (value.is_string()) {
    return !value.get_ref<const std::string &>().empty();
  }
  if (value.is_array() || value.is_object()) {
    return !value.empty();
  }
  return false;
}

// Python str() for the scalar shapes dumps actually contain.
std::string JsonStr(const Json &value) {
  if (value.is_null()) {
    return "None";
  }
  if (value.is_boolean()) {
    return value.get<bool>() ? "True" : "False";
  }
  if (value.is_string()) {
    return value.get_ref<const std::string &>();
  }
  if (value.is_number_integer()) {
    return std::to_string(value.get<long long>());
  }
  if (value.is_number_unsigned()) {
    return std::to_string(value.get<unsigned long long>());
  }
  return {};
}

std::string StrOr(const Json &value, std::string_view fallback) {
  if (value.is_null()) {
    return std::string(fallback);
  }
  return JsonStr(value);
}

std::int64_t IntOr(const Json &value, std::int64_t fallback) {
  if (value.is_boolean()) {
    return value.get<bool>() ? 1 : 0;
  }
  if (value.is_number_unsigned()) {
    // Must come before is_number_integer(): nlohmann reports unsigned values as
    // "integer" too, and `get<int64_t>()` on a value above INT64_MAX wraps
    // (implementation-defined) on the naive cast. Saturate instead so a
    // hostile/broken dump cannot mint a negative offset or size.
    const std::uint64_t raw = value.get<std::uint64_t>();
    if (raw >
        static_cast<std::uint64_t>(std::numeric_limits<std::int64_t>::max())) {
      return std::numeric_limits<std::int64_t>::max();
    }
    return static_cast<std::int64_t>(raw);
  }
  if (value.is_number_integer()) {
    return value.get<std::int64_t>();
  }
  if (value.is_number_float()) {
    const double raw = value.get<double>();
    if (raw != raw) { // NaN
      return fallback;
    }
    constexpr double kInt64Min = -9223372036854775808.0;
    constexpr double kInt64MaxPlusOne = 9223372036854775808.0;
    if (raw <= kInt64Min) {
      return std::numeric_limits<std::int64_t>::min();
    }
    if (raw >= kInt64MaxPlusOne) {
      return std::numeric_limits<std::int64_t>::max();
    }
    return static_cast<std::int64_t>(raw);
  }
  if (!value.is_string()) {
    return fallback;
  }
  const std::string &text = value.get_ref<const std::string &>();
  std::size_t begin = 0;
  std::size_t end = text.size();
  while (begin < end && (text[begin] == ' ' || text[begin] == '\t' ||
                         text[begin] == '\n' || text[begin] == '\r')) {
    ++begin;
  }
  while (end > begin && (text[end - 1] == ' ' || text[end - 1] == '\t' ||
                         text[end - 1] == '\n' || text[end - 1] == '\r')) {
    --end;
  }
  if (begin == end) {
    return fallback;
  }
  bool negative = false;
  if (text[begin] == '+' || text[begin] == '-') {
    negative = text[begin] == '-';
    ++begin;
  }
  if (begin == end) {
    return fallback;
  }
  // Magnitude accumulation with saturation: a decimal string that does not
  // fit int64 is clamped (like the float/unsigned paths) instead of wrapping
  // into an arbitrary value.
  const std::uint64_t limit =
      negative ? 9223372036854775808ull : 9223372036854775807ull;
  std::uint64_t magnitude = 0;
  for (std::size_t i = begin; i < end; ++i) {
    const char c = text[i];
    if (c < '0' || c > '9') {
      return fallback;
    }
    const std::uint64_t digit = static_cast<std::uint64_t>(c - '0');
    if (magnitude > (limit - digit) / 10) {
      return negative ? std::numeric_limits<std::int64_t>::min()
                      : std::numeric_limits<std::int64_t>::max();
    }
    magnitude = magnitude * 10 + digit;
  }
  if (!negative) {
    return static_cast<std::int64_t>(magnitude);
  }
  if (magnitude == 9223372036854775808ull) {
    return std::numeric_limits<std::int64_t>::min();
  }
  return -static_cast<std::int64_t>(magnitude);
}

std::uint64_t RvaOr(const Json &value) {
  if (value.is_string()) {
    const std::string &text = value.get_ref<const std::string &>();
    const bool hex =
        text.size() > 2 && text[0] == '0' && (text[1] == 'x' || text[1] == 'X');
    std::uint64_t result = 0;
    std::size_t index = hex ? 2 : 0;
    if (index >= text.size()) {
      return 0;
    }
    for (; index < text.size(); ++index) {
      const char c = text[index];
      if (hex) {
        std::uint32_t digit = 0;
        if (c >= '0' && c <= '9') {
          digit = static_cast<std::uint32_t>(c - '0');
        } else if (c >= 'a' && c <= 'f') {
          digit = static_cast<std::uint32_t>(c - 'a' + 10);
        } else if (c >= 'A' && c <= 'F') {
          digit = static_cast<std::uint32_t>(c - 'A' + 10);
        } else {
          return 0;
        }
        result = result * 16 + digit;
      } else {
        if (c < '0' || c > '9') {
          return 0;
        }
        result = result * 10 + static_cast<std::uint32_t>(c - '0');
      }
    }
    return result;
  }
  const std::int64_t value_int = IntOr(value, 0);
  return value_int < 0 ? 0 : static_cast<std::uint64_t>(value_int);
}

std::int32_t ToInt32(std::int64_t value) {
  if (value > 0x7FFFFFFF) {
    return 0x7FFFFFFF;
  }
  if (value < -0x7FFFFFFF - 1) {
    return -0x7FFFFFFF - 1;
  }
  return static_cast<std::int32_t>(value);
}

std::uint32_t ToUInt32(std::int64_t value) {
  if (value <= 0) {
    return 0;
  }
  if (value > 0xFFFFFFFFll) {
    return 0xFFFFFFFFu;
  }
  return static_cast<std::uint32_t>(value);
}

std::vector<std::string> MetaNames(const Json &entries) {
  std::vector<std::string> names;
  if (!entries.is_array()) {
    return names;
  }
  for (const Json &entry : entries.get_ref<const Json::array_t &>()) {
    if (entry.is_string()) {
      const std::string &name = entry.get_ref<const std::string &>();
      if (!name.empty()) {
        names.push_back(name);
      }
      continue;
    }
    if (entry.is_object()) {
      const Json &raw = Member(entry, "name");
      if (Truthy(raw)) {
        names.push_back(JsonStr(raw));
      }
    }
  }
  return names;
}

std::vector<std::pair<std::string, std::string>>
SortedScalarPairs(const KvBlock &block) {
  std::vector<std::pair<std::string, std::string>> pairs;
  for (const auto &[key, entry] : block.items) {
    if (!entry.IsBlock()) {
      pairs.emplace_back(key, entry.value);
    }
  }
  return pairs;
}

// ---------------------------------------------------------------------------
// Schema fingerprint (must stay bit-identical to tools/schema_manifest.py)
// ---------------------------------------------------------------------------

std::uint32_t ComputeSchemaDumpId(const Json &data) {
  struct ModuleCount {
    std::string name;
    std::int64_t classes = 0;
    std::int64_t enums = 0;
  };
  std::vector<ModuleCount> modules;
  const Json &raw_modules = Member(data, "modules");
  if (raw_modules.is_array()) {
    for (const Json &entry : raw_modules.get_ref<const Json::array_t &>()) {
      ModuleCount row;
      row.name = StrOr(Member(entry, "name"), "?");
      row.classes =
          IntOr(Member(entry, "class_count"),
                static_cast<std::int64_t>(Member(entry, "classes").size()));
      row.enums =
          IntOr(Member(entry, "enum_count"),
                static_cast<std::int64_t>(Member(entry, "enums").size()));
      modules.push_back(std::move(row));
    }
  }
  std::stable_sort(modules.begin(), modules.end(),
                   [](const ModuleCount &lhs, const ModuleCount &rhs) {
                     return lhs.name < rhs.name;
                   });
  const std::string timestamp = JsonStr(Member(data, "timestamp"));
  std::int64_t sum_classes = 0;
  std::int64_t sum_enums = 0;
  for (const ModuleCount &row : modules) {
    sum_classes += row.classes;
    sum_enums += row.enums;
  }
  const std::int64_t total_classes =
      IntOr(Member(data, "total_classes"), sum_classes);
  const std::int64_t total_enums =
      IntOr(Member(data, "total_enums"), sum_enums);
  const std::int64_t total_fields = IntOr(Member(data, "total_fields"), 0);

  std::string canonical = timestamp;
  for (const ModuleCount &row : modules) {
    canonical.push_back('|');
    canonical += row.name;
    canonical.push_back(':');
    canonical += std::to_string(row.classes);
    canonical.push_back(':');
    canonical += std::to_string(row.enums);
  }
  canonical += "|totals:";
  canonical += std::to_string(total_classes);
  canonical.push_back(':');
  canonical += std::to_string(total_enums);
  canonical.push_back(':');
  canonical += std::to_string(total_fields);
  return Fnv1a32(canonical);
}

// `enum name -> declared width`, conflicting widths are skipped and counted.
std::map<std::string, std::int32_t> EnumSizes(const Json &data, Skips &skips) {
  std::map<std::string, std::set<std::int32_t>> sizes;
  const Json &modules = Member(data, "modules");
  if (!modules.is_array()) {
    return {};
  }
  for (const Json &module : modules.get_ref<const Json::array_t &>()) {
    const Json &enums = Member(module, "enums");
    if (!enums.is_array()) {
      continue;
    }
    for (const Json &enum_entry : enums.get_ref<const Json::array_t &>()) {
      const std::string name = JsonStr(Member(enum_entry, "name"));
      if (name.empty()) {
        skips.Bump("enum_unnamed");
        continue;
      }
      sizes[name].insert(ToInt32(IntOr(Member(enum_entry, "size"), 0)));
    }
  }
  std::map<std::string, std::int32_t> resolved;
  for (const auto &[name, values] : sizes) {
    if (values.size() == 1) {
      resolved[name] = *values.begin();
    } else {
      skips.Bump("enum_size_conflict");
    }
  }
  return resolved;
}

GlobalKind KindFromDump(const std::string &kind) {
  if (kind == "static") {
    return GlobalKind::Static;
  }
  if (kind == "pointer") {
    return GlobalKind::Pointer;
  }
  return GlobalKind::Pattern;
}

// ---------------------------------------------------------------------------
// dezlock `_all-modules.json` (dump v1)
// ---------------------------------------------------------------------------

SchemaBundle LoadDumpJson(const Json &data, Skips &skips) {
  const std::map<std::string, std::int32_t> enum_sizes = EnumSizes(data, skips);
  SchemaBundle bundle;

  const Json &raw_modules = Member(data, "modules");
  if (raw_modules.is_array()) {
    for (const Json &raw_module :
         raw_modules.get_ref<const Json::array_t &>()) {
      const std::string module_name = StrOr(Member(raw_module, "name"), "?");

      std::map<std::string, std::pair<std::uint64_t, std::uint32_t>> vtables;
      const Json &raw_vtables = Member(raw_module, "vtables");
      if (raw_vtables.is_array()) {
        for (const Json &vtable :
             raw_vtables.get_ref<const Json::array_t &>()) {
          if (!vtable.is_object()) {
            continue;
          }
          const Json &functions = Member(vtable, "functions");
          vtables[StrOr(Member(vtable, "class"), "")] = {
              RvaOr(Member(vtable, "vtable_rva")),
              functions.is_array()
                  ? static_cast<std::uint32_t>(functions.size())
                  : 0u};
        }
      }

      std::vector<ClassIR> module_classes;
      const Json &raw_classes = Member(raw_module, "classes");
      if (raw_classes.is_array()) {
        for (const Json &raw_class :
             raw_classes.get_ref<const Json::array_t &>()) {
          const std::string class_name = JsonStr(Member(raw_class, "name"));
          if (class_name.empty()) {
            skips.Bump("class_unnamed");
            continue;
          }
          const std::uint32_t class_hash = Fnv1a32(class_name);

          std::vector<FieldIR> instance_fields;
          std::vector<FieldIR> static_fields;
          const auto load_fields = [&](const Json &raw_fields, bool is_static,
                                       std::vector<FieldIR> &out) {
            if (!raw_fields.is_array()) {
              return;
            }
            for (const Json &raw_field :
                 raw_fields.get_ref<const Json::array_t &>()) {
              if (!raw_field.is_object()) {
                skips.Bump("field_non_dict");
                continue;
              }
              const std::string field_name = JsonStr(Member(raw_field, "name"));
              if (field_name.empty()) {
                skips.Bump("field_unnamed");
                continue;
              }
              const std::string type_name = JsonStr(Member(raw_field, "type"));
              FieldIR field;
              field.name = field_name;
              field.hash = Fnv1a32(field_name);
              field.type_name = type_name;
              field.canonical = ClassifyType(type_name, enum_sizes);
              if (field.canonical.kind == TypeKind::Unknown) {
                skips.Bump("field_type_unknown");
              }
              field.offset = ToInt32(IntOr(Member(raw_field, "offset"), 0));
              field.wire_size = ToInt32(IntOr(Member(raw_field, "size"), 0));
              field.module = module_name;
              field.class_name = class_name;
              field.metadata = MetaNames(Member(raw_field, "metadata"));
              field.is_static = is_static;
              out.push_back(std::move(field));
            }
          };
          load_fields(Member(raw_class, "fields"), false, instance_fields);
          load_fields(Member(raw_class, "static_fields"), true, static_fields);

          ClassIR class_ir;
          class_ir.name = class_name;
          class_ir.hash = class_hash;
          class_ir.module = module_name;
          class_ir.size = ToInt32(IntOr(Member(raw_class, "size"), 0));
          class_ir.parent = StrOr(Member(raw_class, "parent"), "");
          const Json &inheritance = Member(raw_class, "inheritance");
          if (inheritance.is_array()) {
            for (const Json &item :
                 inheritance.get_ref<const Json::array_t &>()) {
              class_ir.inheritance.push_back(JsonStr(item));
            }
          }
          class_ir.metadata = MetaNames(Member(raw_class, "metadata"));
          const Json &components = Member(raw_class, "components");
          if (components.is_array()) {
            for (const Json &component :
                 components.get_ref<const Json::array_t &>()) {
              if (!component.is_object()) {
                continue;
              }
              class_ir.components.emplace_back(
                  JsonStr(Member(component, "name")),
                  ToInt32(IntOr(Member(component, "offset"), 0)));
            }
          }
          for (const FieldIR &field : instance_fields) {
            bundle.fields.push_back(field);
          }
          for (const FieldIR &field : static_fields) {
            bundle.fields.push_back(field);
          }
          class_ir.fields = std::move(instance_fields);
          class_ir.static_fields = std::move(static_fields);
          const auto vtable_it = vtables.find(class_name);
          if (vtable_it != vtables.end()) {
            class_ir.vtable_rva = vtable_it->second.first;
            class_ir.vtable_functions = vtable_it->second.second;
          }
          module_classes.push_back(class_ir);

          // Netprops mirror tools/import_schema.py: one row per
          // (class, field, metadata flag); class-level rows use field "".
          for (const std::string &meta : class_ir.metadata) {
            NetPropIR row;
            row.class_name = class_name;
            row.class_hash = class_hash;
            row.meta = meta;
            row.meta_hash = Fnv1a32(meta);
            bundle.netprops.push_back(std::move(row));
          }
          for (const FieldIR &field : class_ir.fields) {
            for (const std::string &meta : field.metadata) {
              NetPropIR row;
              row.class_name = class_name;
              row.class_hash = class_hash;
              row.field_name = field.name;
              row.field_hash = field.hash;
              row.meta = meta;
              row.meta_hash = Fnv1a32(meta);
              bundle.netprops.push_back(std::move(row));
            }
          }
          bundle.classes.push_back(class_ir);
        }
      }

      const Json &raw_enums = Member(raw_module, "enums");
      if (raw_enums.is_array()) {
        for (const Json &raw_enum :
             raw_enums.get_ref<const Json::array_t &>()) {
          const std::string enum_name = JsonStr(Member(raw_enum, "name"));
          if (enum_name.empty()) {
            skips.Bump("enum_unnamed");
            continue;
          }
          EnumIR enum_ir;
          enum_ir.name = enum_name;
          enum_ir.hash = Fnv1a32(enum_name);
          enum_ir.module = module_name;
          enum_ir.size = ToInt32(IntOr(Member(raw_enum, "size"), 0));
          const Json &values = Member(raw_enum, "values");
          if (values.is_array()) {
            for (const Json &value : values.get_ref<const Json::array_t &>()) {
              if (!value.is_object() || !Truthy(Member(value, "name"))) {
                continue;
              }
              const std::string value_name = JsonStr(Member(value, "name"));
              EnumValueIR enum_value;
              enum_value.name = value_name;
              enum_value.hash = Fnv1a32(value_name);
              enum_value.value = IntOr(Member(value, "value"), 0);
              enum_ir.values.push_back(std::move(enum_value));
            }
          }
          bundle.enums.push_back(std::move(enum_ir));
        }
      }

      ModuleIR module;
      module.name = module_name;
      module.build =
          ModuleBuild::External; // classified once engine modules exist
      module.class_count =
          ToInt32(IntOr(Member(raw_module, "class_count"),
                        static_cast<std::int64_t>(module_classes.size())));
      module.enum_count = ToInt32(
          IntOr(Member(raw_module, "enum_count"),
                static_cast<std::int64_t>(Member(raw_module, "enums").size())));
      std::int64_t field_count = 0;
      for (const ClassIR &class_ir : module_classes) {
        field_count += static_cast<std::int64_t>(class_ir.fields.size());
      }
      module.field_count = ToInt32(field_count);
      module.vtable_count =
          raw_vtables.is_array()
              ? ToInt32(static_cast<std::int64_t>(raw_vtables.size()))
              : 0;
      module.classes = std::move(module_classes);
      bundle.modules.push_back(std::move(module));
    }
  }

  const Json &globals = Member(data, "globals");
  if (globals.is_object()) {
    for (const auto &[module_name, entries] :
         globals.get_ref<const Json::object_t &>()) {
      if (!entries.is_array()) {
        skips.Bump("global_bucket_non_list");
        continue;
      }
      for (const Json &entry : entries.get_ref<const Json::array_t &>()) {
        if (!entry.is_object()) {
          skips.Bump("global_entry_non_dict");
          continue;
        }
        const std::string name = JsonStr(Member(entry, "class"));
        if (name.empty()) {
          skips.Bump("global_unnamed");
          continue;
        }
        GlobalIR global;
        global.name = name;
        global.hash = Fnv1a32(name);
        global.module = module_name;
        global.kind = KindFromDump(StrOr(Member(entry, "type"), "static"));
        global.rva = RvaOr(Member(entry, "rva"));
        global.vtable_rva = RvaOr(Member(entry, "vtable_rva"));
        global.has_schema = Truthy(Member(entry, "has_schema"));
        global.parent = StrOr(Member(entry, "parent"), "");
        global.function_count =
            ToUInt32(IntOr(Member(entry, "function_count"), 0));
        bundle.globals.push_back(std::move(global));
      }
    }
  }
  const Json &pattern_globals = Member(data, "pattern_globals");
  if (pattern_globals.is_object()) {
    for (const auto &[module_name, entries] :
         pattern_globals.get_ref<const Json::object_t &>()) {
      if (!entries.is_object()) {
        skips.Bump("pattern_global_bucket_non_dict");
        continue;
      }
      for (const auto &[name, entry] :
           entries.get_ref<const Json::object_t &>()) {
        if (!entry.is_object()) {
          skips.Bump("pattern_global_entry_non_dict");
          continue;
        }
        GlobalIR global;
        global.name = name;
        global.hash = Fnv1a32(name);
        global.module = module_name;
        global.kind = GlobalKind::Pattern;
        global.rva = RvaOr(Member(entry, "rva"));
        bundle.globals.push_back(std::move(global));
      }
    }
  }

  bundle.meta.dump_timestamp = JsonStr(Member(data, "timestamp"));
  bundle.meta.schema_dump_id = ComputeSchemaDumpId(data);
  bundle.meta.total_classes = ToUInt32(IntOr(Member(data, "total_classes"), 0));
  bundle.meta.total_enums = ToUInt32(IntOr(Member(data, "total_enums"), 0));
  bundle.meta.total_fields = ToUInt32(IntOr(Member(data, "total_fields"), 0));
  bundle.meta.total_static_fields =
      ToUInt32(IntOr(Member(data, "total_static_fields"), 0));
  bundle.meta.total_enumerators =
      ToUInt32(IntOr(Member(data, "total_enumerators"), 0));
  bundle.source = "dump_json";
  return bundle;
}

// ---------------------------------------------------------------------------
// fenv-schema DumpIR (own dumper, format version from fenv/ir.hpp)
// ---------------------------------------------------------------------------

bool ParseFenvDump(const Json &doc, fenv::DumpIR &out, std::string &error) {
  const Json &meta = Member(doc, "meta");
  if (!meta.is_object()) {
    error = "missing meta object";
    return false;
  }
  out.meta.tool = StrOr(Member(meta, "tool"), "");
  out.meta.tool_version = StrOr(Member(meta, "tool_version"), "");
  out.meta.format_version =
      ToInt32(IntOr(Member(meta, "format_version"), fenv::kIrFormatVersion));
  out.meta.scan_root = StrOr(Member(meta, "scan_root"), "");
  // "static" (offline PE probe) or "live" (injected SchemaSystem worker). The
  // key is always written by the dumper; an absent value is treated as
  // "static" so a truncated document can never pass as a live schema source.
  out.meta.mode = StrOr(Member(meta, "mode"), "static");
  if (out.meta.mode.empty()) {
    out.meta.mode = "static";
  }
  out.meta.schema_class_count =
      ToUInt32(IntOr(Member(meta, "schema_class_count"), 0));
  out.meta.schema_field_count =
      ToUInt32(IntOr(Member(meta, "schema_field_count"), 0));
  out.meta.schema_static_field_count =
      ToUInt32(IntOr(Member(meta, "schema_static_field_count"), 0));
  out.meta.schema_enum_count =
      ToUInt32(IntOr(Member(meta, "schema_enum_count"), 0));
  out.meta.schema_enumerator_count =
      ToUInt32(IntOr(Member(meta, "schema_enumerator_count"), 0));
  if (out.meta.tool != fenv::kToolName) {
    error = "meta.tool is " + out.meta.tool + ", expected " + fenv::kToolName;
    return false;
  }
  if (out.meta.format_version != fenv::kIrFormatVersion) {
    error =
        "meta.format_version is " + std::to_string(out.meta.format_version) +
        ", this consumer supports " + std::to_string(fenv::kIrFormatVersion);
    return false;
  }

  const Json &modules = Member(doc, "modules");
  if (modules.is_array()) {
    for (const Json &raw : modules.get_ref<const Json::array_t &>()) {
      fenv::ModuleIR module;
      module.name = JsonStr(Member(raw, "name"));
      module.export_name = StrOr(Member(raw, "export_name"), "");
      const std::string arch = StrOr(Member(raw, "arch"), "unknown");
      module.arch = arch == "x64"   ? fenv::PeArch::X64
                    : arch == "x86" ? fenv::PeArch::X86
                                    : fenv::PeArch::Unknown;
      module.machine =
          static_cast<std::uint16_t>(IntOr(Member(raw, "machine"), 0));
      module.pe_timestamp = ToUInt32(IntOr(Member(raw, "pe_timestamp"), 0));
      module.size_of_image = ToUInt32(IntOr(Member(raw, "size_of_image"), 0));
      module.checksum = ToUInt32(IntOr(Member(raw, "checksum"), 0));
      module.file_size =
          static_cast<std::uint64_t>(IntOr(Member(raw, "file_size"), 0));
      module.export_count = ToUInt32(IntOr(Member(raw, "export_count"), 0));
      module.interface_count =
          ToUInt32(IntOr(Member(raw, "interface_count"), 0));
      out.modules.push_back(std::move(module));
    }
  }

  const Json &exports = Member(doc, "exports");
  if (exports.is_array()) {
    for (const Json &raw : exports.get_ref<const Json::array_t &>()) {
      fenv::ExportIR entry;
      entry.module = JsonStr(Member(raw, "module"));
      entry.name = StrOr(Member(raw, "name"), "");
      entry.ordinal = ToUInt32(IntOr(Member(raw, "ordinal"), 0));
      entry.rva = ToUInt32(IntOr(Member(raw, "rva"), 0));
      entry.forwarder = Truthy(Member(raw, "forwarder"));
      entry.forward_target = StrOr(Member(raw, "forward_target"), "");
      out.exports.push_back(std::move(entry));
    }
  }

  const Json &interfaces = Member(doc, "interfaces");
  if (interfaces.is_array()) {
    for (const Json &raw : interfaces.get_ref<const Json::array_t &>()) {
      fenv::InterfaceIR entry;
      entry.module = JsonStr(Member(raw, "module"));
      entry.name = JsonStr(Member(raw, "name"));
      const std::string source = StrOr(Member(raw, "source"), "string_suffix");
      entry.source = source == "export_name" ? fenv::InterfaceSource::ExportName
                     : source == "string_version_word"
                         ? fenv::InterfaceSource::StringVersionWord
                         : fenv::InterfaceSource::StringSuffix;
      out.interfaces.push_back(std::move(entry));
    }
  }

  const Json &classes = Member(doc, "classes");
  if (classes.is_array()) {
    for (const Json &raw : classes.get_ref<const Json::array_t &>()) {
      fenv::ClassIR entry;
      entry.module = JsonStr(Member(raw, "module"));
      entry.name = JsonStr(Member(raw, "name"));
      entry.parent = StrOr(Member(raw, "parent"), "");
      entry.size = ToUInt32(IntOr(Member(raw, "size"), 0));
      entry.metadata = MetaNames(Member(raw, "metadata"));
      out.classes.push_back(std::move(entry));
    }
  }

  const Json &fields = Member(doc, "fields");
  if (fields.is_array()) {
    for (const Json &raw : fields.get_ref<const Json::array_t &>()) {
      fenv::FieldIR entry;
      entry.module = JsonStr(Member(raw, "module"));
      entry.class_name = JsonStr(Member(raw, "class"));
      entry.name = JsonStr(Member(raw, "name"));
      entry.type = JsonStr(Member(raw, "type"));
      entry.offset = ToUInt32(IntOr(Member(raw, "offset"), 0));
      entry.size = ToUInt32(IntOr(Member(raw, "size"), 0));
      entry.metadata = MetaNames(Member(raw, "metadata"));
      out.fields.push_back(std::move(entry));
    }
  }

  // Class-level statics: no instance offset (the engine stores a pointer), so
  // they only carry module/class/name/type/size/metadata.
  const Json &statics = Member(doc, "statics");
  if (statics.is_array()) {
    for (const Json &raw : statics.get_ref<const Json::array_t &>()) {
      fenv::StaticFieldIR entry;
      entry.module = JsonStr(Member(raw, "module"));
      entry.class_name = JsonStr(Member(raw, "class"));
      entry.name = JsonStr(Member(raw, "name"));
      entry.type = JsonStr(Member(raw, "type"));
      entry.size = ToUInt32(IntOr(Member(raw, "size"), 0));
      entry.metadata = MetaNames(Member(raw, "metadata"));
      out.statics.push_back(std::move(entry));
    }
  }

  const Json &enums = Member(doc, "enums");
  if (enums.is_array()) {
    for (const Json &raw : enums.get_ref<const Json::array_t &>()) {
      fenv::EnumIR entry;
      entry.module = JsonStr(Member(raw, "module"));
      entry.name = JsonStr(Member(raw, "name"));
      entry.size =
          static_cast<std::uint8_t>(IntOr(Member(raw, "size"), 0));
      const Json &values = Member(raw, "values");
      if (values.is_array()) {
        for (const Json &value : values.get_ref<const Json::array_t &>()) {
          fenv::EnumValueIR enum_value;
          enum_value.name = JsonStr(Member(value, "name"));
          enum_value.value = IntOr(Member(value, "value"), 0);
          entry.values.push_back(std::move(enum_value));
        }
      }
      out.enums.push_back(std::move(entry));
    }
  }

  const Json &globals = Member(doc, "globals");
  if (globals.is_array()) {
    for (const Json &raw : globals.get_ref<const Json::array_t &>()) {
      fenv::GlobalIR entry;
      entry.module = JsonStr(Member(raw, "module"));
      entry.name = JsonStr(Member(raw, "name"));
      entry.parent = StrOr(Member(raw, "parent"), "");
      const std::string kind = StrOr(Member(raw, "kind"), "pointer");
      entry.kind = kind == "static"    ? fenv::GlobalKind::Static
                   : kind == "pattern" ? fenv::GlobalKind::Pattern
                                       : fenv::GlobalKind::Pointer;
      entry.has_schema = Truthy(Member(raw, "has_schema"));
      entry.function_count = ToUInt32(IntOr(Member(raw, "function_count"), 0));
      entry.interface_name = StrOr(Member(raw, "interface"), "");
      if (entry.name.empty()) {
        continue;
      }
      out.globals.push_back(std::move(entry));
    }
  }

  const Json &netprops = Member(doc, "netprops");
  if (netprops.is_array()) {
    for (const Json &raw : netprops.get_ref<const Json::array_t &>()) {
      fenv::NetpropIR entry;
      entry.module = JsonStr(Member(raw, "module"));
      entry.table = JsonStr(Member(raw, "table"));
      entry.name = JsonStr(Member(raw, "name"));
      entry.type = JsonStr(Member(raw, "type"));
      entry.offset = ToUInt32(IntOr(Member(raw, "offset"), 0));
      entry.flags = ToUInt32(IntOr(Member(raw, "flags"), 0));
      // Added additively for the live `networksystem` collector. Missing keys
      // keep their zero/empty defaults so an older DumpIR stays readable.
      entry.path = StrOr(Member(raw, "path"), "");
      entry.bit_count = ToUInt32(IntOr(Member(raw, "bit_count"), 0));
      entry.encode_flags = ToUInt32(IntOr(Member(raw, "encode_flags"), 0));
      entry.priority = ToUInt32(IntOr(Member(raw, "priority"), 0));
      entry.encoder = StrOr(Member(raw, "encoder"), "");
      entry.user_group = StrOr(Member(raw, "user_group"), "");
      entry.offset_delta = ToInt32(IntOr(Member(raw, "offset_delta"), 0));
      entry.serializer_version =
          ToInt32(IntOr(Member(raw, "serializer_version"), 0));
      entry.change_callback = StrOr(Member(raw, "change_callback"), "");
      entry.change_tag = ToUInt32(IntOr(Member(raw, "change_tag"), 0));
      entry.group_index = static_cast<std::uint8_t>(std::min<std::uint32_t>(
          ToUInt32(IntOr(Member(raw, "group_index"), 0)), 0xFFu));
      entry.polymorphic_count =
          ToInt32(IntOr(Member(raw, "polymorphic_count"), 0));
      out.netprops.push_back(std::move(entry));
    }
  }

  // Additive v2 collections. A document written by an older dumper simply has
  // no such key; every row defaults to its zero/empty value and nothing else in
  // the document changes meaning.
  const Json &slots = Member(doc, "slots");
  if (slots.is_array()) {
    for (const Json &raw : slots.get_ref<const Json::array_t &>()) {
      fenv::SlotIR entry;
      entry.module = StrOr(Member(raw, "module"), "");
      entry.class_name = StrOr(Member(raw, "class"), "");
      entry.name = StrOr(Member(raw, "name"), "");
      entry.field = StrOr(Member(raw, "field"), "");
      entry.type = StrOr(Member(raw, "type"), "");
      entry.index = ToUInt32(IntOr(Member(raw, "index"), 0));
      const std::string kind = StrOr(Member(raw, "kind"), "unknown");
      entry.kind = kind == "virtual" ? fenv::SlotKind::Virtual
                   : kind == "static_accessor"
                       ? fenv::SlotKind::StaticAccessor
                       : fenv::SlotKind::Unknown;
      out.slots.push_back(std::move(entry));
    }
  }

  const Json &convars = Member(doc, "convars");
  if (convars.is_array()) {
    for (const Json &raw : convars.get_ref<const Json::array_t &>()) {
      fenv::ConVarIR entry;
      entry.module = StrOr(Member(raw, "module"), "");
      entry.name = StrOr(Member(raw, "name"), "");
      entry.type = StrOr(Member(raw, "type"), "");
      entry.default_value = StrOr(Member(raw, "default_value"), "");
      entry.flags = ToUInt32(IntOr(Member(raw, "flags"), 0));
      out.convars.push_back(std::move(entry));
    }
  }

  const Json &gameevents_ex = Member(doc, "gameevents_ex");
  if (gameevents_ex.is_array()) {
    for (const Json &raw : gameevents_ex.get_ref<const Json::array_t &>()) {
      fenv::GameEventExIR entry;
      entry.name = StrOr(Member(raw, "name"), "");
      entry.id = ToUInt32(IntOr(Member(raw, "id"), 0));
      entry.source = StrOr(Member(raw, "source"), "");
      const Json &keys = Member(raw, "keys");
      if (keys.is_array()) {
        for (const Json &key : keys.get_ref<const Json::array_t &>()) {
          fenv::GameEventKeyIR key_ir;
          key_ir.name = StrOr(Member(key, "name"), "");
          key_ir.type = StrOr(Member(key, "type"), "");
          if (key_ir.name.empty()) {
            continue;
          }
          entry.keys.push_back(std::move(key_ir));
        }
      }
      out.gameevents_ex.push_back(std::move(entry));
    }
  }

  const Json &resources = Member(doc, "resources");
  if (resources.is_array()) {
    for (const Json &raw : resources.get_ref<const Json::array_t &>()) {
      fenv::ResourceIR entry;
      entry.module = StrOr(Member(raw, "module"), "");
      entry.name = StrOr(Member(raw, "name"), "");
      entry.obtain = StrOr(Member(raw, "obtain"), "");
      entry.evidence = StrOr(Member(raw, "evidence"), "");
      entry.in_dump = Truthy(Member(raw, "in_dump"));
      out.resources.push_back(std::move(entry));
    }
  }

  const Json &huds = Member(doc, "huds");
  if (huds.is_array()) {
    for (const Json &raw : huds.get_ref<const Json::array_t &>()) {
      fenv::HudIR entry;
      entry.module = StrOr(Member(raw, "module"), "");
      entry.name = StrOr(Member(raw, "name"), "");
      entry.kind = StrOr(Member(raw, "kind"), "");
      entry.base = StrOr(Member(raw, "base"), "");
      entry.verified = Truthy(Member(raw, "verified"));
      out.huds.push_back(std::move(entry));
    }
  }
  return true;
}

// Adapts the project dumper's DumpIR to the codegen IR. The dumper's format
// version 1 does not carry the patch fingerprint or per-module vtable rows, so
// those stay 0/-1 (rendered as null); nothing is invented. The dumper's netprop
// rows are the flattened-serializer graph, not the legacy metadata-flag mirror
// manifest v2 counts, so they are kept in `serializer_netprops` (consumed by
// `--emit netprops`) instead of being reinterpreted as metadata rows.
//
// The dumper keeps `classes`, `fields` and `statics` as flat top-level
// collections, so the adapter attaches them to their module (the shape every
// other loader produces) and keeps the flat tables populated as well; a row
// whose owning class/module is absent is counted instead of vanishing.
SchemaBundle AdaptFenvDump(const fenv::DumpIR &ir, Skips &skips) {
  SchemaBundle bundle;

  std::map<std::string, std::int32_t> enum_sizes;
  for (const fenv::EnumIR &enum_ir : ir.enums) {
    if (enum_ir.name.empty()) {
      skips.Bump("enum_unnamed");
      continue;
    }
    // A zero width means "unknown width" and keeps the type classifier from
    // inventing an underlying integer type.
    const std::int32_t size = static_cast<std::int32_t>(enum_ir.size);
    const auto it = enum_sizes.find(enum_ir.name);
    if (it == enum_sizes.end()) {
      enum_sizes[enum_ir.name] = size;
    } else if (it->second != size) {
      skips.Bump("enum_size_conflict");
    }
  }

  using ClassKey = std::pair<std::string, std::string>;
  std::map<ClassKey, std::vector<const fenv::FieldIR *>> fields_by_class;
  for (const fenv::FieldIR &field : ir.fields) {
    fields_by_class[{field.module, field.class_name}].push_back(&field);
  }
  std::map<ClassKey, std::vector<const fenv::StaticFieldIR *>> statics_by_class;
  for (const fenv::StaticFieldIR &field : ir.statics) {
    statics_by_class[{field.module, field.class_name}].push_back(&field);
  }

  std::map<std::string, std::int64_t> classes_by_module;
  std::map<std::string, std::int64_t> enums_by_module;
  std::map<std::string, std::int64_t> fields_by_module;
  std::map<std::string, std::vector<ClassIR>> class_rows_by_module;
  std::set<ClassKey> class_keys;

  std::uint32_t instance_fields = 0;
  std::uint32_t static_fields = 0;

  for (const fenv::ClassIR &raw_class : ir.classes) {
    if (raw_class.name.empty()) {
      skips.Bump("class_unnamed");
      continue;
    }
    ClassIR class_ir;
    class_ir.name = raw_class.name;
    class_ir.hash = Fnv1a32(raw_class.name);
    class_ir.module = raw_class.module;
    class_ir.size = ToInt32(raw_class.size);
    class_ir.parent = raw_class.parent;
    class_ir.metadata = raw_class.metadata;

    const ClassKey key{raw_class.module, raw_class.name};
    class_keys.insert(key);
    const auto fields_it = fields_by_class.find(key);
    if (fields_it != fields_by_class.end()) {
      for (const fenv::FieldIR *raw_field : fields_it->second) {
        if (raw_field->name.empty()) {
          skips.Bump("field_unnamed");
          continue;
        }
        FieldIR field;
        field.name = raw_field->name;
        field.hash = Fnv1a32(raw_field->name);
        field.type_name = raw_field->type;
        field.canonical = ClassifyType(raw_field->type, enum_sizes);
        if (field.canonical.kind == TypeKind::Unknown) {
          skips.Bump("field_type_unknown");
        }
        field.offset = ToInt32(raw_field->offset);
        field.wire_size = ToInt32(raw_field->size);
        field.module = raw_field->module;
        field.class_name = raw_class.name;
        field.metadata = raw_field->metadata;
        class_ir.fields.push_back(std::move(field));
      }
    }
    // Statics carry no instance offset (the engine stores a pointer), so the
    // offset stays 0 and `is_static` marks them for the schema emitters.
    const auto statics_it = statics_by_class.find(key);
    if (statics_it != statics_by_class.end()) {
      for (const fenv::StaticFieldIR *raw_static : statics_it->second) {
        if (raw_static->name.empty()) {
          skips.Bump("static_unnamed");
          continue;
        }
        FieldIR field;
        field.name = raw_static->name;
        field.hash = Fnv1a32(raw_static->name);
        field.type_name = raw_static->type;
        field.canonical = ClassifyType(raw_static->type, enum_sizes);
        if (field.canonical.kind == TypeKind::Unknown) {
          skips.Bump("static_type_unknown");
        }
        field.offset = 0;
        field.wire_size = ToInt32(raw_static->size);
        field.module = raw_static->module;
        field.class_name = raw_class.name;
        field.metadata = raw_static->metadata;
        field.is_static = true;
        class_ir.static_fields.push_back(std::move(field));
      }
    }

    instance_fields += static_cast<std::uint32_t>(class_ir.fields.size());
    static_fields += static_cast<std::uint32_t>(class_ir.static_fields.size());
    for (const FieldIR &field : class_ir.fields) {
      bundle.fields.push_back(field);
    }
    for (const FieldIR &field : class_ir.static_fields) {
      bundle.fields.push_back(field);
    }
    classes_by_module[class_ir.module] += 1;
    fields_by_module[class_ir.module] += static_cast<std::int64_t>(
        class_ir.fields.size() + class_ir.static_fields.size());
    class_rows_by_module[class_ir.module].push_back(class_ir);
    bundle.classes.push_back(std::move(class_ir));
  }

  // A field/static whose declaring class is absent from `classes` cannot be
  // attached; count it instead of dropping it silently.
  for (const auto &[key, rows] : fields_by_class) {
    if (class_keys.count(key) == 0) {
      skips.Bump("field_class_unknown", static_cast<std::int64_t>(rows.size()));
    }
  }
  for (const auto &[key, rows] : statics_by_class) {
    if (class_keys.count(key) == 0) {
      skips.Bump("static_class_unknown",
                 static_cast<std::int64_t>(rows.size()));
    }
  }

  for (const fenv::EnumIR &raw_enum : ir.enums) {
    if (raw_enum.name.empty()) {
      continue;
    }
    EnumIR enum_ir;
    enum_ir.name = raw_enum.name;
    enum_ir.hash = Fnv1a32(raw_enum.name);
    enum_ir.module = raw_enum.module;
    enum_ir.size = static_cast<std::int32_t>(raw_enum.size);
    for (const fenv::EnumValueIR &raw_value : raw_enum.values) {
      if (raw_value.name.empty()) {
        continue;
      }
      EnumValueIR value;
      value.name = raw_value.name;
      value.hash = Fnv1a32(raw_value.name);
      value.value = raw_value.value;
      enum_ir.values.push_back(std::move(value));
    }
    enums_by_module[enum_ir.module] += 1;
    bundle.enums.push_back(std::move(enum_ir));
  }

  std::set<std::string> module_names;
  for (const fenv::ModuleIR &raw_module : ir.modules) {
    module_names.insert(raw_module.name);
    ModuleIR module;
    module.name = raw_module.name;
    module.build = ModuleBuild::External;
    module.class_count = ToInt32(classes_by_module[module.name]);
    module.enum_count = ToInt32(enums_by_module[module.name]);
    module.field_count = ToInt32(fields_by_module[module.name]);
    module.vtable_count = -1; // the dumper's format v1 carries no vtable rows
    const auto rows = class_rows_by_module.find(module.name);
    if (rows != class_rows_by_module.end()) {
      module.classes = rows->second;
    }
    bundle.modules.push_back(std::move(module));
  }
  for (const auto &[module, rows] : class_rows_by_module) {
    if (module_names.count(module) == 0) {
      skips.Bump("class_module_unknown",
                 static_cast<std::int64_t>(rows.size()));
    }
  }

  for (const fenv::InterfaceIR &entry : ir.interfaces) {
    bundle.interfaces_by_module[entry.module].push_back(entry.name);
  }

  // Serializer rows keep the dumper spelling (including any empty `path`);
  // `--emit netprops` derives and validates the canonical `<table>.<name>`.
  bundle.serializer_netprops = ir.netprops;

  // Additive v2 rows: hash the identity spelling and split static accessors
  // out of the slot stream. An empty identity is counted, never silently
  // dropped, and a StaticAccessor row without a backing field is still kept
  // (the field name is discovery data, not the row identity).
  for (const fenv::SlotIR &raw_slot : ir.slots) {
    if (raw_slot.name.empty()) {
      skips.Bump("slot_unnamed");
      continue;
    }
    if (raw_slot.kind == fenv::SlotKind::StaticAccessor) {
      StaticAccessorIR accessor;
      accessor.module = raw_slot.module;
      accessor.class_name = raw_slot.class_name;
      accessor.class_hash = Fnv1a32(raw_slot.class_name);
      accessor.field_name =
          raw_slot.field.empty() ? raw_slot.name : raw_slot.field;
      accessor.field_hash = Fnv1a32(accessor.field_name);
      accessor.type_name = raw_slot.type;
      accessor.index = raw_slot.index;
      bundle.static_accessors.push_back(std::move(accessor));
      continue;
    }
    SlotIR slot;
    slot.module = raw_slot.module;
    slot.class_name = raw_slot.class_name;
    slot.class_hash = Fnv1a32(raw_slot.class_name);
    slot.name = raw_slot.name;
    slot.hash = Fnv1a32(raw_slot.name);
    slot.field = raw_slot.field;
    slot.field_hash = Fnv1a32(raw_slot.field);
    slot.type_name = raw_slot.type;
    slot.index = raw_slot.index;
    slot.kind = raw_slot.kind;
    bundle.slots.push_back(std::move(slot));
  }

  for (const fenv::ConVarIR &raw_convar : ir.convars) {
    if (raw_convar.name.empty()) {
      skips.Bump("convar_unnamed");
      continue;
    }
    ConVarIR convar;
    convar.module = raw_convar.module;
    convar.name = raw_convar.name;
    convar.hash = Fnv1a32(raw_convar.name);
    convar.type_name = raw_convar.type;
    convar.default_value = raw_convar.default_value;
    convar.flags = raw_convar.flags;
    bundle.convars.push_back(std::move(convar));
  }

  for (const fenv::GameEventExIR &raw_event : ir.gameevents_ex) {
    if (raw_event.name.empty()) {
      skips.Bump("gameevent_ex_unnamed");
      continue;
    }
    GameEventExIR event;
    event.name = raw_event.name;
    event.hash = Fnv1a32(raw_event.name);
    event.id = raw_event.id;
    event.source = raw_event.source;
    event.keys.reserve(raw_event.keys.size());
    for (const fenv::GameEventKeyIR &raw_key : raw_event.keys) {
      event.keys.emplace_back(raw_key.name, raw_key.type);
    }
    bundle.gameevents_ex.push_back(std::move(event));
  }

  for (const fenv::ResourceIR &raw_resource : ir.resources) {
    if (raw_resource.name.empty()) {
      skips.Bump("resource_unnamed");
      continue;
    }
    ResourceIR resource;
    resource.module = raw_resource.module;
    resource.name = raw_resource.name;
    resource.hash = Fnv1a32(raw_resource.name);
    resource.obtain = raw_resource.obtain;
    resource.evidence = raw_resource.evidence;
    resource.in_dump = raw_resource.in_dump;
    bundle.resources.push_back(std::move(resource));
  }

  for (const fenv::HudIR &raw_hud : ir.huds) {
    if (raw_hud.name.empty()) {
      skips.Bump("hud_unnamed");
      continue;
    }
    HudIR hud;
    hud.module = raw_hud.module;
    hud.name = raw_hud.name;
    hud.hash = Fnv1a32(raw_hud.name);
    hud.kind = raw_hud.kind;
    hud.base = raw_hud.base;
    hud.verified = raw_hud.verified;
    bundle.huds.push_back(std::move(hud));
  }

  bundle.meta.total_classes = static_cast<std::uint32_t>(bundle.classes.size());
  bundle.meta.total_enums = static_cast<std::uint32_t>(bundle.enums.size());
  bundle.meta.total_fields = instance_fields;
  bundle.meta.total_static_fields = static_fields;
  std::uint32_t enumerators = 0;
  for (const EnumIR &enum_ir : bundle.enums) {
    enumerators += static_cast<std::uint32_t>(enum_ir.values.size());
  }
  bundle.meta.total_enumerators = enumerators;
  // Fingerprint for the project's own live dumps: FNV-1a over the
  // sorted (module, PE timestamp, class/enum counts) plus schema
  // totals. Deterministic per game build (no wall-clock, no ASLR
  // addresses), distinct per patch; the dezlock fingerprint above is
  // untouched and stays bit-identical to tools/schema_manifest.py.
  {
    std::map<std::string, std::uint32_t> pe_time;
    for (const fenv::ModuleIR &raw_module : ir.modules) {
      pe_time[raw_module.name] = raw_module.pe_timestamp;
    }
    std::map<std::string, const ModuleIR *> by_name;
    for (const ModuleIR &module : bundle.modules) {
      by_name[module.name] = &module;
    }
    std::string canonical = "fenv_ir";
    for (const auto &[name, module] : by_name) {
      canonical.push_back('|');
      canonical += name;
      canonical.push_back(':');
      canonical += std::to_string(pe_time[name]);
      canonical.push_back(':');
      canonical += std::to_string(module->class_count);
      canonical.push_back(':');
      canonical += std::to_string(module->enum_count);
    }
    canonical += "|totals:";
    canonical += std::to_string(bundle.meta.total_classes);
    canonical.push_back(':');
    canonical += std::to_string(bundle.meta.total_enums);
    canonical.push_back(':');
    canonical += std::to_string(bundle.meta.total_fields);
    bundle.meta.schema_dump_id = Fnv1a32(canonical);
  }
  bundle.source = "fenv_ir";
  // Live worker globals (CreateInterface-resolved singletons): identity only,
  // never addresses. fenv::GlobalKind enumerators numerically match the
  // codegen GlobalKind (Static=0, Pointer=1, Pattern=2).
  for (const fenv::GlobalIR &raw_global : ir.globals) {
    if (raw_global.name.empty()) {
      skips.Bump("global_unnamed");
      continue;
    }
    GlobalIR global;
    global.name = raw_global.name;
    global.hash = Fnv1a32(raw_global.name);
    global.module = raw_global.module;
    global.kind = static_cast<GlobalKind>(raw_global.kind);
    global.rva = 0;
    global.vtable_rva = 0;
    global.has_schema = raw_global.has_schema;
    global.parent = raw_global.parent;
    global.function_count = raw_global.function_count;
    bundle.globals.push_back(std::move(global));
  }
  return bundle;
}

// ---------------------------------------------------------------------------
// Committed-header fallback (no dump on the machine)
// ---------------------------------------------------------------------------

struct PinnedSchema {
  std::uint32_t dump_id = 0;
  std::string timestamp;
  std::vector<std::tuple<std::string, std::uint32_t, std::uint32_t>> modules;
  std::uint32_t total_classes = 0;
  std::uint32_t total_enums = 0;
  std::uint32_t total_fields = 0;
};

bool SkipSpace(std::string_view text, std::size_t &at) {
  while (at < text.size() && (text[at] == ' ' || text[at] == '\t' ||
                              text[at] == '\r' || text[at] == '\n')) {
    ++at;
  }
  return at < text.size();
}

bool ParseHexValue(std::string_view text, std::size_t &at, std::uint32_t &value,
                   std::size_t max_digits) {
  if (at + 2 > text.size() || text[at] != '0' ||
      (text[at + 1] != 'x' && text[at + 1] != 'X')) {
    return false;
  }
  std::size_t index = at + 2;
  std::uint32_t result = 0;
  std::size_t digits = 0;
  while (index < text.size() && digits < max_digits) {
    const char c = text[index];
    std::uint32_t digit = 0;
    if (c >= '0' && c <= '9') {
      digit = static_cast<std::uint32_t>(c - '0');
    } else if (c >= 'a' && c <= 'f') {
      digit = static_cast<std::uint32_t>(c - 'a' + 10);
    } else if (c >= 'A' && c <= 'F') {
      digit = static_cast<std::uint32_t>(c - 'A' + 10);
    } else {
      break;
    }
    result = result * 16 + digit;
    ++index;
    ++digits;
  }
  if (digits == 0) {
    return false;
  }
  value = result;
  at = index;
  return true;
}

bool ParseDecimalValue(std::string_view text, std::size_t &at,
                       std::uint64_t &value) {
  std::uint64_t result = 0;
  std::size_t digits = 0;
  while (at < text.size() && text[at] >= '0' && text[at] <= '9') {
    result = result * 10 + static_cast<std::uint64_t>(text[at] - '0');
    ++at;
    ++digits;
  }
  if (digits == 0) {
    return false;
  }
  value = result;
  return true;
}

bool ParseQuotedRaw(std::string_view text, std::size_t &at, std::string &raw) {
  if (at >= text.size() || text[at] != '"') {
    return false;
  }
  std::size_t index = at + 1;
  raw.clear();
  while (index < text.size()) {
    const char c = text[index];
    if (c == '\\' && index + 1 < text.size()) {
      raw.push_back(c);
      raw.push_back(text[index + 1]);
      index += 2;
      continue;
    }
    if (c == '"') {
      at = index + 1;
      return true;
    }
    raw.push_back(c);
    ++index;
  }
  return false;
}

std::string JsonUnescape(const std::string &raw) {
  Json parsed;
  if (ParseJson("\"" + raw + "\"", parsed) && parsed.is_string()) {
    return parsed.get_ref<const std::string &>();
  }
  return raw;
}

namespace {

// Finds `key` (optionally followed by `[]`) and the `=` that defines it,
// returning the position right after `=`. Comment mentions of the same
// identifier are skipped because they are not followed by an assignment.
std::size_t FindConstantAssignment(std::string_view text,
                                   std::string_view key) {
  std::size_t at = 0;
  while ((at = text.find(key, at)) != std::string_view::npos) {
    std::size_t cursor = at + key.size();
    if (cursor + 1 < text.size() && text[cursor] == '[' &&
        text[cursor + 1] == ']') {
      cursor += 2;
    }
    while (cursor < text.size() &&
           (text[cursor] == ' ' || text[cursor] == '\t')) {
      ++cursor;
    }
    if (cursor < text.size() && text[cursor] == '=') {
      return cursor + 1;
    }
    at += key.size();
  }
  return std::string_view::npos;
}

} // namespace

std::optional<PinnedSchema> ParseSchemaManifestHeader(std::string_view text) {
  PinnedSchema pinned;
  std::size_t at = FindConstantAssignment(text, "kSchemaDumpId");
  if (at == std::string_view::npos) {
    return std::nullopt;
  }
  if (!SkipSpace(text, at) || !ParseHexValue(text, at, pinned.dump_id, 8)) {
    return std::nullopt;
  }

  const std::size_t ts_eq = FindConstantAssignment(text, "kDumpTimestamp");
  if (ts_eq != std::string_view::npos) {
    std::size_t cursor = ts_eq;
    if (SkipSpace(text, cursor)) {
      std::string raw;
      if (ParseQuotedRaw(text, cursor, raw)) {
        pinned.timestamp = JsonUnescape(raw);
      }
    }
  }

  const struct {
    const char *key;
    std::uint32_t *target;
  } totals[] = {
      {"kTotalClasses", &pinned.total_classes},
      {"kTotalEnums", &pinned.total_enums},
      {"kTotalFields", &pinned.total_fields},
  };
  for (const auto &entry : totals) {
    std::size_t cursor = FindConstantAssignment(text, entry.key);
    if (cursor == std::string_view::npos) {
      continue;
    }
    std::uint64_t value = 0;
    if (SkipSpace(text, cursor) && ParseDecimalValue(text, cursor, value)) {
      *entry.target = static_cast<std::uint32_t>(value);
    }
  }

  // `{ "client.dll", 2u, 1u }`
  std::size_t index = 0;
  while (index < text.size()) {
    const std::size_t brace = text.find('{', index);
    if (brace == std::string_view::npos) {
      break;
    }
    std::size_t cursor = brace + 1;
    std::string raw;
    std::uint64_t classes = 0;
    std::uint64_t enums = 0;
    bool ok = SkipSpace(text, cursor) && ParseQuotedRaw(text, cursor, raw);
    ok = ok && SkipSpace(text, cursor) && cursor < text.size() &&
         text[cursor] == ',';
    if (ok) {
      ++cursor;
      ok = SkipSpace(text, cursor) &&
           ParseDecimalValue(text, cursor, classes) && cursor < text.size() &&
           (text[cursor] == 'u' || text[cursor] == 'U');
    }
    if (ok) {
      ++cursor;
      ok = SkipSpace(text, cursor) && cursor < text.size() &&
           text[cursor] == ',';
    }
    if (ok) {
      ++cursor;
      ok = SkipSpace(text, cursor) && ParseDecimalValue(text, cursor, enums) &&
           cursor < text.size() && (text[cursor] == 'u' || text[cursor] == 'U');
    }
    if (ok) {
      ++cursor;
      ok = SkipSpace(text, cursor) && cursor < text.size() &&
           text[cursor] == '}';
    }
    if (ok) {
      pinned.modules.emplace_back(JsonUnescape(raw),
                                  static_cast<std::uint32_t>(classes),
                                  static_cast<std::uint32_t>(enums));
    }
    index = brace + 1;
  }
  return pinned;
}

std::vector<NetPropIR> LoadNetpropsHeader(std::string_view text, Skips &skips) {
  std::vector<NetPropIR> rows;
  std::size_t index = 0;
  while (index < text.size()) {
    const std::size_t brace = text.find('{', index);
    if (brace == std::string_view::npos) {
      break;
    }
    std::size_t cursor = brace + 1;
    std::uint32_t class_hash = 0;
    std::uint32_t field_hash = 0;
    std::uint32_t meta_hash = 0;
    std::string class_name;
    std::string field_name;
    std::string meta;
    bool ok =
        SkipSpace(text, cursor) && ParseHexValue(text, cursor, class_hash, 8);
    ok = ok && cursor < text.size() &&
         (text[cursor] == 'u' || text[cursor] == 'U');
    if (ok) {
      ++cursor;
      ok = SkipSpace(text, cursor) && cursor < text.size() &&
           text[cursor] == ',';
    }
    if (ok) {
      ++cursor;
      ok =
          SkipSpace(text, cursor) && ParseHexValue(text, cursor, field_hash, 8);
    }
    if (ok) {
      ok = cursor < text.size() && (text[cursor] == 'u' || text[cursor] == 'U');
    }
    if (ok) {
      ++cursor;
      ok = SkipSpace(text, cursor) && cursor < text.size() &&
           text[cursor] == ',';
    }
    if (ok) {
      ++cursor;
      ok = SkipSpace(text, cursor) && ParseHexValue(text, cursor, meta_hash, 8);
    }
    if (ok) {
      ok = cursor < text.size() && (text[cursor] == 'u' || text[cursor] == 'U');
    }
    if (ok) {
      ++cursor;
      ok = SkipSpace(text, cursor) && cursor < text.size() &&
           text[cursor] == ',';
    }
    std::string raw;
    if (ok) {
      ++cursor;
      ok = SkipSpace(text, cursor) && ParseQuotedRaw(text, cursor, raw);
      class_name = JsonUnescape(raw);
    }
    if (ok) {
      ok = SkipSpace(text, cursor) && cursor < text.size() &&
           text[cursor] == ',';
    }
    if (ok) {
      ++cursor;
      ok = SkipSpace(text, cursor) && ParseQuotedRaw(text, cursor, raw);
      field_name = JsonUnescape(raw);
    }
    if (ok) {
      ok = SkipSpace(text, cursor) && cursor < text.size() &&
           text[cursor] == ',';
    }
    if (ok) {
      ++cursor;
      ok = SkipSpace(text, cursor) && ParseQuotedRaw(text, cursor, raw);
      meta = JsonUnescape(raw);
    }
    if (ok) {
      NetPropIR row;
      row.class_name = class_name;
      row.class_hash = class_hash;
      row.field_name = field_name;
      row.field_hash = field_hash;
      row.meta = meta;
      row.meta_hash = meta_hash;
      rows.push_back(std::move(row));
    }
    index = brace + 1;
  }
  if (rows.empty()) {
    skips.Bump("netprops_header_rows_missing");
  }
  return rows;
}

std::vector<GlobalIR> LoadGlobalsHeader(std::string_view text, Skips &skips) {
  std::vector<GlobalIR> out;
  std::string current;
  std::size_t index = 0;
  while (index <= text.size()) {
    const std::size_t end = text.find('\n', index);
    const std::size_t line_end =
        end == std::string_view::npos ? text.size() : end;
    std::string_view line = text.substr(index, line_end - index);
    while (!line.empty() && (line.front() == ' ' || line.front() == '\t' ||
                             line.front() == '\r')) {
      line.remove_prefix(1);
    }
    while (!line.empty() &&
           (line.back() == ' ' || line.back() == '\t' || line.back() == '\r')) {
      line.remove_suffix(1);
    }
    constexpr std::string_view kNamespace = "namespace ";
    if (line.starts_with(kNamespace)) {
      std::size_t cursor = kNamespace.size();
      std::string name;
      while (cursor < line.size() &&
             ((line[cursor] >= 'a' && line[cursor] <= 'z') ||
              (line[cursor] >= 'A' && line[cursor] <= 'Z') ||
              (line[cursor] >= '0' && line[cursor] <= '9') ||
              line[cursor] == '_')) {
        name.push_back(line[cursor]);
        ++cursor;
      }
      std::size_t brace = cursor;
      while (brace < line.size() &&
             (line[brace] == ' ' || line[brace] == '\t')) {
        ++brace;
      }
      if (!name.empty() && brace < line.size() && line[brace] == '{') {
        current = name;
      }
    } else if (line.starts_with("}")) {
      const std::size_t close_at = line.find("namespace ");
      if (close_at != std::string_view::npos) {
        std::size_t cursor = close_at + 10;
        std::string name;
        while (cursor < line.size() &&
               ((line[cursor] >= 'a' && line[cursor] <= 'z') ||
                (line[cursor] >= 'A' && line[cursor] <= 'Z') ||
                (line[cursor] >= '0' && line[cursor] <= '9') ||
                line[cursor] == '_')) {
          name.push_back(line[cursor]);
          ++cursor;
        }
        if (name == current) {
          current.clear();
        }
      }
    } else if (!current.empty() && current != "globals" &&
               current != "detail") {
      constexpr std::string_view kResolve = "inline uintptr_t resolve_";
      if (line.starts_with(kResolve)) {
        std::size_t cursor = kResolve.size();
        std::string name;
        while (cursor < line.size() &&
               ((line[cursor] >= 'a' && line[cursor] <= 'z') ||
                (line[cursor] >= 'A' && line[cursor] <= 'Z') ||
                (line[cursor] >= '0' && line[cursor] <= '9') ||
                line[cursor] == '_')) {
          name.push_back(line[cursor]);
          ++cursor;
        }
        if (!name.empty() && cursor + 1 < line.size() && line[cursor] == '(' &&
            line[cursor + 1] == ')') {
          GlobalIR global;
          global.name = name;
          global.hash = Fnv1a32(name);
          global.module = current;
          global.kind = GlobalKind::Pattern;
          out.push_back(std::move(global));
        }
      }
    }
    if (end == std::string_view::npos) {
      break;
    }
    index = end + 1;
  }
  if (out.empty()) {
    skips.Bump("globals_header_rows_missing");
  }
  return out;
}

SchemaBundle LoadManifestHeader(const fs::path &repo_root, Skips &skips,
                                DiagSink &diag) {
  SchemaBundle bundle;
  const fs::path header =
      repo_root / "third_party" / "internal-sdk" / "_schema_manifest.hpp";
  std::string text;
  std::string error;
  if (!ReadTextFileUtf8(header, text, error)) {
    skips.Bump("schema_source_missing");
    diag.Warn("no schema dump and no committed manifest header; "
              "manifest carries header/VPK data only");
    return bundle;
  }
  const std::optional<PinnedSchema> pinned = ParseSchemaManifestHeader(text);
  if (!pinned.has_value()) {
    skips.Bump("schema_source_missing");
    diag.Warn("cannot parse " + PathForLog(header) +
              "; treating schema as absent");
    return bundle;
  }

  for (const auto &[name, classes, enums] : pinned->modules) {
    ModuleIR module;
    module.name = name;
    module.build = ModuleBuild::External;
    module.class_count = ToInt32(classes);
    module.enum_count = ToInt32(enums);
    module.field_count = -1;
    module.vtable_count = -1;
    bundle.modules.push_back(std::move(module));
  }

  const fs::path netprops_path =
      repo_root / "third_party" / "internal-sdk" / "_netprops.hpp";
  if (ReadTextFileUtf8(netprops_path, text, error)) {
    bundle.netprops = LoadNetpropsHeader(text, skips);
  } else {
    skips.Bump("netprops_header_rows_missing");
  }
  const fs::path globals_path =
      repo_root / "third_party" / "internal-sdk" / "_globals.hpp";
  if (ReadTextFileUtf8(globals_path, text, error)) {
    bundle.globals = LoadGlobalsHeader(text, skips);
  } else {
    skips.Bump("globals_header_rows_missing");
  }

  bundle.meta.dump_timestamp = pinned->timestamp;
  bundle.meta.schema_dump_id = pinned->dump_id;
  bundle.meta.total_classes = pinned->total_classes;
  bundle.meta.total_enums = pinned->total_enums;
  bundle.meta.total_fields = pinned->total_fields;
  bundle.source = "manifest_header";
  return bundle;
}

// ---------------------------------------------------------------------------
// VPK text inputs
// ---------------------------------------------------------------------------

bool WantedVpkFile(std::string_view full) {
  for (const std::string_view candidate : kLocLocalizationFiles) {
    if (full == candidate) {
      return true;
    }
  }
  for (const std::string_view candidate : kScriptFiles) {
    if (full == candidate) {
      return true;
    }
  }
  if (full == kGameEventsFile) {
    return true;
  }
  return full.starts_with(kHeroPrefix) && full.ends_with(".txt");
}

bool ReadU16(std::string_view data, std::size_t at, std::uint16_t &value) {
  if (at + 2 > data.size()) {
    return false;
  }
  value = static_cast<std::uint16_t>(
      static_cast<std::uint8_t>(data[at]) |
      (static_cast<std::uint16_t>(static_cast<std::uint8_t>(data[at + 1]))
       << 8));
  return true;
}

bool ReadU32(std::string_view data, std::size_t at, std::uint32_t &value) {
  if (at + 4 > data.size()) {
    return false;
  }
  value = static_cast<std::uint32_t>(static_cast<std::uint8_t>(data[at])) |
          (static_cast<std::uint32_t>(static_cast<std::uint8_t>(data[at + 1]))
           << 8) |
          (static_cast<std::uint32_t>(static_cast<std::uint8_t>(data[at + 2]))
           << 16) |
          (static_cast<std::uint32_t>(static_cast<std::uint8_t>(data[at + 3]))
           << 24);
  return true;
}

bool ReadCString(std::string_view data, std::size_t &at, std::string &out) {
  const std::size_t end = data.find('\0', at);
  if (end == std::string_view::npos) {
    return false;
  }
  out = SanitizeUtf8(data.substr(at, end - at));
  at = end + 1;
  return true;
}

std::string ZeroPadded(std::uint16_t value) {
  std::string text = std::to_string(value);
  while (text.size() < 3) {
    text.insert(text.begin(), '0');
  }
  return text;
}

std::map<std::string, std::string>
ReadVpkTexts(const fs::path &vpk_dir, std::set<std::string> *image_files,
             std::set<std::string> *layout_files) {
  std::map<std::string, std::string> texts;
  std::string data;
  std::string error;
  if (!ReadFileBytes(vpk_dir / "pak01_dir.vpk", data, error)) {
    return texts;
  }
  if (data.size() < 12) {
    return texts;
  }
  std::uint32_t signature = 0;
  std::uint32_t version = 0;
  std::uint32_t tree_size = 0;
  if (!ReadU32(data, 0, signature) || !ReadU32(data, 4, version) ||
      !ReadU32(data, 8, tree_size)) {
    return texts;
  }
  if (signature != 0x55AA1234u) {
    return texts;
  }
  std::size_t pos = 12 + (version == 2 ? 16 : 0);
  const std::size_t tree_end = std::min(data.size(), pos + tree_size);

  struct Entry {
    std::uint16_t archive = 0;
    std::uint32_t offset = 0;
    std::uint32_t length = 0;
    std::string preload;
  };
  std::map<std::string, Entry> entries;

  while (pos < tree_end) {
    std::string ext;
    if (!ReadCString(data, pos, ext) || ext.empty()) {
      break;
    }
    while (pos < tree_end) {
      std::string path;
      if (!ReadCString(data, pos, path) || path.empty()) {
        break;
      }
      while (pos < tree_end) {
        std::string name;
        if (!ReadCString(data, pos, name) || name.empty()) {
          break;
        }
        std::uint32_t crc = 0;
        std::uint16_t preload_bytes = 0;
        std::uint16_t archive = 0;
        std::uint32_t offset = 0;
        std::uint32_t length = 0;
        std::uint16_t terminator = 0;
        if (!ReadU32(data, pos, crc) ||
            !ReadU16(data, pos + 4, preload_bytes) ||
            !ReadU16(data, pos + 6, archive) ||
            !ReadU32(data, pos + 8, offset) ||
            !ReadU32(data, pos + 12, length) ||
            !ReadU16(data, pos + 16, terminator)) {
          return texts;
        }
        (void)crc;
        (void)terminator;
        pos += 18;
        if (preload_bytes > 0) {
          if (pos + preload_bytes > data.size()) {
            return texts;
          }
          std::string preload = data.substr(pos, preload_bytes);
          pos += preload_bytes;
          const std::string full = path + "/" + name + "." + ext;
          if (image_files != nullptr && full.starts_with("panorama/images/")) {
            image_files->insert(full);
          }
          if (layout_files != nullptr && full.starts_with("panorama/layout/")) {
            layout_files->insert(full);
          }
          if (WantedVpkFile(full)) {
            entries[full] = Entry{archive, offset, length, std::move(preload)};
          }
        } else {
          const std::string full = path + "/" + name + "." + ext;
          if (image_files != nullptr && full.starts_with("panorama/images/")) {
            image_files->insert(full);
          }
          if (layout_files != nullptr && full.starts_with("panorama/layout/")) {
            layout_files->insert(full);
          }
          if (WantedVpkFile(full)) {
            entries[full] = Entry{archive, offset, length, {}};
          }
        }
      }
    }
  }

  for (auto &[full, entry] : entries) {
    std::string blob = std::move(entry.preload);
    if (entry.archive != 0x7FFFu) {
      const fs::path shard =
          vpk_dir / ("pak01_" + ZeroPadded(entry.archive) + ".vpk");
      std::string shard_bytes;
      if (!ReadFileBytes(shard, shard_bytes, error)) {
        continue;
      }
      if (entry.offset > shard_bytes.size()) {
        continue;
      }
      const std::size_t available = shard_bytes.size() - entry.offset;
      blob.append(shard_bytes, entry.offset,
                  std::min<std::size_t>(entry.length, available));
    }
    texts[full] = SanitizeUtf8(blob);
  }
  return texts;
}

std::map<std::string, std::string>
ReadCacheTexts(const fs::path &cache_dir, std::set<std::string> *image_files,
               std::set<std::string> *layout_files) {
  std::map<std::string, std::string> texts;
  std::error_code error;
  fs::recursive_directory_iterator it(
      cache_dir, fs::directory_options::skip_permission_denied, error);
  const fs::recursive_directory_iterator end;
  if (error) {
    return texts;
  }
  for (; it != end; it.increment(error)) {
    if (error) {
      error.clear();
      continue;
    }
    std::error_code file_error;
    if (!it->is_regular_file(file_error) || file_error) {
      continue;
    }
    const std::string full =
        it->path().lexically_relative(cache_dir).generic_string();
    if (image_files != nullptr && full.starts_with("panorama/images/")) {
      image_files->insert(full);
    }
    if (layout_files != nullptr && full.starts_with("panorama/layout/")) {
      layout_files->insert(full);
    }
    if (!WantedVpkFile(full)) {
      continue;
    }
    std::string text;
    std::string read_error;
    if (ReadTextFileUtf8(it->path(), text, read_error)) {
      texts[full] = std::move(text);
    }
  }
  return texts;
}

// ---------------------------------------------------------------------------
// VPK-derived IR
// ---------------------------------------------------------------------------

std::vector<VDataEntryIR> TableEntries(const KvBlock *block,
                                       std::string_view table, Skips &skips) {
  std::vector<VDataEntryIR> out;
  if (block == nullptr) {
    return out;
  }
  for (const auto &[name, entry] : block->items) {
    if (name.empty() || name.front() == '#') {
      skips.Bump("vdata_unnamed_entry");
      continue;
    }
    if (!entry.IsBlock()) {
      skips.Bump("vdata_entry_non_dict");
      continue;
    }
    std::int64_t nested = 0;
    for (const auto &[child_name, child] : entry.child->items) {
      (void)child_name;
      if (child.IsBlock()) {
        ++nested;
      }
    }
    if (nested > 0) {
      skips.Bump("vdata_nested_blocks_skipped", nested);
    }
    VDataEntryIR row;
    row.table = std::string(table);
    row.name = name;
    row.hash = Fnv1a32(name);
    row.fields = SortedScalarPairs(*entry.child);
    out.push_back(std::move(row));
  }
  return out;
}

std::vector<VDataEntryIR>
LoadVData(const std::map<std::string, std::string> &texts, Skips &skips) {
  std::vector<VDataEntryIR> entries;

  // Parsed blocks stay alive here; std::map nodes keep stable addresses, so the
  // hero pointers below survive vector growth of `owned`.
  std::vector<std::unique_ptr<KvBlock>> owned;

  const auto parse_root = [&](std::string_view full, std::string_view root_key,
                              std::string_view table) {
    const auto it = texts.find(std::string(full));
    if (it == texts.end()) {
      skips.Bump("vdata_file_missing");
      return;
    }
    owned.push_back(std::make_unique<KvBlock>(ParseKeyValues(it->second)));
    const KvBlock *root = owned.back()->FindBlock(root_key);
    std::vector<VDataEntryIR> rows = TableEntries(root, table, skips);
    entries.insert(entries.end(), std::make_move_iterator(rows.begin()),
                   std::make_move_iterator(rows.end()));
  };

  parse_root("scripts/npc/items.txt", "DOTAAbilities", "items");
  parse_root("scripts/npc/npc_abilities.txt", "DOTAAbilities", "abilities");

  std::map<std::string, const KvEntry *> heroes;
  const auto heroes_it = texts.find("scripts/npc/npc_heroes.txt");
  if (heroes_it != texts.end()) {
    owned.push_back(
        std::make_unique<KvBlock>(ParseKeyValues(heroes_it->second)));
    if (const KvBlock *root = owned.back()->FindBlock("DOTAHeroes")) {
      for (const auto &[name, entry] : root->items) {
        heroes[name] = &entry;
      }
    }
  } else {
    skips.Bump("vdata_file_missing");
  }
  for (const auto &[full, text] : texts) {
    if (!full.starts_with(kHeroPrefix) || !full.ends_with(".txt")) {
      continue;
    }
    owned.push_back(std::make_unique<KvBlock>(ParseKeyValues(text)));
    if (const KvBlock *root = owned.back()->FindBlock("DOTAHeroes")) {
      for (const auto &[name, entry] : root->items) {
        if (!name.empty() && name.front() != '#') {
          heroes.emplace(name, &entry); // npc_heroes.txt wins
        }
      }
    }
  }
  for (const auto &[name, entry] : heroes) {
    if (name.empty() || name.front() == '#') {
      skips.Bump("vdata_unnamed_entry");
      continue;
    }
    if (!entry->IsBlock()) {
      skips.Bump("vdata_entry_non_dict");
      continue;
    }
    std::int64_t nested = 0;
    for (const auto &[child_name, child] : entry->child->items) {
      (void)child_name;
      if (child.IsBlock()) {
        ++nested;
      }
    }
    if (nested > 0) {
      skips.Bump("vdata_nested_blocks_skipped", nested);
    }
    VDataEntryIR row;
    row.table = "heroes";
    row.name = name;
    row.hash = Fnv1a32(name);
    row.fields = SortedScalarPairs(*entry->child);
    entries.push_back(std::move(row));
  }

  parse_root("scripts/npc/npc_units.txt", "DOTAUnits", "units");

  std::map<std::string, std::string> ability_ids;
  const auto ability_it = texts.find("scripts/npc/npc_ability_ids.txt");
  if (ability_it == texts.end()) {
    skips.Bump("vdata_file_missing");
  } else {
    owned.push_back(
        std::make_unique<KvBlock>(ParseKeyValues(ability_it->second)));
    if (const KvBlock *root = owned.back()->FindBlock("DOTAAbilityIDs")) {
      std::vector<const KvBlock *> pending{root};
      while (!pending.empty()) {
        const KvBlock *block = pending.back();
        pending.pop_back();
        for (const auto &[key, entry] : block->items) {
          if (entry.IsBlock()) {
            pending.push_back(entry.child.get());
          } else {
            ability_ids[key] = entry.value;
          }
        }
      }
    }
  }
  for (const auto &[name, id] : ability_ids) {
    VDataEntryIR row;
    row.table = "ability_ids";
    row.name = name;
    row.hash = Fnv1a32(name);
    row.fields.emplace_back("id", id);
    entries.push_back(std::move(row));
  }
  return entries;
}

std::vector<EventIR>
LoadEventsVpk(const std::map<std::string, std::string> &texts, Skips &skips) {
  std::vector<EventIR> events;
  const auto it = texts.find(std::string(kGameEventsFile));
  if (it == texts.end()) {
    skips.Bump("events_file_missing");
    return events;
  }
  const KvBlock root = ParseKeyValues(it->second);
  const KvBlock *section = root.FindBlock("gameevents");
  if (section == nullptr || section->items.empty()) {
    skips.Bump("events_section_missing");
    return events;
  }
  for (const auto &[name, entry] : section->items) {
    if (!entry.IsBlock()) {
      skips.Bump("events_entry_non_dict");
      continue;
    }
    EventIR event;
    event.name = name;
    event.hash = Fnv1a32(name);
    event.keys = SortedScalarPairs(*entry.child);
    events.push_back(std::move(event));
  }
  return events;
}

std::uint8_t LocKind(const std::string &token) {
  std::string lowered;
  lowered.reserve(token.size());
  for (const char c : token) {
    lowered.push_back(
        static_cast<char>((c >= 'A' && c <= 'Z') ? (c - 'A' + 'a') : c));
  }
  const auto ends_with = [&lowered](std::string_view suffix) {
    return lowered.size() >= suffix.size() &&
           lowered.compare(lowered.size() - suffix.size(), suffix.size(),
                           suffix) == 0;
  };
  if (ends_with("_description") || ends_with("_hype") ||
      ends_with("_npedesc1")) {
    return 1;
  }
  return 0;
}

bool HasLocPrefix(const std::string &key) {
  for (const std::string_view prefix : kLocPrefixes) {
    if (key.starts_with(prefix)) {
      return true;
    }
  }
  return false;
}

void CollectLoc(const KvBlock &block,
                std::map<std::string, std::uint8_t> &tokens) {
  for (const auto &[key, entry] : block.items) {
    if (entry.IsBlock()) {
      CollectLoc(*entry.child, tokens);
    } else if (HasLocPrefix(key)) {
      tokens[key] = LocKind(key);
    }
  }
}

std::vector<LocTokenIR>
LoadLocVpk(const std::map<std::string, std::string> &texts, Skips &skips) {
  std::map<std::string, std::uint8_t> tokens;
  for (const std::string_view full : kLocLocalizationFiles) {
    const auto it = texts.find(std::string(full));
    if (it == texts.end()) {
      skips.Bump("loc_file_missing");
      continue;
    }
    const KvBlock root = ParseKeyValues(it->second);
    CollectLoc(root, tokens);
  }
  std::vector<LocTokenIR> loc;
  loc.reserve(tokens.size());
  for (const auto &[token, kind] : tokens) {
    LocTokenIR row;
    row.token = token;
    row.hash = Fnv1a32(token);
    row.kind = kind;
    loc.push_back(std::move(row));
  }
  return loc;
}

std::vector<EventIR> LoadEventsHeader(const fs::path &repo_root, Skips &skips,
                                      std::string &source) {
  const fs::path host =
      repo_root / "host" / "include" / "generated" / "game_events.gen.hpp";
  const fs::path sdk = repo_root / "sdk" / "include" / "dota" / "generated" /
                       "game_events.gen.hpp";
  const bool use_host = PathIsFile(host);
  const fs::path path = use_host ? host : sdk;
  std::string text;
  std::string error;
  if (!ReadTextFileUtf8(path, text, error)) {
    skips.Bump("events_source_missing");
    source = "none";
    return {};
  }

  std::map<std::uint32_t, std::vector<std::pair<std::string, std::string>>>
      keys;
  std::vector<EventIR> events;
  std::size_t index = 0;
  while (index < text.size()) {
    const std::size_t brace = text.find('{', index);
    if (brace == std::string_view::npos) {
      break;
    }
    std::size_t cursor = brace + 1;
    std::uint32_t id = 0;
    bool ok = SkipSpace(text, cursor) && ParseHexValue(text, cursor, id, 8);
    if (ok) {
      ok = cursor < text.size() && (text[cursor] == 'u' || text[cursor] == 'U');
    }
    if (!ok) {
      index = brace + 1;
      continue;
    }
    ++cursor;
    if (!SkipSpace(text, cursor) || cursor >= text.size() ||
        text[cursor] != ',') {
      index = brace + 1;
      continue;
    }
    ++cursor;
    if (!SkipSpace(text, cursor)) {
      index = brace + 1;
      continue;
    }
    if (text[cursor] == '0' && cursor + 1 < text.size() &&
        (text[cursor + 1] == 'x' || text[cursor + 1] == 'X')) {
      // {key_id, key_hash, "name", "type"}
      std::uint32_t key_hash = 0;
      std::string name_raw;
      std::string type_raw;
      bool key_ok = ParseHexValue(text, cursor, key_hash, 8);
      if (key_ok) {
        key_ok = cursor < text.size() &&
                 (text[cursor] == 'u' || text[cursor] == 'U');
      }
      if (key_ok) {
        ++cursor;
        key_ok = SkipSpace(text, cursor) && cursor < text.size() &&
                 text[cursor] == ',';
      }
      if (key_ok) {
        ++cursor;
        key_ok =
            SkipSpace(text, cursor) && ParseQuotedRaw(text, cursor, name_raw);
      }
      if (key_ok) {
        key_ok = SkipSpace(text, cursor) && cursor < text.size() &&
                 text[cursor] == ',';
      }
      if (key_ok) {
        ++cursor;
        key_ok =
            SkipSpace(text, cursor) && ParseQuotedRaw(text, cursor, type_raw);
      }
      if (key_ok) {
        keys[id].emplace_back(JsonUnescape(name_raw), JsonUnescape(type_raw));
      }
    } else {
      // {id, "name", key_begin, key_count}
      std::string name_raw;
      std::uint64_t key_begin = 0;
      std::uint64_t key_count = 0;
      bool event_ok = ParseQuotedRaw(text, cursor, name_raw);
      if (event_ok) {
        event_ok = SkipSpace(text, cursor) && cursor < text.size() &&
                   text[cursor] == ',';
      }
      if (event_ok) {
        ++cursor;
        event_ok = SkipSpace(text, cursor) &&
                   ParseDecimalValue(text, cursor, key_begin) &&
                   cursor < text.size() &&
                   (text[cursor] == 'u' || text[cursor] == 'U');
      }
      if (event_ok) {
        ++cursor;
        event_ok = SkipSpace(text, cursor) && cursor < text.size() &&
                   text[cursor] == ',';
      }
      if (event_ok) {
        ++cursor;
        event_ok = SkipSpace(text, cursor) &&
                   ParseDecimalValue(text, cursor, key_count);
      }
      if (event_ok) {
        EventIR event;
        event.name = JsonUnescape(name_raw);
        event.hash = id;
        events.push_back(std::move(event));
      }
    }
    index = brace + 1;
  }
  // Key rows may appear after the event rows in the generated header (the
  // prototype scans twice), so attach them here instead of at parse time.
  for (EventIR &event : events) {
    const auto it = keys.find(event.hash);
    if (it != keys.end()) {
      event.keys = it->second;
      std::stable_sort(event.keys.begin(), event.keys.end());
    }
  }
  if (!events.empty()) {
    source = use_host ? "host_header" : "sdk_header";
    return events;
  }
  skips.Bump("events_header_rows_missing");
  source = "none";
  return {};
}

std::vector<LocTokenIR> LoadLocHeader(const fs::path &repo_root, Skips &skips,
                                      std::string &source) {
  const fs::path path = repo_root / "sdk" / "include" / "dota" / "generated" /
                        "loc_tokens.gen.hpp";
  std::string text;
  std::string error;
  if (!ReadTextFileUtf8(path, text, error)) {
    skips.Bump("loc_source_missing");
    source = "none";
    return {};
  }
  std::vector<LocTokenIR> rows;
  std::size_t index = 0;
  while (index < text.size()) {
    const std::size_t brace = text.find('{', index);
    if (brace == std::string_view::npos) {
      break;
    }
    std::size_t cursor = brace + 1;
    std::uint32_t hash = 0;
    std::uint32_t internal_hash = 0;
    std::uint64_t kind = 0;
    bool ok = SkipSpace(text, cursor) && ParseHexValue(text, cursor, hash, 8);
    if (ok) {
      ok = cursor < text.size() && (text[cursor] == 'u' || text[cursor] == 'U');
    }
    if (ok) {
      ++cursor;
      ok = SkipSpace(text, cursor) && cursor < text.size() &&
           text[cursor] == ',';
    }
    if (ok) {
      ++cursor;
      ok = SkipSpace(text, cursor) &&
           ParseHexValue(text, cursor, internal_hash, 8);
    }
    if (ok) {
      ok = cursor < text.size() && (text[cursor] == 'u' || text[cursor] == 'U');
    }
    if (ok) {
      ++cursor;
      ok = SkipSpace(text, cursor) && cursor < text.size() &&
           text[cursor] == ',';
    }
    if (ok) {
      ++cursor;
      ok = SkipSpace(text, cursor) && ParseDecimalValue(text, cursor, kind) &&
           cursor < text.size() && (text[cursor] == 'u' || text[cursor] == 'U');
    }
    if (ok) {
      LocTokenIR row;
      row.token.clear();
      row.hash = hash;
      row.kind = static_cast<std::uint8_t>(kind);
      row.internal_hash = internal_hash;
      rows.push_back(std::move(row));
    }
    index = brace + 1;
  }
  if (rows.empty()) {
    skips.Bump("loc_header_rows_missing");
    source = "none";
    return {};
  }
  source = "loc_header";
  return rows;
}

// ---------------------------------------------------------------------------
// Engine interfaces
// ---------------------------------------------------------------------------

std::map<std::string, std::vector<std::string>>
InterfacesFromD2d(const fs::path &repo_root, bool allow_env) {
  std::vector<fs::path> candidates;
  if (allow_env) {
    const char *raw = std::getenv("FENTANYL_DOTA2DUMPED_DIR");
    if (raw != nullptr && *raw != '\0') {
      const fs::path env_dir{std::string(raw)};
      if (PathIsFile(env_dir / "interfaces.hpp")) {
        candidates.push_back(env_dir);
      } else if (PathIsFile(env_dir / "hpp" / "interfaces.hpp")) {
        candidates.push_back(env_dir / "hpp");
      }
    }
  }
  candidates.push_back(repo_root / "dota2dumped-main" / "hpp");

  fs::path path;
  for (const fs::path &candidate : candidates) {
    if (PathIsFile(candidate / "interfaces.hpp")) {
      path = candidate / "interfaces.hpp";
      break;
    }
  }
  std::map<std::string, std::vector<std::string>> grouped;
  if (path.empty()) {
    return grouped;
  }
  std::string text;
  std::string error;
  if (!ReadTextFileUtf8(path, text, error)) {
    return grouped;
  }

  std::string_view body(text);
  const std::size_t ns_at = body.find("namespace interfaces");
  if (ns_at != std::string_view::npos) {
    const std::size_t brace = body.find('{', ns_at);
    if (brace != std::string_view::npos) {
      const std::size_t last = body.rfind('}');
      if (last != std::string_view::npos && last > brace) {
        body = body.substr(brace + 1, last - brace - 1);
      }
    }
  }

  std::size_t index = 0;
  while (index < body.size()) {
    const std::size_t ns = body.find("namespace ", index);
    if (ns == std::string_view::npos) {
      break;
    }
    std::size_t cursor = ns + 10;
    std::string name;
    while (cursor < body.size() &&
           ((body[cursor] >= 'a' && body[cursor] <= 'z') ||
            (body[cursor] >= 'A' && body[cursor] <= 'Z') ||
            (body[cursor] >= '0' && body[cursor] <= '9') ||
            body[cursor] == '_')) {
      name.push_back(body[cursor]);
      ++cursor;
    }
    std::size_t open = cursor;
    while (open < body.size() && (body[open] == ' ' || body[open] == '\t' ||
                                  body[open] == '\r' || body[open] == '\n')) {
      ++open;
    }
    if (name.empty() || open >= body.size() || body[open] != '{') {
      index = ns + 10;
      continue;
    }
    const std::size_t close = body.find('}', open + 1);
    if (close == std::string_view::npos) {
      break;
    }
    const std::string_view scope = body.substr(open + 1, close - open - 1);
    std::size_t scan = 0;
    while (scan < scope.size()) {
      const std::size_t decl = scope.find("constexpr", scan);
      if (decl == std::string_view::npos) {
        break;
      }
      std::size_t p = decl + 9;
      const auto skip_space = [&scope](std::size_t &at) {
        while (at < scope.size() && (scope[at] == ' ' || scope[at] == '\t' ||
                                     scope[at] == '\r' || scope[at] == '\n')) {
          ++at;
        }
      };
      skip_space(p);
      constexpr std::string_view kPtrdiff = "std::ptrdiff_t";
      if (scope.substr(p, kPtrdiff.size()) == kPtrdiff) {
        p += kPtrdiff.size();
        skip_space(p);
        std::string ident;
        while (p < scope.size() &&
               ((scope[p] >= 'a' && scope[p] <= 'z') ||
                (scope[p] >= 'A' && scope[p] <= 'Z') ||
                (scope[p] >= '0' && scope[p] <= '9') || scope[p] == '_')) {
          ident.push_back(scope[p]);
          ++p;
        }
        skip_space(p);
        if (!ident.empty() && p < scope.size() && scope[p] == '=') {
          grouped[ModuleStem(name)].push_back(ident);
        }
      }
      scan = decl + 9;
    }
    index = close + 1;
  }
  return grouped;
}

std::map<std::string, std::vector<std::string>>
InterfacesFromGenerated(const fs::path &repo_root) {
  std::map<std::string, std::vector<std::string>> grouped;
  const fs::path path = repo_root / "sdk" / "include" / "dota" / "generated" /
                        "engine_interfaces.gen.hpp";
  std::string text;
  std::string error;
  if (!ReadTextFileUtf8(path, text, error)) {
    return grouped;
  }
  std::string current;
  std::size_t index = 0;
  while (index <= text.size()) {
    const std::size_t end = text.find('\n', index);
    const std::size_t line_end = end == std::string::npos ? text.size() : end;
    std::string_view line(text);
    line = line.substr(index, line_end - index);
    while (!line.empty() && (line.front() == ' ' || line.front() == '\t' ||
                             line.front() == '\r')) {
      line.remove_prefix(1);
    }
    constexpr std::string_view kNamespace = "namespace ";
    if (line.starts_with(kNamespace)) {
      std::size_t cursor = kNamespace.size();
      std::string name;
      while (cursor < line.size() &&
             ((line[cursor] >= 'a' && line[cursor] <= 'z') ||
              (line[cursor] >= 'A' && line[cursor] <= 'Z') ||
              (line[cursor] >= '0' && line[cursor] <= '9') ||
              line[cursor] == '_')) {
        name.push_back(line[cursor]);
        ++cursor;
      }
      if (!name.empty() && line.find('{') != std::string_view::npos) {
        current = name;
      }
    } else if (line.starts_with("}")) {
      const std::size_t close_at = line.find("namespace ");
      if (close_at != std::string_view::npos) {
        std::string name(line.substr(close_at + 10));
        if (name == current) {
          current.clear();
        }
      }
    } else if (!current.empty() && current.ends_with("_dll")) {
      constexpr std::string_view kUsing = "using ";
      if (line.starts_with(kUsing)) {
        std::size_t cursor = kUsing.size();
        std::string name;
        while (cursor < line.size() &&
               ((line[cursor] >= 'a' && line[cursor] <= 'z') ||
                (line[cursor] >= 'A' && line[cursor] <= 'Z') ||
                (line[cursor] >= '0' && line[cursor] <= '9') ||
                line[cursor] == '_')) {
          name.push_back(line[cursor]);
          ++cursor;
        }
        std::size_t eq = cursor;
        while (eq < line.size() && (line[eq] == ' ' || line[eq] == '\t')) {
          ++eq;
        }
        constexpr std::string_view kDescriptor = "= InterfaceDescriptor<";
        if (!name.empty() &&
            line.substr(eq, kDescriptor.size()) == kDescriptor) {
          std::string stem = current.substr(0, current.size() - 4);
          grouped[ModuleStem(stem)].push_back(name);
        }
      }
    }
    if (end == std::string::npos) {
      break;
    }
    index = end + 1;
  }
  return grouped;
}

std::map<std::string, std::vector<std::string>>
LoadInterfaces(const fs::path &repo_root, bool allow_env, std::string &source) {
  std::map<std::string, std::vector<std::string>> grouped =
      InterfacesFromD2d(repo_root, allow_env);
  source = "d2d_header";
  if (grouped.empty()) {
    grouped = InterfacesFromGenerated(repo_root);
    source = "generated_header";
  }
  if (grouped.empty()) {
    source = "none";
    return grouped;
  }
  for (auto &[stem, names] : grouped) {
    (void)stem;
    std::sort(names.begin(), names.end());
    names.erase(std::unique(names.begin(), names.end()), names.end());
  }
  return grouped;
}

// ---------------------------------------------------------------------------
// Discovery helpers
// ---------------------------------------------------------------------------

bool IsDumpDir(const fs::path &path) {
  // Either the legacy dezlock mirror or the project's own live dump marks a
  // schema directory; the loader prefers a live fenv-ir.json and keeps
  // _all-modules.json as the fallback.
  return PathIsDirectory(path / "internal-sdk") ||
         PathIsFile(path / std::string(kFenvIrJson));
}

fs::path EnvDirectory(const char *name) {
  const char *raw = std::getenv(name);
  if (raw == nullptr || *raw == '\0') {
    return {};
  }
  const fs::path path{std::string(raw)};
  std::error_code error;
  if (!fs::exists(path, error) || error) {
    return {};
  }
  return path;
}

fs::path ResolveDumpDir(const fs::path &repo_root, const fs::path &explicit_dir,
                        bool allow_env) {
  if (!explicit_dir.empty()) {
    return PathIsDirectory(explicit_dir) ? explicit_dir : fs::path{};
  }
  std::vector<fs::path> candidates;
  if (allow_env) {
    const fs::path env_dir = EnvDirectory("FENTANYL_DUMP_DIR");
    if (!env_dir.empty() && IsDumpDir(env_dir)) {
      candidates.push_back(env_dir);
    }
  }
  const fs::path schema_root = repo_root / "source2-dump" / "schema-dump";
  if (PathIsDirectory(schema_root)) {
    std::error_code error;
    fs::directory_iterator it(schema_root, error);
    const fs::directory_iterator end;
    if (!error) {
      for (; it != end; it.increment(error)) {
        if (error) {
          break;
        }
        if (IsDumpDir(it->path())) {
          candidates.push_back(it->path());
        }
      }
    }
  }
  if (candidates.empty()) {
    return {};
  }
  fs::path best = candidates.front();
  std::error_code best_error;
  fs::file_time_type best_time = fs::last_write_time(best, best_error);
  for (std::size_t i = 1; i < candidates.size(); ++i) {
    std::error_code error;
    const fs::file_time_type time = fs::last_write_time(candidates[i], error);
    if (!error && (best_error || time > best_time)) {
      best = candidates[i];
      best_time = time;
      best_error.clear();
    }
  }
  return best;
}

fs::path ResolveVpkDir(const fs::path &explicit_dir, bool allow_env) {
  if (!explicit_dir.empty()) {
    return PathIsFile(explicit_dir / "pak01_dir.vpk") ? explicit_dir
                                                      : fs::path{};
  }
  std::vector<fs::path> candidates;
  if (allow_env) {
    const fs::path env_dir = EnvDirectory("FENTANYL_VPK_DIR");
    if (!env_dir.empty()) {
      candidates.push_back(env_dir);
    }
  }
  for (const fs::path &candidate : candidates) {
    if (PathIsFile(candidate / "pak01_dir.vpk")) {
      return candidate;
    }
  }
  return {};
}

bool HasItemsTxt(const fs::path &cache_dir) {
  std::error_code error;
  fs::recursive_directory_iterator it(
      cache_dir, fs::directory_options::skip_permission_denied, error);
  const fs::recursive_directory_iterator end;
  if (error) {
    return false;
  }
  for (; it != end; it.increment(error)) {
    if (error) {
      error.clear();
      continue;
    }
    std::error_code file_error;
    if (!it->is_regular_file(file_error) || file_error) {
      continue;
    }
    const fs::path relative = it->path().lexically_relative(cache_dir);
    if (relative.generic_string() == "scripts/npc/items.txt") {
      return true;
    }
  }
  return false;
}

fs::path ResolveVpkCache(const fs::path &repo_root,
                         const fs::path &explicit_dir, bool allow_env) {
  std::vector<fs::path> candidates;
  if (!explicit_dir.empty()) {
    candidates.push_back(explicit_dir);
  } else {
    if (allow_env) {
      const fs::path env_dir = EnvDirectory("FENTANYL_VPK_CACHE");
      if (!env_dir.empty()) {
        candidates.push_back(env_dir);
      }
    }
    candidates.push_back(repo_root / "source2-dump" / "vpk");
  }
  for (const fs::path &candidate : candidates) {
    if (PathIsDirectory(candidate) && HasItemsTxt(candidate)) {
      return candidate;
    }
  }
  return {};
}

std::map<std::string, bool> EngineModules(const fs::path &repo_root) {
  std::map<std::string, bool> modules;
  const fs::path root = repo_root / "third_party" / "internal-sdk";
  if (!PathIsDirectory(root)) {
    return modules;
  }
  std::error_code error;
  fs::directory_iterator it(root, error);
  const fs::directory_iterator end;
  if (error) {
    return modules;
  }
  for (; it != end; it.increment(error)) {
    if (error) {
      break;
    }
    std::error_code dir_error;
    if (!it->is_directory(dir_error) || dir_error) {
      continue;
    }
    std::string name = it->path().filename().string();
    for (char &c : name) {
      if (c >= 'A' && c <= 'Z') {
        c = static_cast<char>(c - 'A' + 'a');
      }
    }
    modules[name] = true;
  }
  return modules;
}

// ---------------------------------------------------------------------------
// Mirror scope: the reference Python generator (tools/gen_domain_sdk.py
// write_schema_fields_header) reads only the decompiled mirror headers:
//
//   <mirror>/*/structs/*.hpp plus <mirror>/client/*.hpp and
//   <mirror>/server/*.hpp
//
// where <mirror> is <dump>/internal-sdk when present, else <dump> itself.
// A raw _all-modules.json covers every dumped module, including subdirs the
// mirror never decompiles (e.g. client/entities/) and root headers of
// non-client/server modules. Comparing those rows against the committed
// registries reports them as extra. The scope filter keeps the C++ pipeline
// like-for-like with the committed headers: only (module, class) pairs
// declared via SCHEMA_CLASS in the mirror survive. When no mirror headers
// are found the scope is inactive and the full dump passes through.
// ---------------------------------------------------------------------------

struct MirrorScope {
  std::set<std::string> classes; // lower(module) + sep + class
  std::set<std::string> class_names; // any-module fallback for netprops
  bool active = false;
};

constexpr char kScopeSep = static_cast<char>(31);

std::string ScopeKey(const std::string &module, const std::string &cls) {
  std::string key;
  key.reserve(module.size() + cls.size() + 1);
  for (char c : module) {
    key.push_back(c >= 'A' && c <= 'Z' ? static_cast<char>(c - 'A' + 'a') : c);
  }
  key.push_back(kScopeSep);
  key += cls;
  return key;
}

void ParseScopeBuffer(std::string_view text, MirrorScope &scope) {
  constexpr std::string_view kMarker = "SCHEMA_CLASS";
  const char quote = static_cast<char>(34);
  std::size_t pos = 0;
  while (true) {
    const std::size_t found = text.find(kMarker, pos);
    if (found == std::string_view::npos) {
      return;
    }
    const std::size_t open = text.find('(', found + kMarker.size());
    if (open == std::string_view::npos) {
      return;
    }
    const std::size_t close = text.find(')', open + 1);
    if (close == std::string_view::npos) {
      return;
    }
    // A prose mention of the marker (e.g. inside a comment) owns no string
    // pair inside its own parens: skip the whole pair instead of pairing
    // its quotes with a later declaration.
    const std::size_t q1 = text.find(quote, open + 1);
    std::size_t q2 = std::string_view::npos;
    std::size_t q3 = std::string_view::npos;
    std::size_t q4 = std::string_view::npos;
    if (q1 != std::string_view::npos && q1 < close) {
      q2 = text.find(quote, q1 + 1);
    }
    if (q2 != std::string_view::npos && q2 < close) {
      q3 = text.find(quote, q2 + 1);
    }
    if (q3 != std::string_view::npos && q3 < close) {
      q4 = text.find(quote, q3 + 1);
    }
    if (q4 == std::string_view::npos || q4 >= close) {
      pos = close + 1;
      continue;
    }
    std::string module(text.substr(q1 + 1, q2 - q1 - 1));
    std::string cls(text.substr(q3 + 1, q4 - q3 - 1));
    if (!module.empty() && !cls.empty()) {
      scope.classes.insert(ScopeKey(module, cls));
      scope.class_names.insert(std::move(cls));
    }
    pos = close + 1;
  }
}
void ScanScopeDir(const fs::path &dir, MirrorScope &scope, bool &saw_files) {
  std::error_code error;
  fs::directory_iterator it(dir, error);
  const fs::directory_iterator end;
  if (error) {
    return;
  }
  for (; it != end; it.increment(error)) {
    if (error) {
      break;
    }
    std::error_code file_error;
    if (!it->is_regular_file(file_error) || file_error) {
      continue;
    }
    if (it->path().extension().string() != ".hpp") {
      continue;
    }
    saw_files = true;
    std::string text;
    std::string read_error;
    if (!ReadTextFileUtf8(it->path(), text, read_error)) {
      continue;
    }
    ParseScopeBuffer(std::string_view(text), scope);
  }
}

MirrorScope LoadMirrorScope(const fs::path &dump_dir) {
  MirrorScope scope;
  if (dump_dir.empty()) {
    return scope;
  }
  fs::path mirror = dump_dir / "internal-sdk";
  if (!PathIsDirectory(mirror)) {
    mirror = dump_dir;
  }
  if (!PathIsDirectory(mirror)) {
    return scope;
  }
  bool saw_files = false;
  {
    std::error_code error;
    fs::directory_iterator it(mirror, error);
    const fs::directory_iterator end;
    if (!error) {
      for (; it != end; it.increment(error)) {
        if (error) {
          break;
        }
        std::error_code dir_error;
        if (!it->is_directory(dir_error) || dir_error) {
          continue;
        }
        const fs::path structs = it->path() / "structs";
        if (!PathIsDirectory(structs)) {
          continue;
        }
        ScanScopeDir(structs, scope, saw_files);
      }
    }
  }
  for (const char *sub : {"client", "server"}) {
    const fs::path dir = mirror / sub;
    if (!PathIsDirectory(dir)) {
      continue;
    }
    ScanScopeDir(dir, scope, saw_files);
  }
  scope.active = saw_files && !scope.classes.empty();
  return scope;
}

void ApplyMirrorScope(SchemaBundle &bundle, const MirrorScope &scope,
                      Skips &skips) {
  if (!scope.active) {
    return;
  }
  std::vector<ClassIR> kept_classes;
  kept_classes.reserve(bundle.classes.size());
  for (const ClassIR &cls : bundle.classes) {
    if (scope.classes.find(ScopeKey(cls.module, cls.name)) ==
        scope.classes.end()) {
      skips.Bump("class_out_of_scope");
      continue;
    }
    kept_classes.push_back(cls);
  }
  bundle.classes = std::move(kept_classes);
  std::vector<FieldIR> kept_fields;
  kept_fields.reserve(bundle.fields.size());
  for (const FieldIR &field : bundle.fields) {
    if (scope.classes.find(ScopeKey(field.module, field.class_name)) ==
        scope.classes.end()) {
      skips.Bump("field_out_of_scope");
      continue;
    }
    kept_fields.push_back(field);
  }
  bundle.fields = std::move(kept_fields);
  std::vector<NetPropIR> kept_netprops;
  kept_netprops.reserve(bundle.netprops.size());
  for (const NetPropIR &row : bundle.netprops) {
    if (scope.class_names.find(row.class_name) == scope.class_names.end()) {
      skips.Bump("netprop_out_of_scope");
      continue;
    }
    kept_netprops.push_back(row);
  }
  bundle.netprops = std::move(kept_netprops);
  for (ModuleIR &module : bundle.modules) {
    if (module.classes.empty()) {
      continue;
    }
    std::vector<ClassIR> kept;
    kept.reserve(module.classes.size());
    std::int64_t field_count = 0;
    for (const ClassIR &cls : module.classes) {
      const std::string &mod = cls.module.empty() ? module.name : cls.module;
      if (scope.classes.find(ScopeKey(mod, cls.name)) ==
          scope.classes.end()) {
        continue;
      }
      field_count += static_cast<std::int64_t>(cls.fields.size());
      kept.push_back(cls);
    }
    module.classes = std::move(kept);
    module.class_count = static_cast<std::int32_t>(module.classes.size());
    module.field_count = static_cast<std::int32_t>(field_count);
  }
}

} // namespace

VpkSnapshot LoadVpkSnapshot(const LoadOptions &options) {
  VpkSnapshot snapshot;
  const fs::path vpk_dir = ResolveVpkDir(options.vpk_dir, options.allow_env);
  if (!vpk_dir.empty()) {
    snapshot.texts =
        ReadVpkTexts(vpk_dir, &snapshot.image_files, &snapshot.layout_files);
    snapshot.source = snapshot.texts.empty() && snapshot.layout_files.empty()
                          ? "none"
                          : "vpk";
    return snapshot;
  }
  const fs::path vpk_cache =
      ResolveVpkCache(options.repo_root, options.vpk_cache, options.allow_env);
  if (!vpk_cache.empty()) {
    snapshot.texts = ReadCacheTexts(vpk_cache, &snapshot.image_files,
                                    &snapshot.layout_files);
    snapshot.source = snapshot.texts.empty() && snapshot.layout_files.empty()
                          ? "none"
                          : "cache";
  }
  return snapshot;
}

DumpIR LoadIr(const LoadOptions &options, DiagSink &diag) {
  const fs::path repo_root = options.repo_root;
  Skips skips;

  std::optional<SchemaBundle> bundle;
  const fs::path dump_dir =
      ResolveDumpDir(repo_root, options.dump_dir, options.allow_env);
  if (!dump_dir.empty()) {
    const fs::path all_modules = dump_dir / std::string(kAllModulesJson);
    const fs::path fenv_ir = dump_dir / std::string(kFenvIrJson);
    std::string text;
    std::string error;
    Json document;
    bool parsed = false;
    bool saw_dump_file = false;
    // The project's own live dump (fenv-schema worker) is the primary schema
    // source; dezlock's _all-modules.json stays as the fallback. A static
    // (offline PE probe) fenv-ir.json is never a schema source and keeps the
    // previous fallback behavior below.
    bool have_fenv = false;
    bool fenv_usable = false;
    bool fenv_live = false;
    fenv::DumpIR fenv_dump;
    std::string fenv_error;
    if (PathIsFile(fenv_ir)) {
      have_fenv = true;
      std::string fenv_text;
      Json fenv_document;
      fenv_usable =
          ReadTextFileUtf8(fenv_ir, fenv_text, error) &&
          ParseJson(fenv_text, fenv_document) && fenv_document.is_object() &&
          ParseFenvDump(fenv_document, fenv_dump, fenv_error);
      fenv_live = fenv_usable && fenv_dump.meta.mode == "live";
    }
    if (fenv_live) {
      saw_dump_file = true;
      parsed = true;
      bundle = AdaptFenvDump(fenv_dump, skips);
    } else if (PathIsFile(all_modules)) {
      saw_dump_file = true;
      if (ReadTextFileUtf8(all_modules, text, error) &&
          ParseJson(text, document) && document.is_object()) {
        parsed = true;
        bundle = LoadDumpJson(document, skips);
      } else {
        skips.Bump("dump_json_unreadable");
        diag.Warn("cannot read " + PathForLog(all_modules) + "; falling back");
      }
    } else if (have_fenv) {
      saw_dump_file = true;
      if (!fenv_usable) {
        skips.Bump("dump_json_unreadable");
        if (!fenv_error.empty()) {
          diag.Warn("rejecting " + PathForLog(fenv_ir) + ": " + fenv_error);
        } else {
          diag.Warn("cannot read " + PathForLog(fenv_ir) + "; falling back");
        }
      } else {
        parsed = true;
        // The offline PE probe only fills modules/exports/interfaces; its
        // schema collections are contractually empty and are never a live
        // schema source. Keep the declared mode visible, count anything
        // that would have been imported, and take the schema rows from the
        // committed manifest header instead.
        const std::int64_t ignored =
            static_cast<std::int64_t>(fenv_dump.classes.size()) +
            static_cast<std::int64_t>(fenv_dump.fields.size()) +
            static_cast<std::int64_t>(fenv_dump.statics.size()) +
            static_cast<std::int64_t>(fenv_dump.enums.size());
        skips.Bump("fenv_ir_static_schema_ignored");
        skips.Bump("fenv_static_schema_rows_ignored", ignored);
        skips.Bump("fenv_static_netprops_ignored",
                   static_cast<std::int64_t>(fenv_dump.netprops.size()));
        diag.Warn(PathForLog(fenv_ir) + " carries meta.mode=" +
                  (fenv_dump.meta.mode.empty() ? std::string("<empty>")
                                              : fenv_dump.meta.mode) +
                  "; its schema rows are not a live source - using the "
                  "committed manifest header");
        SchemaBundle fallback = LoadManifestHeader(repo_root, skips, diag);
        // The probe still owns its module list: keep the schema counts from
        // the header and add the probe-only modules (with unknown
        // per-module detail) so their interfaces can be attached.
        std::set<std::string> known_modules;
        for (const ModuleIR &module : fallback.modules) {
          known_modules.insert(module.name);
        }
        for (const fenv::ModuleIR &raw_module : fenv_dump.modules) {
          if (!known_modules.insert(raw_module.name).second) {
            continue;
          }
          ModuleIR module;
          module.name = raw_module.name;
          module.build = ModuleBuild::External;
          module.class_count = -1; // no schema rows in a static probe
          module.enum_count = -1;
          module.field_count = -1;
          module.vtable_count = -1;
          fallback.modules.push_back(std::move(module));
        }
        for (const fenv::InterfaceIR &entry : fenv_dump.interfaces) {
          fallback.interfaces_by_module[entry.module].push_back(entry.name);
        }
        bundle = std::move(fallback);
      }
    }
    if (!parsed && !saw_dump_file) {
      skips.Bump("dump_json_missing");
    }
  }
  if (!bundle.has_value()) {
    bundle = LoadManifestHeader(repo_root, skips, diag);
  }
  // Like-for-like with the reference generator: a dezlock _all-modules.json
  // covers every dumped module, but the committed registries derive from the
  // decompiled mirror only. Filter out-of-scope classes/fields so parity
  // compares the same row universe the Python pipeline emits.
  if (bundle->source == "dump_json" && !dump_dir.empty()) {
    const MirrorScope scope = LoadMirrorScope(dump_dir);
    if (scope.active) {
      ApplyMirrorScope(*bundle, scope, skips);
    } else {
      skips.Bump("mirror_scope_missing");
    }
  }

  std::map<std::string, std::vector<std::string>> interfaces;
  std::string interfaces_source = "none";
  if (!bundle->interfaces_by_module.empty()) {
    interfaces = bundle->interfaces_by_module;
    interfaces_source = bundle->source;
    for (auto &[label, names] : interfaces) {
      (void)label;
      std::sort(names.begin(), names.end());
      names.erase(std::unique(names.begin(), names.end()), names.end());
    }
  } else {
    interfaces =
        LoadInterfaces(repo_root, options.allow_env, interfaces_source);
    if (interfaces.empty()) {
      skips.Bump("interfaces_source_missing");
      interfaces_source = "none";
    }
  }

  const std::map<std::string, bool> engine_modules = EngineModules(repo_root);
  std::vector<ModuleIR> modules;
  modules.reserve(bundle->modules.size());
  for (const ModuleIR &module : bundle->modules) {
    ModuleIR copy = module;
    copy.build = ClassifyBuild(module.name, engine_modules);
    modules.push_back(std::move(copy));
  }

  const fs::path vpk_dir = ResolveVpkDir(options.vpk_dir, options.allow_env);
  const fs::path vpk_cache =
      vpk_dir.empty()
          ? ResolveVpkCache(repo_root, options.vpk_cache, options.allow_env)
          : fs::path{};
  std::map<std::string, std::string> texts;
  std::string vpk_source = "none";
  if (!vpk_dir.empty()) {
    texts = ReadVpkTexts(vpk_dir, nullptr, nullptr);
    vpk_source = texts.empty() ? "none" : "vpk";
  } else if (!vpk_cache.empty()) {
    texts = ReadCacheTexts(vpk_cache, nullptr, nullptr);
    vpk_source = texts.empty() ? "none" : "cache";
  }

  std::vector<VDataEntryIR> vdata;
  std::vector<EventIR> events;
  std::vector<LocTokenIR> loc;
  std::string events_source = "none";
  std::string loc_source = "none";
  if (!texts.empty()) {
    vdata = LoadVData(texts, skips);
    events = LoadEventsVpk(texts, skips);
    events_source = events.empty() ? "none" : "vpk";
    loc = LoadLocVpk(texts, skips);
    loc_source = loc.empty() ? "none" : "vpk";
    if (events.empty()) {
      events = LoadEventsHeader(repo_root, skips, events_source);
    }
    if (loc.empty()) {
      loc = LoadLocHeader(repo_root, skips, loc_source);
    }
  } else {
    skips.Bump("vdata_source_missing");
    diag.Warn("no VPK or VPK snapshot found; gameplay tables are empty");
    events = LoadEventsHeader(repo_root, skips, events_source);
    loc = LoadLocHeader(repo_root, skips, loc_source);
  }

  // Attach interfaces and globals to their modules (declared counts stay).
  std::map<std::string, std::string> by_stem;
  std::map<std::string, std::size_t> index_exact;
  std::vector<ModuleIR> sorted_modules = modules;
  std::stable_sort(sorted_modules.begin(), sorted_modules.end(),
                   [](const ModuleIR &lhs, const ModuleIR &rhs) {
                     return lhs.name < rhs.name;
                   });
  for (const ModuleIR &module : sorted_modules) {
    by_stem.emplace(ModuleStem(module.name), module.name);
  }
  for (std::size_t i = 0; i < modules.size(); ++i) {
    index_exact[modules[i].name] = i;
  }
  const auto match_module = [&](const std::string &raw) -> std::string {
    if (index_exact.find(raw) != index_exact.end()) {
      return raw;
    }
    const auto it = by_stem.find(ModuleStem(raw));
    return it == by_stem.end() ? std::string{} : it->second;
  };

  std::map<std::string, std::vector<std::string>> ifaces_by_module;
  for (const auto &[stem, names] : interfaces) {
    const std::string target = match_module(stem);
    if (target.empty()) {
      skips.Bump("interface_module_unknown");
      continue;
    }
    ifaces_by_module[target].insert(ifaces_by_module[target].end(),
                                    names.begin(), names.end());
  }
  std::map<std::string, std::uint32_t> globals_by_module;
  for (const GlobalIR &global : bundle->globals) {
    const std::string target = match_module(global.module);
    if (target.empty()) {
      skips.Bump("global_module_unknown");
      continue;
    }
    globals_by_module[target] += 1;
  }
  for (ModuleIR &module : modules) {
    module.interfaces = ifaces_by_module[module.name];
    std::sort(module.interfaces.begin(), module.interfaces.end());
    module.interfaces.erase(
        std::unique(module.interfaces.begin(), module.interfaces.end()),
        module.interfaces.end());
    module.global_count = globals_by_module[module.name];
  }

  MetaIR meta = bundle->meta;
  meta.sources["schema"] = bundle->source;
  const bool live_dump = bundle->source == "dump_json" || bundle->source == "fenv_ir";
  meta.sources["netprops"] =
      live_dump ? bundle->source
                : (bundle->netprops.empty() ? "none" : "netprops_header");
  meta.sources["globals"] =
      live_dump ? bundle->source
                : (bundle->globals.empty() ? "none" : "globals_header");
  meta.sources["interfaces"] = interfaces_source;
  meta.sources["vdata"] = vpk_source;
  meta.sources["events"] = events_source;
  meta.sources["loc"] = loc_source;
  // Only announce an additive source when it actually contributed rows, so a
  // v1 dump keeps its existing manifest bytes.
  if (!bundle->slots.empty() || !bundle->static_accessors.empty()) {
    meta.sources["slots"] = bundle->source;
  }
  if (!bundle->convars.empty()) {
    meta.sources["convars"] = bundle->source;
  }
  if (!bundle->gameevents_ex.empty()) {
    meta.sources["gameevents_ex"] = bundle->source;
  }
  if (!bundle->resources.empty()) {
    meta.sources["resources"] = bundle->source;
  }
  if (!bundle->huds.empty()) {
    meta.sources["huds"] = bundle->source;
  }
  meta.skips = skips.counts;

  DumpIR ir;
  ir.meta = std::move(meta);
  ir.modules = std::move(modules);
  ir.classes = std::move(bundle->classes);
  ir.fields = std::move(bundle->fields);
  ir.enums = std::move(bundle->enums);
  ir.globals = std::move(bundle->globals);
  ir.netprops = std::move(bundle->netprops);
  ir.serializer_netprops = std::move(bundle->serializer_netprops);
  ir.slots = std::move(bundle->slots);
  ir.static_accessors = std::move(bundle->static_accessors);
  ir.convars = std::move(bundle->convars);
  ir.gameevents_ex = std::move(bundle->gameevents_ex);
  ir.resources = std::move(bundle->resources);
  ir.huds = std::move(bundle->huds);
  ir.vdata = std::move(vdata);
  ir.events = std::move(events);
  ir.loc = std::move(loc);
  return ir;
}

} // namespace fentanyl::codegen
