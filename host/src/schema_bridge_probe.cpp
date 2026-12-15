#include "ability_specials_lookup.hpp"
#include "dota/generated/entity_scan_families.gen.hpp"
#include "dota/generated/game_database.gen.hpp"
#include "dota/generated/game_events.gen.hpp"
#if __has_include("generated/localization.gen.hpp")
#include "generated/localization.gen.hpp"
#define FENTANYL_HAS_LOCALIZATION_GEN 1
#else
#define FENTANYL_HAS_LOCALIZATION_GEN 0
#endif
#include "engine_bridge.hpp"
#include "host_core.hpp"
#include "internal-sdk/_globals.hpp"
#include "internal-sdk/_patterns.hpp"
#include "internal-sdk/client/structs/CBasePlayerController.hpp"
#include "internal-sdk/client/structs/CDOTA_Buff.hpp"
#include "internal-sdk/client/structs/CDOTA_ItemStockInfo.hpp"
#include "internal-sdk/client/structs/CDOTA_ModifierManager.hpp"
#include "internal-sdk/client/structs/CDOTA_NPC_Observer_Ward.hpp"
#include "internal-sdk/client/structs/CGameSceneNode.hpp"
#include "internal-sdk/client/structs/CPlayer_CameraServices.hpp"
#include "internal-sdk/client/structs/C_BaseEntity.hpp"
#include "internal-sdk/client/structs/C_BasePlayerPawn.hpp"
#include "internal-sdk/client/structs/C_DOTABaseAbility.hpp"
#include "internal-sdk/client/structs/C_DOTAGamerules.hpp"
#include "internal-sdk/client/structs/C_DOTAGamerulesProxy.hpp"
#include "internal-sdk/client/structs/C_DOTAPlayerController.hpp"
#include "internal-sdk/client/structs/C_DOTA_BaseNPC.hpp"
#include "internal-sdk/client/structs/C_DOTA_BaseNPC_Hero.hpp"
#include "internal-sdk/client/structs/C_DOTA_DataNonSpectator.hpp"
#include "internal-sdk/client/structs/C_DOTA_Item.hpp"
#include "internal-sdk/client/structs/C_DOTA_Item_Physical.hpp"
#include "internal-sdk/client/structs/C_DOTA_Item_Rune.hpp"
#include "internal-sdk/client/structs/C_DOTA_PlayerResource.hpp"
#include "internal-sdk/client/structs/C_DOTA_TempTree.hpp"
#include "internal-sdk/client/structs/C_DOTA_UnitInventory.hpp"
#include "internal-sdk/client/structs/C_DOTA_Unit_Courier.hpp"
#include "internal-sdk/client/structs/ClientQuickBuyItemState.hpp"
#include "internal-sdk/client/structs/DataTeamPlayer_t.hpp"
#include "internal-sdk/client/structs/PlayerResourcePlayerData_t.hpp"
#include "internal-sdk/client/structs/PlayerResourcePlayerTeamData_t.hpp"
#include "internal-sdk/schema_runtime.hpp"

#include "schema_bridge_internal.hpp"
#include <algorithm>
#include <array>
#include <atomic>
#include <cctype>
#include <cmath>
#include <condition_variable>
#include <cstdarg>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <filesystem>
#include <memory>
#include <mutex>
#include <string>
#include <string_view>
#include <thread>
#include <unordered_map>
#include <unordered_set>
#include <vector>
#include <winhttp.h>

// Split from schema_bridge.cpp (feat/host-split): byte-verbatim move, zero
// behavior change. // -> schema_bridge_probe.cpp
namespace host {
// ==================== SEH-Isolated Leaf Helpers (no C++ destructors)
// ====================

bool SafeCopyBytesSEH(uintptr_t src_addr, void *dst, size_t size) noexcept {
  if (!src_addr || !dst || size == 0)
    return false;
  __try {
    std::memcpy(dst, reinterpret_cast<const void *>(src_addr), size);
    return true;
  } __except (EXCEPTION_EXECUTE_HANDLER) {
    return false;
  }
}

bool SafeWriteBytesSEH(uintptr_t dst_addr, const void *src,
                       size_t size) noexcept {
  if (!dst_addr || !src || size == 0)
    return false;
  __try {
    std::memcpy(reinterpret_cast<void *>(dst_addr), src, size);
    return true;
  } __except (EXCEPTION_EXECUTE_HANDLER) {
    return false;
  }
}

bool SafeCopyCStringSEH(const char *ptr, char *out_buf, size_t cap) noexcept {
  if (!ptr || !out_buf || cap == 0)
    return false;
  out_buf[0] = '\0';
  __try {
    for (size_t i = 0; i + 1 < cap; ++i) {
      char c = ptr[i];
      out_buf[i] = c;
      if (c == '\0')
        return i > 0;
    }
    out_buf[cap - 1] = '\0';
    return true;
  } __except (EXCEPTION_EXECUTE_HANDLER) {
    out_buf[0] = '\0';
    return false;
  }
}

const void *GetEntityClassInfoSEH(const void *entity_ptr) noexcept {
  if (!entity_ptr)
    return nullptr;
  __try {
    auto *vt = *reinterpret_cast<void *const *const *>(entity_ptr);
    if (!vt || !vt[0])
      return nullptr;
    using GetBindingFn = const void *(__fastcall *)(const void *);
    return reinterpret_cast<GetBindingFn>(vt[0])(entity_ptr);
  } __except (EXCEPTION_EXECUTE_HANDLER) {
    return nullptr;
  }
}

bool GetSchemaTypeSizesSEH(const void *schema_type_ptr,
                           int32_t *out_size) noexcept {
  if (!schema_type_ptr || !out_size)
    return false;
  *out_size = 0;
  __try {
    auto *vt = *reinterpret_cast<void *const *const *>(schema_type_ptr);
    if (!vt || !vt[3])
      return false;
    using GetSizesFn = bool(__fastcall *)(const void *, int32_t *, uint8_t *);
    uint8_t unaligned = 0;
    return reinterpret_cast<GetSizesFn>(vt[3])(schema_type_ptr, out_size,
                                               &unaligned);
  } __except (EXCEPTION_EXECUTE_HANDLER) {
    *out_size = 0;
    return false;
  }
}

bool ReadVecHeaderSEH(uintptr_t vec_addr, int32_t *out_size,
                      uintptr_t *out_data) noexcept {
  if (!vec_addr || !out_size || !out_data)
    return false;
  *out_size = 0;
  *out_data = 0;
  __try {
    const auto *v =
        reinterpret_cast<const CNetworkUtlVectorRaw<uint8_t> *>(vec_addr);
    *out_size = v->size;
    *out_data = reinterpret_cast<uintptr_t>(v->data);
    return true;
  } __except (EXCEPTION_EXECUTE_HANDLER) {
    *out_size = 0;
    *out_data = 0;
    return false;
  }
}

bool IsValidReadablePtrSEH(uintptr_t ptr) noexcept {
  if (ptr < 0x10000ULL)
    return false;
  uint8_t b = 0;
  return sdk::schema::safe_read<uint8_t>(ptr, &b);
}

// ==================== Dynamic SchemaSystem_001 Reflection Cache
// ====================

std::mutex g_DynSchemaMtx;
std::unordered_map<const void *, DynamicClassMeta> g_DynClassCache;
std::unordered_map<dota::Hash64, const void *> g_DynClassByModNameHash;

const char *ModuleNameFromHash(dota::Hash32 mod_hash) noexcept {
  if (mod_hash == 0 || mod_hash == dota::Hash("client") ||
      mod_hash == dota::Hash("client.dll")) {
    return "client.dll";
  }
  if (mod_hash == dota::Hash("engine2") ||
      mod_hash == dota::Hash("engine2.dll"))
    return "engine2.dll";
  if (mod_hash == dota::Hash("server") || mod_hash == dota::Hash("server.dll"))
    return "server.dll";
  if (mod_hash == dota::Hash("schemasystem") ||
      mod_hash == dota::Hash("schemasystem.dll"))
    return "schemasystem.dll";
  if (mod_hash == dota::Hash("panorama") ||
      mod_hash == dota::Hash("panorama.dll"))
    return "panorama.dll";
  if (mod_hash == dota::Hash("networksystem") ||
      mod_hash == dota::Hash("networksystem.dll"))
    return "networksystem.dll";
  return "client.dll";
}

void ParseSchemaTypeNames(const char *raw_type, DynamicFieldMeta &out) {
  if (!raw_type || !raw_type[0])
    return;
  out.type_name = raw_type;
  std::string s = raw_type;
  while (!s.empty() && s.back() == ' ')
    s.pop_back();
  if (!s.empty() && s.back() == '*') {
    out.is_pointer = true;
    s.pop_back();
    while (!s.empty() && s.back() == ' ')
      s.pop_back();
  }
  out.pointee_class = s;
}

bool ReadClassHeaderSEH(const void *ci, char *out_name, size_t name_cap,
                        char *out_mod, size_t mod_cap, int32_t *out_size_of,
                        int16_t *out_field_cnt,
                        const SchemaClassFieldDataAbi **out_fields,
                        int8_t *out_base_cnt,
                        const SchemaBaseClassInfoDataAbi **out_bases) noexcept {
  if (!ci)
    return false;
  __try {
    const auto *leg = reinterpret_cast<const SchemaClassInfoLegacyAbi *>(ci);
    const auto *cur = reinterpret_cast<const SchemaClassInfoCurrentAbi *>(ci);
    if (!SafeCopyCStringSEH(leg->name, out_name, name_cap) ||
        out_name[0] == '\0')
      return false;
    SafeCopyCStringSEH(leg->module, out_mod, mod_cap);

    char alt_buf[192]{};
    bool is_current =
        cur->alt_name &&
        SafeCopyCStringSEH(cur->alt_name, alt_buf, sizeof(alt_buf)) &&
        std::strncmp(alt_buf, out_name, sizeof(alt_buf)) == 0;
    if (is_current) {
      *out_size_of = cur->size_of;
      *out_field_cnt = cur->field_count;
      *out_fields = cur->fields;
      *out_base_cnt = cur->base_class_count;
      *out_bases = cur->base_classes;
    } else {
      *out_size_of = leg->size_of;
      *out_field_cnt = leg->field_count;
      *out_fields = leg->fields;
      *out_base_cnt = leg->base_class_count;
      *out_bases = leg->base_classes;
    }
    return true;
  } __except (EXCEPTION_EXECUTE_HANDLER) {
    return false;
  }
}

const DynamicClassMeta *EnsureDynamicClassMetaLocked(const void *ci,
                                                     int depth) {
  if (!ci || depth > 24)
    return nullptr;
  if (auto it = g_DynClassCache.find(ci); it != g_DynClassCache.end()) {
    return &it->second;
  }

  char name_buf[192]{};
  char mod_buf[128]{};
  int32_t size_of = 0;
  int16_t field_cnt = 0;
  const SchemaClassFieldDataAbi *fields_ptr = nullptr;
  int8_t base_cnt = 0;
  const SchemaBaseClassInfoDataAbi *bases_ptr = nullptr;

  if (!ReadClassHeaderSEH(ci, name_buf, sizeof(name_buf), mod_buf,
                          sizeof(mod_buf), &size_of, &field_cnt, &fields_ptr,
                          &base_cnt, &bases_ptr)) {
    return nullptr;
  }

  DynamicClassMeta meta{};
  meta.class_info = ci;
  meta.name = name_buf;
  meta.module_name =
      mod_buf[0] ? std::string(mod_buf) : std::string("client.dll");
  meta.name_hash = dota::Hash(meta.name);
  meta.size_of = size_of;
  meta.ancestor_hashes.insert(meta.name_hash);

  if (fields_ptr && field_cnt > 0 && field_cnt < 4096) {
    for (int16_t i = 0; i < field_cnt; ++i) {
      SchemaClassFieldDataAbi f{};
      if (!SafeCopyBytesSEH(reinterpret_cast<uintptr_t>(fields_ptr + i), &f,
                            sizeof(f)))
        break;
      char fname[192]{};
      if (!SafeCopyCStringSEH(f.name, fname, sizeof(fname)) || fname[0] == '\0')
        continue;
      DynamicFieldMeta fm{};
      fm.name = fname;
      fm.offset = f.offset;
      if (f.schema_type) {
        int32_t tsz = 0;
        if (GetSchemaTypeSizesSEH(f.schema_type, &tsz) && tsz > 0)
          fm.size = tsz;
        SchemaTypeHeaderAbi hdr{};
        if (SafeCopyBytesSEH(reinterpret_cast<uintptr_t>(f.schema_type), &hdr,
                             sizeof(hdr)) &&
            hdr.name) {
          char tname[192]{};
          if (SafeCopyCStringSEH(hdr.name, tname, sizeof(tname))) {
            ParseSchemaTypeNames(tname, fm);
          }
        }
      }
      meta.fields[dota::Hash(fname)] = std::move(fm);
    }
  }

  if (bases_ptr && base_cnt > 0 && base_cnt < 32) {
    for (int8_t b = 0; b < base_cnt; ++b) {
      SchemaBaseClassInfoDataAbi bi{};
      if (!SafeCopyBytesSEH(reinterpret_cast<uintptr_t>(bases_ptr + b), &bi,
                            sizeof(bi)))
        break;
      if (!bi.base_class_info)
        continue;
      if (const DynamicClassMeta *pmeta =
              EnsureDynamicClassMetaLocked(bi.base_class_info, depth + 1)) {
        for (dota::Hash32 ah : pmeta->ancestor_hashes) {
          meta.ancestor_hashes.insert(ah);
        }
        // SAM-127: hierarchy names for the entity inspector (dedup, capped).
        if (meta.base_names.size() < 64) {
          bool known = false;
          for (const auto &bn : meta.base_names) {
            if (bn == pmeta->name) {
              known = true;
              break;
            }
          }
          if (!known)
            meta.base_names.push_back(pmeta->name);
          for (const auto &bn : pmeta->base_names) {
            if (meta.base_names.size() >= 64)
              break;
            bool seen = false;
            for (const auto &mine : meta.base_names) {
              if (mine == bn) {
                seen = true;
                break;
              }
            }
            if (!seen)
              meta.base_names.push_back(bn);
          }
        }
        for (const auto &[fh, pfm] : pmeta->fields) {
          if (meta.fields.find(fh) == meta.fields.end()) {
            DynamicFieldMeta inherited = pfm;
            inherited.offset += bi.offset;
            meta.fields.emplace(fh, std::move(inherited));
          }
        }
      }
    }
  }

  auto [ins_it, _] = g_DynClassCache.emplace(ci, std::move(meta));
  dota::Hash64 mod_cls_key =
      (static_cast<dota::Hash64>(dota::Hash(ins_it->second.module_name))
       << 32) |
      static_cast<dota::Hash64>(ins_it->second.name_hash);
  g_DynClassByModNameHash[mod_cls_key] = ci;
  return &ins_it->second;
}

const DynamicClassMeta *
LookupDynamicClassByModAndHashLocked(dota::Hash32 mod_hash,
                                     dota::Hash32 class_hash,
                                     const char *opt_class_name) {
  const char *mod_name = ModuleNameFromHash(mod_hash);
  dota::Hash64 key = (static_cast<dota::Hash64>(dota::Hash(mod_name)) << 32) |
                     static_cast<dota::Hash64>(class_hash);
  if (auto it = g_DynClassByModNameHash.find(key);
      it != g_DynClassByModNameHash.end()) {
    return EnsureDynamicClassMetaLocked(it->second);
  }
  if (opt_class_name && opt_class_name[0] != '\0') {
    if (void *sys = sdk::schema::get_schema_system()) {
      if (void *scope = sdk::schema::find_type_scope(sys, mod_name)) {
        if (void *ci =
                sdk::schema::find_declared_class(scope, opt_class_name)) {
          return EnsureDynamicClassMetaLocked(ci);
        }
      }
    }
  }
  return nullptr;
}

int32_t GetSchemaClassSize(const char *mod_name, const char *class_name) {
  std::lock_guard<std::mutex> lock(g_DynSchemaMtx);
  const auto *meta = LookupDynamicClassByModAndHashLocked(
      dota::Hash(mod_name), dota::Hash(class_name), class_name);
  return meta ? meta->size_of : 0;
}

// ==================== Mock Class Hierarchy & Helpers ====================

bool MockClassIsA(std::string_view cls, dota::Hash32 target_hash) noexcept {
  using dota::Hash;
  if (target_hash == 0)
    return false;
  if (Hash(cls) == target_hash)
    return true;
  // CEntityInstance is absent from every dump artifact (no schema record
  // in dezlock output, census, or fenv live IR), so it stays an explicit
  // literal: generating an unprovable constant would be worse. Mock path only.
  if (target_hash == Hash("CEntityInstance") ||
      target_hash == dota::scan::kPinBaseEntity)
    return true;

  auto is_hero =
      cls == "C_DOTA_BaseNPC_Hero" || cls.starts_with("CDOTA_Unit_Hero_");
  auto is_tower = cls == "C_DOTA_BaseNPC_Tower";
  auto is_fort = cls == "C_DOTA_BaseNPC_Fort" ||
                 cls == "C_DOTA_BaseNPC_Barracks" ||
                 cls == "C_DOTA_BaseNPC_Building";
  auto is_creep = cls == "C_DOTA_BaseNPC_Creep" ||
                  cls == "C_DOTA_BaseNPC_Creep_Lane" ||
                  cls == "C_DOTA_BaseNPC_Creep_Neutral" ||
                  cls == "C_DOTA_BaseNPC_Creep_Siege";
  auto is_courier = cls == "C_DOTA_Unit_Courier";
  auto is_ward = cls == "CDOTA_NPC_Observer_Ward" ||
                 cls == "CDOTA_NPC_Observer_Ward_TrueSight";
  auto is_npc =
      is_hero || is_tower || is_fort || is_creep || is_courier || is_ward ||
      cls == "C_DOTA_BaseNPC" || cls == "C_DOTA_BaseNPC_Additive" ||
      cls == "C_DOTA_BaseNPC_LotusPool" ||
      cls == "C_DOTA_BaseNPC_XP_Fountain" || cls == "C_DOTA_Unit_Miniboss" ||
      cls == "C_DOTA_BaseNPC_Watch_Tower" || cls == "C_DOTA_Unit_Twin_Gate" ||
      cls == "C_DOTA_Unit_Fountain" || cls == "C_DOTA_BaseNPC_Healer";

  // C_BaseFlex is absent from every dump artifact (see note above);
  // mock path only.
  if (is_npc && (target_hash == dota::scan::kPinBaseNPC ||
                 target_hash == dota::scan::kPinNextBot ||
                 target_hash == dota::scan::kPinBaseCombat ||
                 target_hash == Hash("C_BaseFlex") ||
                 target_hash == dota::scan::kPinAnimGraph ||
                 target_hash == dota::scan::kPinBaseModel)) {
    return true;
  }
  if ((is_hero || is_courier || is_ward) &&
      target_hash == dota::scan::kScanNpcAdditive)
    return true;
  if (is_hero && target_hash == dota::scan::kScanHero)
    return true;
  if ((is_tower || is_fort) && target_hash == dota::scan::kScanBuilding)
    return true;
  if (is_tower && target_hash == dota::scan::kScanTower)
    return true;
  if (is_creep && target_hash == dota::scan::kScanCreep)
    return true;
  if (cls == "CDOTA_NPC_Observer_Ward_TrueSight" &&
      target_hash == dota::scan::kScanObsWard)
    return true;
  if (cls == "C_DOTA_Item" && target_hash == dota::scan::kPinBaseAbility)
    return true;
  return false;
}

dota::Hash32
InferObjectiveHashFromUnitName(std::string_view unit_name,
                               std::string_view class_name) noexcept {
  using dota::Hash;
  if (!class_name.empty()) {
    dota::Hash32 ch = Hash(class_name);
    if (ch == static_cast<dota::Hash32>(dota::UnitClassId::LotusPool) ||
        ch == static_cast<dota::Hash32>(dota::UnitClassId::XPFountain) ||
        ch == static_cast<dota::Hash32>(dota::UnitClassId::Miniboss) ||
        ch == static_cast<dota::Hash32>(dota::UnitClassId::Lantern) ||
        ch == static_cast<dota::Hash32>(dota::UnitClassId::WatchTower) ||
        ch == static_cast<dota::Hash32>(dota::UnitClassId::TwinGate) ||
        ch == static_cast<dota::Hash32>(dota::UnitClassId::Fountain)) {
      return ch;
    }
  }
  if (unit_name.find("lotus_pool") != std::string_view::npos)
    return static_cast<dota::Hash32>(dota::UnitClassId::LotusPool);
  if (unit_name.find("xp_fountain") != std::string_view::npos ||
      unit_name.find("wisdom") != std::string_view::npos) {
    return static_cast<dota::Hash32>(dota::UnitClassId::XPFountain);
  }
  if (unit_name.find("miniboss") != std::string_view::npos ||
      unit_name.find("tormentor") != std::string_view::npos) {
    return static_cast<dota::Hash32>(dota::UnitClassId::Miniboss);
  }
  if (unit_name.find("lantern") != std::string_view::npos ||
      unit_name.find("watcher") != std::string_view::npos) {
    return static_cast<dota::Hash32>(dota::UnitClassId::Lantern);
  }
  if (unit_name.find("watch_tower") != std::string_view::npos ||
      unit_name.find("outpost") != std::string_view::npos) {
    return static_cast<dota::Hash32>(dota::UnitClassId::WatchTower);
  }
  if (unit_name.find("twin_gate") != std::string_view::npos)
    return static_cast<dota::Hash32>(dota::UnitClassId::TwinGate);
  if (unit_name.find("fountain") != std::string_view::npos)
    return static_cast<dota::Hash32>(dota::UnitClassId::Fountain);
  return !class_name.empty() ? Hash(class_name) : 0u;
}

const char *DefaultClassNameForKind(dota::EntityKind kind) noexcept {
  switch (kind) {
  case dota::EntityKind::Hero:
    return "C_DOTA_BaseNPC_Hero";
  case dota::EntityKind::Creep:
    return "C_DOTA_BaseNPC_Creep_Lane";
  case dota::EntityKind::Tower:
    return "C_DOTA_BaseNPC_Tower";
  case dota::EntityKind::Building:
    return "C_DOTA_BaseNPC_Building";
  case dota::EntityKind::Courier:
    return "C_DOTA_Unit_Courier";
  case dota::EntityKind::Ward:
    return "CDOTA_NPC_Observer_Ward";
  case dota::EntityKind::Rune:
    return "C_DOTA_Item_Rune";
  case dota::EntityKind::PhysicalItem:
    return "C_DOTA_Item_Physical";
  case dota::EntityKind::Tree:
    return "C_DOTA_TempTree";
  default:
    return "C_DOTA_BaseNPC";
  }
}

int32_t LookupCanonicalItemCost(dota::Hash32 id_hash) noexcept {
  return dota::db::ItemCost(static_cast<dota::ItemId>(id_hash));
}

bool TryReadMockSyntheticField(uint64_t target_raw, dota::Hash32 field_hash,
                               void *out_bytes, size_t expected_size) {
  using dota::Hash;
  auto write_val = [out_bytes, expected_size](const auto &v) -> bool {
    if (expected_size < sizeof(v))
      return false;
    std::memcpy(out_bytes, &v, sizeof(v));
    return true;
  };

  if (auto uit = g_Runtime.unit_cache.find(target_raw);
      uit != g_Runtime.unit_cache.end()) {
    const auto &u = uit->second;
    if (field_hash == Hash("m_iHealth"))
      return write_val(static_cast<int32_t>(u.info.hp));
    if (field_hash == Hash("m_iMaxHealth"))
      return write_val(static_cast<int32_t>(u.info.max_hp));
    if (field_hash == Hash("m_flHealthThinkRegen"))
      return write_val(u.info.hp_regen);
    if (field_hash == Hash("m_flMana"))
      return write_val(u.info.mana);
    if (field_hash == Hash("m_flMaxMana"))
      return write_val(u.info.max_mana);
    if (field_hash == Hash("m_flManaThinkRegen"))
      return write_val(u.info.mana_regen);
    if (field_hash == Hash("m_iTeamNum"))
      return write_val(static_cast<uint8_t>(u.info.team));
    if (field_hash == Hash("m_lifeState"))
      return write_val(u.info.life_state);
    if (field_hash == Hash("m_iCurrentLevel"))
      return write_val(static_cast<int32_t>(u.info.level));
    if (field_hash == Hash("m_bIsIllusion"))
      return write_val(u.info.is_illusion);
    if (field_hash == Hash("m_bIsClone"))
      return write_val(u.info.is_clone);
    if (field_hash == Hash("m_iMoveSpeed"))
      return write_val(static_cast<int32_t>(u.info.move_speed));
    if (field_hash == Hash("m_iAttackRange"))
      return write_val(static_cast<int32_t>(u.info.attack_range));
    if (field_hash == Hash("m_flPhysicalArmorValue"))
      return write_val(u.info.armor);
    if (field_hash == Hash("m_flMagicalResistanceValue"))
      return write_val(u.info.magic_resist);
    if (field_hash == Hash("m_nUnitState64"))
      return write_val(static_cast<uint64_t>(u.info.states));
    if (field_hash == Hash("m_flStrengthTotal"))
      return write_val(u.info.str);
    if (field_hash == Hash("m_flAgilityTotal"))
      return write_val(u.info.agi);
    if (field_hash == Hash("m_flIntellectTotal"))
      return write_val(u.info.intel);
    if (field_hash == Hash("m_vecAbsOrigin"))
      return write_val(u.info.pos);
    if (field_hash == Hash("m_nPlayerOwnerID") ||
        field_hash == Hash("m_iPlayerID"))
      return write_val(u.player_id);
    if (field_hash == Hash("m_iHeroFacetKey"))
      return write_val(static_cast<uint64_t>(u.facet_id));
  }

  if (auto ait = g_Runtime.action_cache.find(target_raw);
      ait != g_Runtime.action_cache.end()) {
    const auto &a = ait->second;
    if (field_hash == Hash("m_iLevel"))
      return write_val(static_cast<int32_t>(a.level));
    if (field_hash == Hash("m_bHidden"))
      return write_val(a.is_hidden);
    if (field_hash == Hash("m_bToggleState"))
      return write_val(a.is_toggled);
    if (field_hash == Hash("m_bInAbilityPhase"))
      return write_val(a.is_in_phase);
    if (field_hash == Hash("m_bAutoCastState"))
      return write_val(a.is_autocast);
    if (field_hash == Hash("m_iManaCost"))
      return write_val(static_cast<int32_t>(a.mana_cost));
    if (field_hash == Hash("m_flCooldownLength"))
      return write_val(a.cd_max);
    if (field_hash == Hash("m_fCooldown"))
      return write_val(a.cd_rem > 0.0f ? g_Runtime.game_time + a.cd_rem : 0.0f);
    if (field_hash == Hash("m_flOverrideCastPoint"))
      return write_val(a.cast_point);
    if (field_hash == Hash("m_iCurrentCharges")) {
      auto cit = g_Runtime.action_charges.find(target_raw);
      return write_val(cit != g_Runtime.action_charges.end() ? cit->second : 0);
    }
    if (field_hash == Hash("m_nPurchasedPrice")) {
      auto kit = g_Runtime.action_costs.find(target_raw);
      return write_val(kit != g_Runtime.action_costs.end() ? kit->second : 0);
    }
  }
  return false;
}

// ==================== Entity Traversal & Probing Helpers (Live Mode)
// ====================

const char *SafeReadCStringPtr(void *p) noexcept {
  if (!p)
    return "";
  uintptr_t addr = reinterpret_cast<uintptr_t>(p);
  char test = 0;
  if (!sdk::schema::safe_read<char>(addr, &test))
    return "";
  return reinterpret_cast<const char *>(p);
}

bool LooksLikeIdentifierString(const char *s, size_t max_len) noexcept {
  if (!s)
    return false;
  char buf[128]{};
  if (!SafeCopyCStringSEH(s, buf, (std::min)(max_len, sizeof(buf))))
    return false;
  size_t len = std::strlen(buf);
  if (len < 3)
    return false;
  bool has_alpha_or_under = false;
  for (size_t i = 0; i < len; ++i) {
    unsigned char c = static_cast<unsigned char>(buf[i]);
    if (c < 0x20 || c >= 0x7F)
      return false;
    if ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || c == '_')
      has_alpha_or_under = true;
  }
  return has_alpha_or_under;
}

// Entity patterns are validated against semantic expectations in _patterns.hpp;
// any mismatch makes the resolver return 0. Surface that once instead of
// silently running the live entity path on zeros or stale fallbacks.
void WarnEntityPatternsUnresolvedOnce() noexcept {
  static std::atomic<bool> s_warned{false};
  if (s_warned.exchange(true, std::memory_order_relaxed))
    return;
  OutputDebugStringA(
      "[Fentanyl] entity patterns unresolved (chunk/stride/handle); live "
      "entity traversal disabled until client.dll patterns are refreshed\n");
}

std::string ReadEntityDesignerNameLive(const void *ent_ptr, uint32_t stride,
                                       uint32_t handle_disp) noexcept {
  if (!ent_ptr)
    return {};
  void *identity = nullptr;
  if (!SafeCopyBytesSEH(reinterpret_cast<uintptr_t>(ent_ptr) +
                            sdk::schema::resolve_offset(
                                "client.dll", "CEntityInstance", "m_pEntity"),
                        &identity, sizeof(identity)) ||
      !identity) {
    return {};
  }

  static int32_t s_designer_off = -2;
  if (s_designer_off == -2) {
    int32_t off = sdk::schema::resolve_offset("client.dll", "CEntityIdentity",
                                              "m_designerName");
    if (off < 0)
      off = sdk::schema::resolve_offset("engine2.dll", "CEntityIdentity",
                                        "m_designerName");
    s_designer_off = off;
  }

  uintptr_t id_addr = reinterpret_cast<uintptr_t>(identity);
  if (s_designer_off > 0) {
    const char *str_ptr = nullptr;
    char buf[128]{};
    if (sdk::schema::safe_read<const char *>(
            id_addr + static_cast<uintptr_t>(s_designer_off), &str_ptr) &&
        str_ptr && SafeCopyCStringSEH(str_ptr, buf, sizeof(buf))) {
      return std::string(buf);
    }
    return {};
  }

  // Dynamic slot probe on CEntityIdentity if not exposed by schema scope
  static int32_t s_probed_off = -1;
  uint32_t scan_lim =
      stride > sizeof(uintptr_t) * 2
          ? stride
          : static_cast<uint32_t>(
                (std::max)(0, GetSchemaClassSize("client.dll",
                                                 "CEntityIdentity")));
  if (scan_lim <= sizeof(uintptr_t) * 2)
    return {};
  if (s_probed_off < 0) {
    for (uint32_t off = sizeof(uintptr_t) * 2;
         off + sizeof(uintptr_t) <= scan_lim; off += sizeof(uintptr_t)) {
      if (off == handle_disp)
        continue;
      const char *cand = nullptr;
      if (!sdk::schema::safe_read<const char *>(id_addr + off, &cand) || !cand)
        continue;
      if (LooksLikeIdentifierString(cand, 128)) {
        char buf[128]{};
        SafeCopyCStringSEH(cand, buf, sizeof(buf));
        if (std::strchr(buf, '_') != nullptr ||
            std::strcmp(buf, "worldspawn") == 0) {
          s_probed_off = static_cast<int32_t>(off);
          return std::string(buf);
        }
      }
    }
    return {};
  }

  const char *str_ptr = nullptr;
  char buf[128]{};
  if (sdk::schema::safe_read<const char *>(
          id_addr + static_cast<uintptr_t>(s_probed_off), &str_ptr) &&
      str_ptr && SafeCopyCStringSEH(str_ptr, buf, sizeof(buf))) {
    return std::string(buf);
  }
  return {};
}

bool ReadRawEHandleFromEntity(const void *ent_ptr,
                              uint32_t *out_ehandle) noexcept {
  if (!ent_ptr || !out_ehandle)
    return false;
  int32_t p_ent_off =
      sdk::schema::resolve_offset("client.dll", "CEntityInstance", "m_pEntity");
  if (p_ent_off < 0)
    return false;
  void *identity = nullptr;
  if (!sdk::schema::safe_read<void *>(reinterpret_cast<uintptr_t>(ent_ptr) +
                                          static_cast<uintptr_t>(p_ent_off),
                                      &identity) ||
      !identity) {
    return false;
  }
  uint32_t h_disp = patterns::client::resolve_entity_handle_disp();
  if (h_disp == 0)
    return false;
  return sdk::schema::safe_read<uint32_t>(
      reinterpret_cast<uintptr_t>(identity) + h_disp, out_ehandle);
}

void *ResolveEntityByIndexRaw(uint32_t index) noexcept {
  if (g_Mock.enabled || !GetClientBase() || index >= 0x8000u)
    return nullptr;

  uintptr_t ges_addr = globals::client::resolve_dwGameEntitySystem();
  if (!ges_addr)
    return nullptr;

  uintptr_t ent_sys = 0;
  if (!sdk::schema::safe_read<uintptr_t>(ges_addr, &ent_sys) || !ent_sys) {
    return nullptr;
  }

  uint32_t chunk_disp = patterns::client::resolve_entity_chunk_disp();
  uint32_t stride = patterns::client::resolve_entity_identity_stride();
  if (chunk_disp == 0 || stride == 0) {
    WarnEntityPatternsUnresolvedOnce();
    return nullptr;
  }

  uintptr_t chunk_ptr = 0;
  if (!sdk::schema::safe_read<uintptr_t>(ent_sys + chunk_disp +
                                             sizeof(uintptr_t) * (index >> 9),
                                         &chunk_ptr) ||
      !chunk_ptr) {
    return nullptr;
  }

  uintptr_t identity =
      chunk_ptr + static_cast<uintptr_t>(stride) * (index & 0x1FFu);
  uintptr_t ent_ptr = 0;
  if (!sdk::schema::safe_read<uintptr_t>(identity, &ent_ptr) || !ent_ptr) {
    return nullptr;
  }
  return reinterpret_cast<void *>(ent_ptr);
}

void *ResolveEntityFromHandleRaw(dota::Handle h) noexcept {
  if (g_Mock.enabled || !h.IsValid())
    return nullptr;
  void *ent = ResolveEntityByIndexRaw(h.Index());
  if (!ent)
    return nullptr;

  uint32_t raw_ehandle = 0;
  if (ReadRawEHandleFromEntity(ent, &raw_ehandle)) {
    uint32_t serial = (raw_ehandle >> 15) & 0x1FFFFu;
    if (h.Serial() != 0 && serial != h.Serial())
      return nullptr;
  }
  return ent;
}

dota::Handle HandleFromRawPtrInternal(const void *raw_ptr) noexcept {
  if (g_Mock.enabled || !raw_ptr)
    return {};
  uint32_t raw_ehandle = 0xFFFFFFFFu;
  if (!ReadRawEHandleFromEntity(raw_ptr, &raw_ehandle)) {
    return {};
  }
  sdk::CHandle ch{raw_ehandle};
  return ch.to_handle();
}

// Reads C_UtlVectorEmbeddedNetworkVar<T> header safely regardless of leading
// vtable vs raw CUtlVector layout
bool ReadEmbeddedNetworkVarVectorSEH(uintptr_t blob_addr, uintptr_t client_base,
                                     int32_t *out_size,
                                     uintptr_t *out_data) noexcept {
  if (!blob_addr || !out_size || !out_data)
    return false;
  *out_size = 0;
  *out_data = 0;
  __try {
    uintptr_t slot0 = *reinterpret_cast<const uintptr_t *>(blob_addr);
    bool has_vtable = (client_base != 0 && slot0 >= client_base &&
                       slot0 < client_base + 0x10000000ULL);
    if (!has_vtable && slot0 > 0x100000ULL &&
        *reinterpret_cast<const int32_t *>(blob_addr) > 1024) {
      has_vtable = true;
    }
    uintptr_t vec_addr = has_vtable ? (blob_addr + sizeof(void *)) : blob_addr;
    const auto *v =
        reinterpret_cast<const CNetworkUtlVectorRaw<uint8_t> *>(vec_addr);
    if (v->size <= 0 || v->size > 256 || !v->data)
      return false;
    *out_size = v->size;
    *out_data = reinterpret_cast<uintptr_t>(v->data);
    return true;
  } __except (EXCEPTION_EXECUTE_HANDLER) {
    *out_size = 0;
    *out_data = 0;
    return false;
  }
}

void FillHeroInfoFromRawSEH(sdk::C_DOTA_BaseNPC *npc, dota::Handle h,
                            dota::EntityKind kind, dota::HeroInfo &out,
                            char *out_unit_name, size_t unit_name_cap,
                            int32_t *out_player_id,
                            int32_t *out_facet_id) noexcept {
  out = {};
  out.id = h;
  out.kind = kind;
  if (out_unit_name && unit_name_cap > 0)
    out_unit_name[0] = '\0';
  if (out_player_id)
    *out_player_id = -1;
  if (out_facet_id)
    *out_facet_id = 0;
  if (!npc)
    return;

  __try {
    out.team = static_cast<dota::Team>(npc->m_iTeamNum());
    out.life_state = npc->m_lifeState();
    out.hp = static_cast<float>(npc->m_iHealth());
    out.max_hp = static_cast<float>(npc->m_iMaxHealth());
    out.is_alive = (out.life_state == 0 && out.hp > 0.0f);
    out.hp_regen = npc->m_flHealthThinkRegen();
    out.mana = npc->m_flMana();
    out.max_mana = npc->m_flMaxMana();
    out.mana_regen = npc->m_flManaThinkRegen();
    out.armor = npc->m_flPhysicalArmorValue();
    out.magic_resist = npc->m_flMagicalResistanceValue();
    out.move_speed = static_cast<float>(npc->m_iMoveSpeed());
    out.attack_range = static_cast<float>(npc->m_iAttackRange());
    out.states = static_cast<dota::UnitState>(npc->m_nUnitState64());
    out.is_illusion = npc->m_bIsIllusion();
    out.is_clone = npc->m_bIsClone();
    out.level = static_cast<uint8_t>(npc->m_iCurrentLevel());

    if (auto *sn =
            static_cast<sdk::CGameSceneNode *>(npc->m_pGameSceneNode())) {
      out.pos = sn->m_vecAbsOrigin();
      out.yaw = sn->m_angAbsRotation().yaw;
      out.is_dormant = sn->m_bDormant();
    }

    if (out_player_id) {
      if (const void *pid_ptr = npc->m_nPlayerOwnerID()) {
        std::memcpy(out_player_id, pid_ptr, sizeof(int32_t));
      }
    }

    if (kind == dota::EntityKind::Hero) {
      auto *hero = static_cast<sdk::C_DOTA_BaseNPC_Hero *>(npc);
      out.level = static_cast<uint8_t>(hero->m_iCurrentLevel());
      out.str = hero->m_flStrengthTotal();
      out.agi = hero->m_flAgilityTotal();
      out.intel = hero->m_flIntellectTotal();

      sdk::CHandle repl = hero->m_hReplicatingOtherHeroModel();
      if (repl.is_valid() && !out.is_illusion) {
        out.is_clone = true;
        out.real_hero_id = repl.to_handle();
      }
      if (out_facet_id) {
        if (const void *fk = hero->m_iHeroFacetKey()) {
          std::memcpy(out_facet_id, fk, sizeof(int32_t));
        }
      }
    }

    const char *unit_name = SafeReadCStringPtr(npc->m_iszUnitName());
    if (unit_name && unit_name[0] != '\0') {
      out.name_hash = dota::Hash(unit_name);
      if (out_unit_name && unit_name_cap > 0) {
        std::strncpy(out_unit_name, unit_name, unit_name_cap - 1);
        out_unit_name[unit_name_cap - 1] = '\0';
      }
    }
  } __except (EXCEPTION_EXECUTE_HANDLER) {
  }
}

void FillActionInfoFromRawSEH(sdk::C_DOTABaseAbility *ab, dota::Handle act_h,
                              dota::Handle owner_h, const dota::HeroInfo &owner,
                              uint8_t slot, float game_time, bool is_item,
                              dota::ActionInfo &out, int32_t *out_charges,
                              int32_t *out_cost) noexcept {
  out = {};
  out.id = act_h;
  out.owner = owner_h;
  out.slot = slot;
  if (out_charges)
    *out_charges = 0;
  if (out_cost)
    *out_cost = 0;
  if (!ab)
    return;

  __try {
    out.level = static_cast<uint8_t>(ab->m_iLevel());
    out.is_learned = out.level > 0;
    out.is_hidden = ab->m_bHidden();
    out.is_toggled = ab->m_bToggleState();
    out.is_in_phase = ab->m_bInAbilityPhase();
    out.is_autocast = ab->m_bAutoCastState();
    out.cd_max = ab->m_flCooldownLength();
    out.cd_rem = (std::max)(0.0f, ab->m_fCooldown() - game_time);
    out.mana_cost = static_cast<float>(ab->m_iManaCost());
    out.cast_point = ab->m_flOverrideCastPoint();

    if (is_item) {
      auto *item = static_cast<sdk::C_DOTA_Item *>(ab);
      if (out_charges)
        *out_charges = item->m_iCurrentCharges();
      if (out_cost)
        *out_cost = item->m_nPurchasedPrice();
      out.is_learned = true;
    } else {
      if (out_charges)
        *out_charges = ab->m_nAbilityCurrentCharges();
    }

    bool silenced = dota::HasFlag(owner.states, dota::UnitState::Silenced);
    bool stunned = dota::HasFlag(owner.states, dota::UnitState::Stunned) ||
                   dota::HasFlag(owner.states, dota::UnitState::Hexed);
    out.is_ready = out.is_learned && !out.is_hidden && (out.cd_rem <= 0.0f) &&
                   (owner.mana >= out.mana_cost) && !silenced && !stunned;
  } __except (EXCEPTION_EXECUTE_HANDLER) {
  }
}

bool ExtractModifierListSEH(sdk::C_DOTA_BaseNPC *npc, dota::Handle owner_h,
                            void **out_buffs, size_t max_buffs,
                            size_t *out_count) noexcept {
  if (!npc || !out_buffs || !out_count || max_buffs == 0)
    return false;
  *out_count = 0;
  const void *mod_mgr_blob = npc->m_ModifierManager();
  if (!mod_mgr_blob)
    return false;

  int32_t compact_off = sdk::schema::resolve_offset(
      "client.dll", "CDOTA_ModifierManager", "m_bCompactBuffListPending");
  if (compact_off <= static_cast<int32_t>(sizeof(void *))) {
    compact_off = GetSchemaClassSize("client.dll", "CDOTA_ModifierManager");
  }
  if (compact_off <= static_cast<int32_t>(sizeof(void *)))
    return false;

  uintptr_t mgr = reinterpret_cast<uintptr_t>(mod_mgr_blob);
  for (int32_t cand = static_cast<int32_t>(sizeof(void *));
       cand + static_cast<int32_t>(sizeof(CNetworkUtlVectorRaw<void *>)) <=
       compact_off + 8;
       cand += static_cast<int32_t>(sizeof(void *))) {
    int32_t sz = 0;
    uintptr_t data_ptr = 0;
    if (!ReadVecHeaderSEH(mgr + static_cast<uintptr_t>(cand), &sz, &data_ptr))
      continue;
    if (sz <= 0 || sz > 128 || data_ptr < 0x10000ULL)
      continue;

    void *first_buff = nullptr;
    if (!sdk::schema::safe_read<void *>(data_ptr, &first_buff) || !first_buff)
      continue;

    sdk::CHandle parent_ch{};
    __try {
      parent_ch = static_cast<sdk::CDOTA_Buff *>(first_buff)->m_hParent();
    } __except (EXCEPTION_EXECUTE_HANDLER) {
      continue;
    }
    if (!parent_ch.is_valid() || parent_ch.to_handle() != owner_h)
      continue;

    size_t n = (std::min)(max_buffs, static_cast<size_t>(sz));
    size_t written = 0;
    for (size_t i = 0; i < n; ++i) {
      void *bptr = nullptr;
      if (sdk::schema::safe_read<void *>(data_ptr + i * sizeof(void *),
                                         &bptr) &&
          bptr) {
        out_buffs[written++] = bptr;
      }
    }
    *out_count = written;
    return true;
  }
  return false;
}

bool ReadBuffDetailsSEH(void *buff_ptr, char *out_name, size_t name_cap,
                        int32_t *out_serial, float *out_duration,
                        float *out_die_time, int32_t *out_stacks,
                        dota::Handle *out_caster, dota::Handle *out_ability,
                        dota::Handle *out_parent, int32_t *out_team) noexcept {
  if (!buff_ptr || !out_name || name_cap == 0)
    return false;
  out_name[0] = '\0';
  __try {
    auto *b = static_cast<sdk::CDOTA_Buff *>(buff_ptr);
    const char *nm = SafeReadCStringPtr(b->m_name());
    if (nm && nm[0] != '\0') {
      std::strncpy(out_name, nm, name_cap - 1);
      out_name[name_cap - 1] = '\0';
    }
    if (out_serial)
      *out_serial = b->m_iSerialNumber();
    if (out_duration)
      *out_duration = b->m_flDuration();
    if (out_die_time)
      *out_die_time = b->m_flDieTime();
    if (out_stacks)
      *out_stacks = b->m_iStackCount();
    if (out_caster)
      *out_caster = b->m_hCaster().to_handle();
    if (out_ability)
      *out_ability = b->m_hAbility().to_handle();
    if (out_parent)
      *out_parent = b->m_hParent().to_handle();
    if (out_team)
      *out_team = b->m_iTeam();
    return out_name[0] != '\0';
  } __except (EXCEPTION_EXECUTE_HANDLER) {
    out_name[0] = '\0';
    return false;
  }
}

dota::Handle AllocLiveBuffHandleLocked(dota::Handle parent, int32_t serial,
                                       dota::Hash32 name_hash) {
  uint64_t key = (static_cast<uint64_t>(parent.Index()) << 48) ^
                 (static_cast<uint64_t>(static_cast<uint32_t>(serial)) << 16) ^
                 static_cast<uint64_t>(name_hash);
  if (auto it = g_Runtime.live_buff_handles.find(key);
      it != g_Runtime.live_buff_handles.end()) {
    return it->second;
  }
  uint64_t seq = g_Runtime.next_live_buff_seq++;
  dota::Handle h{(seq << 32) | 0x7000ULL | (seq & 0x0FFFull)};
  g_Runtime.live_buff_handles[key] = h;
  return h;
}

void FillMockBundleLocked(uint64_t hraw, dota::Handle h, const MockUnit &mu,
                          uint32_t tick, bool skip_stale_erase = false);
void EraseMockBundleLocked(dota::Handle h);

CachedUnitBundle *GetOrBuildUnitBundle(dota::Handle h) {
  // SAM-174 round 2: per-tick handle->pointer cache. The tick tag is the
  // single freshness gate in both modes (the mock only substitutes the fill
  // source); repeats within a tick are tag hits — one cached load per
  // handle per tick (see Entity_CacheStats / B0-8). Counting runs only while
  // armed via Entity_CacheStatsArm, so the release hot path pays one
  // predictable branch instead of atomic RMWs.
  const bool armed =
      g_Ind.entity_cache_stats_armed.load(std::memory_order_relaxed);
  if (!h.IsValid()) {
    if (armed)
      g_Ind.entity_cache_misses.fetch_add(1, std::memory_order_relaxed);
    return nullptr;
  }
  const uint32_t tick = g_Runtime.tick_count;
  if (g_Mock.enabled) {
    auto it = g_Runtime.unit_cache.find(h.raw);
    const bool hit = it != g_Runtime.unit_cache.end() &&
                     it->second.tick == tick && tick != 0;
    if (armed) {
      if (hit)
        g_Ind.entity_cache_hits.fetch_add(1, std::memory_order_relaxed);
      else
        g_Ind.entity_cache_misses.fetch_add(1, std::memory_order_relaxed);
    }
    if (it == g_Runtime.unit_cache.end())
      return nullptr;
    // Fresh tag: one load per handle per tick — serve the cached bundle
    // without touching g_Mock.mtx or rebuilding anything (B0-8).
    if (hit)
      return &it->second;
    // Stale tag (tick advanced without a re-sync, or tick 0): revalidate the
    // bundle from the mock store instead of retagging torn data. The Tick
    // path holds g_Mock.mtx already, so take it only when it is free.
    {
      std::unique_lock<std::mutex> mlock(g_Mock.mtx, std::try_to_lock);
      if (mlock.owns_lock()) {
        if (auto uit = g_Mock.units.find(h.raw); uit != g_Mock.units.end()) {
          FillMockBundleLocked(h.raw, h, uit->second, tick);
          auto fresh = g_Runtime.unit_cache.find(h.raw);
          return fresh != g_Runtime.unit_cache.end() ? &fresh->second
                                                    : nullptr;
        }
        // The unit left the mock store: drop the stale bundle and its rows.
        EraseMockBundleLocked(h);
        return nullptr;
      }
    }
    // The mock lock is busy (a concurrent mutation holds it): serve the
    // previous tick's bundle as-is — still a counted miss, never retagged
    // as fresh without revalidation.
    return &it->second;
  }

  auto &b = g_Runtime.unit_cache[h.raw];
  if (b.tick == tick && tick != 0) {
    if (armed)
      g_Ind.entity_cache_hits.fetch_add(1, std::memory_order_relaxed);
    return &b;
  }
  if (armed)
    g_Ind.entity_cache_misses.fetch_add(1, std::memory_order_relaxed);
  void *raw = ResolveEntityFromHandleRaw(h);
  if (!raw)
    return nullptr;

  dota::EntityKind inferred_kind = dota::EntityKind::Unknown;
  const void *ci = GetEntityClassInfoSEH(raw);
  if (ci) {
    std::lock_guard<std::mutex> slock(g_DynSchemaMtx);
    if (const DynamicClassMeta *cm = EnsureDynamicClassMetaLocked(ci)) {
      b.class_name = cm->name;
      b.class_hash = cm->name_hash;
      // Scan families come from the dump-derived census via
      // dota/generated/entity_scan_families.gen.hpp (just gen-routing).
      if (cm->ancestor_hashes.count(dota::scan::kScanHero))
        inferred_kind = dota::EntityKind::Hero;
      else if (cm->ancestor_hashes.count(dota::scan::kScanTower))
        inferred_kind = dota::EntityKind::Tower;
      else if (cm->ancestor_hashes.count(dota::scan::kScanBuilding))
        inferred_kind = dota::EntityKind::Building;
      else if (cm->ancestor_hashes.count(dota::scan::kScanCourier))
        inferred_kind = dota::EntityKind::Courier;
      else if (cm->ancestor_hashes.count(dota::scan::kScanObsWard))
        inferred_kind = dota::EntityKind::Ward;
      else if (cm->ancestor_hashes.count(dota::scan::kScanCreep))
        inferred_kind = dota::EntityKind::Creep;
    }
  }

  auto *npc = static_cast<sdk::C_DOTA_BaseNPC *>(raw);
  char uname_buf[192]{};
  FillHeroInfoFromRawSEH(npc, h, inferred_kind, b.info, uname_buf,
                         sizeof(uname_buf), &b.player_id, &b.facet_id);
  b.unit_name = uname_buf;
  if (b.unit_name.empty()) {
    b.unit_name = ReadEntityDesignerNameLive(
        raw, patterns::client::resolve_entity_identity_stride(),
        patterns::client::resolve_entity_handle_disp());
    if (!b.unit_name.empty() && b.info.name_hash == 0) {
      b.info.name_hash = dota::Hash(b.unit_name);
    }
  }

  b.actions.clear();
  b.abilities.clear();
  b.items.clear();
  b.buffs.clear();

  uint32_t stride = patterns::client::resolve_entity_identity_stride();
  uint32_t hdisp = patterns::client::resolve_entity_handle_disp();

  int32_t ab_size = 0;
  uintptr_t ab_data = 0;
  if (ReadVecHeaderSEH(reinterpret_cast<uintptr_t>(npc->m_vecAbilities()),
                       &ab_size, &ab_data) &&
      ab_data && ab_size > 0 && ab_size < 64) {
    for (int32_t i = 0; i < ab_size; ++i) {
      sdk::CHandle ch{};
      if (!sdk::schema::safe_read<sdk::CHandle>(
              ab_data + static_cast<size_t>(i) * sizeof(sdk::CHandle), &ch))
        continue;
      dota::Handle ab_h = ch.to_handle();
      if (!ab_h.IsValid())
        continue;
      void *ab_raw = ResolveEntityFromHandleRaw(ab_h);
      if (!ab_raw)
        continue;
      dota::ActionInfo ainfo{};
      int32_t charges = 0, cost = 0;
      FillActionInfoFromRawSEH(static_cast<sdk::C_DOTABaseAbility *>(ab_raw),
                               ab_h, h, b.info, static_cast<uint8_t>(i),
                               g_Runtime.game_time, false, ainfo, &charges,
                               &cost);
      std::string ab_name = ReadEntityDesignerNameLive(ab_raw, stride, hdisp);
      if (!ab_name.empty()) {
        ainfo.name_hash = dota::Hash(ab_name);
        g_Runtime.action_names[ab_h.raw] = std::move(ab_name);
      }
      g_Runtime.action_charges[ab_h.raw] = charges;
      b.abilities.push_back(ab_h);
      b.actions.push_back(ainfo);
      g_Runtime.action_cache[ab_h.raw] = ainfo;
    }
  }

  if (auto *inv =
          reinterpret_cast<sdk::C_DOTA_UnitInventory *>(npc->m_Inventory())) {
    int32_t it_size = 0;
    uintptr_t it_data = 0;
    if (ReadVecHeaderSEH(reinterpret_cast<uintptr_t>(inv->m_hItems()), &it_size,
                         &it_data) &&
        it_data && it_size > 0 && it_size <= 27) {
      for (int32_t s = 0; s < it_size && s <= 16; ++s) {
        sdk::CHandle ch{};
        if (!sdk::schema::safe_read<sdk::CHandle>(
                it_data + static_cast<size_t>(s) * sizeof(sdk::CHandle), &ch))
          continue;
        dota::Handle it_h = ch.to_handle();
        if (!it_h.IsValid())
          continue;
        void *it_raw = ResolveEntityFromHandleRaw(it_h);
        if (!it_raw)
          continue;
        dota::ActionInfo ainfo{};
        int32_t charges = 0, cost = 0;
        FillActionInfoFromRawSEH(static_cast<sdk::C_DOTABaseAbility *>(it_raw),
                                 it_h, h, b.info, static_cast<uint8_t>(s),
                                 g_Runtime.game_time, true, ainfo, &charges,
                                 &cost);
        ainfo.behavior = ainfo.behavior | dota::AbilityBehavior::Item;
        ainfo.is_in_backpack = (s >= 6 && s <= 8);
        ainfo.is_in_stash = (s >= 9 && s <= 14);
        if (ainfo.is_in_backpack || ainfo.is_in_stash ||
            dota::HasFlag(b.info.states, dota::UnitState::Muted)) {
          ainfo.is_ready = false;
        }
        std::string it_name = ReadEntityDesignerNameLive(it_raw, stride, hdisp);
        if (!it_name.empty()) {
          ainfo.name_hash = dota::Hash(it_name);
          if (cost <= 0)
            cost = LookupCanonicalItemCost(ainfo.name_hash);
          g_Runtime.action_names[it_h.raw] = std::move(it_name);
        }
        g_Runtime.action_charges[it_h.raw] = charges;
        g_Runtime.action_costs[it_h.raw] = cost;
        b.items.push_back(it_h);
        b.actions.push_back(ainfo);
        g_Runtime.action_cache[it_h.raw] = ainfo;
      }
    }
  }

  // Walk modifiers via CDOTA_ModifierManager
  void *raw_buffs[128]{};
  size_t buff_cnt = 0;
  if (ExtractModifierListSEH(npc, h, raw_buffs, 128, &buff_cnt)) {
    for (size_t i = 0; i < buff_cnt; ++i) {
      char bname[192]{};
      int32_t serial = 0, stacks = 0, bteam = 0;
      float dur = 0.0f, die_t = 0.0f;
      dota::Handle caster{}, ab{}, parent{};
      if (!ReadBuffDetailsSEH(raw_buffs[i], bname, sizeof(bname), &serial, &dur,
                              &die_t, &stacks, &caster, &ab, &parent, &bteam)) {
        continue;
      }
      dota::Hash32 nh = dota::Hash(bname);
      dota::Handle bh = AllocLiveBuffHandleLocked(h, serial, nh);
      CachedBuffInfo bi{};
      bi.id = bh;
      bi.parent = h;
      bi.caster = caster;
      bi.ability = ab;
      bi.name = bname;
      bi.name_hash = nh;
      bi.duration = dur;
      bi.die_time = die_t;
      bi.stacks = stacks;
      bi.serial = serial;
      bi.live_ptr = raw_buffs[i];
      if (bteam != 0 &&
          static_cast<uint8_t>(bteam) != static_cast<uint8_t>(b.info.team)) {
        bi.is_debuff = true;
      } else if (caster.IsValid() && caster != h) {
        if (auto *cb = g_Runtime.unit_cache.find(caster.raw) !=
                               g_Runtime.unit_cache.end()
                           ? &g_Runtime.unit_cache[caster.raw]
                           : nullptr) {
          if (cb->info.team != dota::Team::None &&
              cb->info.team != b.info.team) {
            bi.is_debuff = true;
          }
        }
      }
      g_Runtime.buff_cache[bh.raw] = std::move(bi);
      b.buffs.push_back(bh);
    }
  }

  b.tick = g_Runtime.tick_count;
  return &b;
}

dota::Handle AllocateMockHandle() noexcept {
  uint64_t seq = g_Mock.next_handle_seq++;
  uint64_t idx = seq & 0x7FFFull;
  if (idx == 0) {
    seq = g_Mock.next_handle_seq++;
    idx = seq & 0x7FFFull;
  }
  return {(seq << 32) | idx};
}

// Defined next to the live identity walk; declared here so the mock sync
// exercises the same bounded table.
void RecordCensusClassLocked(dota::Hash32 class_hash, dota::Handle h);

// Drops this parent's buff rows (a single-unit refresh owns its parent only;
// the full sync below clears buff_cache wholesale instead).
void EraseMockBuffRowsLocked(dota::Handle h) {
  for (auto it = g_Runtime.buff_cache.begin();
       it != g_Runtime.buff_cache.end();) {
    if (it->second.parent == h)
      it = g_Runtime.buff_cache.erase(it);
    else
      ++it;
  }
}

// Drops one mock unit's action rows (abilities + items listed on its bundle).
void EraseMockActionRowsLocked(const CachedUnitBundle &b) {
  for (dota::Handle ah : b.abilities) {
    g_Runtime.action_cache.erase(ah.raw);
    g_Runtime.action_names.erase(ah.raw);
    g_Runtime.action_costs.erase(ah.raw);
    g_Runtime.action_charges.erase(ah.raw);
  }
  for (dota::Handle ih : b.items) {
    g_Runtime.action_cache.erase(ih.raw);
    g_Runtime.action_names.erase(ih.raw);
    g_Runtime.action_costs.erase(ih.raw);
    g_Runtime.action_charges.erase(ih.raw);
  }
}

// Fills one mock unit's bundle + its action/buff cache rows in place. The
// per-tick sync calls this for every unit (fill at tick start); the
// stale-tick path in GetOrBuildUnitBundle reuses it for a single unit, so a
// bundle whose tick lagged is revalidated from the mock store instead of
// being retagged blind. Caller must hold g_Runtime.mtx and g_Mock.mtx (the
// sync holds both; the serve path takes g_Mock.mtx via try_to_lock).
// hraw must exist in g_Mock.units.
void FillMockBundleLocked(uint64_t hraw, dota::Handle h, const MockUnit &mu,
                          uint32_t tick, bool skip_stale_erase) {
  CachedUnitBundle b{};
  b.tick = tick;
  b.info = mu.info;
  b.unit_name = mu.unit_name;
  b.class_name = mu.class_name;
  b.class_hash = mu.class_hash;
  b.abilities = mu.abilities;
  b.items = mu.items;
  b.buffs = mu.buffs;
  if (mu.is_local_hero || h == g_Mock.local_hero) {
    b.player_id = g_Mock.local_player_id;
  }
  if (auto sit = g_Mock.schema_fields.find(hraw);
      sit != g_Mock.schema_fields.end()) {
    if (auto fit = sit->second.find(dota::Hash("m_iHeroFacetKey"));
        fit != sit->second.end() && fit->second.size() >= sizeof(int32_t)) {
      std::memcpy(&b.facet_id, fit->second.data(), sizeof(int32_t));
    }
    if (auto pit = sit->second.find(dota::Hash("m_nPlayerOwnerID"));
        pit != sit->second.end() && pit->second.size() >= sizeof(int32_t)) {
      std::memcpy(&b.player_id, pit->second.data(), sizeof(int32_t));
    }
  }

  // A refresh must not leave rows of removed actions/buffs behind (the full
  // sync clears the caches wholesale; a single refresh only owns this unit):
  // erase the previous rows first, the fill loops below rewrite the live
  // ones (mirrors the buff-row handling).
  if (auto oit = g_Runtime.unit_cache.find(hraw);
      oit != g_Runtime.unit_cache.end())
    EraseMockActionRowsLocked(oit->second);
  // SAM-174 review round 1: the full sync cleared buff_cache wholesale, so
  // the per-unit erase would scan other units' fresh rows (O(UxB) dead work).
  if (!skip_stale_erase)
    EraseMockBuffRowsLocked(h);

  for (dota::Handle ah : mu.abilities) {
    if (auto ait = g_Mock.actions.find(ah.raw); ait != g_Mock.actions.end()) {
      dota::ActionInfo ainfo = ait->second.info;
      ainfo.id = ah;
      ainfo.owner = h;
      b.actions.push_back(ainfo);
      g_Runtime.action_cache[ah.raw] = ainfo;
      g_Runtime.action_names[ah.raw] = ait->second.name;
      g_Runtime.action_costs[ah.raw] = ait->second.cost;
      g_Runtime.action_charges[ah.raw] = ait->second.charges;
    }
  }
  for (dota::Handle ih : mu.items) {
    if (auto ait = g_Mock.actions.find(ih.raw); ait != g_Mock.actions.end()) {
      dota::ActionInfo ainfo = ait->second.info;
      ainfo.id = ih;
      ainfo.owner = h;
      ainfo.behavior = ainfo.behavior | dota::AbilityBehavior::Item;
      b.actions.push_back(ainfo);
      g_Runtime.action_cache[ih.raw] = ainfo;
      g_Runtime.action_names[ih.raw] = ait->second.name;
      g_Runtime.action_costs[ih.raw] = ait->second.cost;
      g_Runtime.action_charges[ih.raw] = ait->second.charges;
    }
  }

  for (dota::Handle bh : mu.buffs) {
    if (auto bit = g_Mock.buffs.find(bh.raw); bit != g_Mock.buffs.end()) {
      const MockBuff &mb = bit->second;
      CachedBuffInfo bi{};
      bi.id = mb.id;
      bi.parent = h;
      bi.caster = mb.caster;
      bi.ability = mb.ability;
      bi.name = mb.name;
      bi.name_hash = mb.name_hash;
      bi.duration = mb.duration;
      bi.die_time = mb.die_time;
      bi.stacks = mb.stacks;
      bi.is_debuff = mb.is_debuff;
      g_Runtime.buff_cache[bh.raw] = std::move(bi);
    }
  }

  g_Runtime.unit_cache[hraw] = std::move(b);
}

// Drops a stale bundle whose unit left the mock store, with that unit's
// action and buff rows (mirrors the sync's clear-then-fill for one unit).
void EraseMockBundleLocked(dota::Handle h) {
  if (auto it = g_Runtime.unit_cache.find(h.raw);
      it != g_Runtime.unit_cache.end()) {
    EraseMockActionRowsLocked(it->second);
    g_Runtime.unit_cache.erase(it);
  }
  EraseMockBuffRowsLocked(h);
}

// Rebuilds g_Runtime views cleanly from g_Mock (caller must hold g_Mock.mtx and
// g_Runtime.mtx)
void SyncRuntimeFromMockLocked(bool publish_ring) {
  g_Runtime.game_time = g_Mock.game_time;
  g_Runtime.dota_time = g_Mock.dota_time;
  g_Runtime.game_state = static_cast<dota::Enum::GameState>(g_Mock.game_state);
  g_Runtime.is_daytime = g_Mock.is_daytime;
  g_Runtime.is_nightstalker_night = g_Mock.is_nightstalker_night;
  g_Runtime.time_of_day = g_Mock.time_of_day;
  g_Runtime.glyph_cd = g_Mock.glyph_cooldown_until;
  g_Runtime.scan_cd = g_Mock.scan_cooldown_until;
  g_Runtime.scan_charges = g_Mock.scan_charges;
  g_Runtime.local_hero = g_Mock.local_hero;
  g_Runtime.local_player_id = g_Mock.local_player_id;
  g_Runtime.tempest_double = {};

  g_Runtime.all_heroes.clear();
  g_Runtime.all_creeps.clear();
  g_Runtime.all_towers.clear();
  g_Runtime.all_buildings.clear();
  g_Runtime.all_couriers.clear();
  g_Runtime.all_live_entities.clear();
  g_Runtime.controlled_units.clear();
  g_Runtime.unit_cache.clear();
  g_Runtime.action_cache.clear();
  g_Runtime.action_names.clear();
  g_Runtime.action_costs.clear();
  g_Runtime.action_charges.clear();
  g_Runtime.buff_cache.clear();

  dota::Team local_team = dota::Team::None;
  if (auto luit = g_Mock.units.find(g_Mock.local_hero.raw);
      luit != g_Mock.units.end()) {
    local_team = luit->second.info.team;
  }

  for (uint64_t hraw : g_Mock.unit_order) {
    auto it = g_Mock.units.find(hraw);
    if (it == g_Mock.units.end())
      continue;
    const MockUnit &mu = it->second;
    dota::Handle h = mu.info.id;
    g_Runtime.all_live_entities.push_back(h);

    // Caches were cleared wholesale above: no stale rows exist for this
    // unit yet, skip the per-unit erase (O(UxB) dead scans otherwise).
    FillMockBundleLocked(hraw, h, mu, g_Runtime.tick_count, true);

    switch (mu.info.kind) {
    case dota::EntityKind::Hero:
      g_Runtime.all_heroes.push_back(h);
      if (mu.is_local_hero || h == g_Mock.local_hero ||
          (local_team != dota::Team::None && mu.info.team == local_team &&
           mu.info.is_clone)) {
        g_Runtime.controlled_units.push_back(h);
        if (mu.info.is_clone && h != g_Mock.local_hero) {
          g_Runtime.tempest_double = h;
        }
      }
      break;
    case dota::EntityKind::Creep:
      g_Runtime.all_creeps.push_back(h);
      break;
    case dota::EntityKind::Tower:
      g_Runtime.all_towers.push_back(h);
      g_Runtime.all_buildings.push_back(h);
      break;
    case dota::EntityKind::Building:
      g_Runtime.all_buildings.push_back(h);
      break;
    case dota::EntityKind::Courier:
      g_Runtime.all_couriers.push_back(h);
      if (local_team != dota::Team::None && mu.info.team == local_team) {
        g_Runtime.controlled_units.push_back(h);
      }
      break;
    default:
      break;
    }
  }

  g_Runtime.trees = g_Mock.trees;
  g_Runtime.runes = g_Mock.runes;
  g_Runtime.physical_items = g_Mock.physical_items;
  g_Runtime.thinkers = g_Mock.thinkers;
  g_Runtime.wards = g_Mock.wards;
  g_Runtime.tracking_projectiles = g_Mock.tracking_projectiles;
  g_Runtime.linear_projectiles = g_Mock.linear_projectiles;
  g_Runtime.attacks = g_Mock.attacks;
  g_Runtime.camera = g_Mock.camera;
  g_Runtime.quick_buy = g_Mock.quick_buy;
  g_Runtime.item_stock = g_Mock.item_stock;

  g_Runtime.economies.clear();
  g_Runtime.economies.reserve(g_Mock.economies.size());
  for (const auto &[pid, econ] : g_Mock.economies) {
    g_Runtime.economies.push_back(econ);
  }
  std::sort(
      g_Runtime.economies.begin(), g_Runtime.economies.end(),
      [](const dota::PlayerEconomyAbi &a, const dota::PlayerEconomyAbi &b) {
        return a.player_id < b.player_id;
      });
  // Mock runs have no live identity source; never leak a previous live record.
  g_Runtime.player_identity.clear();
  g_Runtime.player_resource_stats.clear();

  // Mock census: the mock unit stream is the entity stream. Class hashes come
  // from the MockUnit record, so the same bounded table shape is exercised as
  // in the live identity walk.
  g_Runtime.class_census.clear();
  g_Runtime.class_census_index.clear();
  g_Runtime.census = {};
  g_Runtime.census.live_entities =
      static_cast<uint32_t>(g_Runtime.all_live_entities.size());
  for (const auto &[raw, bundle] : g_Runtime.unit_cache) {
    (void)raw;
    RecordCensusClassLocked(bundle.class_hash, bundle.info.id);
  }

  g_Runtime.team_stats.clear();
  g_Runtime.team_handles.fill({});
  for (const auto &[team_key, stats] : g_Mock.team_stats) {
    g_Runtime.team_stats.push_back(stats);
    if (stats.team_entity.IsValid()) {
      const size_t tidx = static_cast<size_t>(team_key);
      if (tidx < g_Runtime.team_handles.size())
        g_Runtime.team_handles[tidx] = stats.team_entity;
    }
  }
  g_Runtime.econ_diag = {};
  g_Runtime.econ_diag.economy_records =
      static_cast<uint32_t>(g_Runtime.economies.size());
  g_Runtime.econ_diag.team_entities =
      static_cast<uint32_t>(g_Runtime.team_stats.size());

  // M3: the mock projectile feed lands in the same serve-side store the poll
  // getters read, so stamp generations/TTL here (single choke point for all
  // mock mutations). Truncation keeps the store within engine capacity.
  NoteProjectilesSeenLocked(g_Runtime.game_time);

  std::lock_guard<std::mutex> ilock(g_Ind.mtx);
  RebuildSoACacheLocked();
  // SAM-162: версия кольца — только на границе тика (publish_ring).
  if (publish_ring)
    PublishSnapshotLocked();
}

// M3 projectile read-poll hardening (host serve side only; no ABI change).
// Entity handles/entindexes recycle and combatlog names never establish
// identity, so each live handle_id carries a monotonic generation plus a
// last-seen timestamp in g_Runtime.projectile_track:
// - presence in the serve-side store counts as live observation: brand-new
//   ids adopt a fresh monotonic generation, asserted ids refresh last_seen;
// - a handle_id seen with a different source/target fingerprint is a
//   recycled engine id and bumps generation instead of aliasing the old
//   projectile;
// - track records for ids no longer asserted expire past kTtlSec, so a
//   later reuse adopts a fresh generation (stale handles never alias);
// - stores are truncated to kStoreCap (engine MAX_PROJECTILES = 1024).
// Caller must hold g_Runtime.mtx. Uses only host-internal std containers.
void NoteProjectilesSeenLocked(float now_game_time) {
  constexpr size_t kCap = ProjectileTrackState::kStoreCap;
  constexpr float kTtl = ProjectileTrackState::kTtlSec;
  auto &track = g_Runtime.projectile_track;

  const auto fingerprint_tracking =
      [](const dota::TrackingProjectileAbi &p) noexcept -> uint64_t {
    // FNV-1a over the identity triple; positions/speed are state, not id.
    uint64_t h = 1469598103934665603ULL;
    const uint64_t parts[3] = {p.source.raw, p.target.raw, p.ability.raw};
    for (uint64_t w : parts) {
      for (int b = 0; b < 8; ++b) {
        h ^= static_cast<uint64_t>(static_cast<unsigned char>(w >> (b * 8)));
        h *= 1099511628211ULL;
      }
    }
    return h ^ static_cast<uint64_t>(p.handle_id);
  };
  const auto fingerprint_linear =
      [](const dota::LinearProjectileEventAbi &p) noexcept -> uint64_t {
    uint64_t h = 1469598103934665603ULL;
    const uint64_t parts[2] = {p.source.raw, p.ability.raw};
    for (uint64_t w : parts) {
      for (int b = 0; b < 8; ++b) {
        h ^= static_cast<uint64_t>(static_cast<unsigned char>(w >> (b * 8)));
        h *= 1099511628211ULL;
      }
    }
    return h ^ static_cast<uint64_t>(p.handle_id);
  };

  // Presence counts as observation: brand-new ids (or ids whose records
  // expired out of the maps) adopt a fresh monotonic generation stamped at
  // first sight; a known id with a different fingerprint is a recycled
  // engine id and bumps generation. last_seen refreshes for every asserted
  // id; ids absent from the stores age out below. A later reuse re-adopts
  // with a fresh generation (never aliases the old projectile).
  auto note = [&](uint32_t id, uint64_t fp) {
    auto fit = track.fingerprint_by_handle.find(id);
    if (fit == track.fingerprint_by_handle.end()) {
      track.generation_by_handle[id] = track.generation_seq++;
      track.fingerprint_by_handle[id] = fp;
    } else if (fit->second != fp) {
      // Same handle_id, different identity: engine recycled the id.
      track.generation_by_handle[id] = track.generation_seq++;
      fit->second = fp;
    }
    track.last_seen_by_handle[id] = now_game_time;
  };

  for (const auto &p : g_Runtime.tracking_projectiles)
    note(p.handle_id, fingerprint_tracking(p));
  for (const auto &p : g_Runtime.linear_projectiles)
    note(p.handle_id, fingerprint_linear(p));

  // Expire: erase track records for ids no longer asserted once they age
  // past TTL (grace window covers single-tick fill gaps). The serve-side
  // stores themselves are source truth (mock-controlled or filler-rebuilt)
  // and are only truncated, never TTL-dropped, so long-lived polls such as
  // the 10-minute M3 harness keep observing asserted entries.
  {
    std::unordered_set<uint32_t> live_ids;
    live_ids.reserve(g_Runtime.tracking_projectiles.size() +
                     g_Runtime.linear_projectiles.size());
    for (const auto &p : g_Runtime.tracking_projectiles)
      live_ids.insert(p.handle_id);
    for (const auto &p : g_Runtime.linear_projectiles)
      live_ids.insert(p.handle_id);
    for (auto it = track.last_seen_by_handle.begin();
         it != track.last_seen_by_handle.end();) {
      const bool asserted = live_ids.find(it->first) != live_ids.end();
      const bool expired = (now_game_time - it->second) > kTtl;
      if (!asserted && expired) {
        track.generation_by_handle.erase(it->first);
        track.fingerprint_by_handle.erase(it->first);
        it = track.last_seen_by_handle.erase(it);
      } else {
        ++it;
      }
    }
  }

  // Truncate over-cap stores (keep newest; engine drops on full).
  if (g_Runtime.tracking_projectiles.size() > kCap) {
    const size_t drop = g_Runtime.tracking_projectiles.size() - kCap;
    g_Runtime.tracking_projectiles.erase(
        g_Runtime.tracking_projectiles.begin(),
        g_Runtime.tracking_projectiles.begin() + static_cast<ptrdiff_t>(drop));
  }
  if (g_Runtime.linear_projectiles.size() > kCap) {
    const size_t drop = g_Runtime.linear_projectiles.size() - kCap;
    g_Runtime.linear_projectiles.erase(g_Runtime.linear_projectiles.begin(),
                                       g_Runtime.linear_projectiles.begin() +
                                           static_cast<ptrdiff_t>(drop));
  }
}

// ==================== DEFAULT DOMAIN SERVICE IMPLEMENTATIONS
// ====================

void DefaultOrderCastNoTarget(dota::Handle issuer, dota::Handle action,
                              int32_t priority) {
  dota::OrderEvent ev{};
  ev.order = dota::OrderType::CastNoTarget;
  ev.issuer = issuer;
  ev.ability = action;
  host_impl::GetHostApiTable()->Order_Submit(ev, priority, 250);
}

void DefaultOrderCastTarget(dota::Handle issuer, dota::Handle action,
                            dota::Handle target, int32_t priority) {
  dota::OrderEvent ev{};
  ev.order = dota::OrderType::CastTarget;
  ev.issuer = issuer;
  ev.ability = action;
  ev.target_unit = target;
  host_impl::GetHostApiTable()->Order_Submit(ev, priority, 250);
}

void DefaultOrderCastPosition(dota::Handle issuer, dota::Handle action,
                              dota::Vec3 pos, int32_t priority) {
  dota::OrderEvent ev{};
  ev.order = dota::OrderType::CastPosition;
  ev.issuer = issuer;
  ev.ability = action;
  ev.target_pos = pos;
  host_impl::GetHostApiTable()->Order_Submit(ev, priority, 250);
}

void DefaultOrderAttack(dota::Handle issuer, dota::Handle target,
                        int32_t priority) {
  dota::OrderEvent ev{};
  ev.order = dota::OrderType::AttackTarget;
  ev.issuer = issuer;
  ev.target_unit = target;
  host_impl::GetHostApiTable()->Order_Submit(ev, priority, 250);
}

void DefaultOrderMoveTo(dota::Handle issuer, dota::Vec3 pos, int32_t priority) {
  dota::OrderEvent ev{};
  ev.order = dota::OrderType::MoveToPosition;
  ev.issuer = issuer;
  ev.target_pos = pos;
  host_impl::GetHostApiTable()->Order_Submit(ev, priority, 250);
}

const dota::IOrderService g_DefaultOrderService = {
    .CastNoTarget = &DefaultOrderCastNoTarget,
    .CastTarget = &DefaultOrderCastTarget,
    .CastPosition = &DefaultOrderCastPosition,
    .Attack = &DefaultOrderAttack,
    .MoveTo = &DefaultOrderMoveTo,
};

float TB_EnemyRiskAt(dota::Vec3, float) { return 0.0f; }
float TB_EnemyTowerRisk(dota::Vec3) { return 0.0f; }
bool TB_TowerSafe(dota::Vec3) { return true; }
bool TB_LaneUnsafe(dota::Vec3, bool, float) { return false; }
bool TB_ChannelThreatNear(dota::Vec3, dota::Vec3 *) { return false; }
bool TB_FindBestKeenLanding(dota::Vec3 stand, bool, dota::Vec3 *out_l,
                            float *out_r) {
  if (out_l)
    *out_l = stand;
  if (out_r)
    *out_r = 0.0f;
  return false;
}
bool TB_FindTreeHideSpot(dota::Vec3 hero_pos, float blink_max,
                         dota::Vec3 *out_spot) {
  if (out_spot)
    *out_spot = hero_pos + dota::Vec3{blink_max * 0.5f, 0.0f, 0.0f};
  return false;
}
dota::Vec3 TB_SnapWalkable(dota::Vec3 desired, dota::Vec3) { return desired; }
dota::Vec3 TB_FriendlyFountainPos() {
  // Canonical geometry (dota::map) instead of a second hardcoded copy.
  return dota::map::kRadiantFountain;
}
dota::Vec3 TB_ProtectedWaitSpot(dota::Vec3 stand) { return stand; }
bool TB_EvaluateScheduleAndRoute(float, float, float, bool, bool, bool, bool,
                                 dota::FarmSpot *, dota::FSMState *out_s,
                                 dota::GameTime *) {
  if (out_s)
    *out_s = dota::FSMState::Decide;
  return false;
}
bool TB_UpdateLiveWaveSpot(dota::FarmSpot &, int32_t *out_c, bool *out_nc) {
  if (out_c)
    *out_c = 0;
  if (out_nc)
    *out_nc = false;
  return false;
}
float TB_ReadLiveCampEhp(const dota::FarmSpot &, bool *out_occ, bool *out_vis) {
  if (out_occ)
    *out_occ = false;
  if (out_vis)
    *out_vis = false;
  return 0.0f;
}
dota::Handle TB_FindAncientLaserTarget(const dota::FarmSpot &, float) {
  return {};
}
dota::Handle TB_FindCampAggroTarget(const dota::FarmSpot &) { return {}; }
bool TB_DispatchSaveOnModifier(dota::Handle, dota::Handle, dota::Handle) {
  return false;
}

const dota::ITinkerBrainService g_DefaultTinkerService = {
    .EnemyRiskAt = &TB_EnemyRiskAt,
    .EnemyTowerRisk = &TB_EnemyTowerRisk,
    .TowerSafe = &TB_TowerSafe,
    .LaneUnsafe = &TB_LaneUnsafe,
    .ChannelThreatNear = &TB_ChannelThreatNear,
    .FindBestKeenLanding = &TB_FindBestKeenLanding,
    .FindTreeHideSpot = &TB_FindTreeHideSpot,
    .SnapWalkable = &TB_SnapWalkable,
    .FriendlyFountainPos = &TB_FriendlyFountainPos,
    .ProtectedWaitSpot = &TB_ProtectedWaitSpot,
    .EvaluateScheduleAndRoute = &TB_EvaluateScheduleAndRoute,
    .UpdateLiveWaveSpot = &TB_UpdateLiveWaveSpot,
    .ReadLiveCampEhp = &TB_ReadLiveCampEhp,
    .FindAncientLaserTarget = &TB_FindAncientLaserTarget,
    .FindCampAggroTarget = &TB_FindCampAggroTarget,
    .DispatchSaveOnModifier = &TB_DispatchSaveOnModifier,
};

bool InvokeSubscriberSEH(dota::EventCallback cb, void *ctx, const void *payload,
                         size_t sz, dota::Enum::Flow *out,
                         DWORD *out_exc) noexcept {
  __try {
    *out = cb(ctx, payload, sz);
    return true;
  } __except (RecordSehFault(GetExceptionCode(), GetExceptionInformation())) {
    *out = dota::Enum::Flow::Continue;
    if (out_exc)
      *out_exc = GetExceptionCode();
    return false;
  }
}

} // namespace host
