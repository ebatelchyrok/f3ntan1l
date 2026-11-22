/**
 * fenv-schema worker — engine globals collector (implementation)
 *
 * Acquisition is interface-name only. See the header for the safety rules and
 * `docs/ida_contracts/interfaces.md` §1.1 for the verified `CreateInterface`
 * contract this relies on: a per-module `InterfaceReg` walk, a factory taking
 * no arguments, and a pre-allocated singleton result.
 */
#include "globals_collector.hpp"

#ifndef NOMINMAX
#define NOMINMAX
#endif
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <Windows.h>

#include <cstring>
#include <set>
#include <utility>

#include "seh_memory.hpp"
#include "worker_log.hpp"

namespace fenv::worker {
namespace {

// ---------------------------------------------------------------------------
// Documented acquisition table
//
// Every row is a `(module, CreateInterface token)` pair taken from a committed
// contract. The module argument is load-bearing: `CreateInterface` only answers
// for names registered in its own chain (interfaces.md §1.1). A name that is
// documented as reachable only through another object's `QueryInterface`
// (`ResourceManifestRegistry001`, `ResourceHandleUtils001`) is deliberately
// absent: it can never resolve through this path (interfaces_full.md §8.1/§10).
// ---------------------------------------------------------------------------
constexpr InterfaceSpec kDocumentedInterfaces[] = {
    // schemasystem: interfaces.md §3.1, schema_abi_full.md §4.
    {"schemasystem.dll", "SchemaSystem_001"},
    // tier0: interfaces_full.md §3 (class CCvar). interfaces.md §5.4 marks
    // tier0's export as unverified, so a live run may count `module-absent`.
    {"tier0.dll", "VEngineCvar007"},
    // localize / inputsystem: interfaces_full.md §4, §5.1, §5.2.
    {"localize.dll", "Localize_001"},
    {"inputsystem.dll", "InputSystemVersion001"},
    {"inputsystem.dll", "InputStackSystemVersion001"},
    // particles / panorama: interfaces_full.md §6, §7.
    {"particles.dll", "ParticleSystemMgr003"},
    {"panorama.dll", "PanoramaUIEngine001"},
    // resourcesystem: interfaces_full.md §8.2.
    {"resourcesystem.dll", "ResourceSystem013"},
    // networksystem: interfaces.md §2.2. FlattenedSerializersVersion001 is
    // the one registration verified from an InterfaceReg initializer.
    {"networksystem.dll", "FlattenedSerializersVersion001"},
    {"networksystem.dll", "NetworkSystemVersion001"},
    {"networksystem.dll", "NetworkMessagesVersion001"},
    {"networksystem.dll", "SerializedEntitiesVersion001"},
    // engine2: interfaces.md §2.1. GameResourceServiceClientV001 carries a
    // documented attribution conflict (§5.1); a non-null answer from engine2
    // is runtime proof, a null answer is a counted skip, never a guess.
    {"engine2.dll", "Source2EngineToClient001"},
    {"engine2.dll", "GameResourceServiceClientV001"},
    {"engine2.dll", "NetworkClientService_001"},
    // vscript / navsystem: interfaces.md §2.2. NavSystem001's ownership is
    // UNRESOLVED in the static artifacts; only this module's own chain can
    // resolve it, otherwise it stays a skip.
    {"vscript.dll", "VScriptManager010"},
    {"navsystem.dll", "NavSystem001"},
};

// --- process boundary ------------------------------------------------------

using EngineCreateInterfaceFn = void *(*)(const char *, int *);

// Isolated so MSVC never sees an unwindable object inside `__try` (C2712).
CreateInterfaceStatus
CallCreateInterfaceGuarded(EngineCreateInterfaceFn function, const char *name,
                           void *&out) {
  int error = 0;
  void *instance = nullptr;
  bool faulted = false;
  __try {
    instance = function(name, &error);
  } __except (EXCEPTION_EXECUTE_HANDLER) {
    faulted = true;
  }
  if (faulted) {
    out = nullptr;
    return CreateInterfaceStatus::Faulted;
  }
  if (instance == nullptr) {
    out = nullptr;
    return CreateInterfaceStatus::NotRegistered;
  }
  out = instance;
  return CreateInterfaceStatus::Resolved;
}

CreateInterfaceStatus ProcessCreateInterface(void *, const LoadedModule &module,
                                             const char *name, void *&out) {
  out = nullptr;
  if (module.base == 0 || name == nullptr || *name == '\0')
    return CreateInterfaceStatus::NotRegistered;

  HMODULE handle = reinterpret_cast<HMODULE>(module.base);
  FARPROC procedure = ::GetProcAddress(handle, "CreateInterface");
  if (procedure == nullptr)
    return CreateInterfaceStatus::ExportAbsent;
  return CallCreateInterfaceGuarded(
      reinterpret_cast<EngineCreateInterfaceFn>(procedure), name, out);
}

} // namespace

std::span<const InterfaceSpec> DocumentedInterfaces() {
  return std::span<const InterfaceSpec>(kDocumentedInterfaces);
}

GlobalsHost MakeProcessGlobalsHost() {
  GlobalsHost host;
  host.create_interface = &ProcessCreateInterface;
  host.context = nullptr;
  return host;
}

bool InterfaceSpecsAreValid(std::span<const InterfaceSpec> specs) {
  if (specs.empty())
    return false;
  std::set<std::string> seen;
  for (const InterfaceSpec &spec : specs) {
    if (spec.module == nullptr || spec.name == nullptr)
      return false;
    const std::string module = spec.module;
    const std::string name = spec.name;
    if (module.empty() || name.empty())
      return false;
    if (module.size() <= 4 ||
        module.compare(module.size() - 4, 4, ".dll") != 0) {
      return false;
    }
    for (const char c : module) {
      if (c <= 0x20 || c >= 0x7F)
        return false;
    }
    for (const char c : name) {
      if (c <= 0x20 || c >= 0x7F)
        return false;
    }
    if (!seen.insert(module + "\n" + name).second)
      return false;
  }
  return true;
}

GlobalsCollector::GlobalsCollector(const std::vector<LoadedModule> &modules,
                                   const std::vector<RttiRecord> &rtti,
                                   const SchemaWalker *walker, GlobalsHost host,
                                   std::span<const InterfaceSpec> specs)
    : modules_(modules), rtti_(rtti), walker_(walker), host_(host),
      specs_(specs.begin(), specs.end()) {
  vtables_.reserve(rtti_.size());
  for (const RttiRecord &record : rtti_) {
    if (record.info.vtable_rva == 0 || record.module.empty())
      continue;
    const LoadedModule *module =
        FindLoadedModule(modules_, record.module.c_str());
    if (module == nullptr || module->base == 0 || module->size == 0)
      continue;
    // The scan produced this RVA from the image itself; still bound it so a
    // corrupt record can never index a vtable outside its own module.
    if (record.info.vtable_rva >= module->size)
      continue;
    const std::uintptr_t address = module->base + record.info.vtable_rva;
    if (address < module->base) // uintptr overflow guard
      continue;
    // First record wins: a duplicate RTTI entry must not change the name.
    vtables_.emplace(address, &record.info);
  }
}

const LoadedModule *
GlobalsCollector::ImageContaining(std::uintptr_t address) const {
  if (address < kMinValidAddress)
    return nullptr;
  for (const LoadedModule &module : modules_) {
    if (module.base == 0 || module.size == 0)
      continue;
    if (address >= module.base && address - module.base < module.size)
      return &module;
  }
  return nullptr;
}

void LogGlobalsBegin(int specs, int modules, int rtti, bool host_available) {
  LogLine("globals: begin specs=%d modules=%d rtti=%d host=%d", specs, modules,
          rtti, host_available ? 1 : 0);
}

void LogGlobalsDone(const GlobalsStats &stats) {
  LogLine("globals: done rows=%d specs=%d module_absent=%d export_absent=%d "
          "not_registered=%d host_unavailable=%d faults=%d instance_invalid=%d "
          "instance_outside_image=%d vtable_unreadable=%d "
          "vtable_outside_image=%d rtti_unresolved=%d duplicates=%d",
          stats.rows, stats.specs, stats.module_absent, stats.export_absent,
          stats.not_registered, stats.host_unavailable, stats.faults,
          stats.instance_invalid, stats.instance_outside_image,
          stats.vtable_unreadable, stats.vtable_outside_image,
          stats.rtti_unresolved, stats.duplicate);
}

void GlobalsCollector::Collect(std::vector<fenv::GlobalIR> &out) {
  stats_ = GlobalsStats{};
  std::set<std::pair<std::string, std::string>> seen;

  const auto skip = [](const InterfaceSpec &spec, const char *reason) {
    LogLine("global %s!%s: skip=%s",
            spec.module != nullptr ? spec.module : "<null>",
            spec.name != nullptr ? spec.name : "<null>", reason);
  };

  for (const InterfaceSpec &spec : specs_) {
    ++stats_.specs;
    if (spec.module == nullptr || spec.name == nullptr ||
        *spec.module == '\0' || *spec.name == '\0') {
      ++stats_.not_registered;
      skip(spec, "invalid-spec");
      continue;
    }

    const LoadedModule *module = FindLoadedModule(modules_, spec.module);
    if (module == nullptr) {
      ++stats_.module_absent;
      skip(spec, "module-absent");
      continue;
    }
    if (host_.create_interface == nullptr) {
      ++stats_.host_unavailable;
      skip(spec, "host-unavailable");
      continue;
    }

    void *instance = nullptr;
    switch (
        host_.create_interface(host_.context, *module, spec.name, instance)) {
    case CreateInterfaceStatus::Resolved:
      break;
    case CreateInterfaceStatus::ExportAbsent:
      ++stats_.export_absent;
      skip(spec, "export-absent");
      continue;
    case CreateInterfaceStatus::NotRegistered:
      ++stats_.not_registered;
      skip(spec, "not-registered");
      continue;
    case CreateInterfaceStatus::Faulted:
      ++stats_.faults;
      skip(spec, "factory-fault");
      continue;
    default:
      ++stats_.faults;
      skip(spec, "factory-fault");
      continue;
    }

    const std::uintptr_t address = reinterpret_cast<std::uintptr_t>(instance);
    if (address < kMinValidAddress || (address & 7u) != 0) {
      ++stats_.instance_invalid;
      skip(spec, "instance-invalid");
      continue;
    }

    const LoadedModule *owner = ImageContaining(address);
    if (owner == nullptr) {
      ++stats_.instance_outside_image;
      skip(spec, "instance-outside-image");
      continue;
    }

    std::uintptr_t vtable = 0;
    if (!ReadPtr(address, vtable) || vtable < kMinValidAddress ||
        (vtable & 7u) != 0) {
      ++stats_.vtable_unreadable;
      skip(spec, "vtable-unreadable");
      continue;
    }
    const LoadedModule *vtable_owner = ImageContaining(vtable);
    if (vtable_owner == nullptr) {
      ++stats_.vtable_outside_image;
      skip(spec, "vtable-outside-image");
      continue;
    }

    const auto rtti_it = vtables_.find(vtable);
    if (rtti_it == vtables_.end() || rtti_it->second == nullptr ||
        rtti_it->second->name.empty()) {
      ++stats_.rtti_unresolved;
      // Module-relative RVA only: the log is diagnostic, the IR stays
      // address-free. A miss here means the vtable is a secondary table or
      // the RTTI pass-4 catalog did not reach it.
      LogLine("global %s!%s: skip=rtti-unresolved vtable_module=%s "
              "vtable_rva=0x%X",
              spec.module, spec.name, vtable_owner->name.c_str(),
              static_cast<unsigned>(vtable - vtable_owner->base));
      continue;
    }
    const RttiClass &rtti = *rtti_it->second;

    if (!seen.insert(std::make_pair(owner->name, rtti.name)).second) {
      ++stats_.duplicate;
      skip(spec, "duplicate-identity");
      continue;
    }

    fenv::GlobalIR row;
    row.module = owner->name;
    row.name = rtti.name;
    row.parent = rtti.parent;
    row.kind = fenv::GlobalKind::Pointer;
    row.has_schema =
        walker_ != nullptr && walker_->HasClass(row.module, row.name);
    row.function_count = rtti.function_count;
    row.interface_name = spec.name;
    out.push_back(std::move(row));
    ++stats_.rows;

    LogLine("global %s!%s -> %s.%s (parent=%s slots=%u schema=%d)", spec.module,
            spec.name, owner->name.c_str(), rtti.name.c_str(),
            rtti.parent.c_str(), static_cast<unsigned>(rtti.function_count),
            row.has_schema ? 1 : 0);
  }
}

} // namespace fenv::worker
