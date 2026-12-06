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
//   поле:  low::GetField<float>(h, "m_flMana") / low::SetField(h, hash, v)
//   верб:  low::EmitOrder(ev, prio, ttl) == Order_Submit 1:1
//   срез:  low::SoA tick = low::SnapshotTick()
//   класс: low::IsA(h, "CDOTA_Unit_Hero_Lion")
//
// Спавн и полуинициализированные сущности (§4.4): событие создания приходит
// в фазе Spawning (OnEntityCreate — часть полей ещё пуста), полный доступ —
// с onSpawned (OnNpcSpawned). Поэтому low-чтения, способные отсутствовать,
// возвращают fn::Option: нет данных — пусто, а не сноска.

#include "dota/detail/abi_autogen.hpp"
#include "dota/types.hpp"
#include "fn/core_stl.hpp"

#include <span>

namespace dota::low {

// ---- поля схемы: чтение/запись 1:1 (Hash32, цепочки, оффсеты из GameIR) ----

// Оффсет поля из GameIR; -1 когда хост не знает пару (модуль, класс, поле).
inline int32_t Offset(std::string_view module, std::string_view cls,
                      std::string_view field) noexcept {
  if (!detail::g_Api || !detail::g_Api->Schema_ResolveOffset)
    return -1;
  // CoreApiTable хранит имена как std::string_view — никакого кэша здесь.
  return detail::g_Api->Schema_ResolveOffset(module, cls, field);
}

template <typename T>
inline fn::Option<T> GetField(Handle h, Hash32 mod, Hash32 field) noexcept {
  if (!h.IsValid() || !detail::g_Api || !detail::g_Api->Schema_ReadField)
    return {};
  const Hash32 path[1] = {field};
  T out{};
  if (detail::g_Api->Schema_ReadField(h, mod, std::span<const Hash32>(path, 1),
                                      &out, sizeof(T)))
    return fn::Option<T>{out};
  return {};
}

template <typename T>
inline fn::Option<T> GetField(Handle h, Hash32 mod,
                              std::span<const Hash32> chain) noexcept {
  if (!h.IsValid() || !detail::g_Api || !detail::g_Api->Schema_ReadField ||
      chain.empty())
    return {};
  T out{};
  if (detail::g_Api->Schema_ReadField(h, mod, chain, &out, sizeof(T)))
    return fn::Option<T>{out};
  return {};
}

template <typename T>
inline bool SetField(Handle h, Hash32 mod, Hash32 field,
                     const T &val) noexcept {
  if (!h.IsValid() || !detail::g_Api ||
      !detail::g_Api->Schema_WriteClientField)
    return false;
  const Hash32 path[1] = {field};
  return detail::g_Api->Schema_WriteClientField(
      h, mod, std::span<const Hash32>(path, 1), &val, sizeof(T));
}

// Имя модуля по умолчанию — клиентская схема, как у CObject.
inline constexpr Hash32 kClientMod() noexcept { return Hash("client"); }

// ---- хэндлы и их внутренности: ничего не прячем ----

inline bool IsA(Handle h, Hash32 mod, Hash32 class_hash) noexcept {
  return (detail::g_Api && detail::g_Api->Schema_IsA)
             ? detail::g_Api->Schema_IsA(h, mod, class_hash)
             : false;
}

inline std::string_view ClassName(Handle h) noexcept {
  return (detail::g_Api && detail::g_Api->Schema_GetClassName)
             ? detail::g_Api->Schema_GetClassName(h)
             : std::string_view{};
}

// ---- вербы 1:1: прямой order emission, без посредников ----

inline void EmitOrder(const OrderEvent &ev, int32_t priority,
                      uint32_t ttl_ms) noexcept {
  if (detail::g_Api && detail::g_Api->Order_Submit)
    detail::g_Api->Order_Submit(ev, priority, ttl_ms);
}

// Такой же прямой сабмит, как CAbilityBase::SubmitOrder внутри core:
// core лишь подставляет issuer/ability/позицию, верб тот же.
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
  EmitOrder(ev, priority, ttl_ms);
}

// ---- сырой срез мира и сырые события: читаем то же, что верхние слои ----

struct SnapshotTick {
  SoAEntityView cols{};
  uint32_t tick = 0;
  bool has_tick = false;
};

inline SnapshotTick SnapshotNow() noexcept {
  SnapshotTick s;
  if (!detail::g_Api)
    return s;
  if (detail::g_Api->GameRules_GetTick)
    s.tick = detail::g_Api->GameRules_GetTick();
  else
    return s;
  if (!detail::g_Api->World_GetSoAView)
    return s;
  s.cols = detail::g_Api->World_GetSoAView();
  s.has_tick = true;
  return s;
}

} // namespace dota::low
