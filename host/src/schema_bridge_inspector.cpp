#include "schema_bridge_internal.hpp"

#include "ability_specials_lookup.hpp"
#include "dota/detail/bridge_def.hpp"

#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <mutex>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

// SAM-127 inspector verbs: entity schema fields + plugin Config/state bridge.
// Entity reads reuse the existing SEH-guarded Schema_ReadField (no raw
// access); MockWorld merges stored buffers with MockDefineSchemaFieldMeta.
// Plugin writes land only on the tick thread between ticks in live games
// (the overlay queues edits and FrameTickArm flushes them); MockWorld tests
// bypass the thread gate — there is no concurrent ticker there.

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
inline constexpr size_t kInspectorMaxPendingEdits = 64;

struct InspectorPendingEdit {
  dota::Hash32 plugin_hash = 0;
  dota::Hash32 field_hash = 0;
  std::vector<uint8_t> bytes;
};

std::vector<InspectorPendingEdit> &InspectorPendingEdits() {
  static std::vector<InspectorPendingEdit> edits;
  return edits;
}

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

bool EqInsensitive(std::string_view a, std::string_view b) noexcept {
  if (a.size() != b.size())
    return false;
  for (size_t i = 0; i < a.size(); ++i) {
    const int ca = std::tolower(static_cast<unsigned char>(a[i]));
    const int cb = std::tolower(static_cast<unsigned char>(b[i]));
    if (ca != cb)
      return false;
  }
  return true;
}

bool HasPrefixInsensitive(std::string_view s, std::string_view p) noexcept {
  if (s.size() < p.size())
    return false;
  return EqInsensitive(s.substr(0, p.size()), p);
}

dota::InspectorFieldKind KindForSchemaType(std::string_view type) noexcept {
  if (EqInsensitive(type, "bool"))
    return dota::InspectorFieldKind::Bool;
  if (EqInsensitive(type, "float") || EqInsensitive(type, "double"))
    return dota::InspectorFieldKind::Float;
  if (HasPrefixInsensitive(type, "uint") || EqInsensitive(type, "char"))
    return dota::InspectorFieldKind::UInt;
  if (HasPrefixInsensitive(type, "int"))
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

bool InspectorWriteAllowedOnThisThread() {
  if (host::tl_InWorkerThread)
    return false;
  if (host::g_Mock.enabled)
    return true; // tests/tools: no concurrent ticker exists here.
  if (host::g_Ind.tick_in_progress.load(std::memory_order_relaxed))
    return false; // inside FentanylTick: the tick owns entity memory.
  const uint64_t me = std::hash<std::thread::id>{}(
      std::this_thread::get_id());
  const uint64_t tick_thread =
      host::g_Ind.tick_thread_hash.load(std::memory_order_relaxed);
  return tick_thread != 0 && me == tick_thread;
}

bool ApplyPluginFieldWriteLocked(InspectorPluginEntry &entry,
                                 dota::Hash32 field_hash, const void *src,
                                 size_t size) {
  auto fit = entry.fields.find(field_hash);
  if (fit == entry.fields.end() || !entry.instance || fit->second.size == 0 ||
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
      reinterpret_cast<uintptr_t>(entry.instance) + fit->second.offset;
  return host::SafeWriteBytesSEH(addr, src, fit->second.size);
}

} // namespace

size_t Inspector_GetEntityFieldCount(dota::Handle target) {
#ifdef NDEBUG
  (void)target;
  return 0; // SAM-127: inspector is off in release builds of the host.
#else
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
#endif
}

bool Inspector_GetEntityFieldAt(dota::Handle target, size_t index,
                                dota::InspectorFieldInfo *out) {
#ifdef NDEBUG
  (void)target;
  (void)index;
  (void)out;
  return false; // SAM-127: inspector is off in release builds of the host.
#else
  if (!target.IsValid() || !out)
    return false;
  std::vector<SnapField> snap;
  if (host::g_Mock.enabled) {
    std::lock_guard<std::mutex> mlock(host::g_Mock.mtx);
    auto it = host::g_Mock.schema_fields.find(target.raw);
    if (it == host::g_Mock.schema_fields.end())
      return false;
    auto mit = host::g_Mock.schema_field_meta.find(target.raw);
    snap.reserve(it->second.size());
    for (const auto &[fh, buf] : it->second) {
      SnapField f;
      f.hash = fh;
      f.size = static_cast<int32_t>(buf.size());
      if (mit != host::g_Mock.schema_field_meta.end()) {
        if (auto mfit = mit->second.find(fh); mfit != mit->second.end()) {
          f.name = mfit->second.name;
          f.type = mfit->second.type;
        }
      }
      snap.push_back(std::move(f));
    }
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
  // Value through the existing SEH-guarded read path (uniform for live and
  // MockWorld); the registry mutex is not held here, so no lock inversion
  // with the schema meta mutex inside Schema_ReadField.
  if (f.size > 0 &&
      static_cast<size_t>(f.size) <= dota::kInspectorMaxValueBytes) {
    const dota::Hash32 chain[1] = {f.hash};
    uint8_t buf[dota::kInspectorMaxValueBytes] = {};
    if (Schema_ReadField(target, dota::Hash32{0}, chain, buf,
                         static_cast<size_t>(f.size))) {
      std::memcpy(fi.value, buf, static_cast<size_t>(f.size));
      fi.value_size = static_cast<uint8_t>(f.size);
      fi.has_value = true;
    }
  }
  *out = fi;
  return true;
#endif
}

bool Inspector_GetEntityClass(dota::Handle target,
                              dota::InspectorClassInfo *out) {
#ifdef NDEBUG
  (void)target;
  (void)out;
  return false; // SAM-127: inspector is off in release builds of the host.
#else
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
#endif
}

void Inspector_RegisterPlugin(std::string_view name, const void *instance) {
#ifndef NDEBUG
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
  // Re-registration (e.g. hot reload): the instance moved, so previously
  // recorded offsets may point at the old image — drop them and let the
  // freshly loaded plugin re-register its fields with matching layout.
  it->second.name = std::string(name);
  it->second.instance = instance;
  it->second.fields.clear();
#else
  (void)name;
  (void)instance;
#endif
}

void Inspector_UnregisterPlugin(dota::Hash32 plugin_hash) {
#ifndef NDEBUG
  std::lock_guard<std::mutex> lock(g_InspectorMtx);
  InspectorRegistry().erase(plugin_hash);
#else
  (void)plugin_hash;
#endif
}

void Inspector_RegisterPluginField(dota::Hash32 plugin_hash,
                                   const dota::InspectorFieldDesc *field) {
#ifndef NDEBUG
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
#else
  (void)plugin_hash;
  (void)field;
#endif
}

bool Inspector_ReadPluginField(dota::Hash32 plugin_hash,
                               dota::Hash32 field_hash, void *out_bytes,
                               size_t size) {
#ifdef NDEBUG
  (void)plugin_hash;
  (void)field_hash;
  (void)out_bytes;
  (void)size;
  return false; // SAM-127: inspector is off in release builds of the host.
#else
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
#endif
}

bool Inspector_WritePluginField(dota::Hash32 plugin_hash,
                                dota::Hash32 field_hash, const void *src_bytes,
                                size_t size) {
#ifdef NDEBUG
  (void)plugin_hash;
  (void)field_hash;
  (void)src_bytes;
  (void)size;
  return false; // SAM-127: inspector is off in release builds of the host.
#else
  if (!src_bytes || size == 0)
    return false;
  // Game thread between ticks only: pool workers race ticks, and the render
  // thread races the tick — the overlay queues edits instead (flushed by
  // FrameTickArm). MockWorld tests have no concurrent ticker.
  if (!InspectorWriteAllowedOnThisThread())
    return false;
  std::lock_guard<std::mutex> lock(g_InspectorMtx);
  auto &reg = InspectorRegistry();
  auto it = reg.find(plugin_hash);
  if (it == reg.end())
    return false;
  return ApplyPluginFieldWriteLocked(it->second, field_hash, src_bytes, size);
#endif
}

size_t Inspector_GetPluginCount() {
#ifdef NDEBUG
  return 0; // SAM-127: inspector is off in release builds of the host.
#else
  std::lock_guard<std::mutex> lock(g_InspectorMtx);
  return InspectorRegistry().size();
#endif
}

bool Inspector_GetPluginAt(size_t index, dota::InspectorPluginInfo *out) {
#ifdef NDEBUG
  (void)index;
  (void)out;
  return false; // SAM-127: inspector is off in release builds of the host.
#else
  if (!out)
    return false;
  std::lock_guard<std::mutex> lock(g_InspectorMtx);
  auto &reg = InspectorRegistry();
  if (index >= reg.size())
    return false;
  std::vector<const InspectorPluginEntry *> sorted;
  sorted.reserve(reg.size());
  for (const auto &[h, e] : reg)
    sorted.push_back(&e);
  std::sort(sorted.begin(), sorted.end(),
            [](const InspectorPluginEntry *a, const InspectorPluginEntry *b) {
              return a->name < b->name;
            });
  const InspectorPluginEntry *e = sorted[index];
  dota::InspectorPluginInfo pi{};
  CopyStr(pi.name, sizeof(pi.name), e->name);
  pi.hash = dota::Hash(e->name);
  pi.field_count = static_cast<uint32_t>(e->fields.size());
  *out = pi;
  return true;
#endif
}

size_t Inspector_GetPluginFieldCount(dota::Hash32 plugin_hash) {
#ifndef NDEBUG
  std::lock_guard<std::mutex> lock(g_InspectorMtx);
  auto &reg = InspectorRegistry();
  auto it = reg.find(plugin_hash);
  return it == reg.end() ? 0 : it->second.fields.size();
#else
  (void)plugin_hash;
  return 0;
#endif
}

bool Inspector_GetPluginFieldAt(dota::Hash32 plugin_hash, size_t index,
                                dota::InspectorFieldDesc *out) {
#ifndef NDEBUG
  if (!out)
    return false;
  std::lock_guard<std::mutex> lock(g_InspectorMtx);
  auto &reg = InspectorRegistry();
  auto it = reg.find(plugin_hash);
  if (it == reg.end() || index >= it->second.fields.size())
    return false;
  std::vector<dota::InspectorFieldDesc> sorted;
  sorted.reserve(it->second.fields.size());
  for (const auto &[fh, d] : it->second.fields)
    sorted.push_back(d);
  std::sort(sorted.begin(), sorted.end(), [](const auto &a, const auto &b) {
    const size_t na = BoundedStrLen(a.name, sizeof(a.name));
    const size_t nb = BoundedStrLen(b.name, sizeof(b.name));
    const std::string_view sa(a.name, na), sb(b.name, nb);
    return sa < sb;
  });
  *out = sorted[index];
  return true;
#else
  (void)plugin_hash;
  (void)index;
  (void)out;
  return false;
#endif
}

// Entity detail for the overlay: modifiers, abilities with levels, ability
// specials (SpecialKey), unit picked from under the cursor, and the shared
// case-insensitive field-name filter used by both inspector windows.
size_t Inspector_GetModifierCount(dota::Handle target) {
#ifndef NDEBUG
  dota::Handle buf[32]{};
  return NPC_GetModifiers(target, buf, 32);
#else
  (void)target;
  return 0;
#endif
}

bool Inspector_GetModifierAt(dota::Handle target, size_t index, char *name_out,
                             size_t name_cap, float *duration, int32_t *stacks,
                             bool *is_debuff) {
#ifndef NDEBUG
  if (!name_out || name_cap == 0)
    return false;
  dota::Handle buf[32]{};
  const size_t n = NPC_GetModifiers(target, buf, 32);
  if (index >= n)
    return false;
  const dota::Handle mod = buf[index];
  const std::string_view nm = Modifier_GetName(mod);
  const size_t len = (std::min)(name_cap - 1, nm.size());
  std::memcpy(name_out, nm.data(), len);
  name_out[len] = '\0';
  if (duration)
    *duration = Modifier_GetDuration(mod);
  if (stacks)
    *stacks = Modifier_GetStackCount(mod);
  if (is_debuff)
    *is_debuff = Modifier_IsDebuff(mod);
  return true;
#else
  (void)target;
  (void)index;
  (void)name_out;
  (void)name_cap;
  (void)duration;
  (void)stacks;
  (void)is_debuff;
  return false;
#endif
}

size_t Inspector_GetAbilityCount(dota::Handle target) {
#ifndef NDEBUG
  dota::Handle buf[32]{};
  return NPC_GetAbilities(target, buf, 32);
#else
  (void)target;
  return 0;
#endif
}

bool Inspector_GetAbilityAt(dota::Handle target, size_t index, char *name_out,
                            size_t name_cap, int32_t *level) {
#ifndef NDEBUG
  if (!name_out || name_cap == 0)
    return false;
  dota::Handle buf[32]{};
  const size_t n = NPC_GetAbilities(target, buf, 32);
  if (index >= n)
    return false;
  const dota::Handle ab = buf[index];
  const std::string_view nm = Ability_GetName(ab);
  const size_t len = (std::min)(name_cap - 1, nm.size());
  std::memcpy(name_out, nm.data(), len);
  name_out[len] = '\0';
  if (level)
    *level = Ability_GetLevel(ab);
  return true;
#else
  (void)target;
  (void)index;
  (void)name_out;
  (void)name_cap;
  (void)level;
  return false;
#endif
}

// Ability special (SpecialKey) evaluation at a level override; key discovery
// in MockWorld comes from stored special_values (see
// Inspector_GetAbilitySpecialKeyCount/At), live values come from game KV.
float Inspector_EvalAbilitySpecial(dota::Handle ability, dota::Hash32 key_hash,
                                  int32_t level_override) {
#ifndef NDEBUG
  return Data_EvalAbilitySpecial(ability, key_hash, level_override);
#else
  (void)ability;
  (void)key_hash;
  (void)level_override;
  return 0.0f;
#endif
}

size_t Inspector_GetAbilitySpecialKeyCount(dota::Handle ability) {
#ifndef NDEBUG
  if (host::g_Mock.enabled) {
    std::lock_guard<std::mutex> mlock(host::g_Mock.mtx);
    auto it = host::g_Mock.actions.find(ability.raw);
    return it == host::g_Mock.actions.end()
               ? 0
               : it->second.special_values.size();
  }
  // Live: special keys are the VPK AbilityValues run for this ability
  // (rows sorted by (ability_hash, key_hash); identity is Hash(name)).
  const uint32_t ability_hash = dota::Hash(Ability_GetName(ability));
  return ability_hash == 0 ? 0 : host::CountAbilitySpecialKeys(ability_hash);
#else
  (void)ability;
  return 0;
#endif
}

bool Inspector_GetAbilitySpecialKeyAt(dota::Handle ability, size_t index,
                                      dota::Hash32 *key_hash_out) {
#ifndef NDEBUG
  if (!key_hash_out)
    return false;
  if (host::g_Mock.enabled) {
    std::lock_guard<std::mutex> mlock(host::g_Mock.mtx);
    auto it = host::g_Mock.actions.find(ability.raw);
    if (it == host::g_Mock.actions.end() ||
        index >= it->second.special_values.size())
      return false;
    std::vector<dota::Hash32> keys;
    keys.reserve(it->second.special_values.size());
    for (const auto &[kh, v] : it->second.special_values)
      keys.push_back(kh);
    std::sort(keys.begin(), keys.end());
    *key_hash_out = keys[index];
    return true;
  }
  // Live: index into the VPK AbilityValues run for this ability.
  const uint32_t ability_hash = dota::Hash(Ability_GetName(ability));
  return host::AbilitySpecialKeyAt(ability_hash, index, key_hash_out);
#else
  (void)ability;
  (void)index;
  (void)key_hash_out;
  return false;
#endif
}

dota::Handle Inspector_PickUnitUnderCursor() {
#ifndef NDEBUG
  // Existing cursor→entity mapping, falling back to the nearest hero list
  // inside Input_GetEntityUnderCursor; the overlay then falls back to the
  // local hero when nothing is under the cursor.
  dota::Handle h = Input_GetEntityUnderCursor();
  if (h.IsValid())
    return h;
  return Heroes_GetLocal();
#else
  return dota::Handle{};
#endif
}

bool Inspector_MatchFieldFilter(std::string_view name,
                                std::string_view filter) noexcept {
  if (filter.empty())
    return true;
  if (filter.size() > name.size())
    return false;
  for (size_t i = 0; i + filter.size() <= name.size(); ++i) {
    bool hit = true;
    for (size_t j = 0; j < filter.size(); ++j) {
      const int a = std::tolower(static_cast<unsigned char>(name[i + j]));
      const int b = std::tolower(static_cast<unsigned char>(filter[j]));
      if (a != b) {
        hit = false;
        break;
      }
    }
    if (hit)
      return true;
  }
  return false;
}

void Inspector_QueuePluginEdit(dota::Hash32 plugin_hash,
                               dota::Hash32 field_hash, const void *src_bytes,
                               size_t size) {
#ifndef NDEBUG
  if (!src_bytes || size == 0 || size > 64)
    return;
  std::lock_guard<std::mutex> lock(g_InspectorMtx);
  auto &edits = InspectorPendingEdits();
  if (edits.size() >= kInspectorMaxPendingEdits)
    edits.erase(edits.begin());
  InspectorPendingEdit e{};
  e.plugin_hash = plugin_hash;
  e.field_hash = field_hash;
  e.bytes.assign(static_cast<const uint8_t *>(src_bytes),
                 static_cast<const uint8_t *>(src_bytes) + size);
  edits.push_back(std::move(e));
#else
  (void)plugin_hash;
  (void)field_hash;
  (void)src_bytes;
  (void)size;
#endif
}

// SAM-217: headless JSON snapshot of inspector state (no UI).
// {"plugins":[{name,hash,fields:[{name,kind,size}]}],"orders":[{unit,order,
// target,x,y,z,tag,game_time}],"overlays":{enabled},"profile":{counters}}.
// Paradigm node/status state rides on plugin fields (registered via
// Inspector_RegisterPluginField); live orders come from recent_tagged_orders.
size_t Inspector_ExportSnapshotJson(char *out, size_t cap) {
  struct PlugRow {
    std::string name;
    uint32_t hash = 0;
    std::vector<dota::InspectorFieldDesc> fields;
  };
  struct OrdRow {
    uint64_t unit = 0;
    uint32_t order = 0;
    uint64_t target = 0;
    float x = 0.0f, y = 0.0f, z = 0.0f;
    uint32_t tag = 0;
    float game_time = 0.0f;
  };
  struct TaskFrameRow {
    std::string file;
    uint32_t line = 0;
  };
  struct TaskRow {
    uint64_t owner = 0;
    uint64_t key = 0;
    std::vector<TaskFrameRow> frames;
  };
  std::vector<PlugRow> plugs;
  std::vector<OrdRow> ords;
  std::vector<TaskRow> tasks;
  bool overlays = true;
  ProfilerSnapshot prof{};
  {
    // One lock at a time (no g_InspectorMtx -> g_Runtime nesting anywhere).
    std::lock_guard<std::mutex> lock(g_InspectorMtx);
    auto &reg = InspectorRegistry();
    plugs.reserve(reg.size());
    for (const auto &[h, e] : reg) {
      PlugRow r{};
      r.name = e.name;
      r.hash = h;
      r.fields.reserve(e.fields.size());
      for (const auto &[fh, d] : e.fields)
        r.fields.push_back(d);
      std::sort(r.fields.begin(), r.fields.end(), [](const auto &a,
                                                     const auto &b) {
        const size_t na = BoundedStrLen(a.name, sizeof(a.name));
        const size_t nb = BoundedStrLen(b.name, sizeof(b.name));
        return std::string_view(a.name, na) < std::string_view(b.name, nb);
      });
      plugs.push_back(std::move(r));
    }
  }
  std::sort(plugs.begin(), plugs.end(),
            [](const PlugRow &a, const PlugRow &b) { return a.name < b.name; });
  {
    std::lock_guard<std::recursive_mutex> rlock(host::g_Runtime.mtx);
    ords.reserve(host::g_Runtime.recent_tagged_orders.size());
    for (const auto &o : host::g_Runtime.recent_tagged_orders) {
      OrdRow r{};
      r.unit = o.unit.raw;
      r.order = static_cast<uint32_t>(o.order);
      r.target = o.target.raw;
      r.x = o.pos.x;
      r.y = o.pos.y;
      r.z = o.pos.z;
      r.tag = o.tag_hash;
      r.game_time = o.game_time;
      ords.push_back(r);
    }
  }
  {
    std::lock_guard<std::mutex> olock(host::g_Omni.mtx);
    overlays = host::g_Omni.debug_overlays_enabled;
    prof.total = host::g_Omni.profiler_zones_total;
    prof.over_budget = host::g_Omni.profiler_zones_over_budget;
    prof.max_dur_ns = host::g_Omni.profiler_max_dur_ns;
    tasks.reserve(host::g_Omni.async_task_stacks.size());
    for (const auto &t : host::g_Omni.async_task_stacks) {
      TaskRow r{};
      r.owner = t.owner;
      r.key = t.task_key;
      r.frames.reserve(t.frames.size());
      for (const auto &fr : t.frames) {
        TaskFrameRow f{};
        f.file = fr.first;
        f.line = fr.second;
        r.frames.push_back(std::move(f));
      }
      tasks.push_back(std::move(r));
    }
  }
  // Row builder: every row commits whole or not at all (valid JSON always);
  // the return is the full length (snprintf semantics). Section heads and
  // the tail commit only with room for everything that must still close
  // the document after them, so a tight buffer still yields a complete,
  // parseable document (heads/tail are never left half-written).
  auto append_esc = [](std::string &s, const char *p, size_t n) {
    for (size_t i = 0; i < n; ++i) {
      const char c = p[i];
      if (c == '\0')
        break;
      if (c == '"' || c == '\\') {
        s += '\\';
        s += c;
      } else if (static_cast<unsigned char>(c) < 0x20) {
        char u[7]{};
        std::snprintf(u, sizeof(u), "\\u%04x",
                      static_cast<unsigned>(static_cast<unsigned char>(c)));
        s += u;
      } else {
        s += c;
      }
    }
  };
  auto append_u64 = [](std::string &s, uint64_t v) {
    char b[20]{};
    size_t n = 0;
    if (v == 0) {
      b[0] = '0';
      n = 1;
    } else {
      char rev[20]{};
      while (v > 0 && n < sizeof(rev)) {
        rev[n++] = static_cast<char>('0' + (v % 10));
        v /= 10;
      }
      for (size_t i = 0; i < n; ++i)
        b[i] = rev[n - 1 - i];
    }
    s.append(b, n);
  };
  auto append_flt = [](std::string &s, float v) {
    // Sized formatting: %.3f of a large-magnitude float exceeds any small
    // fixed buffer, so measure first instead of risking an over-read.
    if (!std::isfinite(static_cast<double>(v))) {
      s += "0.000"; // JSON has no NaN/Inf; non-finite coords clamp to 0
      return;
    }
    const int n = std::snprintf(nullptr, 0, "%.3f", static_cast<double>(v));
    if (n <= 0) {
      s += "0.000";
      return;
    }
    const size_t base = s.size();
    s.resize(base + static_cast<size_t>(n) + 1, '\0');
    std::snprintf(s.data() + base, static_cast<size_t>(n) + 1, "%.3f",
                  static_cast<double>(v));
    s.resize(base + static_cast<size_t>(n));
  };
  std::string tail("],\"overlays\":{\"enabled\":");
  tail += (overlays ? "true}" : "false}");
  tail += ",\"profile\":{\"total\":";
  append_u64(tail, prof.total);
  tail += ",\"over250\":";
  append_u64(tail, prof.over_budget);
  tail += ",\"max_ns\":";
  append_u64(tail, prof.max_dur_ns);
  tail += "},\"tasks\":[";
  bool first_task = true;
  for (const TaskRow &t : tasks) {
    if (!first_task)
      tail += ',';
    first_task = false;
    tail += "{\"key\":";
    append_u64(tail, t.key);
    tail += ",\"owner\":";
    append_u64(tail, t.owner);
    tail += ",\"frames\":[";
    bool first_frame = true;
    for (const TaskFrameRow &f : t.frames) {
      if (!first_frame)
        tail += ',';
      first_frame = false;
      tail += "{\"file\":\"";
      append_esc(tail, f.file.data(), f.file.size());
      tail += "\",\"line\":";
      append_u64(tail, f.line);
      tail += '}';
    }
    tail += "]}";
  }
  tail += "]}";
  const std::string orders_head("],\"orders\":[");
  const bool measuring = (out == nullptr || cap == 0);
  std::string doc("{\"plugins\":[");
  size_t full = doc.size() + orders_head.size() + tail.size();
  bool first_plug_doc = true, first_plug_full = true;
  for (const PlugRow &p : plugs) {
    // Measure-then-commit per plugin row so a tight buffer drops whole
    // plugins, never half rows. The leading comma lives in neither body
    // nor need: doc/full comma flags account it exactly once each.
    std::string body("{\"name\":\"");
    append_esc(body, p.name.data(), p.name.size());
    body += "\",\"hash\":";
    append_u64(body, p.hash);
    body += ",\"fields\":[";
    bool ff = true;
    for (const auto &f : p.fields) {
      if (!ff)
        body += ',';
      body += "{\"name\":\"";
      append_esc(body, f.name, BoundedStrLen(f.name, sizeof(f.name)));
      body += "\",\"kind\":";
      append_u64(body, static_cast<uint64_t>(f.kind));
      body += ",\"size\":";
      append_u64(body, f.size);
      body += "}";
      ff = false;
    }
    body += "]}";
    full += body.size() + (first_plug_full ? 0 : 1);
    first_plug_full = false;
    const size_t need = body.size() + (first_plug_doc ? 0 : 1);
    // A plugin row may commit only with room for the sections that must
    // still close the document after it.
    if (measuring ||
        doc.size() + need + orders_head.size() + tail.size() + 1 <= cap) {
      if (!first_plug_doc)
        doc += ',';
      doc += body;
      first_plug_doc = false;
    }
    // Else: drop the whole plugin; full still counts it.
  }
  doc += orders_head;
  bool first_ord_doc = true, first_ord_full = true;
  for (const OrdRow &o : ords) {
    std::string body("{\"unit\":");
    append_u64(body, o.unit);
    body += ",\"order\":";
    append_u64(body, o.order);
    body += ",\"target\":";
    append_u64(body, o.target);
    body += ",\"x\":";
    append_flt(body, o.x);
    body += ",\"y\":";
    append_flt(body, o.y);
    body += ",\"z\":";
    append_flt(body, o.z);
    body += ",\"tag\":";
    append_u64(body, o.tag);
    body += ",\"game_time\":";
    append_flt(body, o.game_time);
    body += "}";
    full += body.size() + (first_ord_full ? 0 : 1);
    first_ord_full = false;
    const size_t need = body.size() + (first_ord_doc ? 0 : 1);
    // An order row may commit only with room for the tail that must close
    // the document after it.
    if (measuring || doc.size() + need + tail.size() + 1 <= cap) {
      if (!first_ord_doc)
        doc += ',';
      doc += body;
      first_ord_doc = false;
    }
    // Else: drop the whole order; full still counts it.
  }
  doc += tail;
  if (out && cap > 0) {
    // Rows reserve tail + NUL on commit, so a short doc only means the
    // bare skeleton itself does not fit: emit empty, never a prefix.
    if (doc.size() + 1 > cap) {
      out[0] = '\0';
    } else {
      std::memcpy(out, doc.data(), doc.size());
      out[doc.size()] = '\0';
    }
  }
  return full;
}

size_t Inspector_TaskStackCount() {
  std::lock_guard<std::mutex> lock(host::g_Omni.mtx);
  return host::g_Omni.async_task_stacks.size();
}

bool Inspector_TaskStackAt(size_t index, InspectorTaskView *out,
                           InspectorTaskFrameInfo *frames, size_t cap) {
  std::lock_guard<std::mutex> lock(host::g_Omni.mtx);
  const auto &list = host::g_Omni.async_task_stacks;
  if (index >= list.size())
    return false;
  const auto &t = list[index];
  if (out) {
    out->task_key = t.task_key;
    out->owner = t.owner;
    out->frame_count = static_cast<uint32_t>(t.frames.size());
  }
  if (frames != nullptr) {
    const size_t n = (std::min)(cap, t.frames.size());
    for (size_t i = 0; i < n; ++i) {
      InspectorTaskFrameInfo &f = frames[i];
      f = {};
      const std::string &src = t.frames[i].first;
      const size_t k = (std::min)(src.size(), sizeof(f.file) - 1);
      std::memcpy(f.file, src.data(), k);
      f.file[k] = '\0';
      f.line = t.frames[i].second;
    }
  }
  return true;
}

// Called from FrameTickArm (tick thread, between ticks): queued overlay edits
// land while no tick owns entity memory.
void Inspector_FlushPendingEdits() {
#ifndef NDEBUG
  std::lock_guard<std::mutex> lock(g_InspectorMtx);
  auto &reg = InspectorRegistry();
  auto &edits = InspectorPendingEdits();
  for (const auto &e : edits) {
    auto it = reg.find(e.plugin_hash);
    if (it == reg.end())
      continue;
    ApplyPluginFieldWriteLocked(it->second, e.field_hash, e.bytes.data(),
                                e.bytes.size());
  }
  edits.clear();
#endif
}

} // namespace host_impl
