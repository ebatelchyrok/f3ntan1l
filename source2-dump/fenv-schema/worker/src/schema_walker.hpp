/**
 * fenv-schema worker — live SchemaSystem walker
 *
 * Ported from the proven dezlock-dump walker (`src/schema-manager.cpp`) with
 * the same probes, validators and SEH discipline, but emitting the project's
 * own IR types instead of the dezlock JSON shape.
 *
 * Acquisition contract (docs/ida_findings.md):
 *   - `CreateInterface("SchemaSystem_001")` from schemasystem.dll;
 *   - `CSchemaSystem::vtable[13]`  -> find type scope for a module name;
 *   - `CSchemaSystemTypeScope::vtable[2]` -> find a declared class by name;
 *   - `CSchemaType::vtable[3]` -> byte size of a field type.
 *
 * `InstallSchemaBindings` is a module-registration entry point, not an
 * enumerator, and is never called.
 *
 * The vtable indices are a probed contract for one engine build, not a
 * permanent ABI: they must be re-verified against `docs/ida_findings.md`
 * whenever schemasystem.dll changes.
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

// Probed vtable slots (see header comment).
inline constexpr std::size_t kSchemaSystemFindTypeScopeSlot = 13;
inline constexpr std::size_t kTypeScopeFindDeclaredClassSlot = 2;
inline constexpr std::size_t kSchemaTypeGetSizesSlot = 3;

// CSchemaSystemTypeScope layout facts used by the walker.
inline constexpr std::uintptr_t kTypeScopeNameOffset = 0x08; // m_szName[256]
inline constexpr std::uintptr_t kTypeScopeClassHashOffset =
    0x0560; // CUtlTSHash

// CUtlTSHash V2 geometry (Win x64).
inline constexpr int kHashBucketCount = 256;
inline constexpr std::uintptr_t kHashBucketStride = 0x18;
inline constexpr std::uintptr_t kHashFrameDataOffset = 0x10; // m_Data
inline constexpr std::uintptr_t kHashFrameNextOffset = 0x08; // m_pNext

// Element strides of the schema records (see schema-manager.cpp comments).
inline constexpr std::uintptr_t kClassFieldStride = 0x20;
inline constexpr std::uintptr_t kBaseClassStride = 0x10;
inline constexpr std::uintptr_t kMetadataEntryStride = 0x10;
inline constexpr std::uintptr_t kEnumeratorStride = 0x20;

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
  ClassLayout layout = ClassLayout::Unknown;
  std::vector<WalkField> fields;
  std::vector<WalkField> static_fields;
  std::vector<WalkBase> bases;
  std::vector<std::string> metadata;
};

struct WalkEnum {
  std::string module;
  std::string name;
  std::int8_t size = 0;
  std::vector<EnumValueIR> values;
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

  // Single-record resolvers (layout detection, fields, bases, statics,
  // metadata).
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
  std::unordered_map<std::string, std::size_t> class_index_;
  std::unordered_map<std::string, std::size_t> enum_index_;
};

} // namespace fenv::worker

#endif // FENV_WORKER_SCHEMA_WALKER_HPP
