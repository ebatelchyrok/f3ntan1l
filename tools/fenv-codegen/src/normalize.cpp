#include "fentanyl/codegen/normalize.hpp"

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <map>
#include <set>
#include <string>
#include <tuple>
#include <utility>
#include <vector>

#include "ordered.hpp"

namespace fentanyl::codegen {
namespace {

class SkipCounts {
public:
  explicit SkipCounts(const std::map<std::string, std::int64_t> &initial)
      : counts_(initial) {}

  void Bump(std::string_view key, std::size_t count = 1) {
    if (count == 0) {
      return;
    }
    counts_[std::string(key)] += static_cast<std::int64_t>(count);
  }

  std::map<std::string, std::int64_t> Take() const { return counts_; }

private:
  std::map<std::string, std::int64_t> counts_;
};

std::vector<CollisionIR> FindCollisions(
    std::string kind,
    const std::vector<std::pair<std::uint32_t, std::string>> &pairs) {
  std::map<std::uint32_t, std::vector<std::string>> by_hash;
  for (const auto &[hash, name] : pairs) {
    by_hash[hash].push_back(name);
  }
  std::vector<CollisionIR> collisions;
  for (auto &[hash, names] : by_hash) {
    SortUniqueStrings(names);
    if (names.size() < 2) {
      continue;
    }
    CollisionIR row;
    row.kind = kind;
    row.hash = hash;
    row.names = std::move(names);
    collisions.push_back(std::move(row));
  }
  return collisions;
}

// The dumper's `fenv::ToString(SlotKind)` lives in fenv-schema and is not part
// of this executable's link set, so the ordering key spells the enumerator
// locally. The spellings are the dumper's own (`virtual`, `static_accessor`,
// `unknown`).
const char *SlotKindName(fenv::SlotKind kind) {
  switch (kind) {
  case fenv::SlotKind::Virtual:
    return "virtual";
  case fenv::SlotKind::StaticAccessor:
    return "static_accessor";
  case fenv::SlotKind::Unknown:
    break;
  }
  return "unknown";
}

} // namespace

DumpIR Normalize(DumpIR ir, NormalizeReport &report) {
  SkipCounts counts(ir.meta.skips);
  std::vector<std::string> problems;
  std::vector<CollisionIR> collisions;

  // ---- modules ----
  std::size_t duplicates =
      SortAndDedupe(ir.modules, [](const ModuleIR &m) { return m.name; });
  counts.Bump("duplicate_modules", duplicates);

  std::vector<ModuleIR> normalized_modules;
  normalized_modules.reserve(ir.modules.size());
  for (ModuleIR module : ir.modules) {
    const std::size_t class_duplicates =
        SortAndDedupe(module.classes, [](const ClassIR &c) { return c.name; });
    counts.Bump("duplicate_classes", class_duplicates);
    for (ClassIR &class_ir : module.classes) {
      const std::size_t instance_duplicates =
          SortAndDedupe(class_ir.fields, [](const FieldIR &f) {
            return std::tie(f.offset, f.name, f.type_name, f.is_static);
          });
      const std::size_t static_duplicates =
          SortAndDedupe(class_ir.static_fields, [](const FieldIR &f) {
            return std::tie(f.offset, f.name, f.type_name, f.is_static);
          });
      counts.Bump("duplicate_fields", instance_duplicates + static_duplicates);

      std::sort(class_ir.metadata.begin(), class_ir.metadata.end());
      class_ir.metadata.erase(
          std::unique(class_ir.metadata.begin(), class_ir.metadata.end()),
          class_ir.metadata.end());
      std::sort(class_ir.components.begin(), class_ir.components.end());
    }
    if (module.class_count >= 0 &&
        module.classes.size() > static_cast<std::size_t>(module.class_count)) {
      counts.Bump("module_class_count_understated");
    }
    SortUniqueStrings(module.interfaces);
    normalized_modules.push_back(std::move(module));
  }

  // ---- flat classes / fields ----
  // Nested module rows are authoritative. A loader may additionally hand over
  // the flat tables (`DumpIR::classes` / `DumpIR::fields`); those rows are
  // preserved when no module row covers them, so a source that only fills the
  // flat tables cannot lose its whole class/field detail during normalization.
  using ClassKey = std::pair<std::string, std::string>;
  using FieldKey = std::tuple<std::string, std::string, std::int32_t,
                              std::string, bool, std::string>;
  const auto class_key = [](const ClassIR &c) {
    return ClassKey(c.module, c.name);
  };
  const auto field_key = [](const FieldIR &f) {
    return FieldKey(f.module, f.class_name, f.offset, f.name, f.is_static,
                    f.type_name);
  };

  std::vector<ClassIR> flat_classes;
  std::set<ClassKey> nested_class_keys;
  for (const ModuleIR &module : normalized_modules) {
    for (const ClassIR &class_ir : module.classes) {
      nested_class_keys.insert(class_key(class_ir));
      flat_classes.push_back(class_ir);
    }
  }
  std::size_t flat_only_classes = 0;
  for (const ClassIR &class_ir : ir.classes) {
    if (!nested_class_keys.insert(class_key(class_ir)).second) {
      continue;
    }
    ++flat_only_classes;
    flat_classes.push_back(class_ir);
  }
  counts.Bump("flat_classes_without_module_rows", flat_only_classes);
  duplicates = SortAndDedupe(flat_classes, [](const ClassIR &c) {
    return std::tie(c.module, c.name);
  });
  counts.Bump("duplicate_classes", duplicates);

  std::vector<FieldIR> flat_fields;
  std::set<FieldKey> nested_field_keys;
  for (const ClassIR &class_ir : flat_classes) {
    for (const FieldIR &field : class_ir.fields) {
      nested_field_keys.insert(field_key(field));
      flat_fields.push_back(field);
    }
    for (const FieldIR &field : class_ir.static_fields) {
      nested_field_keys.insert(field_key(field));
      flat_fields.push_back(field);
    }
  }
  std::size_t flat_only_fields = 0;
  for (const FieldIR &field : ir.fields) {
    if (!nested_field_keys.insert(field_key(field)).second) {
      continue;
    }
    ++flat_only_fields;
    flat_fields.push_back(field);
  }
  counts.Bump("flat_fields_without_class_rows", flat_only_fields);
  duplicates = SortAndDedupe(flat_fields, [](const FieldIR &f) {
    return std::tie(f.module, f.class_name, f.offset, f.name, f.is_static,
                    f.type_name);
  });
  counts.Bump("duplicate_fields", duplicates);

  // ---- enums ----
  for (EnumIR &enum_ir : ir.enums) {
    const std::size_t value_duplicates =
        SortAndDedupe(enum_ir.values, [](const EnumValueIR &v) {
          return std::tie(v.value, v.name);
        });
    counts.Bump("duplicate_enum_values", value_duplicates);
  }
  duplicates = SortAndDedupe(
      ir.enums, [](const EnumIR &e) { return std::tie(e.module, e.name); });
  counts.Bump("duplicate_enums", duplicates);

  // ---- globals ----
  duplicates = SortAndDedupe(ir.globals, [](const GlobalIR &g) {
    return std::make_tuple(g.module, g.name, std::string(ToString(g.kind)));
  });
  counts.Bump("duplicate_globals", duplicates);

  // ---- netprops ----
  duplicates = SortAndDedupe(ir.netprops, [](const NetPropIR &n) {
    return std::tie(n.class_hash, n.field_hash, n.meta_hash, n.class_name,
                    n.field_name, n.meta);
  });
  counts.Bump("duplicate_netprops", duplicates);

  // ---- serializer netprops ----
  // The dumper already canonicalizes these rows; sort again so the codegen IR
  // is deterministic even when the JSON array order changes. The emitter owns
  // the registry order and its own duplicate policy, so nothing is dropped.
  SortBy(ir.serializer_netprops, [](const fenv::NetpropIR &n) {
    return std::tie(n.module, n.table, n.serializer_version, n.offset, n.name,
                    n.path, n.type, n.flags, n.bit_count, n.encode_flags,
                    n.priority, n.encoder, n.user_group, n.offset_delta,
                    n.change_callback, n.change_tag, n.group_index,
                    n.polymorphic_count);
  });

  // ---- additive v2 rows ----
  duplicates = SortAndDedupe(ir.slots, [](const SlotIR &s) {
    return std::make_tuple(s.module, s.class_hash, s.class_name, s.index,
                           s.hash, s.name, s.field_hash, s.field, s.type_name,
                           std::string(SlotKindName(s.kind)));
  });
  counts.Bump("duplicate_slots", duplicates);

  duplicates = SortAndDedupe(ir.static_accessors, [](const StaticAccessorIR &a) {
    return std::tie(a.module, a.class_hash, a.class_name, a.field_hash,
                    a.field_name, a.type_name, a.index);
  });
  counts.Bump("duplicate_static_accessors", duplicates);

  duplicates = SortAndDedupe(ir.convars, [](const ConVarIR &c) {
    return std::tie(c.module, c.hash, c.name, c.type_name, c.default_value,
                    c.flags);
  });
  counts.Bump("duplicate_convars", duplicates);

  duplicates = SortAndDedupe(ir.gameevents_ex, [](const GameEventExIR &e) {
    return std::tie(e.hash, e.name, e.id, e.source, e.keys);
  });
  counts.Bump("duplicate_gameevents_ex", duplicates);

  duplicates = SortAndDedupe(ir.resources, [](const ResourceIR &r) {
    return std::tie(r.module, r.hash, r.name, r.obtain, r.evidence, r.in_dump);
  });
  counts.Bump("duplicate_resources", duplicates);

  duplicates = SortAndDedupe(ir.huds, [](const HudIR &h) {
    return std::tie(h.kind, h.module, h.hash, h.name, h.base, h.verified);
  });
  counts.Bump("duplicate_huds", duplicates);

  // ---- VPK tables ----
  duplicates = SortAndDedupe(ir.vdata, [](const VDataEntryIR &v) {
    return std::tie(v.table, v.name);
  });
  counts.Bump("duplicate_vdata_entries", duplicates);

  duplicates = SortAndDedupe(
      ir.events, [](const EventIR &e) { return std::tie(e.hash, e.name); });
  counts.Bump("duplicate_events", duplicates);

  SortBy(ir.loc, [](const LocTokenIR &t) {
    return std::tie(t.hash, t.kind, t.internal_hash, t.token);
  });
  {
    std::vector<LocTokenIR> unique_loc;
    unique_loc.reserve(ir.loc.size());
    std::set<std::string> seen_tokens;
    std::set<std::tuple<std::uint32_t, std::uint8_t, std::uint32_t>>
        seen_hashes;
    std::size_t loc_duplicates = 0;
    for (const LocTokenIR &row : ir.loc) {
      if (!row.token.empty()) {
        if (!seen_tokens.insert(row.token).second) {
          ++loc_duplicates;
          continue;
        }
      } else if (!seen_hashes.insert({row.hash, row.kind, row.internal_hash})
                      .second) {
        ++loc_duplicates;
        continue;
      }
      unique_loc.push_back(row);
    }
    counts.Bump("duplicate_loc_tokens", loc_duplicates);
    ir.loc = std::move(unique_loc);
  }

  // ---- FNV-1a 32 collision audit ----
  {
    std::vector<std::pair<std::uint32_t, std::string>> pairs;
    pairs.reserve(flat_classes.size());
    for (const ClassIR &class_ir : flat_classes) {
      pairs.emplace_back(class_ir.hash, class_ir.name);
    }
    std::vector<CollisionIR> rows = FindCollisions("class", pairs);
    collisions.insert(collisions.end(), std::make_move_iterator(rows.begin()),
                      std::make_move_iterator(rows.end()));
  }
  {
    std::vector<std::pair<std::uint32_t, std::string>> pairs;
    pairs.reserve(flat_fields.size());
    for (const FieldIR &field : flat_fields) {
      pairs.emplace_back(field.hash, field.name);
    }
    std::vector<CollisionIR> rows = FindCollisions("field", pairs);
    collisions.insert(collisions.end(), std::make_move_iterator(rows.begin()),
                      std::make_move_iterator(rows.end()));
  }
  {
    std::vector<std::pair<std::uint32_t, std::string>> pairs;
    pairs.reserve(ir.enums.size());
    for (const EnumIR &enum_ir : ir.enums) {
      pairs.emplace_back(enum_ir.hash, enum_ir.name);
    }
    std::vector<CollisionIR> rows = FindCollisions("enum", pairs);
    collisions.insert(collisions.end(), std::make_move_iterator(rows.begin()),
                      std::make_move_iterator(rows.end()));
  }
  {
    std::vector<std::pair<std::uint32_t, std::string>> pairs;
    for (const EnumIR &enum_ir : ir.enums) {
      for (const EnumValueIR &value : enum_ir.values) {
        pairs.emplace_back(value.hash, value.name);
      }
    }
    std::vector<CollisionIR> rows = FindCollisions("enum_value", pairs);
    collisions.insert(collisions.end(), std::make_move_iterator(rows.begin()),
                      std::make_move_iterator(rows.end()));
  }
  {
    std::vector<std::pair<std::uint32_t, std::string>> pairs;
    pairs.reserve(ir.globals.size());
    for (const GlobalIR &global : ir.globals) {
      pairs.emplace_back(global.hash, global.name);
    }
    std::vector<CollisionIR> rows = FindCollisions("global", pairs);
    collisions.insert(collisions.end(), std::make_move_iterator(rows.begin()),
                      std::make_move_iterator(rows.end()));
  }
  {
    std::vector<std::pair<std::uint32_t, std::string>> pairs;
    pairs.reserve(ir.events.size());
    for (const EventIR &event : ir.events) {
      pairs.emplace_back(event.hash, event.name);
    }
    std::vector<CollisionIR> rows = FindCollisions("event", pairs);
    collisions.insert(collisions.end(), std::make_move_iterator(rows.begin()),
                      std::make_move_iterator(rows.end()));
  }
  {
    std::vector<std::pair<std::uint32_t, std::string>> pairs;
    pairs.reserve(ir.netprops.size());
    for (const NetPropIR &netprop : ir.netprops) {
      pairs.emplace_back(netprop.meta_hash, netprop.meta);
    }
    std::vector<CollisionIR> rows = FindCollisions("meta", pairs);
    collisions.insert(collisions.end(), std::make_move_iterator(rows.begin()),
                      std::make_move_iterator(rows.end()));
  }
  {
    std::set<std::string> tables;
    for (const VDataEntryIR &entry : ir.vdata) {
      tables.insert(entry.table);
    }
    for (const std::string &table : tables) {
      std::vector<std::pair<std::uint32_t, std::string>> pairs;
      for (const VDataEntryIR &entry : ir.vdata) {
        if (entry.table == table) {
          pairs.emplace_back(entry.hash, entry.name);
        }
      }
      std::vector<CollisionIR> rows = FindCollisions("vdata:" + table, pairs);
      collisions.insert(collisions.end(), std::make_move_iterator(rows.begin()),
                        std::make_move_iterator(rows.end()));
    }
  }
  {
    std::vector<std::pair<std::uint32_t, std::string>> pairs;
    for (const LocTokenIR &row : ir.loc) {
      if (!row.token.empty()) {
        pairs.emplace_back(row.hash, row.token);
      }
    }
    std::vector<CollisionIR> rows = FindCollisions("loc", pairs);
    collisions.insert(collisions.end(), std::make_move_iterator(rows.begin()),
                      std::make_move_iterator(rows.end()));
  }
  // A slot name is only unique inside its owning class, so the audit groups by
  // (module, class) and reports the class in the kind.
  {
    std::map<std::pair<std::string, std::string>,
             std::vector<std::pair<std::uint32_t, std::string>>>
        by_class;
    for (const SlotIR &slot : ir.slots) {
      by_class[{slot.module, slot.class_name}].emplace_back(slot.hash,
                                                            slot.name);
    }
    for (const auto &[owner, pairs] : by_class) {
      std::vector<CollisionIR> rows =
          FindCollisions("slot:" + owner.second, pairs);
      collisions.insert(collisions.end(),
                        std::make_move_iterator(rows.begin()),
                        std::make_move_iterator(rows.end()));
    }
  }
  {
    std::vector<std::pair<std::uint32_t, std::string>> pairs;
    pairs.reserve(ir.convars.size());
    for (const ConVarIR &convar : ir.convars) {
      pairs.emplace_back(convar.hash, convar.name);
    }
    std::vector<CollisionIR> rows = FindCollisions("convar", pairs);
    collisions.insert(collisions.end(), std::make_move_iterator(rows.begin()),
                      std::make_move_iterator(rows.end()));
  }
  {
    std::vector<std::pair<std::uint32_t, std::string>> pairs;
    pairs.reserve(ir.gameevents_ex.size());
    for (const GameEventExIR &event : ir.gameevents_ex) {
      pairs.emplace_back(event.hash, event.name);
    }
    std::vector<CollisionIR> rows = FindCollisions("gameevent_ex", pairs);
    collisions.insert(collisions.end(), std::make_move_iterator(rows.begin()),
                      std::make_move_iterator(rows.end()));
  }
  {
    std::vector<std::pair<std::uint32_t, std::string>> pairs;
    pairs.reserve(ir.resources.size());
    for (const ResourceIR &resource : ir.resources) {
      pairs.emplace_back(resource.hash, resource.name);
    }
    std::vector<CollisionIR> rows = FindCollisions("resource", pairs);
    collisions.insert(collisions.end(), std::make_move_iterator(rows.begin()),
                      std::make_move_iterator(rows.end()));
  }
  // HUD names are unique per kind (`class`, `panel`, `layout`).
  {
    std::map<std::string,
             std::vector<std::pair<std::uint32_t, std::string>>>
        by_kind;
    for (const HudIR &hud : ir.huds) {
      by_kind[hud.kind].emplace_back(hud.hash, hud.name);
    }
    for (const auto &[kind, pairs] : by_kind) {
      std::vector<CollisionIR> rows =
          FindCollisions("hud:" + kind, pairs);
      collisions.insert(collisions.end(),
                        std::make_move_iterator(rows.begin()),
                        std::make_move_iterator(rows.end()));
    }
  }
  std::stable_sort(collisions.begin(), collisions.end(),
                   [](const CollisionIR &lhs, const CollisionIR &rhs) {
                     return std::tie(lhs.kind, lhs.hash, lhs.names) <
                            std::tie(rhs.kind, rhs.hash, rhs.names);
                   });

  if (ir.meta.schema_dump_id == 0 && ir.meta.total_classes > 0) {
    problems.emplace_back("schema_dump_id_missing");
  }
  if (flat_classes.empty() && ir.meta.total_classes > 0) {
    counts.Bump("schema_class_details_missing");
  }
  std::sort(problems.begin(), problems.end());

  DumpIR normalized;
  normalized.meta = ir.meta;
  normalized.meta.skips = counts.Take();
  normalized.modules = std::move(normalized_modules);
  normalized.classes = std::move(flat_classes);
  normalized.fields = std::move(flat_fields);
  normalized.enums = std::move(ir.enums);
  normalized.globals = std::move(ir.globals);
  normalized.netprops = std::move(ir.netprops);
  normalized.serializer_netprops = std::move(ir.serializer_netprops);
  normalized.slots = std::move(ir.slots);
  normalized.static_accessors = std::move(ir.static_accessors);
  normalized.convars = std::move(ir.convars);
  normalized.gameevents_ex = std::move(ir.gameevents_ex);
  normalized.resources = std::move(ir.resources);
  normalized.huds = std::move(ir.huds);
  normalized.vdata = std::move(ir.vdata);
  normalized.events = std::move(ir.events);
  normalized.loc = std::move(ir.loc);

  report.collisions = std::move(collisions);
  report.problems = std::move(problems);
  return normalized;
}

} // namespace fentanyl::codegen
