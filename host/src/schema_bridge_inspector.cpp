#include "schema_bridge_internal.hpp"

#include "dota/detail/bridge_def.hpp"

#include <algorithm>
#include <cstring>
#include <mutex>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

// SAM-127 inspector verbs: entity schema fields + plugin Config/state bridge.
// Entity reads reuse the existing SEH-guarded Schema_* paths (no raw access);
// MockWorld enumerates g_Mock.schema_fields (hashes only, offset -1).
// Plugin writes are rejected from pool worker threads; the overlay flushes
// edits between ticks (same discipline as Schema_WriteClientField, which
// carries no thread gate either).
namespace host_impl {
namespace {

std::mutex g_InspectorMtx;

struct InspectorPluginEntry {
  std::string name;
  const void *instance = nullptr;
  std::unordered_map<dota::Hash32, dota::InspectorFieldDesc> fields;
};

std::unordered_map<dota::Hash32, InspectorPluginEntry> &InspectorRegistry() {
  static std::unordered_map<dota::Hash32, InspectorPluginEntry> reg;
  return reg;
}

inline constexpr size_t kInspectorMaxPlugins = 256;
inline constexpr size_t kInspectorMaxFields = 4096;

size_t BoundedStrLen(const char *s, size_t cap) noexcept {
  size_t n = 0;
  while (n < cap && s[n] != '\0')
    ++n;
  return n;
}

void CopyStr(char *dst, size_t cap, const std::string &s) noexcept {
  if (cap == 0)
    return;
  const size_t n = (std::min)(cap - 1, s.size());
  std::memcpy(dst, s.data(), n);
  dst[n] = '\0';
}

dota::InspectorFieldKind KindForSchemaType(std::string_view type) noexcept {
  if (type == "bool")
    return dota::InspectorFieldKind::Bool;
  if (type == "float" || type == "double")
    return dota::InspectorFieldKind::Float;
  if (type.size() >= 4 && type.substr(0, 4) == "uint")
    return dota::InspectorFieldKind::UInt;
  if (type.size() >= 3 && type.substr(0, 3) == "int")
    return dota::InspectorFieldKind::Int;
  return dota::InspectorFieldKind::Opaque;
}

struct SnapField {
  dota::Hash32 hash = 0;
  std::string name;
  std::string type;
  int32_t offset = -1;
  int32_t size = 0;
};

} // namespace

size_t Inspector_GetEntityFieldCount(dota::Handle target) {
  if (!target.IsValid())
    return 0;
  if (host::g_Mock.enabled) {
    std::lock_guard<std::mutex> mlock(host::g_Mock.mtx);
    auto it = host::g_Mock.schema_fields.find(target.raw);
    return it == host::g_Mock.schema_fields.end() ? 0 : it->second.size();
  }
  void *obj = host::ResolveEntityFromHandleRaw(target);
  if (!obj)
    return 0;
  const void *ci = host::GetEntityClassInfoSEH(obj);
  if (!ci)
    return 0;
  std::lock_guard<std::mutex> slock(host::g_DynSchemaMtx);
  const host::DynamicClassMeta *meta = host::EnsureDynamicClassMetaLocked(ci);
  return meta ? meta->fields.size() : 0;
}

bool Inspector_GetEntityFieldAt(dota::Handle target, size_t index,
                                dota::InspectorFieldInfo *out) {
  if (!target.IsValid() || !out)
    return false;
  std::vector<SnapField> snap;
  if (host::g_Mock.enabled) {
    std::lock_guard<std::mutex> mlock(host::g_Mock.mtx);
    auto it = host::g_Mock.schema_fields.find(target.raw);
    if (it == host::g_Mock.schema_fields.end())
      return false;
    snap.reserve(it->second.size());
    for (const auto &[fh, buf] : it->second)
      snap.push_back({fh, {}, {}, -1, static_cast<int32_t>(buf.size())});
  } else {
    void *obj = host::ResolveEntityFromHandleRaw(target);
    if (!obj)
      return false;
    const void *ci = host::GetEntityClassInfoSEH(obj);
    if (!ci)
      return false;
    std::lock_guard<std::mutex> slock(host::g_DynSchemaMtx);
    const host::DynamicClassMeta *meta = host::EnsureDynamicClassMetaLocked(ci);
    if (!meta)
      return false;
    snap.reserve(meta->fields.size());
    for (const auto &[fh, fm] : meta->fields)
      snap.push_back(
          {fh, fm.name, fm.type_name, fm.offset, fm.size});
  }
  std::sort(snap.begin(), snap.end(), [](const SnapField &a,
                                         const SnapField &b) {
    if (a.offset != b.offset)
      return a.offset < b.offset;
    return a.hash < b.hash;
  });
  if (index >= snap.size())
    return false;
  const SnapField &f = snap[index];
  dota::InspectorFieldInfo fi{};
  CopyStr(fi.name, sizeof(fi.name), f.name);
  CopyStr(fi.type, sizeof(fi.type), f.type);
  fi.name_hash = f.hash;
  fi.offset = f.offset;
  fi.size = f.size > 0 ? static_cast<uint32_t>(f.size) : 0u;
  fi.kind = f.type.empty() ? dota::InspectorFieldKind::Opaque
                           : KindForSchemaType(f.type);
  *out = fi;
  return true;
}

bool Inspector_GetEntityClass(dota::Handle target,
                              dota::InspectorClassInfo *out) {
  if (!target.IsValid() || !out)
    return false;
  dota::InspectorClassInfo ci{};
  if (host::g_Mock.enabled) {
    const std::string_view cls = Schema_GetClassName(target);
    CopyStr(ci.class_name, sizeof(ci.class_name), std::string(cls));
    std::lock_guard<std::mutex> mlock(host::g_Mock.mtx);
    auto it = host::g_Mock.schema_fields.find(target.raw);
    ci.field_count = it == host::g_Mock.schema_fields.end()
                         ? 0u
                         : static_cast<uint32_t>(it->second.size());
    *out = ci;
    return true;
  }
  void *obj = host::ResolveEntityFromHandleRaw(target);
  if (!obj)
    return false;
  const void *eci = host::GetEntityClassInfoSEH(obj);
  if (!eci)
    return false;
  std::lock_guard<std::mutex> slock(host::g_DynSchemaMtx);
  const host::DynamicClassMeta *meta =
      host::EnsureDynamicClassMetaLocked(eci);
  if (!meta)
    return false;
  CopyStr(ci.class_name, sizeof(ci.class_name), meta->name);
  for (const auto &bn : meta->base_names) {
    if (ci.base_count >= 8)
      break;
    CopyStr(ci.bases[ci.base_count], sizeof(ci.bases[0]), bn);
    ++ci.base_count;
  }
  ci.field_count = static_cast<uint32_t>(meta->fields.size());
  *out = ci;
  return true;
}

void Inspector_RegisterPlugin(std::string_view name, const void *instance) {
  if (name.empty() || !instance)
    return;
  std::lock_guard<std::mutex> lock(g_InspectorMtx);
  auto &reg = InspectorRegistry();
  const dota::Hash32 h = dota::Hash(std::string(name));
  auto it = reg.find(h);
  if (it == reg.end()) {
    if (reg.size() >= kInspectorMaxPlugins)
      return;
    InspectorPluginEntry e{};
    e.name = std::string(name);
    e.instance = instance;
    reg.emplace(h, std::move(e));
    return;
  }
  // Re-registration (e.g. hot reload): refresh identity, keep field descs
  // (offsets are layout-relative and stay valid when the layout matches).
  it->second.name = std::string(name);
  it->second.instance = instance;
}

void Inspector_UnregisterPlugin(dota::Hash32 plugin_hash) {
  std::lock_guard<std::mutex> lock(g_InspectorMtx);
  InspectorRegistry().erase(plugin_hash);
}

void Inspector_RegisterPluginField(dota::Hash32 plugin_hash,
                                   const dota::InspectorFieldDesc *field) {
  if (!field || field->size == 0)
    return;
  if (BoundedStrLen(field->name, sizeof(field->name)) == 0)
    return;
  std::lock_guard<std::mutex> lock(g_InspectorMtx);
  auto &reg = InspectorRegistry();
  auto it = reg.find(plugin_hash);
  if (it == reg.end())
    return;
  const dota::Hash32 fh = dota::Hash(
      std::string(field->name, BoundedStrLen(field->name, sizeof(field->name))));
  if (it->second.fields.size() >= kInspectorMaxFields &&
      it->second.fields.find(fh) == it->second.fields.end())
    return;
  it->second.fields[fh] = *field;
}

bool Inspector_ReadPluginField(dota::Hash32 plugin_hash,
                               dota::Hash32 field_hash, void *out_bytes,
                               size_t size) {
  if (!out_bytes || size == 0)
    return false;
  std::lock_guard<std::mutex> lock(g_InspectorMtx);
  auto &reg = InspectorRegistry();
  auto it = reg.find(plugin_hash);
  if (it == reg.end() || !it->second.instance)
    return false;
  auto fit = it->second.fields.find(field_hash);
  if (fit == it->second.fields.end() || fit->second.size == 0 ||
      size < fit->second.size)
    return false;
  const uintptr_t addr =
      reinterpret_cast<uintptr_t>(it->second.instance) + fit->second.offset;
  return host::SafeCopyBytesSEH(addr, out_bytes, fit->second.size);
}

bool Inspector_WritePluginField(dota::Hash32 plugin_hash,
                                dota::Hash32 field_hash, const void *src_bytes,
                                size_t size) {
  if (!src_bytes || size == 0)
    return false;
  // Game thread only: pool workers race ticks, so they never write.
  if (host::tl_InWorkerThread)
    return false;
  std::lock_guard<std::mutex> lock(g_InspectorMtx);
  auto &reg = InspectorRegistry();
  auto it = reg.find(plugin_hash);
  if (it == reg.end() || !it->second.instance)
    return false;
  auto fit = it->second.fields.find(field_hash);
  if (fit == it->second.fields.end() || fit->second.size == 0 ||
      size != fit->second.size)
    return false;
  switch (fit->second.kind) {
  case dota::InspectorFieldKind::Bool:
  case dota::InspectorFieldKind::Int:
  case dota::InspectorFieldKind::UInt:
  case dota::InspectorFieldKind::Float:
  case dota::InspectorFieldKind::Unit:
    break;
  default:
    return false;
  }
  const uintptr_t addr =
      reinterpret_cast<uintptr_t>(it->second.instance) + fit->second.offset;
  return host::SafeWriteBytesSEH(addr, src_bytes, fit->second.size);
}

} // namespace host_impl
