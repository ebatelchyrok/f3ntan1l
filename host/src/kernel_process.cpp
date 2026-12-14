// SAM-159 [B0-5]: kernel object manager, load error texts, audit mapping.
//
// Host-only translation unit. All plugin-owned resources (subscriptions,
// menu widgets, net intercepts, unsafe hooks, services, heap) are tracked in
// one table keyed by owner module_id; the single unload path closes the whole
// table so a leaked handle is impossible by construction. Closers run WITHOUT
// the manager lock held (subsystems take their own locks).

#include "host_core.hpp"
#include "kernel_process.hpp"
#include "schema_bridge_internal.hpp"
#include "unsafe_ops.hpp"

#include <cstdio>
#include <cstring>
#include <mutex>
#include <string>
#include <unordered_map>
#include <vector>

namespace host {

namespace {

struct KernelObjectEntry {
  KernelObjectType type = KernelObjectType::Timer;
  uint32_t refs = 1;
  uint64_t owner = 0;
  uint64_t payload = 0;
  uint32_t gen = 0;
  std::string name;
};

std::mutex g_KernelObjectsMtx;
std::unordered_map<uint32_t, KernelObjectEntry> g_KernelLive;
std::unordered_map<uint32_t, uint32_t> g_KernelNextGen;
uint32_t g_KernelNextIndex = 1;
uint64_t g_KernelCreated = 0;
uint64_t g_KernelClosed = 0;

bool Matches(const KernelObjectEntry &e, KernelObjectType type,
             uint64_t owner, uint64_t payload) noexcept {
  return e.type == type && e.owner == owner && e.payload == payload;
}

} // namespace

const char *LoadErrorText(LoadError e) noexcept {
  switch (e) {
  case LoadError::Ok:
    return "ok";
  case LoadError::FileTruncated:
    return "object truncated or unreadable (E1001): rebuild the plugin .obj";
  case LoadError::BadMachine:
    return "unsupported machine, need AMD64 COFF (E1002): check the compiler target";
  case LoadError::WritableExecutable:
    return "section asks W+X (E1003): rebuild without writable-executable sections";
  case LoadError::TlsSection:
    return "TLS section rejected (E1004): COFF modules must not carry TLS";
  case LoadError::XcuPayload:
    return "non-zero .CRT$XCU payload (E1005): dynamic initializers never run, "
           "move init into OnLoad";
  case LoadError::BannedExternal:
    return "banned external (E1006): exception/unwind/CRT-throw machinery is "
           "forbidden, build CRT-free (/Zl /GS- /EHs-c- /GR-)";
  case LoadError::DeniedExternal:
    return "external not on the safe list (E1007): import only via the X-table";
  case LoadError::BadReloc:
    return "unsupported relocation type (E1008): only ABSOLUTE/ADDR64/ADDR32NB/REL32*";
  case LoadError::UnresolvedReloc:
    return "unresolved relocation (E1009): external failed the audit";
  case LoadError::MissingEntry:
    return "DotaPluginEntry missing (E1010): the object defines no plugin entry";
  case LoadError::OverflowRelocs:
    return "extended relocation counts unsupported (E1011)";
  case LoadError::FileIo:
    return "cannot read the object file (E1012): missing file or size outside caps";
  case LoadError::ImageTooBig:
    return "image exceeds the hostile-object cap (E1013)";
  case LoadError::EntryFailed:
    return "DotaPluginEntry failed (E1014): returned false, version mismatch, or crashed";
  case LoadError::OnLoadFailed:
    return "plugin OnLoad failed (E1015): see the debug channel for details";
  case LoadError::AbiMismatch:
    return "plugin ABI version/pin mismatch (E1016): rebuild against this host";
  case LoadError::QuotaExhausted:
    return "plugin instance allocation failed (E1017): module quota exhausted";
  case LoadError::ProtectFailed:
    return "cannot protect the mapped image (E1018): VirtualProtect/heap failure";
  }
  return "unknown load error";
}

LoadError LoadErrorFromAudit(int audit_code) noexcept {
  // Numeric mirror of CoffLoader::AuditCode (host_core.hpp).
  switch (audit_code) {
  case 0:
    return LoadError::Ok;
  case 1:
    return LoadError::FileTruncated;
  case 2:
    return LoadError::BadMachine;
  case 3:
    return LoadError::TlsSection;
  case 4:
    return LoadError::XcuPayload;
  case 5:
    return LoadError::BannedExternal;
  case 6:
    return LoadError::DeniedExternal;
  case 7:
    return LoadError::BadReloc;
  case 8:
    return LoadError::UnresolvedReloc;
  case 9:
    return LoadError::MissingEntry;
  case 10:
    return LoadError::OverflowRelocs;
  case 11:
    return LoadError::WritableExecutable;
  default:
    return LoadError::FileTruncated;
  }
}

KernelObjectManager &KernelObjects() noexcept {
  static KernelObjectManager mgr;
  return mgr;
}

// SAM-159: plugin services die with their PluginProcess (K-06). Runs on the
// unload path from CloseOwner (manager lock already released) and on the
// legacy fault sweep; host defaults (owner 0) are never removed.
void Service_UnregisterByOwner(uint64_t owner_module_id) {
  if (owner_module_id == 0)
    return;
  std::lock_guard<std::mutex> lock(g_ServiceMtx);
  for (auto it = g_Services.begin(); it != g_Services.end();) {
    if (it->second.owner_module_id == owner_module_id)
      it = g_Services.erase(it);
    else
      ++it;
  }
}

KernelHandle KernelObjectManager::Create(KernelObjectType type,
                                         uint64_t owner_module_id,
                                         uint64_t payload_id,
                                         const char *name) noexcept {
  std::lock_guard<std::mutex> lock(g_KernelObjectsMtx);
  // Set semantics (mirrors the old per-env dedup): re-tracking the same
  // (type, owner, payload) returns the existing handle, never a duplicate.
  for (const auto &[index, e] : g_KernelLive) {
    if (Matches(e, type, owner_module_id, payload_id))
      return KernelHandle{index, e.gen};
  }
  uint32_t index = g_KernelNextIndex++;
  if (index == 0xFFFFFFFFu) { // practically unreachable; fail closed
    --g_KernelNextIndex;
    return kInvalidKernelHandle;
  }
  uint32_t gen = g_KernelNextGen[index]++;
  KernelObjectEntry e;
  e.type = type;
  e.owner = owner_module_id;
  e.payload = payload_id;
  e.gen = gen;
  if (name)
    e.name.assign(name, strnlen(name, 127));
  g_KernelLive.emplace(index, std::move(e));
  ++g_KernelCreated;
  return KernelHandle{index, gen};
}

bool KernelObjectManager::AddRef(KernelHandle h) noexcept {
  if (!h.Valid())
    return false;
  std::lock_guard<std::mutex> lock(g_KernelObjectsMtx);
  auto it = g_KernelLive.find(h.index);
  if (it == g_KernelLive.end() || it->second.gen != h.gen)
    return false;
  ++it->second.refs;
  return true;
}

bool KernelObjectManager::Release(KernelHandle h) noexcept {
  if (!h.Valid())
    return false;
  std::lock_guard<std::mutex> lock(g_KernelObjectsMtx);
  auto it = g_KernelLive.find(h.index);
  if (it == g_KernelLive.end() || it->second.gen != h.gen)
    return false;
  if (it->second.refs > 0 && --it->second.refs == 0) {
    g_KernelLive.erase(it);
    ++g_KernelClosed;
  }
  return true;
}

size_t KernelObjectManager::ReleaseByPayload(KernelObjectType type,
                                             uint64_t payload_id) noexcept {
  std::lock_guard<std::mutex> lock(g_KernelObjectsMtx);
  size_t n = 0;
  for (auto it = g_KernelLive.begin(); it != g_KernelLive.end();) {
    if (it->second.type == type && it->second.payload == payload_id) {
      it = g_KernelLive.erase(it);
      ++g_KernelClosed;
      ++n;
    } else {
      ++it;
    }
  }
  return n;
}

size_t KernelObjectManager::CloseOwner(uint64_t owner_module_id) noexcept {
  // Extract under the lock, release without it: subsystem closers take
  // their own locks (EventBus, menu, omni, unsafe, services).
  std::vector<uint64_t> subs, widgets, intercepts, unsafe_hooks;
  std::vector<std::string> leaked_names;
  bool has_services = false;
  {
    std::lock_guard<std::mutex> lock(g_KernelObjectsMtx);
    for (auto it = g_KernelLive.begin(); it != g_KernelLive.end();) {
      if (it->second.owner != owner_module_id) {
        ++it;
        continue;
      }
      KernelObjectEntry e = it->second;
      it = g_KernelLive.erase(it);
      ++g_KernelClosed;
      leaked_names.push_back(e.name.empty() ? KernelObjectTypeName(e.type)
                                            : e.name);
      switch (e.type) {
      case KernelObjectType::Subscription:
        subs.push_back(e.payload);
        break;
      case KernelObjectType::MenuWidget:
        widgets.push_back(e.payload);
        break;
      case KernelObjectType::NetIntercept:
        intercepts.push_back(e.payload);
        break;
      case KernelObjectType::UnsafeHook:
        unsafe_hooks.push_back(e.payload);
        break;
      case KernelObjectType::Service:
        has_services = true;
        break;
      case KernelObjectType::Timer:
      case KernelObjectType::Task:
      case KernelObjectType::Heap:
        break; // wave 0: no live per-handle state (see header); drop only
      }
    }
  }
  // Each type knows how to die (K-06). All closers tolerate unknown ids.
  // Unsafe hooks go first: no trampoline may point into freed image code.
  if (!unsafe_hooks.empty())
    UnsafeRemoveHooks(unsafe_hooks);
  for (uint64_t id : subs)
    GetEventBus().Unsubscribe(id);
  if (!widgets.empty())
    ClearMenuWidgetsForModule(owner_module_id, widgets);
  if (!intercepts.empty())
    UninterceptNetForModule(intercepts);
  if (has_services)
    Service_UnregisterByOwner(owner_module_id);
  // A leftover here is a plugin leak: the plugin never closed the handle
  // itself, so the kernel closed it on unload (K-06). Names go to the debug
  // channel (visible in dev; release keeps the channel too, debugger-only).
  if (!leaked_names.empty()) {
    char note[1024]{};
    int w = std::snprintf(note, sizeof(note),
                          "[Fentanyl] kernel objects closed on unload, "
                          "owner=0x%llX count=%zu:",
                          static_cast<unsigned long long>(owner_module_id),
                          leaked_names.size());
    for (const auto &nm : leaked_names) {
      if (w < 0 || static_cast<size_t>(w) >= sizeof(note) - 4)
        break;
      w += std::snprintf(note + w, sizeof(note) - static_cast<size_t>(w),
                         " [%s]", nm.c_str());
    }
    OutputDebugStringA(note);
  }
  return leaked_names.size();
}

size_t KernelObjectManager::RevokeOwner(uint64_t owner_module_id) noexcept {
  // Fault path: resources are already revoked explicitly; drop bookkeeping.
  std::lock_guard<std::mutex> lock(g_KernelObjectsMtx);
  size_t n = 0;
  for (auto it = g_KernelLive.begin(); it != g_KernelLive.end();) {
    if (it->second.owner == owner_module_id) {
      it = g_KernelLive.erase(it);
      ++g_KernelClosed;
      ++n;
    } else {
      ++it;
    }
  }
  return n;
}

size_t KernelObjectManager::LiveCount(uint64_t owner_module_id) noexcept {
  return LiveCountFor(owner_module_id, KernelObjectType::Timer) +
         LiveCountFor(owner_module_id, KernelObjectType::Subscription) +
         LiveCountFor(owner_module_id, KernelObjectType::Task) +
         LiveCountFor(owner_module_id, KernelObjectType::Service) +
         LiveCountFor(owner_module_id, KernelObjectType::Heap) +
         LiveCountFor(owner_module_id, KernelObjectType::MenuWidget) +
         LiveCountFor(owner_module_id, KernelObjectType::NetIntercept) +
         LiveCountFor(owner_module_id, KernelObjectType::UnsafeHook);
}

size_t KernelObjectManager::LiveCountFor(uint64_t owner_module_id,
                                         KernelObjectType type) noexcept {
  std::lock_guard<std::mutex> lock(g_KernelObjectsMtx);
  size_t n = 0;
  for (const auto &[index, e] : g_KernelLive) {
    (void)index;
    if (e.owner == owner_module_id && e.type == type)
      ++n;
  }
  return n;
}

size_t KernelObjectManager::CollectPayloads(uint64_t owner_module_id,
                                                 KernelObjectType type,
                                                 uint64_t *out,
                                                 size_t cap) noexcept {
  if (!out || cap == 0)
    return 0;
  std::lock_guard<std::mutex> lock(g_KernelObjectsMtx);
  size_t total = 0;
  size_t copied = 0;
  for (const auto &[index, e] : g_KernelLive) {
    (void)index;
    if (e.owner == owner_module_id && e.type == type) {
      if (copied < cap)
        out[copied++] = e.payload;
      ++total;
    }
  }
  return total;
}

bool KernelObjectManager::IsPayloadOwnedElsewhere(
    KernelObjectType type, uint64_t self_owner, uint64_t payload_id) noexcept {
  std::lock_guard<std::mutex> lock(g_KernelObjectsMtx);
  for (const auto &[index, e] : g_KernelLive) {
    (void)index;
    if (e.type == type && e.payload == payload_id && e.owner != self_owner)
      return true;
  }
  return false;
}

size_t KernelObjectManager::LiveTotal() noexcept {
  std::lock_guard<std::mutex> lock(g_KernelObjectsMtx);
  return g_KernelLive.size();
}

uint64_t KernelObjectManager::CreatedTotal() noexcept {
  std::lock_guard<std::mutex> lock(g_KernelObjectsMtx);
  return g_KernelCreated;
}

uint64_t KernelObjectManager::ClosedTotal() noexcept {
  std::lock_guard<std::mutex> lock(g_KernelObjectsMtx);
  return g_KernelClosed;
}

} // namespace host
