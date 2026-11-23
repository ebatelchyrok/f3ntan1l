#include "engine_bridge.hpp"

#include <Windows.h>

#include <cstdio>
#include <cstring>
#include <mutex>

namespace host::engine {

namespace {

// ---------------------------------------------------------------------------
// P0 spec table.
//
// Module ownership and version strings come from the project's own dumper
// inputs (dota2dumped `hpp/interfaces.hpp`, mirrored in
// sdk/include/dota/generated/engine_interfaces.gen.hpp) and from
// docs/ida_findings.md. Nothing else is pinned here: no RVAs, no vtable
// indices, no field offsets.
//
// `versions` is a ladder, primary first. A rung other than the first is only
// reported as `ResolvedFallbackVersion`, because a different version means a
// different vtable layout for the caller to verify.
//
// GameResourceServiceClientV001 is registered by engine2.dll (dumper RVA
// 0x61D6D0 in that module). docs/ida_findings.md also lists the name as a
// string in resourcesystem.dll; the registration module is what matters for
// CreateInterface, so engine2.dll is the spec.
// ---------------------------------------------------------------------------
struct InterfaceSpec {
  dota::InterfaceId id;
  const char *module;
  const char *versions[4];
  bool probe_vtable;
};

constexpr InterfaceSpec kSpecs[] = {
    {dota::InterfaceId::schemasystem_dll_SchemaSystem_001,
     "schemasystem.dll",
     {"SchemaSystem_001"},
     true},
    {dota::InterfaceId::tier0_dll_VEngineCvar007,
     "tier0.dll",
     {"VEngineCvar007"},
     true},
    {dota::InterfaceId::engine2_dll_Source2EngineToClient001,
     "engine2.dll",
     {"Source2EngineToClient001"},
     true},
    {dota::InterfaceId::engine2_dll_GameResourceServiceClientV001,
     "engine2.dll",
     {"GameResourceServiceClientV001"},
     true},
    {dota::InterfaceId::localize_dll_Localize_001,
     "localize.dll",
     {"Localize_001"},
     true},
    {dota::InterfaceId::inputsystem_dll_InputSystemVersion001,
     "inputsystem.dll",
     {"InputSystemVersion001"},
     true},
    {dota::InterfaceId::engine2_dll_NetworkClientService_001,
     "engine2.dll",
     {"NetworkClientService_001"},
     true},
    // Particle create chain (interfaces_full.md §6: slots 14/16/17 CALLABLE).
    {dota::InterfaceId::particles_dll_ParticleSystemMgr003,
     "particles.dll",
     {"ParticleSystemMgr003"},
     true},
    // Resource system; QueryInterface (slot 2) reaches the manifest registry
    // (interfaces_full.md §8).
    {dota::InterfaceId::resourcesystem_dll_ResourceSystem013,
     "resourcesystem.dll",
     {"ResourceSystem013"},
     true},
};

constexpr size_t kSpecCount = sizeof(kSpecs) / sizeof(kSpecs[0]);
constexpr size_t kMaxModuleCache = 8;
constexpr uint32_t kRetryIntervalTicks = 600; // ~10 s at 60 Hz

// ---------------------------------------------------------------------------
// Win32 provider (default). All of these are noexcept and allocation-free.
// ---------------------------------------------------------------------------

bool SameOwnerModule(const void *ptr, void *module) noexcept {
  if (!ptr || !module)
    return false;
  HMODULE owner = nullptr;
  if (!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                              GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                          reinterpret_cast<LPCWSTR>(const_cast<void *>(ptr)),
                          &owner))
    return false;
  return reinterpret_cast<void *>(owner) == module;
}

void *WinGetModule(const char *module_name) noexcept {
  if (!module_name || !*module_name)
    return nullptr;
  return reinterpret_cast<void *>(GetModuleHandleA(module_name));
}

void *WinGetExport(void *module, const char *proc_name) noexcept {
  if (!module || !proc_name || !*proc_name)
    return nullptr;
  return reinterpret_cast<void *>(
      GetProcAddress(static_cast<HMODULE>(module), proc_name));
}

// [ptr, ptr + size) must stay inside the image of `module`. Checked by asking
// the loader which module owns both ends of the range; no psapi dependency and
// no assumption about the module base.
bool WinModuleContains(void *module, const void *ptr, size_t size) noexcept {
  if (!module || !ptr || size == 0)
    return false;
  const uintptr_t begin = reinterpret_cast<uintptr_t>(ptr);
  const uintptr_t last = begin + (size - 1);
  if (last < begin)
    return false;
  return SameOwnerModule(ptr, module) &&
         SameOwnerModule(reinterpret_cast<const void *>(last), module);
}

bool WinIsExecutable(const void *ptr, size_t size) noexcept {
  if (!ptr || size == 0)
    return false;
  MEMORY_BASIC_INFORMATION mbi{};
  if (VirtualQuery(ptr, &mbi, sizeof(mbi)) == 0)
    return false;
  if (mbi.State != MEM_COMMIT)
    return false;
  if ((mbi.Protect & (PAGE_GUARD | PAGE_NOACCESS)) != 0)
    return false;
  const DWORD protect = mbi.Protect & 0xFF;
  if (protect != PAGE_EXECUTE && protect != PAGE_EXECUTE_READ &&
      protect != PAGE_EXECUTE_READWRITE && protect != PAGE_EXECUTE_WRITECOPY)
    return false;
  const uintptr_t start = reinterpret_cast<uintptr_t>(mbi.BaseAddress);
  const uintptr_t addr = reinterpret_cast<uintptr_t>(ptr);
  if (addr < start)
    return false;
  return size <= start + mbi.RegionSize - addr;
}

void ReportShapeMismatch(const char *module) noexcept {
  char msg[160]{};
  std::snprintf(msg, sizeof(msg),
                "[Fentanyl] engine: vtable shape mismatch for %s\n",
                module ? module : "?");
  OutputDebugStringA(msg);
}

// ---------------------------------------------------------------------------
// State. Everything is guarded by g_mtx; the class itself owns no storage.
// ---------------------------------------------------------------------------

struct SlotState {
  InterfaceEntry entry{};
  uint32_t next_retry_tick = 0;
  bool warned_shape = false;
  const char *const *ladder = nullptr;
  size_t ladder_count = 0;
};

struct ModuleCacheEntry {
  const char *name = nullptr;
  void *module = nullptr;
  void *create_interface = nullptr;
  bool looked_up = false;
};

std::mutex g_mtx;
SlotState g_slots[kSpecCount];
ModuleCacheEntry g_module_cache[kMaxModuleCache];
size_t g_module_cache_count = 0;
BridgeHost g_bridge_host{};
bool g_bridge_host_installed = false;
uint32_t g_last_tick = 0;

void *BridgeGetModule(const char *module_name) noexcept {
  return g_bridge_host_installed && g_bridge_host.get_module
             ? g_bridge_host.get_module(module_name)
             : WinGetModule(module_name);
}

void *BridgeGetExport(void *module, const char *proc_name) noexcept {
  return g_bridge_host_installed && g_bridge_host.get_export
             ? g_bridge_host.get_export(module, proc_name)
             : WinGetExport(module, proc_name);
}

bool BridgeModuleContains(void *module, const void *ptr, size_t size) noexcept {
  return g_bridge_host_installed && g_bridge_host.module_contains
             ? g_bridge_host.module_contains(module, ptr, size)
             : WinModuleContains(module, ptr, size);
}

bool BridgeIsExecutable(const void *ptr, size_t size) noexcept {
  return g_bridge_host_installed && g_bridge_host.is_executable
             ? g_bridge_host.is_executable(ptr, size)
             : WinIsExecutable(ptr, size);
}

// Cached `CreateInterface` per module. The module handle is re-read on every
// call (cheap loader lookup) so a module that was missing at the first attempt
// can be picked up later; the export lookup is skipped while the handle is
// unchanged.
struct ModuleHandles {
  void *module = nullptr;
  void *create_interface = nullptr;
};

ModuleCacheEntry *FindModuleCacheLocked(const char *module_name) noexcept {
  for (size_t i = 0; i < g_module_cache_count; ++i) {
    if (g_module_cache[i].name &&
        std::strcmp(g_module_cache[i].name, module_name) == 0)
      return &g_module_cache[i];
  }
  if (g_module_cache_count < kMaxModuleCache) {
    ModuleCacheEntry &entry = g_module_cache[g_module_cache_count++];
    entry.name = module_name;
    return &entry;
  }
  return nullptr;
}

ModuleHandles ResolveModuleLocked(const char *module_name) noexcept {
  ModuleHandles handles{};
  handles.module = BridgeGetModule(module_name);
  if (!handles.module)
    return handles;

  ModuleCacheEntry *cached = FindModuleCacheLocked(module_name);
  if (cached && cached->looked_up && cached->module == handles.module) {
    handles.create_interface = cached->create_interface;
    return handles;
  }

  handles.create_interface = BridgeGetExport(handles.module, "CreateInterface");
  if (cached) {
    cached->module = handles.module;
    cached->create_interface = handles.create_interface;
    cached->looked_up = true;
  }
  return handles;
}

// ---------------------------------------------------------------------------
// SEH islands. Each one lives in its own function with only POD locals so it
// can use __try under /EHsc.
// ---------------------------------------------------------------------------

struct CreateCall {
  void *ptr = nullptr;
  int error = 0;
  bool faulted = false;
};

CreateCall CallCreateInterface(void *create_interface,
                               const char *name) noexcept {
  CreateCall call{};
  if (!create_interface || !name || !*name) {
    call.faulted = true;
    return call;
  }
  using CreateInterfaceFn = void *(*)(const char *, int *);
  const auto fn = reinterpret_cast<CreateInterfaceFn>(create_interface);
  __try {
    call.ptr = fn(name, &call.error);
  } __except (EXCEPTION_EXECUTE_HANDLER) {
    call.ptr = nullptr;
    call.faulted = true;
  }
  return call;
}

struct VtableProbe {
  bool read_ok = false;
  void *vtable = nullptr;
  void *slot0 = nullptr;
};

VtableProbe ProbeVtable(void *iface) noexcept {
  VtableProbe probe{};
  __try {
    probe.vtable = *static_cast<void **>(iface);
    if (probe.vtable)
      probe.slot0 = *static_cast<void **>(probe.vtable);
    probe.read_ok = true;
  } __except (EXCEPTION_EXECUTE_HANDLER) {
    probe.read_ok = false;
  }
  return probe;
}

// ---------------------------------------------------------------------------
// Resolver core.
// ---------------------------------------------------------------------------

Status ResolveLocked(size_t index, uint32_t tick_count) noexcept {
  SlotState &slot = g_slots[index];
  if (IsResolved(slot.entry.status))
    return slot.entry.status;

  const InterfaceSpec &spec = kSpecs[index];
  slot.entry.module = spec.module;
  slot.entry.ptr = nullptr;
  slot.entry.version = nullptr;
  ++slot.entry.attempts;

  const ModuleHandles handles = ResolveModuleLocked(spec.module);
  if (!handles.module) {
    slot.entry.status = Status::ModuleMissing;
    slot.next_retry_tick = tick_count + kRetryIntervalTicks;
    return slot.entry.status;
  }
  if (!handles.create_interface) {
    slot.entry.status = Status::ExportMissing;
    slot.next_retry_tick = tick_count + kRetryIntervalTicks;
    return slot.entry.status;
  }

  const char *const *versions = spec.versions;
  size_t version_count = EngineInterfaces::SpecVersionCount(index);
  if (slot.ladder && slot.ladder_count > 0) {
    versions = slot.ladder;
    version_count = slot.ladder_count;
  }

  Status failure = Status::NotFound;
  for (size_t rung = 0; rung < version_count; ++rung) {
    const char *name = versions[rung];
    if (!name || !*name)
      break;

    const CreateCall call = CallCreateInterface(handles.create_interface, name);
    if (call.faulted) {
      failure = Status::CreateFaulted;
      continue;
    }
    if (!call.ptr) {
      failure = Status::NotFound;
      continue;
    }
    if (!BridgeModuleContains(handles.module, call.ptr, 1)) {
      failure = Status::BadPointer;
      continue;
    }
    if (spec.probe_vtable) {
      const VtableProbe probe = ProbeVtable(call.ptr);
      if (!probe.read_ok || !probe.vtable || !probe.slot0 ||
          !BridgeModuleContains(handles.module, probe.vtable, 1) ||
          !BridgeIsExecutable(probe.slot0, 1)) {
        failure = Status::ShapeMismatch;
        if (!slot.warned_shape) {
          slot.warned_shape = true;
          ReportShapeMismatch(spec.module);
        }
        continue;
      }
    }

    slot.entry.ptr = call.ptr;
    slot.entry.version = name;
    slot.entry.status =
        rung == 0 ? Status::Resolved : Status::ResolvedFallbackVersion;
    slot.next_retry_tick = 0;
    return slot.entry.status;
  }

  slot.entry.status = failure;
  slot.next_retry_tick = tick_count + kRetryIntervalTicks;
  return slot.entry.status;
}

} // namespace

// ---------------------------------------------------------------------------
// Public surface.
// ---------------------------------------------------------------------------

const char *StatusName(Status status) noexcept {
  switch (status) {
  case Status::NeverAttempted:
    return "NeverAttempted";
  case Status::Resolved:
    return "Resolved";
  case Status::ResolvedFallbackVersion:
    return "ResolvedFallbackVersion";
  case Status::UnknownInterface:
    return "UnknownInterface";
  case Status::ModuleMissing:
    return "ModuleMissing";
  case Status::ExportMissing:
    return "ExportMissing";
  case Status::NotFound:
    return "NotFound";
  case Status::CreateFaulted:
    return "CreateFaulted";
  case Status::BadPointer:
    return "BadPointer";
  case Status::ShapeMismatch:
    return "ShapeMismatch";
  }
  return "Unknown";
}

bool IsResolved(Status status) noexcept {
  return status == Status::Resolved ||
         status == Status::ResolvedFallbackVersion;
}

EngineInterfaces &EngineInterfaces::Get() noexcept {
  static EngineInterfaces instance;
  return instance;
}

Status EngineInterfaces::Resolve(dota::InterfaceId id) noexcept {
  const int index = SpecIndexOf(id);
  if (index < 0)
    return Status::UnknownInterface;
  std::lock_guard<std::mutex> lock(g_mtx);
  return ResolveLocked(static_cast<size_t>(index), g_last_tick);
}

void EngineInterfaces::ResolveAllPending(uint32_t tick_count) noexcept {
  std::lock_guard<std::mutex> lock(g_mtx);
  g_last_tick = tick_count;
  for (size_t i = 0; i < kSpecCount; ++i) {
    SlotState &slot = g_slots[i];
    if (IsResolved(slot.entry.status))
      continue;
    if (slot.entry.attempts > 0 &&
        static_cast<int32_t>(tick_count - slot.next_retry_tick) < 0)
      continue;
    (void)ResolveLocked(i, tick_count);
  }
}

Status EngineInterfaces::GetStatus(dota::InterfaceId id) noexcept {
  const int index = SpecIndexOf(id);
  if (index < 0)
    return Status::UnknownInterface;
  std::lock_guard<std::mutex> lock(g_mtx);
  return g_slots[static_cast<size_t>(index)].entry.status;
}

bool EngineInterfaces::TryGet(dota::InterfaceId id,
                              InterfaceEntry &out) noexcept {
  const int index = SpecIndexOf(id);
  if (index < 0)
    return false;
  std::lock_guard<std::mutex> lock(g_mtx);
  out = g_slots[static_cast<size_t>(index)].entry;
  return true;
}

namespace {

// FNV-1a of the version string, matching dota::Hash and the generated
// engine_interfaces.gen.hpp descriptors. No hash constants are stored here.
int SpecIndexByHash(uint32_t interface_hash) noexcept {
  if (interface_hash == 0)
    return -1;
  for (size_t i = 0; i < kSpecCount; ++i) {
    for (size_t v = 0; v < sizeof(kSpecs[i].versions) /
                                sizeof(kSpecs[i].versions[0]);
         ++v) {
      const char *version = kSpecs[i].versions[v];
      if (!version)
        break;
      if (dota::Hash(version) == interface_hash)
        return static_cast<int>(i);
    }
  }
  return -1;
}

} // namespace

Status EngineInterfaces::ResolveByHash(uint32_t interface_hash) noexcept {
  const int index = SpecIndexByHash(interface_hash);
  if (index < 0)
    return Status::UnknownInterface;
  std::lock_guard<std::mutex> lock(g_mtx);
  return ResolveLocked(static_cast<size_t>(index), g_last_tick);
}

Status EngineInterfaces::GetStatusByHash(uint32_t interface_hash) noexcept {
  const int index = SpecIndexByHash(interface_hash);
  if (index < 0)
    return Status::UnknownInterface;
  std::lock_guard<std::mutex> lock(g_mtx);
  return g_slots[static_cast<size_t>(index)].entry.status;
}

bool EngineInterfaces::TryGetByHash(uint32_t interface_hash,
                                    InterfaceEntry &out) noexcept {
  const int index = SpecIndexByHash(interface_hash);
  if (index < 0)
    return false;
  std::lock_guard<std::mutex> lock(g_mtx);
  out = g_slots[static_cast<size_t>(index)].entry;
  return true;
}

size_t EngineInterfaces::SpecCount() noexcept { return kSpecCount; }

dota::InterfaceId EngineInterfaces::SpecId(size_t index) noexcept {
  if (index >= kSpecCount)
    return static_cast<dota::InterfaceId>(0);
  return kSpecs[index].id;
}

const char *EngineInterfaces::SpecModule(size_t index) noexcept {
  if (index >= kSpecCount)
    return nullptr;
  return kSpecs[index].module;
}

size_t EngineInterfaces::SpecVersionCount(size_t index) noexcept {
  if (index >= kSpecCount)
    return 0;
  const size_t capacity =
      sizeof(kSpecs[index].versions) / sizeof(kSpecs[index].versions[0]);
  size_t count = 0;
  while (count < capacity && kSpecs[index].versions[count])
    ++count;
  return count;
}

const char *EngineInterfaces::SpecVersion(size_t index,
                                          size_t version_index) noexcept {
  const size_t count = SpecVersionCount(index);
  if (version_index >= count)
    return nullptr;
  return kSpecs[index].versions[version_index];
}

int EngineInterfaces::SpecIndexOf(dota::InterfaceId id) noexcept {
  for (size_t i = 0; i < kSpecCount; ++i) {
    if (kSpecs[i].id == id)
      return static_cast<int>(i);
  }
  return -1;
}

void EngineInterfaces::SetBridgeHostForTests(
    const BridgeHost *bridge_host) noexcept {
  std::lock_guard<std::mutex> lock(g_mtx);
  // The cache may hold handles/export addresses produced by the previous
  // provider; drop it on every switch.
  g_module_cache_count = 0;
  for (size_t i = 0; i < kMaxModuleCache; ++i)
    g_module_cache[i] = ModuleCacheEntry{};
  if (!bridge_host) {
    g_bridge_host = BridgeHost{};
    g_bridge_host_installed = false;
    return;
  }
  g_bridge_host = *bridge_host;
  g_bridge_host_installed = true;
}

bool EngineInterfaces::SetLadderForTests(dota::InterfaceId id,
                                         const char *const *versions,
                                         size_t count) noexcept {
  const int index = SpecIndexOf(id);
  if (index < 0)
    return false;
  std::lock_guard<std::mutex> lock(g_mtx);
  SlotState &slot = g_slots[static_cast<size_t>(index)];
  if (!versions || count == 0) {
    slot.ladder = nullptr;
    slot.ladder_count = 0;
    return true;
  }
  if (count > 8)
    count = 8;
  slot.ladder = versions;
  slot.ladder_count = count;
  slot.entry.status = Status::NeverAttempted;
  slot.entry.ptr = nullptr;
  slot.entry.version = nullptr;
  slot.entry.attempts = 0;
  slot.warned_shape = false;
  slot.next_retry_tick = 0;
  return true;
}

void EngineInterfaces::ResetForTests() noexcept {
  std::lock_guard<std::mutex> lock(g_mtx);
  for (size_t i = 0; i < kSpecCount; ++i)
    g_slots[i] = SlotState{};
  for (size_t i = 0; i < kMaxModuleCache; ++i)
    g_module_cache[i] = ModuleCacheEntry{};
  g_module_cache_count = 0;
  g_bridge_host = BridgeHost{};
  g_bridge_host_installed = false;
  g_last_tick = 0;
}

} // namespace host::engine
