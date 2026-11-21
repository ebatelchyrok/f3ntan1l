#include "fentanyl/codegen/emit_manifest.hpp"

#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <map>
#include <set>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace fentanyl::codegen {
namespace {

Json EmptyObject() { return Json::object(); }
Json EmptyArray() { return Json::array(); }

Json JsonStringArray(const std::vector<std::string> &values) {
  Json array = EmptyArray();
  for (const std::string &value : values) {
    array.push_back(value);
  }
  return array;
}

std::string Hex32(std::uint32_t value) {
  char buffer[16];
  std::snprintf(buffer, sizeof(buffer), "0x%08x", value);
  return std::string(buffer);
}

const Json &Field(const Json &object, std::string_view key) {
  static const Json kNull;
  if (!object.is_object()) {
    return kNull;
  }
  const auto it = object.find(std::string(key));
  return it == object.end() ? kNull : *it;
}

std::string PythonStr(const Json &value) {
  if (value.is_null()) {
    return "None";
  }
  if (value.is_boolean()) {
    return value.get<bool>() ? "True" : "False";
  }
  if (value.is_number_integer()) {
    return std::to_string(value.get<long long>());
  }
  if (value.is_number_unsigned()) {
    return std::to_string(value.get<unsigned long long>());
  }
  if (value.is_string()) {
    return value.get_ref<const std::string &>();
  }
  return "<value>";
}

std::string PythonRepr(const Json &value) {
  if (value.is_null()) {
    return "None";
  }
  if (value.is_boolean()) {
    return value.get<bool>() ? "True" : "False";
  }
  if (value.is_number_integer()) {
    return std::to_string(value.get<long long>());
  }
  if (value.is_number_unsigned()) {
    return std::to_string(value.get<unsigned long long>());
  }
  if (value.is_string()) {
    std::string out = "'";
    for (const char raw : value.get_ref<const std::string &>()) {
      const unsigned char c = static_cast<unsigned char>(raw);
      switch (c) {
      case '\\':
        out.append("\\\\");
        continue;
      case '\'':
        out.append("\\'");
        continue;
      case '\n':
        out.append("\\n");
        continue;
      case '\r':
        out.append("\\r");
        continue;
      case '\t':
        out.append("\\t");
        continue;
      default:
        break;
      }
      if (c < 0x20 || c >= 0x7F) {
        char buffer[8];
        std::snprintf(buffer, sizeof(buffer), "\\x%02x", c);
        out.append(buffer);
      } else {
        out.push_back(static_cast<char>(c));
      }
    }
    out.push_back('\'');
    return out;
  }
  return "<value>";
}

std::string PythonReprList(const Json &array) {
  if (!array.is_array()) {
    return "[]";
  }
  std::string out = "[";
  bool first = true;
  for (const Json &item : array.get_ref<const Json::array_t &>()) {
    if (!first) {
      out.append(", ");
    }
    first = false;
    out += PythonRepr(item);
  }
  out.push_back(']');
  return out;
}

void AppendCountDiff(std::vector<std::string> &diffs, const std::string &label,
                     const Json &expected, const Json &actual) {
  if (expected == actual) {
    return;
  }
  diffs.push_back(label + ": " + PythonRepr(expected) +
                  " != " + PythonRepr(actual));
}

std::vector<std::string> SortedKeys(const Json &object) {
  std::vector<std::string> keys;
  if (!object.is_object()) {
    return keys;
  }
  for (const auto &[key, value] : object.get_ref<const Json::object_t &>()) {
    (void)value;
    keys.push_back(key);
  }
  std::sort(keys.begin(), keys.end());
  return keys;
}

std::vector<std::string> InterfaceSet(const Json &module_row) {
  std::vector<std::string> names;
  const Json &interfaces = Field(module_row, "interfaces");
  if (interfaces.is_array()) {
    for (const Json &item : interfaces.get_ref<const Json::array_t &>()) {
      if (item.is_string()) {
        names.push_back(item.get_ref<const std::string &>());
      }
    }
  }
  std::sort(names.begin(), names.end());
  names.erase(std::unique(names.begin(), names.end()), names.end());
  return names;
}

} // namespace

Json BuildManifest(const DumpIR &ir, const NormalizeReport &report) {
  std::map<std::string, std::uint64_t> fields_ir_by_module;
  std::map<std::string, std::uint64_t> enums_ir_by_module;
  for (const FieldIR &field : ir.fields) {
    if (!field.is_static) {
      fields_ir_by_module[field.module] += 1;
    }
  }
  for (const EnumIR &enum_ir : ir.enums) {
    enums_ir_by_module[enum_ir.module] += 1;
  }

  Json collisions = EmptyArray();
  for (const CollisionIR &collision : report.collisions) {
    Json row = EmptyObject();
    row["hash"] = static_cast<std::uint64_t>(collision.hash);
    row["hash_hex"] = Hex32(collision.hash);
    row["kind"] = collision.kind;
    row["names"] = JsonStringArray(collision.names);
    collisions.push_back(std::move(row));
  }

  Json modules = EmptyArray();
  for (const ModuleIR &module : ir.modules) {
    Json counts = EmptyObject();
    counts["classes"] = static_cast<std::uint64_t>(
        module.class_count < 0 ? 0 : module.class_count);
    counts["classes_ir"] = static_cast<std::uint64_t>(module.classes.size());
    counts["enums"] = static_cast<std::uint64_t>(
        module.enum_count < 0 ? 0 : module.enum_count);
    counts["enums_ir"] =
        static_cast<std::uint64_t>(enums_ir_by_module.count(module.name) != 0
                                       ? enums_ir_by_module[module.name]
                                       : 0);
    counts["fields"] = module.field_count >= 0
                           ? Json(static_cast<std::int64_t>(module.field_count))
                           : Json(nullptr);
    counts["fields_ir"] =
        static_cast<std::uint64_t>(fields_ir_by_module.count(module.name) != 0
                                       ? fields_ir_by_module[module.name]
                                       : 0);
    counts["globals"] = static_cast<std::uint64_t>(module.global_count);
    counts["interfaces"] = static_cast<std::uint64_t>(module.interfaces.size());
    counts["vtables"] =
        module.vtable_count >= 0
            ? Json(static_cast<std::int64_t>(module.vtable_count))
            : Json(nullptr);

    Json row = EmptyObject();
    row["build"] = ToString(module.build);
    row["counts"] = std::move(counts);
    row["interfaces"] = JsonStringArray(module.interfaces);
    row["name"] = module.name;
    modules.push_back(std::move(row));
  }

  std::map<std::string, std::uint64_t> vdata_by_table;
  for (const VDataEntryIR &entry : ir.vdata) {
    vdata_by_table[entry.table] += 1;
  }
  Json vdata_tables = EmptyObject();
  for (const auto &[table, count] : vdata_by_table) {
    vdata_tables[table] = count;
  }

  std::uint64_t event_keys = 0;
  for (const EventIR &event : ir.events) {
    event_keys += static_cast<std::uint64_t>(event.keys.size());
  }
  std::uint64_t fields_ir = 0;
  std::uint64_t static_fields_ir = 0;
  for (const FieldIR &field : ir.fields) {
    if (field.is_static) {
      ++static_fields_ir;
    } else {
      ++fields_ir;
    }
  }

  Json counts = EmptyObject();
  counts["classes"] = static_cast<std::uint64_t>(ir.meta.total_classes);
  counts["classes_ir"] = static_cast<std::uint64_t>(ir.classes.size());
  counts["collisions"] = static_cast<std::uint64_t>(report.collisions.size());
  counts["enumerators"] = static_cast<std::uint64_t>(ir.meta.total_enumerators);
  counts["enums"] = static_cast<std::uint64_t>(ir.meta.total_enums);
  counts["enums_ir"] = static_cast<std::uint64_t>(ir.enums.size());
  counts["event_keys"] = event_keys;
  counts["events"] = static_cast<std::uint64_t>(ir.events.size());
  counts["fields"] = static_cast<std::uint64_t>(ir.meta.total_fields);
  counts["fields_ir"] = fields_ir;
  counts["globals"] = static_cast<std::uint64_t>(ir.globals.size());
  counts["loc_tokens"] = static_cast<std::uint64_t>(ir.loc.size());
  counts["modules"] = static_cast<std::uint64_t>(ir.modules.size());
  counts["netprops"] = static_cast<std::uint64_t>(ir.netprops.size());
  counts["static_fields"] =
      static_cast<std::uint64_t>(ir.meta.total_static_fields);
  counts["static_fields_ir"] = static_fields_ir;
  counts["vdata_entries"] = static_cast<std::uint64_t>(ir.vdata.size());
  counts["vdata_tables"] = std::move(vdata_tables);

  Json generator = EmptyObject();
  generator["ir_version"] = static_cast<std::uint64_t>(ir.meta.ir_version);
  generator["manifest_version"] = static_cast<std::uint64_t>(kManifestVersion);
  generator["name"] = kGeneratorName;
  generator["version"] = kGeneratorVersion;

  Json problems = EmptyArray();
  for (const std::string &problem : report.problems) {
    problems.push_back(problem);
  }

  Json schema = EmptyObject();
  schema["dump_timestamp"] = ir.meta.dump_timestamp;
  schema["kSchemaDumpId"] = static_cast<std::uint64_t>(ir.meta.schema_dump_id);
  schema["kSchemaDumpIdHex"] = Hex32(ir.meta.schema_dump_id);

  Json skips = EmptyObject();
  for (const auto &[key, value] : ir.meta.skips) {
    skips[key] = static_cast<std::int64_t>(value);
  }

  Json sources = EmptyObject();
  for (const auto &[key, value] : ir.meta.sources) {
    sources[key] = value;
  }

  Json manifest = EmptyObject();
  manifest["collisions"] = std::move(collisions);
  manifest["counts"] = std::move(counts);
  manifest["generator"] = std::move(generator);
  manifest["modules"] = std::move(modules);
  manifest["problems"] = std::move(problems);
  manifest["schema"] = std::move(schema);
  manifest["skips"] = std::move(skips);
  manifest["sources"] = std::move(sources);
  return manifest;
}

bool RenderManifest(const Json &manifest, std::string &out,
                    std::string &error) {
  return RenderJson(manifest, out, error);
}

std::vector<std::string> DiffManifests(const Json &expected, const Json &actual,
                                       std::size_t limit) {
  std::vector<std::string> diffs;

  const Json &expected_schema = Field(expected, "schema");
  const Json &actual_schema = Field(actual, "schema");
  for (const char *key : {"kSchemaDumpIdHex", "dump_timestamp"}) {
    AppendCountDiff(diffs, std::string("schema.") + key,
                    Field(expected_schema, key), Field(actual_schema, key));
  }

  const Json &expected_sources = Field(expected, "sources");
  const Json &actual_sources = Field(actual, "sources");
  {
    std::set<std::string> keys;
    for (const std::string &key : SortedKeys(expected_sources)) {
      keys.insert(key);
    }
    for (const std::string &key : SortedKeys(actual_sources)) {
      keys.insert(key);
    }
    for (const std::string &key : keys) {
      AppendCountDiff(diffs, "sources." + key, Field(expected_sources, key),
                      Field(actual_sources, key));
    }
  }

  const Json &expected_counts = Field(expected, "counts");
  const Json &actual_counts = Field(actual, "counts");
  {
    std::set<std::string> keys;
    for (const std::string &key : SortedKeys(expected_counts)) {
      if (key != "vdata_tables") {
        keys.insert(key);
      }
    }
    for (const std::string &key : SortedKeys(actual_counts)) {
      if (key != "vdata_tables") {
        keys.insert(key);
      }
    }
    for (const std::string &key : keys) {
      AppendCountDiff(diffs, "counts." + key, Field(expected_counts, key),
                      Field(actual_counts, key));
    }
  }
  {
    const Json &expected_tables = Field(expected_counts, "vdata_tables");
    const Json &actual_tables = Field(actual_counts, "vdata_tables");
    std::set<std::string> tables;
    for (const std::string &key : SortedKeys(expected_tables)) {
      tables.insert(key);
    }
    for (const std::string &key : SortedKeys(actual_tables)) {
      tables.insert(key);
    }
    for (const std::string &table : tables) {
      AppendCountDiff(diffs, "counts.vdata_tables." + table,
                      Field(expected_tables, table),
                      Field(actual_tables, table));
    }
  }

  {
    std::map<std::string, const Json *> expected_modules;
    std::map<std::string, const Json *> actual_modules;
    const Json &expected_rows = Field(expected, "modules");
    const Json &actual_rows = Field(actual, "modules");
    if (expected_rows.is_array()) {
      for (const Json &row : expected_rows.get_ref<const Json::array_t &>()) {
        const Json &name = Field(row, "name");
        if (name.is_string()) {
          expected_modules[name.get_ref<const std::string &>()] = &row;
        }
      }
    }
    if (actual_rows.is_array()) {
      for (const Json &row : actual_rows.get_ref<const Json::array_t &>()) {
        const Json &name = Field(row, "name");
        if (name.is_string()) {
          actual_modules[name.get_ref<const std::string &>()] = &row;
        }
      }
    }
    std::set<std::string> names;
    for (const auto &[name, row] : expected_modules) {
      (void)row;
      names.insert(name);
    }
    for (const auto &[name, row] : actual_modules) {
      (void)row;
      names.insert(name);
    }
    for (const std::string &name : names) {
      const auto left_it = expected_modules.find(name);
      const auto right_it = actual_modules.find(name);
      if (left_it == expected_modules.end()) {
        const Json &right_counts = Field(*right_it->second, "counts");
        diffs.push_back("module added: " + name + " (classes=" +
                        PythonStr(Field(right_counts, "classes")) + " enums=" +
                        PythonStr(Field(right_counts, "enums")) + ")");
        continue;
      }
      if (right_it == actual_modules.end()) {
        diffs.push_back("module removed: " + name);
        continue;
      }
      const Json &left = *left_it->second;
      const Json &right = *right_it->second;
      AppendCountDiff(diffs, "module " + name + ".build", Field(left, "build"),
                      Field(right, "build"));
      const Json &left_counts = Field(left, "counts");
      const Json &right_counts = Field(right, "counts");
      std::set<std::string> count_keys;
      for (const std::string &key : SortedKeys(left_counts)) {
        count_keys.insert(key);
      }
      for (const std::string &key : SortedKeys(right_counts)) {
        count_keys.insert(key);
      }
      for (const std::string &key : count_keys) {
        AppendCountDiff(diffs, "module " + name + "." + key,
                        Field(left_counts, key), Field(right_counts, key));
      }
      const std::vector<std::string> left_interfaces = InterfaceSet(left);
      const std::vector<std::string> right_interfaces = InterfaceSet(right);
      std::size_t left_index = 0;
      std::size_t right_index = 0;
      while (left_index < left_interfaces.size() ||
             right_index < right_interfaces.size()) {
        if (right_index >= right_interfaces.size() ||
            (left_index < left_interfaces.size() &&
             left_interfaces[left_index] < right_interfaces[right_index])) {
          diffs.push_back("module " + name +
                          ".interface removed: " + left_interfaces[left_index]);
          ++left_index;
        } else if (left_index >= left_interfaces.size() ||
                   right_interfaces[right_index] <
                       left_interfaces[left_index]) {
          diffs.push_back("module " + name +
                          ".interface added: " + right_interfaces[right_index]);
          ++right_index;
        } else {
          ++left_index;
          ++right_index;
        }
      }
    }
  }

  {
    const Json &expected_skips = Field(expected, "skips");
    const Json &actual_skips = Field(actual, "skips");
    std::set<std::string> keys;
    for (const std::string &key : SortedKeys(expected_skips)) {
      keys.insert(key);
    }
    for (const std::string &key : SortedKeys(actual_skips)) {
      keys.insert(key);
    }
    for (const std::string &key : keys) {
      const Json &left = Field(expected_skips, key);
      const Json &right = Field(actual_skips, key);
      if (left != right) {
        diffs.push_back("skips." + key + ": " + PythonStr(left) + " -> " +
                        PythonStr(right));
      }
    }
  }

  const Json &expected_collisions = Field(expected, "collisions");
  const Json &actual_collisions = Field(actual, "collisions");
  if (expected_collisions.size() != actual_collisions.size()) {
    diffs.push_back(
        "collisions: " + std::to_string(expected_collisions.size()) + " -> " +
        std::to_string(actual_collisions.size()));
  }
  const Json &expected_problems = Field(expected, "problems");
  const Json &actual_problems = Field(actual, "problems");
  if (expected_problems != actual_problems) {
    diffs.push_back("problems: " + PythonReprList(expected_problems) + " -> " +
                    PythonReprList(actual_problems));
  }

  if (diffs.size() > limit) {
    const std::size_t extra = diffs.size() - limit;
    diffs.resize(limit);
    diffs.push_back("... and " + std::to_string(extra) + " more difference(s)");
  }
  return diffs;
}

} // namespace fentanyl::codegen
