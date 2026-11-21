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

  std::sort(ir.netprops.begin(), ir.netprops.end(),
            [](const NetpropIR &a, const NetpropIR &b) {
              return std::tie(a.module, a.table, a.offset, a.name) <
                     std::tie(b.module, b.table, b.offset, b.name);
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
  WriteArray(writer, "netprops", ir.netprops, WriteNetprop);
  writer.EndObject();
  out.push_back('\n');
  return out;
}

} // namespace fenv
