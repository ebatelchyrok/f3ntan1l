/**
 * fenv-schema worker — live SchemaSystem walker
 *
 * Consumes the schema ABI verified in `docs/ida_contracts/schema_abi_full.md`
 * (schemasystem.dll, sha256 ff7f00c3…777d). All engine offsets live in
 * `schema_abi.hpp`; this walker has one `SchemaClassInfoData_t` layout and does
 * not probe for a second one.
 *
 * Acquisition contract (contract §2.1, §3.2, §8.2):
 *   - `CreateInterface("SchemaSystem_001")` from schemasystem.dll;
 *   - `CSchemaSystem::vtable[13]`  -> find type scope for a module name;
 *   - `CSchemaSystemTypeScope::vtable[2]` -> find a declared class by name;
 *   - `CSchemaType::vtable[3]` -> byte size of a field type.
 *
 * `InstallSchemaBindings` is a module-registration entry point, not an
 * enumerator, and is never called.
 *
 * The vtable indices are a contract for one engine build, not a permanent ABI:
 * they must be re-verified against the contract document whenever
 * schemasystem.dll changes.
 */
#pragma once
#ifndef FENV_WORKER_SCHEMA_WALKER_HPP
#define FENV_WORKER_SCHEMA_WALKER_HPP

#include <cstdint>
#include <string>
#include <unordered_map>
#include <vector>

#include "fenv/ir.hpp"

namespace fenv::worker {

// Walker output records. Engine offsets and record strides live in
// schema_abi.hpp; only what the walker emits is declared here.

struct WalkField {
  std::string name;
  std::string type;
  std::int32_t offset = 0;
  std::int32_t size = 0;
  std::vector<std::string> metadata;
};

struct WalkBase {
  std::string name;
  std::int32_t offset = 0;       // offset of the base inside the derived class
  std::uintptr_t class_info = 0; // raw CSchemaClassInfo* for discovery
};

struct WalkClass {
  std::string module;
  std::string name;
  std::int32_t size = 0;
  // Engine `m_nAlign` (SchemaClassInfoData_t +0x28); 0 when unreadable.
  std::int32_t align = 0;
  // The verified ABI has exactly one class-info layout (§4.4); the label is
  // kept because IR v1 serialises it and is always `Current` for live rows.
  ClassLayout layout = ClassLayout::Unknown;
  std::vector<WalkField> fields;
  std::vector<WalkBase> bases;
  std::vector<std::string> metadata; // class static-metadata entry names
};

struct WalkEnum {
  std::string module;
  std::string name;
  std::int8_t size = 0;
  std::vector<EnumValueIR> values;
  std::vector<std::string> metadata; // enum static-metadata entry names
};

class SchemaWalker {
public:
  explicit SchemaWalker(void *schema_system);

  bool Ready() const { return schema_system_ != nullptr; }
  void *schema_system() const { return schema_system_; }

  // Enumerates every loaded module that has a matching type scope and walks it.
  // Returns the number of modules that yielded classes or enums.
  int WalkAllModules();

  // Walks one type scope. Public so the self-test can drive a synthetic scope
  // without the game process. Returns true when at least one class or enum was
  // resolved.
  bool WalkScope(void *type_scope, const char *module_name);

  // Single-record resolvers (fields, bases, class/enum metadata).
  bool ResolveClass(void *class_info, const char *module_name,
                    WalkClass &out) const;
  bool ResolveEnum(void *enum_info, const char *module_name,
                   WalkEnum &out) const;

  // Vtable-backed lookups. Returns nullptr when the engine call faults or the
  // object is not present.
  void *FindTypeScope(const char *module) const;
  void *FindDeclaredClass(void *type_scope, const char *class_name) const;

  const std::vector<WalkClass> &classes() const { return classes_; }
  const std::vector<WalkEnum> &enums() const { return enums_; }
  const std::vector<std::string> &modules() const { return modules_; }

  // P0 probe (§0) skips counted so far: records rejected fail-closed by
  // `schema_probe.hpp` instead of being emitted with fallback values.
  int probe_skips() const { return probe_skips_; }

  bool HasClass(const std::string &module, const std::string &name) const;
  const WalkClass *FindClass(const std::string &module,
                             const std::string &name) const;

private:
  bool EnumerateClasses(void *type_scope, const char *module_name);
  bool EnumerateEnums(void *type_scope, const char *module_name);
  void InsertClass(const std::string &module, const std::string &key_name,
                   WalkClass &&value);
  void InsertEnum(const std::string &module, WalkEnum &&value);

  void *schema_system_ = nullptr;
  std::vector<WalkClass> classes_;
  std::vector<WalkEnum> enums_;
  std::vector<std::string> modules_;
  // Fail-closed P0 probe skips (mutable: ResolveClass is const).
  mutable int probe_skips_ = 0;
  std::unordered_map<std::string, std::size_t> class_index_;
  std::unordered_map<std::string, std::size_t> enum_index_;
};

} // namespace fenv::worker

#endif // FENV_WORKER_SCHEMA_WALKER_HPP
