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
  std::vector<ClassIR> flat_classes;
  for (const ModuleIR &module : normalized_modules) {
    flat_classes.insert(flat_classes.end(), module.classes.begin(),
                        module.classes.end());
  }
  duplicates = SortAndDedupe(flat_classes, [](const ClassIR &c) {
    return std::tie(c.module, c.name);
  });
  counts.Bump("duplicate_classes", duplicates);

  std::vector<FieldIR> flat_fields;
  for (const ClassIR &class_ir : flat_classes) {
    flat_fields.insert(flat_fields.end(), class_ir.fields.begin(),
                       class_ir.fields.end());
    flat_fields.insert(flat_fields.end(), class_ir.static_fields.begin(),
                       class_ir.static_fields.end());
  }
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
  normalized.vdata = std::move(ir.vdata);
  normalized.events = std::move(ir.events);
  normalized.loc = std::move(ir.loc);

  report.collisions = std::move(collisions);
  report.problems = std::move(problems);
  return normalized;
}

} // namespace fentanyl::codegen
