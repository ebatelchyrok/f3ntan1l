/**
 * fenv-schema worker — IR assembly (implementation)
 */
#include "ir_builder.hpp"

#include <algorithm>
#include <set>

namespace fenv::worker {

void BuildDumpIR(const SchemaWalker &walker,
                 const std::vector<RttiRecord> &rtti, DumpIR &out) {
  out = DumpIR{};
  out.meta.mode = "live";

  std::set<std::string> module_names;
  for (const std::string &name : walker.modules())
    module_names.insert(name);

  for (const WalkClass &walked : walker.classes()) {
    module_names.insert(walked.module);
    ClassIR entry;
    entry.module = walked.module;
    entry.name = walked.name;
    entry.size = walked.size > 0 ? static_cast<std::uint32_t>(walked.size) : 0;
    entry.layout = walked.layout;
    if (!walked.bases.empty())
      entry.parent = walked.bases.front().name;
    entry.bases.reserve(walked.bases.size());
    for (const WalkBase &base : walked.bases) {
      entry.bases.push_back(BaseClassIR{
          base.name,
          base.offset > 0 ? static_cast<std::uint32_t>(base.offset) : 0});
    }
    entry.metadata = walked.metadata;
    out.classes.push_back(std::move(entry));

    out.fields.reserve(out.fields.size() + walked.fields.size());
    for (const WalkField &field : walked.fields) {
      FieldIR row;
      row.module = walked.module;
      row.class_name = walked.name;
      row.name = field.name;
      row.type = field.type;
      row.offset =
          field.offset > 0 ? static_cast<std::uint32_t>(field.offset) : 0;
      row.size = field.size > 0 ? static_cast<std::uint32_t>(field.size) : 0;
      row.metadata = field.metadata;
      out.fields.push_back(std::move(row));
    }

    out.statics.reserve(out.statics.size() + walked.static_fields.size());
    for (const WalkField &field : walked.static_fields) {
      StaticFieldIR row;
      row.module = walked.module;
      row.class_name = walked.name;
      row.name = field.name;
      row.type = field.type;
      row.size = field.size > 0 ? static_cast<std::uint32_t>(field.size) : 0;
      row.metadata = field.metadata;
      out.statics.push_back(std::move(row));
    }
  }

  for (const WalkEnum &walked : walker.enums()) {
    module_names.insert(walked.module);
    EnumIR entry;
    entry.module = walked.module;
    entry.name = walked.name;
    entry.size = walked.size > 0 ? static_cast<std::uint8_t>(walked.size) : 0;
    entry.values = walked.values;
    out.enums.push_back(std::move(entry));
  }

  out.rtti_classes.reserve(rtti.size());
  for (const RttiRecord &record : rtti) {
    RttiClassIR entry;
    entry.module = record.module;
    entry.name = record.info.name;
    entry.parent = record.info.parent;
    entry.chain = record.info.chain;
    entry.vtable_rva = record.info.vtable_rva;
    entry.function_count = record.info.function_count;
    out.rtti_classes.push_back(std::move(entry));
    module_names.insert(record.module);
  }

  out.modules.reserve(module_names.size());
  for (const std::string &name : module_names) {
    ModuleIR module;
    module.name = name;
    out.modules.push_back(std::move(module));
  }
}

} // namespace fenv::worker
