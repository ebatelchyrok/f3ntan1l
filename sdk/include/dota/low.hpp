#pragma once

// dota::low — первоклассный low-level слой (SAM-63, поправка владельца).
//
// Три равноправных публичных слоя: low (этот файл), core (тонкие доменные
// типы: CEntity/CNPC/CHero/CAbility/...) и high (opt-in помощники:
// combo/farm/map_aware/threat/dx). Автор может сделать вручную всё, что
// делает любой верхний слой, в той же строке логики — без capability-стен:
// COFF-контракт и песочница хоста остаются, но API ничего не прячет.
//
// Всё ниже — тонкие типизированные обёртки 1:1 над вербами CoreApiTable,
// без скрытых аллокаций, скрытого состояния и магии. Каждая операция
// верхнего слоя обязана быть разложимой в это.
//
// Low-level эквиваленты (канонично):
//   поле:  low::GetField<float>(h, low::kClientMod(), Hash("m_flMana"))
//   верб:  low::EmitOrder(ev, prio, ttl) == Order_Submit 1:1
//   срез:  low::SnapshotTick tick = low::SnapshotNow()
//   класс: low::IsA(h, low::kClientMod(), Hash("CDOTA_Unit_Hero_Lion"))
//
// Спавн и полуинициализированные сущности (§4.4): событие создания приходит
// в фазе Spawning (OnEntityCreate — часть полей ещё пуста), полный доступ —
// с onSpawned (OnNpcSpawned). Поэтому low-чтения, способные отсутствовать,
// возвращают fn::Option: нет данных — пусто, а не сноска.

#include "dota/detail/abi_autogen.hpp"
#include "dota/schema_proxy.hpp"
#include "dota/types.hpp"
#include "fn/option.hpp"

#include <span>

namespace dota::detail {

// Каноническая митигация урона — единственное место формулы (гейт G10math).
// Переехало из entities.hpp: low-слой — первоклассный публичный доступ,
// detail:: здесь только неймспейс, не capability-стена.
inline float PhysicalDamageMultiplier(float armor) noexcept {
  float mult = 1.0f - (0.06f * armor) / (1.0f + 0.06f * std::fabs(armor));
  return mult < 0.05f ? 0.05f : mult;
}

inline float MagicalDamageMultiplier(float resistance) noexcept {
  float mult = 1.0f - resistance;
  return mult < 0.05f ? 0.05f : mult;
}

} // namespace dota::detail

namespace dota::low {

// ---- поля схемы: чтение/запись 1:1 (Hash32, цепочки, оффсеты из GameIR) ----
// Hash32 здесь — валюта самого low-слоя (первоклассный по поправке владельца
// 2026-12-06); гейт §4.1 запрещает Hash32 в доменных типах, а не здесь.

// Оффсет поля из GameIR; -1 когда хост не знает пару (модуль, класс, поле).
// CoreApiTable принимает const char* (NUL-terminated): string_view
// копируется в стековый буфер, никакого кэша здесь.
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline int32_t Offset(std::string_view module, std::string_view cls,
                      std::string_view field) noexcept {
  if (!detail::g_Api || !detail::g_Api->Schema_ResolveOffset)
    return -1;
  if (module.size() >= 64 || cls.size() >= 128 || field.size() >= 128)
    return -1;
  char mod_buf[64]{};
  char cls_buf[128]{};
  char field_buf[128]{};
  for (size_t i = 0; i < module.size(); ++i)
    mod_buf[i] = module[i];
  for (size_t i = 0; i < cls.size(); ++i)
    cls_buf[i] = cls[i];
  for (size_t i = 0; i < field.size(); ++i)
    field_buf[i] = field[i];
  return detail::g_Api->Schema_ResolveOffset(mod_buf, cls_buf, field_buf);
}

// Hash-точный вариант без копирования: 1:1 к Schema_ResolveOffsetByHash.
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline int32_t OffsetByHash(Hash32 mod, Hash32 cls, Hash32 field) noexcept {
  if (!detail::g_Api || !detail::g_Api->Schema_ResolveOffsetByHash)
    return -1;
  return detail::g_Api->Schema_ResolveOffsetByHash(mod, cls, field);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <typename T>
inline fn::Option<T> GetField(Handle h, Hash32 mod, Hash32 field) noexcept {
  if (!h.IsValid() || !detail::g_Api || !detail::g_Api->Schema_ReadField)
    return {};
  // Wire-конверсия (4-байт CHandle -> 8-байт Handle, Vec3 -> WorldPos)
  // — через detail::ReadSchemaFieldByChain: прямой sizeof(T)-копипаст
  // усекал бы Handle/WorldPos. Чтение 1:1 с тем же вербом, без магии.
  const Hash32 path[1] = {field};
  bool ok = false;
  const T v = detail::ReadSchemaFieldByChain<T>(
      h, mod, std::span<const Hash32>(path, 1), T{}, &ok);
  if (ok)
    return fn::Option<T>{v};
  return {};
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <typename T>
inline fn::Option<T> GetField(Handle h, Hash32 mod,
                              std::span<const Hash32> chain) noexcept {
  if (!h.IsValid() || !detail::g_Api || !detail::g_Api->Schema_ReadField ||
      chain.empty())
    return {};
  bool ok = false;
  const T v =
      detail::ReadSchemaFieldByChain<T>(h, mod, chain, T{}, &ok);
  if (ok)
    return fn::Option<T>{v};
  return {};
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <typename T>
inline bool SetField(Handle h, Hash32 mod, Hash32 field,
                     const T &val) noexcept {
  if (!h.IsValid() || !detail::g_Api ||
      !detail::g_Api->Schema_WriteClientField)
    return false;
  // Та же wire-конверсия, что у чтения: Handle пишется 4-байтным CHandle.
  const Hash32 path[1] = {field};
  return detail::WriteSchemaFieldByChain<T>(
      h, mod, std::span<const Hash32>(path, 1), val);
}

// Имя модуля по умолчанию — клиентская схема, как у CObject.
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline constexpr Hash32 kClientMod() noexcept { return Hash("client"); }

// ---- хэндлы и их внутренности: ничего не прячем ----

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline bool IsA(Handle h, Hash32 mod, Hash32 class_hash) noexcept {
  return (detail::g_Api && detail::g_Api->Schema_IsA)
             ? detail::g_Api->Schema_IsA(h, mod, class_hash)
             : false;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline std::string_view ClassName(Handle h) noexcept {
  return (detail::g_Api && detail::g_Api->Schema_GetClassName)
             ? detail::g_Api->Schema_GetClassName(h)
             : std::string_view{};
}

// Рантайм-имя объекта 1:1 (тот же верб, что у
// CEntity/CAbility/CModifier::NameHash): Hash32 кодоген-ID (AbilityId/BuffId/
// HeroId/UnitClassId). Строк нет — сравнение только с константами кодогена.
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline Hash32 NameHash(Handle h) noexcept {
  return (h.IsValid() && detail::g_Api &&
          detail::g_Api->Data_GetRuntimeNameHash)
             ? detail::g_Api->Data_GetRuntimeNameHash(h)
             : Hash32{0};
}

// ---- вербы 1:1: прямой order emission, без посредников ----

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline void EmitOrder(const OrderEvent &ev, int32_t priority,
                      uint32_t ttl_ms) noexcept {
  if (detail::g_Api && detail::g_Api->Order_Submit)
    detail::g_Api->Order_Submit(ev, priority, ttl_ms);
}

// Канонический low-верб выдачи способности: core SubmitAbilityOrder/
// SubmitItemOrder/CommitCombo собираются в этот же OrderEvent и идут
// через low::EmitOrder — одна точка, дрейфа магии слоя в слой нет.
//
// Побайтовая эквивалентность core-пути по умолчанию
// (CAbility::SubmitAbilityOrder, entities.hpp): order/ability/
// target_unit/target_pos/queue — из аргументов; issuer — аргумент
// вызывающего (предусловие: владелец способности, как Ability_GetOwnerNPC
// у core); is_from_script — true (дефолт OrderEvent); show_effects —
// true (= !push при push=false);
// execute_fast — false (= дефолт перегрузок Cast*/Submit*); ttl —
// kDefaultOrderTtlMs=250 у core, здесь задаётся явно. Недефолтные флаги
// (execute_fast=true, show_effects=false) — только через low::EmitOrder
// с собранным вручную OrderEvent, без посредников.
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline void EmitAbilityOrder(Handle issuer, Handle ability, OrderType order,
                             Handle target_unit, Vec3 target_pos, bool queue,
                             int32_t priority, uint32_t ttl_ms) noexcept {
  OrderEvent ev{};
  ev.order = order;
  ev.issuer = issuer;
  ev.ability = ability;
  ev.target_unit = target_unit;
  ev.target_pos = target_pos;
  ev.queue = queue;
  ev.is_from_script = true;
  ev.show_effects = true;
  ev.execute_fast = false;
  EmitOrder(ev, priority, ttl_ms);
}

// ---- сырой срез мира и сырые события: читаем то же, что верхние слои ----

struct SnapshotTick {
  SoAEntityView cols{};
  uint32_t tick = 0;
  bool has_tick = false;
};

// Контракт: has_tick=true означает полный срез (тик + SoA-колонки).
// tick без колонок и колонки без тика бесполезны по отдельности, поэтому
// частичный результат не возвращается: has_tick=false без cols — это
// «снимка нет» в обоих случаях (нет верба тика или нет верба среза).
// Пустой, но валидный срез (tick есть, сущностей 0) — это has_tick=true
// при cols.count==0; вызывающий различает их по has_tick/cols.count.
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline SnapshotTick SnapshotNow() noexcept {
  SnapshotTick s;
  if (!detail::g_Api)
    return s;
  if (detail::g_Api->GameRules_GetTick)
    s.tick = detail::g_Api->GameRules_GetTick();
  else
    return s;
  if (!detail::g_Api->World_GetSoAView) {
    s.tick = 0; // тик без колонок — не срез: has_tick=false без мусора в tick
    return s;
  }
  s.cols = detail::g_Api->World_GetSoAView();
  s.has_tick = true;
  return s;
}

// ---- запросы мира 1:1 (те же вербы, что у core World::*) ----

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline Handle LocalHero() noexcept {
  return (detail::g_Api && detail::g_Api->Heroes_GetLocal)
             ? detail::g_Api->Heroes_GetLocal()
             : Handle{};
}

// COFF-safe core: пишет в caller-буфер, возвращает count.
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline size_t HeroesInRadiusInto(Vec3 center, float radius, Enum::TeamNum team,
                                 Enum::TeamType type, std::span<Handle> out,
                                 bool omit_illusions = true,
                                 bool omit_dormant = true) noexcept {
  if (!detail::g_Api || !detail::g_Api->Heroes_InRadius || out.empty())
    return 0;
  size_t n = detail::g_Api->Heroes_InRadius(center, radius, team, type,
                                           omit_illusions, omit_dormant,
                                           out.data(), out.size());
  return n > out.size() ? out.size() : n;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline size_t CreepsInto(std::span<Handle> out) noexcept {
  if (!detail::g_Api || !detail::g_Api->World_GetCreeps || out.empty())
    return 0;
  size_t n = detail::g_Api->World_GetCreeps(out.data(), out.size());
  return n > out.size() ? out.size() : n;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline size_t AbilitiesInto(Handle npc, std::span<Handle> out) noexcept {
  if (!npc.IsValid() || !detail::g_Api || !detail::g_Api->NPC_GetAbilities ||
      out.empty())
    return 0;
  size_t n = detail::g_Api->NPC_GetAbilities(npc, out.data(), out.size());
  return n > out.size() ? out.size() : n;
}

// ---- состояние юнита 1:1 (те же вербы, что у CEntity/CNPC) ----

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline bool UnitAlive(Handle h) noexcept {
  return (detail::g_Api && detail::g_Api->Entity_IsAlive)
             ? detail::g_Api->Entity_IsAlive(h)
             : false;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline bool UnitDormant(Handle h) noexcept {
  return (detail::g_Api && detail::g_Api->Entity_IsDormant)
             ? detail::g_Api->Entity_IsDormant(h)
             : true;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline Enum::TeamNum UnitTeam(Handle h) noexcept {
  return (detail::g_Api && detail::g_Api->Entity_GetTeamNum)
             ? detail::g_Api->Entity_GetTeamNum(h)
             : Enum::TeamNum::None;
}

// §4.4: отсутствующие данные — пустой Option, а не правдоподобный ноль
// (та же семантика, что у core Pos()/Health()/Mana(): нет данных — пусто).
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline fn::Option<Vec3> UnitPos(Handle h) noexcept {
  if (!h.IsValid() || !detail::g_Api || !detail::g_Api->Entity_GetAbsOrigin)
    return {};
  return fn::Option<Vec3>{detail::g_Api->Entity_GetAbsOrigin(h)};
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline fn::Option<int32_t> UnitHealth(Handle h) noexcept {
  if (!h.IsValid() || !detail::g_Api || !detail::g_Api->Entity_GetHealth)
    return {};
  return fn::Option<int32_t>{detail::g_Api->Entity_GetHealth(h)};
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline fn::Option<float> NpcMana(Handle h) noexcept {
  if (!h.IsValid() || !detail::g_Api || !detail::g_Api->NPC_GetMana)
    return {};
  return fn::Option<float>{detail::g_Api->NPC_GetMana(h)};
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline fn::Option<float> NpcMaxMana(Handle h) noexcept {
  if (!h.IsValid() || !detail::g_Api || !detail::g_Api->NPC_GetMaxMana)
    return {};
  return fn::Option<float>{detail::g_Api->NPC_GetMaxMana(h)};
}

// ---- состояние способностей 1:1 (те же вербы, что у CAbility) ----

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline bool AbilityReady(Handle ab) noexcept {
  return (detail::g_Api && detail::g_Api->Ability_IsReady)
             ? detail::g_Api->Ability_IsReady(ab)
             : false;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline bool AbilityIsCastable(Handle ab, float owner_mana) noexcept {
  return (detail::g_Api && detail::g_Api->Ability_IsCastable)
             ? detail::g_Api->Ability_IsCastable(ab, owner_mana)
             : false;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline float AbilityCost(Handle ab) noexcept {
  return (detail::g_Api && detail::g_Api->Ability_GetManaCost)
             ? detail::g_Api->Ability_GetManaCost(ab)
             : 0.0f;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline float AbilityRange(Handle ab) noexcept {
  return (detail::g_Api && detail::g_Api->Ability_GetCastRange)
             ? detail::g_Api->Ability_GetCastRange(ab)
             : 0.0f;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline float AbilityCastPoint(Handle ab) noexcept {
  return (detail::g_Api && detail::g_Api->Ability_GetCastPoint)
             ? detail::g_Api->Ability_GetCastPoint(ab)
             : 0.0f;
}

// ---- состояние и инвентарь 1:1 (те же вербы, что у CNPC) ----

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline bool HasState(Handle h, Enum::ModifierState state) noexcept {
  return (detail::g_Api && detail::g_Api->NPC_HasState)
             ? detail::g_Api->NPC_HasState(h, state)
             : false;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline bool HasModifier(Handle h, Hash32 buff_id) noexcept {
  return (detail::g_Api && detail::g_Api->NPC_HasModifierById)
             ? detail::g_Api->NPC_HasModifierById(h, buff_id)
             : false;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline Handle ItemById(Handle npc, Hash32 item_id,
                       bool only_active_slots = true) noexcept {
  return (npc.IsValid() && detail::g_Api && detail::g_Api->NPC_GetItemById)
             ? detail::g_Api->NPC_GetItemById(npc, item_id, only_active_slots)
             : Handle{};
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline float NpcArmor(Handle h) noexcept {
  return (detail::g_Api && detail::g_Api->NPC_GetPhysicalArmor)
             ? detail::g_Api->NPC_GetPhysicalArmor(h)
             : 0.0f;
}

// Публичные low-имена канонической митигации (формула выше, в detail::).
// Каноническая формула, гейт G10math: единственное место формулы во всём
// SDK — этот слой; копии в core/high запрещены гейтом.
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline float PhysicalDamageMultiplier(float armor) noexcept {
  return detail::PhysicalDamageMultiplier(armor);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline float MagicalDamageMultiplier(float resistance) noexcept {
  return detail::MagicalDamageMultiplier(resistance);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline fn::Option<float> HullRadius(Handle h) noexcept {
  if (!detail::g_Api || !detail::g_Api->NPC_GetHullRadius)
    return {};
  return fn::Option<float>{detail::g_Api->NPC_GetHullRadius(h)};
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline Vec3 PredictPos(Handle h, float ahead_sec,
                       bool clamp_path = false) noexcept {
  return (detail::g_Api && detail::g_Api->NPC_PredictPos)
             ? detail::g_Api->NPC_PredictPos(h, ahead_sec, clamp_path)
             : UnitPos(h).ValueOr(Vec3{});
}

// ---- навигация и предсказание 1:1 ----

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline bool Traversable(Vec3 pos) noexcept {
  return (detail::g_Api && detail::g_Api->GridNav_IsTraversable)
             ? detail::g_Api->GridNav_IsTraversable(pos)
             : false;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline float PredictHp(Handle target, float ahead_sec) noexcept {
  return (detail::g_Api && detail::g_Api->HealthPred_PredictHP)
             ? detail::g_Api->HealthPred_PredictHP(target, ahead_sec)
             : 0.0f;
}

} // namespace dota::low
