/**
 * fenv-schema - deterministic IR JSON writer (implementation)
 *
 * Determinism rules:
 *   - every collection is sorted into a canonical order before writing;
 *   - integers go through std::to_chars (never a locale-aware stream);
 *   - strings are ASCII-escaped, so output bytes do not depend on the console
 *     code page or the process locale;
 *   - no wall-clock, absolute-path or environment data is emitted beyond the
 *     caller-provided `meta.scan_root`.
 */
#include "ir_json.hpp"

#include <algorithm>
#include <charconv>
#include <map>
#include <tuple>
#include <vector>

namespace fenv {

const char *ToString(PeArch arch) {
  switch (arch) {
  case PeArch::X86:
    return "x86";
  case PeArch::X64:
    return "x64";
  case PeArch::Unknown:
    break;
  }
  return "unknown";
}

const char *ToString(InterfaceSource source) {
  switch (source) {
  case InterfaceSource::ExportName:
    return "export_name";
  case InterfaceSource::StringSuffix:
    return "string_suffix";
  case InterfaceSource::StringVersionWord:
    return "string_version_word";
  }
  return "unknown";
}

const char *ToString(ClassLayout layout) {
  switch (layout) {
  case ClassLayout::Legacy:
    return "legacy";
  case ClassLayout::Current:
    return "current";
  case ClassLayout::Unknown:
    break;
  }
  return "unknown";
}

const char *ToString(GlobalKind kind) {
  switch (kind) {
  case GlobalKind::Static:
    return "static";
  case GlobalKind::Pointer:
    return "pointer";
  case GlobalKind::Pattern:
    return "pattern";
  }
  return "pointer";
}

const char *ToString(ProbeStatus status) {
  switch (status) {
  case ProbeStatus::Ok:
    return "ok";
  case ProbeStatus::Blocked:
    return "blocked";
  case ProbeStatus::Skip:
    return "skip";
  }
  return "skip";
}

const char *ToString(SlotKind kind) {
  switch (kind) {
  case SlotKind::Virtual:
    return "virtual";
  case SlotKind::StaticAccessor:
    return "static_accessor";
  case SlotKind::Unknown:
    break;
  }
  return "unknown";
}

namespace {

// FNV-1a 64. Fields are separated by 0x1F and records by 0x1E so that
// ("ab","c") and ("a","bc") hash differently.
class Fnv64 {
public:
  void Str(const std::string &s) {
    for (const char c : s)
      Byte(static_cast<unsigned char>(c));
    Byte(0x1F);
  }
  void U64(std::uint64_t v) {
    for (int i = 0; i < 8; ++i)
      Byte(static_cast<unsigned char>((v >> (i * 8)) & 0xFF));
    Byte(0x1F);
  }
  void Record() { Byte(0x1E); }
  std::string Hex() const {
    static const char kDigits[] = "0123456789abcdef";
    std::string out(16, '0');
    for (int i = 0; i < 16; ++i)
      out[static_cast<std::size_t>(15 - i)] = kDigits[(h_ >> (i * 4)) & 0xF];
    return out;
  }

private:
  void Byte(unsigned char b) {
    h_ ^= b;
    h_ *= 1099511628211ull;
  }
  std::uint64_t h_ = 14695981039346656037ull;
};

std::string ComputeBuildId(const DumpIR &ir) {
  static const char *const kIdentity[] = {"client.dll", "schemasystem.dll",
                                          "server.dll"};
  Fnv64 h;
  bool any = false;
  for (const char *name : kIdentity) {
    for (const ModuleIR &m : ir.modules) {
      if (m.name != name)
        continue;
      h.Str(m.name);
      h.U64(m.pe_timestamp);
      h.U64(m.size_of_image);
      any = true;
    }
  }
  return any ? h.Hex() : std::string();
}

// Hashes the already-sorted collections, so it must run after sorting.
std::string ComputeSchemaHash(const DumpIR &ir) {
  if (ir.classes.empty() && ir.fields.empty() && ir.enums.empty() &&
      ir.rtti_classes.empty() && ir.netprops.empty() && ir.statics.empty())
    return std::string();
  Fnv64 h;
  for (const ClassIR &c : ir.classes) {
    h.Str(c.module);
    h.Str(c.name);
    h.Str(c.parent);
    h.U64(c.size);
    h.U64(c.alignment);
    for (const BaseClassIR &b : c.bases) {
      h.Str(b.name);
      h.U64(b.offset);
    }
    for (const std::string &m : c.metadata)
      h.Str(m);
    h.Record();
  }
  for (const FieldIR &f : ir.fields) {
    h.Str(f.module);
    h.Str(f.class_name);
    h.Str(f.name);
    h.Str(f.type);
    h.U64(f.offset);
    h.U64(f.size);
    for (const std::string &m : f.metadata)
      h.Str(m);
    h.Record();
  }
  for (const StaticFieldIR &f : ir.statics) {
    h.Str(f.module);
    h.Str(f.class_name);
    h.Str(f.name);
    h.Str(f.type);
    h.Record();
  }
  for (const EnumIR &e : ir.enums) {
    h.Str(e.module);
    h.Str(e.name);
    h.U64(e.size);
    for (const EnumValueIR &v : e.values) {
      h.Str(v.name);
      h.U64(static_cast<std::uint64_t>(v.value));
    }
    h.Record();
  }
  for (const RttiClassIR &r : ir.rtti_classes) {
    h.Str(r.module);
    h.Str(r.name);
    h.Str(r.parent);
    h.U64(r.vtable_rva);
    h.U64(r.function_count);
    h.Record();
  }
  for (const NetpropIR &n : ir.netprops) {
    h.Str(n.module);
    h.Str(n.table);
    h.Str(n.name);
    h.Str(n.type);
    h.U64(n.offset);
    h.U64(n.flags);
    h.U64(n.bit_count);
    h.Str(n.change_callback);
    h.Record();
  }
  return h.Hex();
}

} // namespace

void Canonicalize(DumpIR &ir) {
  std::sort(
      ir.modules.begin(), ir.modules.end(),
      [](const ModuleIR &a, const ModuleIR &b) { return a.name < b.name; });

  std::sort(ir.exports.begin(), ir.exports.end(),
            [](const ExportIR &a, const ExportIR &b) {
              return std::tie(a.module, a.ordinal, a.name) <
                     std::tie(b.module, b.ordinal, b.name);
            });

  std::sort(ir.interfaces.begin(), ir.interfaces.end(),
            [](const InterfaceIR &a, const InterfaceIR &b) {
              return std::tie(a.module, a.name, a.source) <
                     std::tie(b.module, b.name, b.source);
            });

  std::sort(ir.classes.begin(), ir.classes.end(),
            [](const ClassIR &a, const ClassIR &b) {
              return std::tie(a.module, a.name, a.parent) <
                     std::tie(b.module, b.name, b.parent);
            });

  // Engine metadata order and base order are not part of the contract; sort
  // them so the same game build always serializes to the same bytes.
  for (ClassIR &entry : ir.classes) {
    std::sort(entry.bases.begin(), entry.bases.end(),
              [](const BaseClassIR &a, const BaseClassIR &b) {
                return std::tie(a.offset, a.name) < std::tie(b.offset, b.name);
              });
    std::sort(entry.metadata.begin(), entry.metadata.end());
  }

  std::sort(ir.fields.begin(), ir.fields.end(),
            [](const FieldIR &a, const FieldIR &b) {
              return std::tie(a.module, a.class_name, a.offset, a.name,
                              a.type) <
                     std::tie(b.module, b.class_name, b.offset, b.name, b.type);
            });
  for (FieldIR &entry : ir.fields)
    std::sort(entry.metadata.begin(), entry.metadata.end());

  std::sort(ir.statics.begin(), ir.statics.end(),
            [](const StaticFieldIR &a, const StaticFieldIR &b) {
              return std::tie(a.module, a.class_name, a.name, a.type) <
                     std::tie(b.module, b.class_name, b.name, b.type);
            });
  for (StaticFieldIR &entry : ir.statics)
    std::sort(entry.metadata.begin(), entry.metadata.end());

  std::sort(ir.enums.begin(), ir.enums.end(),
            [](const EnumIR &a, const EnumIR &b) {
              return std::tie(a.module, a.name) < std::tie(b.module, b.name);
            });
  // Enum value order is meaningful (aliases, increments), so it is preserved.
  for (EnumIR &entry : ir.enums)
    std::sort(entry.metadata.begin(), entry.metadata.end());

  std::sort(ir.rtti_classes.begin(), ir.rtti_classes.end(),
            [](const RttiClassIR &a, const RttiClassIR &b) {
              return std::tie(a.module, a.name) < std::tie(b.module, b.name);
            });

  // Global identity is (module, class). `interface` is provenance, so it is
  // part of the sort key to stay a total order, but a duplicate identity is a
  // collector bug and is preserved for the consumer to see.
  std::sort(ir.globals.begin(), ir.globals.end(),
            [](const GlobalIR &a, const GlobalIR &b) {
              return std::tie(a.module, a.name, a.interface_name, a.kind) <
                     std::tie(b.module, b.name, b.interface_name, b.kind);
            });

  std::sort(ir.netprops.begin(), ir.netprops.end(),
            [](const NetpropIR &a, const NetpropIR &b) {
              // Serializer permutations share module/table/offset/name, so the
              // sort key must include every emitted scalar to stay a total
              // order; otherwise `std::sort` may reorder equal keys between
              // runs and break deterministic output.
              return std::tie(a.module, a.table, a.serializer_version, a.offset,
                              a.name, a.path, a.type, a.flags, a.bit_count,
                              a.encode_flags, a.priority, a.encoder,
                              a.user_group, a.offset_delta, a.change_callback,
                              a.change_tag, a.group_index,
                              a.polymorphic_count) <
                     std::tie(b.module, b.table, b.serializer_version, b.offset,
                              b.name, b.path, b.type, b.flags, b.bit_count,
                              b.encode_flags, b.priority, b.encoder,
                              b.user_group, b.offset_delta, b.change_callback,
                              b.change_tag, b.group_index, b.polymorphic_count);
            });

  // Additive v2 collections. Every sort key covers every emitted field, so
  // permutations of equal identities serialize deterministically.
  std::sort(ir.slots.begin(), ir.slots.end(),
            [](const SlotIR &a, const SlotIR &b) {
              return std::tie(a.module, a.class_name, a.kind, a.index, a.name,
                              a.field, a.type) <
                     std::tie(b.module, b.class_name, b.kind, b.index, b.name,
                              b.field, b.type);
            });

  std::sort(ir.convars.begin(), ir.convars.end(),
            [](const ConVarIR &a, const ConVarIR &b) {
              return std::tie(a.module, a.name, a.type, a.default_value,
                              a.flags) <
                     std::tie(b.module, b.name, b.type, b.default_value,
                              b.flags);
            });

  // Event key order is wire order; only the event rows are sorted.
  std::sort(ir.gameevents_ex.begin(), ir.gameevents_ex.end(),
            [](const GameEventExIR &a, const GameEventExIR &b) {
              return std::tie(a.name, a.id, a.source) <
                     std::tie(b.name, b.id, b.source);
            });

  std::sort(ir.resources.begin(), ir.resources.end(),
            [](const ResourceIR &a, const ResourceIR &b) {
              return std::tie(a.module, a.name, a.obtain, a.evidence,
                              a.in_dump) <
                     std::tie(b.module, b.name, b.obtain, b.evidence,
                              b.in_dump);
            });

  std::sort(ir.huds.begin(), ir.huds.end(),
            [](const HudIR &a, const HudIR &b) {
              return std::tie(a.kind, a.module, a.name, a.base, a.verified) <
                     std::tie(b.kind, b.module, b.name, b.base, b.verified);
            });

  std::sort(ir.probes.begin(), ir.probes.end(),
            [](const ProbeIR &a, const ProbeIR &b) {
              return std::tie(a.name, a.module, a.reason, a.status) <
                     std::tie(b.name, b.module, b.reason, b.status);
            });
  for (ProbeIR &probe : ir.probes) {
    std::sort(probe.anchors.begin(), probe.anchors.end(),
              [](const ProbeAnchorIR &a, const ProbeAnchorIR &b) {
                return std::tie(a.module, a.name, a.rva) <
                       std::tie(b.module, b.name, b.rva);
              });
  }

  std::sort(ir.wire.begin(), ir.wire.end(),
            [](const WireBlobIR &a, const WireBlobIR &b) {
              return std::tie(a.module, a.name, a.size, a.sha256, a.rva) <
                     std::tie(b.module, b.name, b.size, b.sha256, b.rva);
            });

  std::sort(ir.resource_names.begin(), ir.resource_names.end(),
            [](const ResourceNameIR &a, const ResourceNameIR &b) {
              return std::tie(a.kind, a.module, a.name) <
                     std::tie(b.kind, b.module, b.name);
            });

  std::sort(ir.field_ranges.begin(), ir.field_ranges.end(),
            [](const FieldRangeIR &a, const FieldRangeIR &b) {
              return std::tie(a.module, a.class_name, a.field_name,
                              a.min_value, a.max_value, a.typical_value,
                              a.samples) <
                     std::tie(b.module, b.class_name, b.field_name,
                              b.min_value, b.max_value, b.typical_value,
                              b.samples);
            });

  // Per-module schema counters.
  struct Counters {
    std::uint32_t classes = 0;
    std::uint32_t fields = 0;
    std::uint32_t statics = 0;
    std::uint32_t enums = 0;
    std::uint32_t rtti = 0;
  };
  std::map<std::string, Counters> by_module;
  for (const ClassIR &entry : ir.classes)
    ++by_module[entry.module].classes;
  for (const FieldIR &entry : ir.fields)
    ++by_module[entry.module].fields;
  for (const StaticFieldIR &entry : ir.statics)
    ++by_module[entry.module].statics;
  for (const EnumIR &entry : ir.enums)
    ++by_module[entry.module].enums;
  for (const RttiClassIR &entry : ir.rtti_classes)
    ++by_module[entry.module].rtti;
  for (ModuleIR &module : ir.modules) {
    const auto it = by_module.find(module.name);
    const Counters empty;
    const Counters &counters = it != by_module.end() ? it->second : empty;
    module.class_count = counters.classes;
    module.field_count = counters.fields;
    module.static_field_count = counters.statics;
    module.enum_count = counters.enums;
    module.rtti_class_count = counters.rtti;
  }

  ir.meta.module_count = static_cast<std::uint32_t>(ir.modules.size());
  ir.meta.export_count = static_cast<std::uint32_t>(ir.exports.size());
  ir.meta.interface_count = static_cast<std::uint32_t>(ir.interfaces.size());
  ir.meta.schema_class_count = static_cast<std::uint32_t>(ir.classes.size());
  ir.meta.schema_field_count = static_cast<std::uint32_t>(ir.fields.size());
  ir.meta.schema_static_field_count =
      static_cast<std::uint32_t>(ir.statics.size());
  ir.meta.schema_enum_count = static_cast<std::uint32_t>(ir.enums.size());
  std::uint32_t enumerators = 0;
  for (const EnumIR &entry : ir.enums)
    enumerators += static_cast<std::uint32_t>(entry.values.size());
  ir.meta.schema_enumerator_count = enumerators;
  ir.meta.rtti_class_count = static_cast<std::uint32_t>(ir.rtti_classes.size());
  ir.meta.build_id = ComputeBuildId(ir);
  ir.meta.schema_hash = ComputeSchemaHash(ir);
}

namespace {

class JsonWriter {
public:
  JsonWriter(std::string &out, bool pretty) : out_(out), pretty_(pretty) {}

  void BeginObject() {
    Prefix();
    out_.push_back('{');
    first_.push_back(true);
    ++depth_;
  }

  void EndObject() {
    const bool empty = first_.back();
    first_.pop_back();
    --depth_;
    if (!empty && pretty_) {
      out_.push_back('\n');
      Indent();
    }
    out_.push_back('}');
  }

  void BeginArray() {
    Prefix();
    out_.push_back('[');
    first_.push_back(true);
    ++depth_;
  }

  void EndArray() {
    const bool empty = first_.back();
    first_.pop_back();
    --depth_;
    if (!empty && pretty_) {
      out_.push_back('\n');
      Indent();
    }
    out_.push_back(']');
  }

  void Key(std::string_view key) {
    Prefix();
    WriteQuoted(key);
    out_.append(pretty_ ? ": " : ":");
    pending_key_ = true;
  }

  void Str(std::string_view value) {
    Prefix();
    WriteQuoted(value);
  }

  void UInt(std::uint64_t value) {
    Prefix();
    char buffer[32];
    const auto result = std::to_chars(buffer, buffer + sizeof(buffer), value);
    out_.append(buffer, result.ptr);
  }

  void Int(std::int64_t value) {
    Prefix();
    char buffer[32];
    const auto result = std::to_chars(buffer, buffer + sizeof(buffer), value);
    out_.append(buffer, result.ptr);
  }

  void Bool(bool value) {
    Prefix();
    out_.append(value ? "true" : "false");
  }

private:
  void Prefix() {
    if (first_.empty())
      return; // root value: no separator, no indentation
    if (pending_key_) {
      // The value that follows a key must not emit a separator or a newline.
      pending_key_ = false;
      return;
    }
    if (!first_.back())
      out_.push_back(',');
    first_.back() = false;
    if (pretty_) {
      out_.push_back('\n');
      Indent();
    }
  }

  void Indent() { out_.append(static_cast<std::size_t>(depth_) * 2, ' '); }

  void WriteQuoted(std::string_view text) {
    static constexpr char kHex[] = "0123456789abcdef";
    out_.push_back('"');
    for (char raw : text) {
      const unsigned char c = static_cast<unsigned char>(raw);
      switch (c) {
      case '"':
        out_.append("\\\"");
        continue;
      case '\\':
        out_.append("\\\\");
        continue;
      case '\b':
        out_.append("\\b");
        continue;
      case '\f':
        out_.append("\\f");
        continue;
      case '\n':
        out_.append("\\n");
        continue;
      case '\r':
        out_.append("\\r");
        continue;
      case '\t':
        out_.append("\\t");
        continue;
      default:
        break;
      }
      if (c < 0x20 || c >= 0x7F) {
        out_.append("\\u00");
        out_.push_back(kHex[(c >> 4) & 0xF]);
        out_.push_back(kHex[c & 0xF]);
      } else {
        out_.push_back(static_cast<char>(c));
      }
    }
    out_.push_back('"');
  }

  std::string &out_;
  bool pretty_;
  std::vector<bool> first_;  // per open container: no element written yet
  bool pending_key_ = false; // a key was just written and awaits its value
  int depth_ = 0;
};

void WriteMeta(JsonWriter &w, const MetaIR &meta) {
  w.BeginObject();
  w.Key("tool");
  w.Str(meta.tool);
  w.Key("tool_version");
  w.Str(meta.tool_version);
  w.Key("format_version");
  w.Int(meta.format_version);
  w.Key("mode");
  w.Str(meta.mode);
  w.Key("scan_root");
  w.Str(meta.scan_root);
  w.Key("module_count");
  w.UInt(meta.module_count);
  w.Key("export_count");
  w.UInt(meta.export_count);
  w.Key("interface_count");
  w.UInt(meta.interface_count);
  w.Key("schema_class_count");
  w.UInt(meta.schema_class_count);
  w.Key("schema_field_count");
  w.UInt(meta.schema_field_count);
  w.Key("schema_static_field_count");
  w.UInt(meta.schema_static_field_count);
  w.Key("schema_enum_count");
  w.UInt(meta.schema_enum_count);
  w.Key("schema_enumerator_count");
  w.UInt(meta.schema_enumerator_count);
  w.Key("rtti_class_count");
  w.UInt(meta.rtti_class_count);
  w.Key("build_id");
  w.Str(meta.build_id);
  w.Key("schema_hash");
  w.Str(meta.schema_hash);
  w.EndObject();
}

void WriteModule(JsonWriter &w, const ModuleIR &module) {
  w.BeginObject();
  w.Key("name");
  w.Str(module.name);
  w.Key("export_name");
  w.Str(module.export_name);
  w.Key("arch");
  w.Str(ToString(module.arch));
  w.Key("machine");
  w.UInt(module.machine);
  w.Key("pe_timestamp");
  w.UInt(module.pe_timestamp);
  w.Key("size_of_image");
  w.UInt(module.size_of_image);
  w.Key("checksum");
  w.UInt(module.checksum);
  w.Key("file_size");
  w.UInt(module.file_size);
  w.Key("export_count");
  w.UInt(module.export_count);
  w.Key("interface_count");
  w.UInt(module.interface_count);
  w.Key("class_count");
  w.UInt(module.class_count);
  w.Key("field_count");
  w.UInt(module.field_count);
  w.Key("static_field_count");
  w.UInt(module.static_field_count);
  w.Key("enum_count");
  w.UInt(module.enum_count);
  w.Key("rtti_class_count");
  w.UInt(module.rtti_class_count);
  w.EndObject();
}

void WriteExport(JsonWriter &w, const ExportIR &entry) {
  w.BeginObject();
  w.Key("module");
  w.Str(entry.module);
  w.Key("name");
  w.Str(entry.name);
  w.Key("ordinal");
  w.UInt(entry.ordinal);
  w.Key("rva");
  w.UInt(entry.rva);
  w.Key("forwarder");
  w.Bool(entry.forwarder);
  if (entry.forwarder) {
    w.Key("forward_target");
    w.Str(entry.forward_target);
  }
  w.EndObject();
}

void WriteInterface(JsonWriter &w, const InterfaceIR &entry) {
  w.BeginObject();
  w.Key("module");
  w.Str(entry.module);
  w.Key("name");
  w.Str(entry.name);
  w.Key("source");
  w.Str(ToString(entry.source));
  w.EndObject();
}

template <typename T>
void WriteStringArray(JsonWriter &w, const char *key,
                      const std::vector<T> &items) {
  if (items.empty())
    return;
  w.Key(key);
  w.BeginArray();
  for (const T &item : items)
    w.Str(item);
  w.EndArray();
}

void WriteClass(JsonWriter &w, const ClassIR &entry) {
  w.BeginObject();
  w.Key("module");
  w.Str(entry.module);
  w.Key("name");
  w.Str(entry.name);
  w.Key("parent");
  w.Str(entry.parent);
  w.Key("size");
  w.UInt(entry.size);
  // Always emitted, even when 0: `alignment` feeds `meta.schema_hash`, so
  // the hashed bytes must be visible in the JSON for two producers to hash
  // equal documents equal. (0 = the dump did not carry it: offline probes
  // and historical live dumps.)
  w.Key("alignment");
  w.UInt(entry.alignment);
  if (entry.layout != ClassLayout::Unknown) {
    w.Key("layout");
    w.Str(ToString(entry.layout));
  }
  if (!entry.bases.empty()) {
    w.Key("bases");
    w.BeginArray();
    for (const BaseClassIR &base : entry.bases) {
      w.BeginObject();
      w.Key("name");
      w.Str(base.name);
      w.Key("offset");
      w.UInt(base.offset);
      w.EndObject();
    }
    w.EndArray();
  }
  WriteStringArray(w, "metadata", entry.metadata);
  w.EndObject();
}

void WriteField(JsonWriter &w, const FieldIR &entry) {
  w.BeginObject();
  w.Key("module");
  w.Str(entry.module);
  w.Key("class");
  w.Str(entry.class_name);
  w.Key("name");
  w.Str(entry.name);
  w.Key("type");
  w.Str(entry.type);
  w.Key("offset");
  w.UInt(entry.offset);
  w.Key("size");
  w.UInt(entry.size);
  WriteStringArray(w, "metadata", entry.metadata);
  w.EndObject();
}

void WriteStaticField(JsonWriter &w, const StaticFieldIR &entry) {
  w.BeginObject();
  w.Key("module");
  w.Str(entry.module);
  w.Key("class");
  w.Str(entry.class_name);
  w.Key("name");
  w.Str(entry.name);
  w.Key("type");
  w.Str(entry.type);
  w.Key("size");
  w.UInt(entry.size);
  WriteStringArray(w, "metadata", entry.metadata);
  w.EndObject();
}

void WriteEnum(JsonWriter &w, const EnumIR &entry) {
  w.BeginObject();
  w.Key("module");
  w.Str(entry.module);
  w.Key("name");
  w.Str(entry.name);
  w.Key("size");
  w.UInt(entry.size);
  w.Key("values");
  w.BeginArray();
  for (const EnumValueIR &value : entry.values) {
    w.BeginObject();
    w.Key("name");
    w.Str(value.name);
    w.Key("value");
    w.Int(value.value);
    w.EndObject();
  }
  w.EndArray();
  WriteStringArray(w, "metadata", entry.metadata);
  w.EndObject();
}

void WriteRttiClass(JsonWriter &w, const RttiClassIR &entry) {
  w.BeginObject();
  w.Key("module");
  w.Str(entry.module);
  w.Key("name");
  w.Str(entry.name);
  w.Key("parent");
  w.Str(entry.parent);
  WriteStringArray(w, "chain", entry.chain);
  if (entry.vtable_rva != 0) {
    w.Key("vtable_rva");
    w.UInt(entry.vtable_rva);
  }
  if (entry.function_count != 0) {
    w.Key("function_count");
    w.UInt(entry.function_count);
  }
  w.EndObject();
}

void WriteGlobal(JsonWriter &w, const GlobalIR &entry) {
  w.BeginObject();
  w.Key("module");
  w.Str(entry.module);
  w.Key("name");
  w.Str(entry.name);
  if (!entry.parent.empty()) {
    w.Key("parent");
    w.Str(entry.parent);
  }
  w.Key("kind");
  w.Str(ToString(entry.kind));
  w.Key("has_schema");
  w.Bool(entry.has_schema);
  if (entry.function_count != 0) {
    w.Key("function_count");
    w.UInt(entry.function_count);
  }
  if (!entry.interface_name.empty()) {
    w.Key("interface");
    w.Str(entry.interface_name);
  }
  w.EndObject();
}

void WriteNetprop(JsonWriter &w, const NetpropIR &entry) {
  w.BeginObject();
  w.Key("module");
  w.Str(entry.module);
  w.Key("table");
  w.Str(entry.table);
  w.Key("name");
  w.Str(entry.name);
  w.Key("type");
  w.Str(entry.type);
  w.Key("offset");
  w.UInt(entry.offset);
  w.Key("flags");
  w.UInt(entry.flags);
  // Required flattened-serializer detail. These keys are always present so a
  // consumer can rely on the shape; the optional keys below appear only when
  // the engine carries a value.
  w.Key("path");
  w.Str(entry.path);
  w.Key("bit_count");
  w.UInt(entry.bit_count);
  w.Key("encode_flags");
  w.UInt(entry.encode_flags);
  w.Key("priority");
  w.UInt(entry.priority);
  w.Key("encoder");
  w.Str(entry.encoder);
  w.Key("user_group");
  w.Str(entry.user_group);
  if (entry.offset_delta != 0) {
    w.Key("offset_delta");
    w.Int(entry.offset_delta);
  }
  if (entry.serializer_version != 0) {
    w.Key("serializer_version");
    w.Int(entry.serializer_version);
  }
  if (!entry.change_callback.empty()) {
    w.Key("change_callback");
    w.Str(entry.change_callback);
  }
  if (entry.change_tag != 0) {
    w.Key("change_tag");
    w.UInt(entry.change_tag);
  }
  if (entry.group_index != 0) {
    w.Key("group_index");
    w.UInt(entry.group_index);
  }
  if (entry.polymorphic_count != 0) {
    w.Key("polymorphic_count");
    w.Int(entry.polymorphic_count);
  }
  w.EndObject();
}

void WriteSlot(JsonWriter &w, const SlotIR &entry) {
  w.BeginObject();
  w.Key("module");
  w.Str(entry.module);
  w.Key("class");
  w.Str(entry.class_name);
  w.Key("name");
  w.Str(entry.name);
  w.Key("index");
  w.UInt(entry.index);
  w.Key("kind");
  w.Str(ToString(entry.kind));
  if (!entry.field.empty()) {
    w.Key("field");
    w.Str(entry.field);
  }
  if (!entry.type.empty()) {
    w.Key("type");
    w.Str(entry.type);
  }
  w.EndObject();
}

void WriteConVar(JsonWriter &w, const ConVarIR &entry) {
  w.BeginObject();
  w.Key("module");
  w.Str(entry.module);
  w.Key("name");
  w.Str(entry.name);
  w.Key("type");
  w.Str(entry.type);
  w.Key("default_value");
  w.Str(entry.default_value);
  w.Key("flags");
  w.UInt(entry.flags);
  w.EndObject();
}

void WriteGameEventEx(JsonWriter &w, const GameEventExIR &entry) {
  w.BeginObject();
  w.Key("name");
  w.Str(entry.name);
  w.Key("id");
  w.UInt(entry.id);
  if (!entry.source.empty()) {
    w.Key("source");
    w.Str(entry.source);
  }
  if (!entry.keys.empty()) {
    w.Key("keys");
    w.BeginArray();
    for (const GameEventKeyIR &key : entry.keys) {
      w.BeginObject();
      w.Key("name");
      w.Str(key.name);
      w.Key("type");
      w.Str(key.type);
      w.EndObject();
    }
    w.EndArray();
  }
  w.EndObject();
}

void WriteResource(JsonWriter &w, const ResourceIR &entry) {
  w.BeginObject();
  w.Key("module");
  w.Str(entry.module);
  w.Key("name");
  w.Str(entry.name);
  w.Key("obtain");
  w.Str(entry.obtain);
  w.Key("evidence");
  w.Str(entry.evidence);
  w.Key("in_dump");
  w.Bool(entry.in_dump);
  w.EndObject();
}

void WriteHud(JsonWriter &w, const HudIR &entry) {
  w.BeginObject();
  w.Key("module");
  w.Str(entry.module);
  w.Key("name");
  w.Str(entry.name);
  w.Key("kind");
  w.Str(entry.kind);
  if (!entry.base.empty()) {
    w.Key("base");
    w.Str(entry.base);
  }
  w.Key("verified");
  w.Bool(entry.verified);
  w.EndObject();
}

void WriteProbe(JsonWriter &w, const ProbeIR &entry) {
  w.BeginObject();
  w.Key("name");
  w.Str(entry.name);
  w.Key("status");
  w.Str(ToString(entry.status));
  w.Key("reason");
  w.Str(entry.reason);
  if (!entry.module.empty()) {
    w.Key("module");
    w.Str(entry.module);
  }
  w.Key("observed");
  w.UInt(entry.observed);
  w.Key("resolved");
  w.UInt(entry.resolved);
  w.Key("skipped");
  w.UInt(entry.skipped);
  if (!entry.anchors.empty()) {
    w.Key("anchors");
    w.BeginArray();
    for (const ProbeAnchorIR &anchor : entry.anchors) {
      w.BeginObject();
      w.Key("module");
      w.Str(anchor.module);
      w.Key("name");
      w.Str(anchor.name);
      w.Key("rva");
      w.UInt(anchor.rva);
      if (anchor.value != 0) {
        w.Key("value");
        w.UInt(anchor.value);
      }
      w.EndObject();
    }
    w.EndArray();
  }
  w.EndObject();
}

void WriteResourceName(JsonWriter &w, const ResourceNameIR &entry) {
  w.BeginObject();
  w.Key("module");
  w.Str(entry.module);
  w.Key("kind");
  w.Str(entry.kind);
  w.Key("name");
  w.Str(entry.name);
  w.EndObject();
}

void WriteFieldRange(JsonWriter &w, const FieldRangeIR &entry) {
  w.BeginObject();
  w.Key("module");
  w.Str(entry.module);
  w.Key("class");
  w.Str(entry.class_name);
  w.Key("field");
  w.Str(entry.field_name);
  w.Key("min");
  w.Str(entry.min_value);
  w.Key("max");
  w.Str(entry.max_value);
  w.Key("typical");
  w.Str(entry.typical_value);
  w.Key("samples");
  w.UInt(entry.samples);
  w.EndObject();
}

void WriteWireBlob(JsonWriter &w, const WireBlobIR &entry) {
  w.BeginObject();
  w.Key("module");
  w.Str(entry.module);
  w.Key("name");
  w.Str(entry.name);
  w.Key("package");
  w.Str(entry.package);
  w.Key("syntax");
  w.Str(entry.syntax);
  w.Key("rva");
  w.UInt(entry.rva);
  w.Key("size");
  w.UInt(entry.size);
  w.Key("message_count");
  w.UInt(entry.message_count);
  w.Key("enum_count");
  w.UInt(entry.enum_count);
  w.Key("service_count");
  w.UInt(entry.service_count);
  w.Key("sha256");
  w.Str(entry.sha256);
  w.Key("data_base64");
  w.Str(entry.data_base64);
  if (!entry.file.empty()) {
    w.Key("file");
    w.Str(entry.file);
  }
  w.EndObject();
}

template <typename T, typename Fn>
void WriteArray(JsonWriter &w, const char *key, const std::vector<T> &items,
                Fn write_one) {
  w.Key(key);
  w.BeginArray();
  for (const T &item : items) {
    write_one(w, item);
  }
  w.EndArray();
}

} // namespace

std::string Serialize(const DumpIR &input, bool pretty) {
  DumpIR ir = input;
  Canonicalize(ir);

  std::string out;
  out.reserve(1u << 16);

  JsonWriter writer(out, pretty);
  writer.BeginObject();
  writer.Key("meta");
  WriteMeta(writer, ir.meta);
  WriteArray(writer, "modules", ir.modules, WriteModule);
  WriteArray(writer, "exports", ir.exports, WriteExport);
  WriteArray(writer, "interfaces", ir.interfaces, WriteInterface);
  WriteArray(writer, "classes", ir.classes, WriteClass);
  WriteArray(writer, "fields", ir.fields, WriteField);
  WriteArray(writer, "statics", ir.statics, WriteStaticField);
  WriteArray(writer, "enums", ir.enums, WriteEnum);
  WriteArray(writer, "rtti_classes", ir.rtti_classes, WriteRttiClass);
  WriteArray(writer, "globals", ir.globals, WriteGlobal);
  WriteArray(writer, "netprops", ir.netprops, WriteNetprop);
  WriteArray(writer, "slots", ir.slots, WriteSlot);
  WriteArray(writer, "convars", ir.convars, WriteConVar);
  WriteArray(writer, "gameevents_ex", ir.gameevents_ex, WriteGameEventEx);
  WriteArray(writer, "resources", ir.resources, WriteResource);
  WriteArray(writer, "huds", ir.huds, WriteHud);
  WriteArray(writer, "probes", ir.probes, WriteProbe);
  WriteArray(writer, "wire", ir.wire, WriteWireBlob);
  WriteArray(writer, "resource_names", ir.resource_names, WriteResourceName);
  WriteArray(writer, "field_ranges", ir.field_ranges, WriteFieldRange);
  writer.EndObject();
  out.push_back('\n');
  return out;
}

bool JsonWellFormed(const std::string &text) {
  int depth = 0;
  bool in_string = false;
  bool escaped = false;
  bool saw_value = false;
  for (char c : text) {
    if (in_string) {
      if (escaped) {
        escaped = false;
      } else if (c == '\\') {
        escaped = true;
      } else if (c == '"') {
        in_string = false;
      }
      continue;
    }
    switch (c) {
    case '"':
      in_string = true;
      saw_value = true;
      break;
    case '{':
    case '[':
      ++depth;
      saw_value = true;
      break;
    case '}':
    case ']':
      --depth;
      if (depth < 0)
        return false;
      break;
    case '\n':
    case '\r':
    case '\t':
    case ' ':
    case ',':
    case ':':
      break;
    default:
      saw_value = true;
      break;
    }
  }
  return !in_string && !escaped && depth == 0 && saw_value;
}

namespace {

bool IsJsonSpace(char c) {
  return c == ' ' || c == '\t' || c == '\n' || c == '\r';
}

// Locates `"key":` and returns the offset of the first value byte.
bool FindKeyValueOffset(const std::string &text, const char *key,
                        std::size_t &value_offset) {
  const std::string needle = std::string("\"") + key + "\"";
  const std::size_t pos = text.find(needle);
  if (pos == std::string::npos)
    return false;
  std::size_t at = pos + needle.size();
  while (at < text.size() && IsJsonSpace(text[at]))
    ++at;
  if (at >= text.size() || text[at] != ':')
    return false;
  ++at;
  while (at < text.size() && IsJsonSpace(text[at]))
    ++at;
  value_offset = at;
  return true;
}

// Reads a plain JSON string constant. The IR writer only emits ASCII-escaped
// strings, and the values validated here are short identifiers.
bool ReadJsonString(const std::string &text, std::size_t offset,
                    std::string &value) {
  value.clear();
  if (offset >= text.size() || text[offset] != '"')
    return false;
  for (std::size_t i = offset + 1; i < text.size(); ++i) {
    const char c = text[i];
    if (c == '\\') {
      if (i + 1 >= text.size())
        return false;
      value.push_back(text[++i]);
      continue;
    }
    if (c == '"')
      return true;
    value.push_back(c);
  }
  return false; // unterminated
}

bool ReadJsonUInt(const std::string &text, std::size_t offset,
                  std::uint32_t &value) {
  std::size_t i = offset;
  std::uint32_t acc = 0;
  bool any = false;
  while (i < text.size() && text[i] >= '0' && text[i] <= '9') {
    acc = acc * 10u + static_cast<std::uint32_t>(text[i] - '0');
    ++i;
    any = true;
  }
  if (!any)
    return false;
  value = acc;
  return true;
}

} // namespace

bool ValidateIrDocument(const std::string &text, IrDocumentInfo &info,
                        std::string &error) {
  info = IrDocumentInfo{};
  error.clear();

  if (text.empty()) {
    error = "IR document is empty";
    return false;
  }
  if (!JsonWellFormed(text)) {
    error = "IR document is not structurally well formed JSON";
    return false;
  }

  static constexpr const char *kRequiredKeys[] = {
      "meta",   "modules", "exports", "interfaces",   "classes",
      "fields", "statics", "enums",   "rtti_classes", "netprops"};
  for (const char *key : kRequiredKeys) {
    const std::string needle = std::string("\"") + key + "\"";
    if (text.find(needle) == std::string::npos) {
      error = std::string("IR is missing the top-level key \"") + key + "\"";
      return false;
    }
  }

  std::size_t at = 0;
  std::uint32_t number = 0;
  if (!FindKeyValueOffset(text, "format_version", at) ||
      !ReadJsonUInt(text, at, number)) {
    error = "IR meta.format_version is missing or not an integer";
    return false;
  }
  info.format_version = static_cast<int>(number);
  if (info.format_version != kIrFormatVersion) {
    error = "IR format version " + std::to_string(info.format_version) +
            " is not supported (expected " + std::to_string(kIrFormatVersion) +
            ")";
    return false;
  }

  if (!FindKeyValueOffset(text, "mode", at) ||
      !ReadJsonString(text, at, info.mode)) {
    error = "IR meta.mode is missing or not a string";
    return false;
  }
  if (info.mode != "live") {
    error = "IR meta.mode is \"" + info.mode +
            "\"; expected \"live\" (offline probe output is not a live dump)";
    return false;
  }

  // Counters are advisory, but a mismatch with the arrays means the file was
  // truncated or produced by a different writer.
  if (FindKeyValueOffset(text, "module_count", at) &&
      ReadJsonUInt(text, at, number)) {
    info.module_count = number;
  }
  if (FindKeyValueOffset(text, "schema_class_count", at) &&
      ReadJsonUInt(text, at, number)) {
    info.schema_class_count = number;
  }
  if (FindKeyValueOffset(text, "schema_field_count", at) &&
      ReadJsonUInt(text, at, number)) {
    info.schema_field_count = number;
  }
  return true;
}

} // namespace fenv
