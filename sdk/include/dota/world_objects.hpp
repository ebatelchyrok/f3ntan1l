#pragma once

#include "dota/entities.hpp"
#include "dota/live.hpp"

#include <array>
#include <cstddef>
#include <cstdint>
#include <span>

namespace dota {

namespace detail_world {

inline Duration RemainingFromGameTime(float expire_time) noexcept {
  if (expire_time <= 0.0f)
    return Duration{0.0f};
  float now = (detail::g_Api && detail::g_Api->GameRules_GetGameTime)
                  ? detail::g_Api->GameRules_GetGameTime()
                  : 0.0f;
  float rem = expire_time - now;
  return Duration{rem > 0.0f ? rem : 0.0f};
}

// SAM-183: presence-фолбэк IsLive для мировых объектов. В мок-хосте у
// деревьев/рун/вардов нет резолва сущности (только entity-стор единиц),
// поэтому живость проверяется полным совпадением Handle (индекс + сериал)
// в живом сторе верба перечисления. Капы буферов — те же, что у
// World::Trees/Runes/Wards. Холодный путь (проверка при Live::Now).
template <typename Abi, std::size_t N>
bool StoreContainsId(size_t (*verb)(Abi *out_buf, size_t max_count),
                     Handle id) noexcept {
  if (!verb || !id.IsValid())
    return false;
  Abi buf[N]{};
  const size_t n = verb(buf, N);
  const size_t m = n < N ? n : N;
  for (size_t i = 0; i < m; ++i) {
    if (buf[i].id.raw == id.raw)
      return true;
  }
  return false;
}

// SAM-183: полный снапшот по id для Live::Now тех же сторов. Пусто мимо
// окна — окно вида не шире окна World::Trees/Runes/Wards.
template <typename Abi, typename Wrap, std::size_t N>
fn::Option<Wrap> StoreFindById(size_t (*verb)(Abi *out_buf, size_t max_count),
                               Handle id) noexcept {
  if (!verb || !id.IsValid())
    return fn::Option<Wrap>{};
  Abi buf[N]{};
  const size_t n = verb(buf, N);
  const size_t m = n < N ? n : N;
  for (size_t i = 0; i < m; ++i) {
    if (buf[i].id.raw == id.raw)
      return fn::Option<Wrap>{Wrap(buf[i])};
  }
  return fn::Option<Wrap>{};
}

} // namespace detail_world

class CTree {
  TreeInfoAbi raw_{};

public:
  constexpr CTree() noexcept = default;
  constexpr explicit CTree(const TreeInfoAbi &abi) noexcept : raw_(abi) {}
  // SAM-183: ручка для Live<T>/Now<T>: только id, полный вид подтягивает
  // LiveStoreLookup<CTree>::Find из живого стора при Live::Now.
  constexpr explicit CTree(Handle h) noexcept : raw_{h} {}

  // SAM-183: живость для Live<T>. Сущностный путь — сериальный
  // (Entity().IsLive()); стор-присутствие — фолбэк для мок-хоста
  // (полное совпадение Handle); без id — доверие снимку (стоит).
  bool IsLive() const noexcept {
    if (!IsValid())
      return false;
    if (raw_.id.IsValid()) {
      if (Entity().IsLive())
        return true;
      return detail_world::StoreContainsId<TreeInfoAbi, 128>(
          detail::g_Api ? detail::g_Api->World_GetTrees : nullptr, raw_.id);
    }
    return IsStanding();
  }

  constexpr bool operator==(const CTree &o) const noexcept {
    return raw_.id == o.raw_.id && raw_.tree_id == o.raw_.tree_id;
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr bool IsValid() const noexcept {
    return raw_.id.IsValid() || raw_.tree_id != 0u;
  }
  constexpr explicit operator bool() const noexcept { return IsValid(); }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr Handle Id() const noexcept { return raw_.id; }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  CEntity Entity() const noexcept { return CEntity(raw_.id); }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr uint32_t TreeId() const noexcept { return raw_.tree_id; }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr Vector Pos() const noexcept { return raw_.pos; }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr bool IsStanding() const noexcept { return raw_.is_alive; }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr bool IsActive() const noexcept { return IsStanding(); }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr bool IsTemporary() const noexcept { return raw_.is_temp; }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr const TreeInfoAbi &Abi() const noexcept { return raw_; }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: offline FieldId::m_bIsMangoTree (server)
  // Since: —
  bool IsMangoTree() const noexcept {
    if (!raw_.is_temp || !raw_.id.IsValid())
      return false;
    return Entity().ReadField<bool>(schema::FieldId::m_bIsMangoTree, false);
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: offline FieldId::m_fExpireTime (server)
  // Since: —
  float ExpireTime() const noexcept {
    if (!raw_.is_temp || !raw_.id.IsValid())
      return 0.0f;
    return Entity().ReadField<float>(schema::FieldId::m_fExpireTime, 0.0f);
  }

  // Unit: Distance (тип возврата)
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  Distance DistanceTo(CEntity other) const noexcept {
    return other ? DistanceTo(other.Pos().ValueOr(Vector{}))
                 : Distance{0.0f};
  }
  // Unit: Distance (тип возврата)
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  Distance DistanceTo(Vector pt) const noexcept {
    return Distance{raw_.pos.Dist2D(pt)};
  }

  void CutWith(CNPC unit, CAbility cutter = {},
               bool queue = false) const noexcept {
    if (!unit)
      return;
    if (raw_.is_temp && raw_.id.IsValid()) {
      unit.CutTree(Entity(), cutter, queue);
    } else {
      unit.CutTree(raw_.tree_id, cutter, queue);
    }
  }
};

class CRune {
  RuneInfoAbi raw_{};

public:
  constexpr CRune() noexcept = default;
  constexpr explicit CRune(const RuneInfoAbi &abi) noexcept : raw_(abi) {}
  // SAM-183: ручка для Live<T>/Now<T>: только id, полный вид подтягивает
  // LiveStoreLookup<CRune>::Find из живого стора при Live::Now.
  constexpr explicit CRune(Handle h) noexcept : raw_{h} {}

  // SAM-183: живость для Live<T>. Без id сигнала о поднятии нет — доверие
  // снимку; с id — сериальный entity-путь плюс стор-фолбэк мок-хоста.
  bool IsLive() const noexcept {
    if (!IsValid())
      return false;
    if (raw_.id.IsValid()) {
      if (Entity().IsLive())
        return true;
      return detail_world::StoreContainsId<RuneInfoAbi, 32>(
          detail::g_Api ? detail::g_Api->World_GetRunes : nullptr, raw_.id);
    }
    return true;
  }

  constexpr bool operator==(const CRune &o) const noexcept {
    return raw_.id == o.raw_.id && raw_.type == o.raw_.type;
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr bool IsValid() const noexcept {
    return raw_.id.IsValid() || raw_.type != Enum::RuneType::Invalid;
  }
  constexpr explicit operator bool() const noexcept { return IsValid(); }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr Handle Id() const noexcept { return raw_.id; }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  CEntity Entity() const noexcept { return CEntity(raw_.id); }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr Enum::RuneType Type() const noexcept { return raw_.type; }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr bool IsBounty() const noexcept {
    return raw_.type == Enum::RuneType::Bounty;
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr bool IsWater() const noexcept {
    return raw_.type == Enum::RuneType::Water;
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr bool IsWisdom() const noexcept {
    return raw_.type == Enum::RuneType::Wisdom;
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr bool IsShield() const noexcept {
    return raw_.type == Enum::RuneType::Shield;
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr Vector Pos() const noexcept { return raw_.pos; }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr float SpawnTime() const noexcept { return raw_.spawn_time; }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr const RuneInfoAbi &Abi() const noexcept { return raw_; }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr bool IsPowerup() const noexcept {
    switch (raw_.type) {
    case Enum::RuneType::DoubleDamage:
    case Enum::RuneType::Haste:
    case Enum::RuneType::Illusion:
    case Enum::RuneType::Invisibility:
    case Enum::RuneType::Regeneration:
    case Enum::RuneType::Arcane:
    case Enum::RuneType::Shield:
      return true;
    default:
      return false;
    }
  }

  // Unit: Distance (тип возврата)
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  Distance DistanceTo(CEntity other) const noexcept {
    return other ? DistanceTo(other.Pos().ValueOr(Vector{}))
                 : Distance{0.0f};
  }
  // Unit: Distance (тип возврата)
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  Distance DistanceTo(Vector pt) const noexcept {
    return Distance{raw_.pos.Dist2D(pt)};
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void PickUp(CNPC unit, bool queue = false) const noexcept {
    if (unit && raw_.id.IsValid())
      unit.PickUpRune(Entity(), queue);
  }
};

class CPhysicalItem {
  PhysicalItemInfoAbi raw_{};

public:
  constexpr CPhysicalItem() noexcept = default;
  constexpr explicit CPhysicalItem(const PhysicalItemInfoAbi &abi) noexcept
      : raw_(abi) {}

  constexpr bool operator==(const CPhysicalItem &o) const noexcept {
    return raw_.id == o.raw_.id;
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr bool IsValid() const noexcept { return raw_.id.IsValid(); }
  constexpr explicit operator bool() const noexcept { return IsValid(); }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr Handle Id() const noexcept { return raw_.id; }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  CEntity Entity() const noexcept { return CEntity(raw_.id); }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr Vector Pos() const noexcept { return raw_.pos; }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr float DropTime() const noexcept { return raw_.spawn_time; }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr const PhysicalItemInfoAbi &Abi() const noexcept { return raw_; }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: offline FieldId::m_hItem (server)
  // Since: —
  CItem ContainedItem() const noexcept {
    if (raw_.item_handle.IsValid())
      return CItem(raw_.item_handle);
    if (!raw_.id.IsValid())
      return CItem{};
    return CItem(
        Entity().ReadField<Handle>(schema::FieldId::m_hItem, Handle{}));
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  ItemId ItemType() const noexcept {
    if (raw_.item_id_hash != 0u)
      return static_cast<ItemId>(raw_.item_id_hash);
    if (CItem it = ContainedItem(); it)
      return static_cast<ItemId>(it.NameHash());
    return ItemId{};
  }

  // Unit: Distance (тип возврата)
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  Distance DistanceTo(CEntity other) const noexcept {
    return other ? DistanceTo(other.Pos().ValueOr(Vector{}))
                 : Distance{0.0f};
  }
  // Unit: Distance (тип возврата)
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  Distance DistanceTo(Vector pt) const noexcept {
    return Distance{raw_.pos.Dist2D(pt)};
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void PickUp(CNPC unit, bool queue = false) const noexcept {
    if (unit && raw_.id.IsValid())
      unit.PickUpItem(Entity(), queue);
  }
};

class CThinker {
  ThinkerInfoAbi raw_{};

public:
  constexpr CThinker() noexcept = default;
  constexpr explicit CThinker(const ThinkerInfoAbi &abi) noexcept : raw_(abi) {}

  constexpr bool operator==(const CThinker &o) const noexcept {
    return raw_.id == o.raw_.id && raw_.modifier_hash == o.raw_.modifier_hash;
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr bool IsValid() const noexcept {
    return raw_.id.IsValid() || raw_.modifier_hash != 0u;
  }
  constexpr explicit operator bool() const noexcept { return IsValid(); }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr Handle Id() const noexcept { return raw_.id; }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  CEntity Entity() const noexcept { return CEntity(raw_.id); }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  CNPC Caster() const noexcept { return CNPC(raw_.caster); }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  CAbility Ability() const noexcept { return CAbility(raw_.ability); }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr BuffId ModifierId() const noexcept {
    return static_cast<BuffId>(raw_.modifier_hash);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr Vector Pos() const noexcept { return raw_.pos; }
  // Unit: Distance (тип возврата)
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr Distance Radius() const noexcept { return Distance{raw_.radius}; }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr float CreateTime() const noexcept { return raw_.create_time; }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr const ThinkerInfoAbi &Abi() const noexcept { return raw_; }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  Enum::TeamNum Team() const noexcept {
    if (CNPC c = Caster(); c) {
      Enum::TeamNum t = c.Team();
      if (t != Enum::TeamNum::None)
        return t;
    }
    return raw_.id.IsValid() ? Entity().Team() : Enum::TeamNum::None;
  }

  // Unit: Duration (тип возврата)
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  Duration Remaining() const noexcept {
    return detail_world::RemainingFromGameTime(raw_.expire_time);
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool Contains(WorldPos pos) const noexcept {
    return raw_.radius > 0.0f &&
           raw_.pos.IsInRange2D(Vec3{pos.x, pos.y, pos.z}, raw_.radius);
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool IsHostileTo(CEntity unit) const noexcept {
    if (!unit)
      return false;
    Enum::TeamNum my_team = Team();
    Enum::TeamNum other_team = unit.Team();
    return my_team != Enum::TeamNum::None &&
           other_team != Enum::TeamNum::None && my_team != other_team;
  }

  // Unit: Distance (тип возврата)
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  Distance DistanceTo(CEntity other) const noexcept {
    return other ? DistanceTo(other.Pos().ValueOr(Vector{}))
                 : Distance{0.0f};
  }
  // Unit: Distance (тип возврата)
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  Distance DistanceTo(Vector pt) const noexcept {
    return Distance{raw_.pos.Dist2D(pt)};
  }
};

class CWard {
  WardInfoAbi raw_{};

public:
  static constexpr float kDefaultObserverVision = 1600.0f;
  static constexpr float kSentryTrueSight = 1000.0f;

  constexpr CWard() noexcept = default;
  constexpr explicit CWard(const WardInfoAbi &abi) noexcept : raw_(abi) {}
  // SAM-183: ручка для Live<T>/Now<T>: только id, полный вид подтягивает
  // LiveStoreLookup<CWard>::Find из живого стора при Live::Now.
  constexpr explicit CWard(Handle h) noexcept : raw_{h} {}

  // SAM-183: живость для Live<T>. С id — сериальный entity-путь плюс
  // стор-фолбэк мок-хоста; без id — время жизни снимка.
  bool IsLive() const noexcept {
    if (!IsValid())
      return false;
    if (raw_.id.IsValid()) {
      if (Entity().IsLive())
        return true;
      return detail_world::StoreContainsId<WardInfoAbi, 64>(
          detail::g_Api ? detail::g_Api->World_GetWards : nullptr, raw_.id);
    }
    return Remaining().seconds > 0.0f;
  }

  constexpr bool operator==(const CWard &o) const noexcept {
    return raw_.id == o.raw_.id;
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr bool IsValid() const noexcept { return raw_.id.IsValid(); }
  constexpr explicit operator bool() const noexcept { return IsValid(); }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr Handle Id() const noexcept { return raw_.id; }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  CEntity Entity() const noexcept { return CEntity(raw_.id); }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  CNPC Owner() const noexcept { return CNPC(raw_.owner); }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr Enum::TeamNum Team() const noexcept { return raw_.team; }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr Vector Pos() const noexcept { return raw_.pos; }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr bool IsObserver() const noexcept { return !raw_.is_sentry; }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr bool IsSentry() const noexcept { return raw_.is_sentry; }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr float SpawnTime() const noexcept { return raw_.spawn_time; }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr const WardInfoAbi &Abi() const noexcept { return raw_; }

  // Unit: Distance (тип возврата)
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr Distance VisionRadius() const noexcept {
    if (raw_.vision_range > 0.0f)
      return Distance{raw_.vision_range};
    return Distance{raw_.is_sentry ? 0.0f : kDefaultObserverVision};
  }

  // Unit: Distance (тип возврата)
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr Distance TrueSightRadius() const noexcept {
    return Distance{raw_.is_sentry ? kSentryTrueSight : 0.0f};
  }

  // Unit: Duration (тип возврата)
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  Duration Remaining() const noexcept {
    return detail_world::RemainingFromGameTime(raw_.expire_time);
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool IsEnemyOf(CEntity unit) const noexcept {
    if (!unit)
      return false;
    Enum::TeamNum other = unit.Team();
    return raw_.team != Enum::TeamNum::None && other != Enum::TeamNum::None &&
           raw_.team != other;
  }

  // Unit: Distance (тип возврата)
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  Distance DistanceTo(CEntity other) const noexcept {
    return other ? DistanceTo(other.Pos().ValueOr(Vector{}))
                 : Distance{0.0f};
  }
  // Unit: Distance (тип возврата)
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  Distance DistanceTo(Vector pt) const noexcept {
    return Distance{raw_.pos.Dist2D(pt)};
  }
};

// SAM-183: store-снапшоты для Live::Now. probe(h) этих типов несёт только id,
// полный вид подтягивает LiveStoreLookup::Find из живого стора тем же окном,
// что читает World::Trees/Runes/Wards (капы ниже — те же).
template <> struct LiveStoreLookup<CTree> {
  static constexpr bool kHasStore = true;
  // What: полный снапшот дерева по id для Live::Now (вид с данными, не probe).
  // Low-level: StoreFindById по World_GetTrees, окно 128, как World::Trees.
  // Cost: один скан окна без аллокаций; холодный путь (проверка при Now).
  // Thread: игровой поток в фазе чтения тика.
  // Unit: —
  // Thread level: Game
  // Phase: игровой поток в фазе чтения тика.
  // Price: Cheap — один скан окна без аллокаций; холодный путь (проверка при Now).
  // Source: —
  // Since: —
  static fn::Option<CTree> Find(Handle id) noexcept {
    return detail_world::StoreFindById<TreeInfoAbi, CTree, 128>(
        detail::g_Api ? detail::g_Api->World_GetTrees : nullptr, id);
  }
};

template <> struct LiveStoreLookup<CRune> {
  static constexpr bool kHasStore = true;
  // What: полный снапшот руны по id для Live::Now (вид с данными, не probe).
  // Low-level: StoreFindById по World_GetRunes, окно 32, как World::Runes.
  // Cost: один скан окна без аллокаций; холодный путь (проверка при Now).
  // Thread: игровой поток в фазе чтения тика.
  // Unit: —
  // Thread level: Game
  // Phase: игровой поток в фазе чтения тика.
  // Price: Cheap — один скан окна без аллокаций; холодный путь (проверка при Now).
  // Source: —
  // Since: —
  static fn::Option<CRune> Find(Handle id) noexcept {
    return detail_world::StoreFindById<RuneInfoAbi, CRune, 32>(
        detail::g_Api ? detail::g_Api->World_GetRunes : nullptr, id);
  }
};

template <> struct LiveStoreLookup<CWard> {
  static constexpr bool kHasStore = true;
  // What: полный снапшот варда по id для Live::Now (вид с данными, не probe).
  // Low-level: StoreFindById по World_GetWards, окно 64, как World::Wards.
  // Cost: один скан окна без аллокаций; холодный путь (проверка при Now).
  // Thread: игровой поток в фазе чтения тика.
  // Unit: —
  // Thread level: Game
  // Phase: игровой поток в фазе чтения тика.
  // Price: Cheap — один скан окна без аллокаций; холодный путь (проверка при Now).
  // Source: —
  // Since: —
  static fn::Option<CWard> Find(Handle id) noexcept {
    return detail_world::StoreFindById<WardInfoAbi, CWard, 64>(
        detail::g_Api ? detail::g_Api->World_GetWards : nullptr, id);
  }
};

// ==================== Typed Map Objective Facades ====================

class CLotusPool : public CNPC {
public:
  static constexpr UnitClassId kClassId = UnitClassId::LotusPool;
  using CNPC::CNPC;

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: offline FieldId::m_nLotusCount (server); offline FieldId::m_nLotusesAvailable (server)
  // Since: —
  int32_t LotusCount() const noexcept {
    int32_t c =
        ReadField<int32_t>(schema::FieldId::m_nLotusCount, -1);
    if (c >= 0)
      return c;
    if (CModifier m = GetModifierById(
            static_cast<Hash32>(BuffId::Modifier_PassiveLotusPool))) {
      return m.ReadField<int32_t>(schema::FieldId::m_nLotusesAvailable, 0);
    }
    return 0;
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: offline FieldId::m_nLotusMax (server)
  // Since: —
  int32_t MaxLotuses() const noexcept {
    return ReadField<int32_t>(schema::FieldId::m_nLotusMax, 6);
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool HasLotuses() const noexcept { return LotusCount() > 0; }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: offline FieldId::m_bInVision (server)
  // Since: —
  bool InVision() const noexcept {
    return ReadField<bool>(schema::FieldId::m_bInVision, false);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: offline FieldId::m_nIntervals (server)
  // Since: —
  int32_t Intervals() const noexcept {
    return ReadField<int32_t>(schema::FieldId::m_nIntervals, 0);
  }
};

class CWisdomShrine : public CNPC {
public:
  static constexpr UnitClassId kClassId = UnitClassId::XPFountain;
  using CNPC::CNPC;

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: offline FieldId::m_bActive (server)
  // Since: —
  bool IsActive() const noexcept {
    return ReadField<bool>(schema::FieldId::m_bActive, false);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: offline FieldId::m_bIsBeingGranted (server)
  // Since: —
  bool IsBeingGranted() const noexcept {
    return ReadField<bool>(schema::FieldId::m_bIsBeingGranted, false);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: offline FieldId::m_nIntervals (server)
  // Since: —
  int32_t Intervals() const noexcept {
    return ReadField<int32_t>(schema::FieldId::m_nIntervals, 0);
  }
};

class CTormentor : public CNPC {
public:
  static constexpr UnitClassId kClassId = UnitClassId::Miniboss;
  using CNPC::CNPC;

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: offline FieldId::m_nVisualTeam (server)
  // Since: —
  Enum::TeamNum VisualTeam() const noexcept {
    int32_t t =
        ReadField<int32_t>(schema::FieldId::m_nVisualTeam, -1);
    if (t == static_cast<int32_t>(Enum::TeamNum::Radiant) ||
        t == static_cast<int32_t>(Enum::TeamNum::Dire))
      return static_cast<Enum::TeamNum>(t);
    return Team();
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool HasShield() const noexcept {
    return HasModifierById(
        static_cast<Hash32>(BuffId::Modifier_MinibossUnyieldingShield));
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool HasReflect() const noexcept {
    return HasModifierById(
        static_cast<Hash32>(BuffId::Modifier_MinibossReflect));
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  int32_t ReflectStacks() const noexcept {
    CModifier m =
        GetModifierById(static_cast<Hash32>(BuffId::Modifier_MinibossReflect));
    return m ? m.GetStackCount() : 0;
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: offline FieldId::m_flDamageAbsorbed (server)
  // Since: —
  float ShieldAbsorbed() const noexcept {
    CModifier m = GetModifierById(
        static_cast<Hash32>(BuffId::Modifier_MinibossUnyieldingShield));
    return m ? m.ReadField<float>(schema::FieldId::m_flDamageAbsorbed, 0.0f)
             : 0.0f;
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  float BarrierAmount() const noexcept {
    return GetBarrier(Enum::DamageType::Physical);
  }
};

class CWatcher : public CNPC {
public:
  static constexpr UnitClassId kClassId = UnitClassId::Lantern;
  using CNPC::CNPC;

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: offline FieldId::m_nCurrentOwningTeam (server); offline FieldId::m_nOwningTeamNumber (server)
  // Since: —
  Enum::TeamNum OwningTeam() const noexcept {
    int32_t t = ReadField<int32_t>(schema::FieldId::m_nCurrentOwningTeam, -1);
    if (t >= 0)
      return static_cast<Enum::TeamNum>(t);
    if (CModifier m = GetModifierById(
            static_cast<Hash32>(BuffId::Modifier_WatcherState))) {
      int32_t mt =
          m.ReadField<int32_t>(schema::FieldId::m_nOwningTeamNumber, -1);
      if (mt >= 0)
        return static_cast<Enum::TeamNum>(mt);
    }
    return Team();
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool IsCaptured() const noexcept {
    Enum::TeamNum t = OwningTeam();
    return t == Enum::TeamNum::Radiant || t == Enum::TeamNum::Dire;
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool IsCapturedBy(Enum::TeamNum team) const noexcept {
    return team != Enum::TeamNum::None && OwningTeam() == team;
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: offline FieldId::m_bCanBeCaptured (server)
  // Since: —
  bool CanBeCaptured() const noexcept {
    return ReadField<bool>(schema::FieldId::m_bCanBeCaptured, false);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: offline FieldId::m_nCurrentActivity (server)
  // Since: —
  int32_t CurrentActivity() const noexcept {
    return ReadField<int32_t>(schema::FieldId::m_nCurrentActivity, 0);
  }
};

class CTwinGate : public CNPC {
public:
  static constexpr UnitClassId kClassId = UnitClassId::TwinGate;
  using CNPC::CNPC;

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: offline FieldId::m_hOtherPortal (server)
  // Since: —
  CTwinGate OtherPortal() const noexcept {
    return CTwinGate(
        ReadField<Handle>(schema::FieldId::m_hOtherPortal, Handle{}));
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool CanWarp() const noexcept {
    return IsAlive() && OtherPortal().Id().IsValid();
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void Warp(CNPC unit, bool queue = false) const noexcept {
    if (!unit || !h_.IsValid() || !detail::g_Api ||
        !detail::g_Api->Order_Submit)
      return;
    OrderEvent ev{};
    ev.order = OrderType::MoveToTarget;
    ev.issuer = unit.Id();
    ev.target_unit = h_;
    ev.target_pos = Pos().ValueOr(Vector{});
    ev.queue = queue;
    detail::g_Api->Order_Submit(
        ev, static_cast<int32_t>(Enum::OrderPriority::StandardCast),
        detail::kDefaultOrderTtlMs);
  }
};

// Канонический дом лагерей и особых сущностей (SAM-63 §4.3): перенесено из
// umbrella_parity.hpp. CCampBox/Camps/CustomEntities поверх Camp_*/
// CustomEntities_* верб; только Into/Stream варианты.

class CCampBox {
  CampBoxInfoAbi data_{};

public:
  constexpr CCampBox() noexcept = default;
  constexpr explicit CCampBox(const CampBoxInfoAbi &abi) noexcept
      : data_(abi) {}

  constexpr uint32_t Id() const noexcept { return data_.id; }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr Enum::CampTier Tier() const noexcept {
    return static_cast<Enum::CampTier>(data_.tier);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr Vector Center() const noexcept { return data_.center; }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr Vector BoxMin() const noexcept { return data_.box_min; }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr Vector BoxMax() const noexcept { return data_.box_max; }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr int32_t KnownStacks() const noexcept { return data_.known_stacks; }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr bool IsKnownClear() const noexcept { return data_.is_known_clear; }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr bool IsEmpty() const noexcept {
    return data_.is_known_clear || data_.known_stacks == 0;
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr bool IsStacked() const noexcept { return data_.known_stacks > 1; }
  constexpr explicit operator bool() const noexcept { return data_.id != 0u; }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr bool Contains(Vector pos) const noexcept {
    return pos.x >= data_.box_min.x && pos.x <= data_.box_max.x &&
           pos.y >= data_.box_min.y && pos.y <= data_.box_max.y;
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  float DistTo(Vector pos) const noexcept { return data_.center.Dist2D(pos); }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  float DistTo(CEntity ent) const noexcept {
    return ent.IsValid() ? data_.center.Dist2D(ent.Pos().ValueOr(Vector{}))
                         : 1e9f;
  }
};

namespace Camps {

// COFF-safe core: writes into caller-provided storage, returns count.
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline size_t AllInto(std::span<CCampBox> out) noexcept {
  if (!detail::g_Api || !detail::g_Api->Camp_GetBoxes || out.empty())
    return 0;
  CampBoxInfoAbi raw[32]{};
  size_t n = detail::g_Api->Camp_GetBoxes(raw, 32);
  if (n > 32)
    n = 32;
  if (n > out.size())
    n = out.size();
  for (size_t i = 0; i < n; ++i)
    out[i] = CCampBox(raw[i]);
  return n;
}

// Value variant: fully caller-owned, no aliasing across calls.
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline fn::Vec<CCampBox, 32> AllStream() noexcept {
  fn::Vec<CCampBox, 32> s;
  CCampBox buf[32]{};
  const size_t n = AllInto(std::span<CCampBox>(buf, 32));
  for (size_t i = 0; i < n; ++i)
    s.Push(buf[i]);
  return s;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
[[deprecated("Use Camps::AllInto(out) or Camps::AllStream(): shared static "
             "buffer is racy under fn::par")]]
inline std::span<const CCampBox> All() noexcept {
  // legacy: shared static buffer, kept for source compatibility only.
  DOTA_SCRATCH_TLS std::array<CCampBox, 32> s_boxes{};
  const size_t n = AllInto(std::span<CCampBox>(s_boxes.data(), 32));
  return {s_boxes.data(), n};
}

// COFF-safe core: writes into caller-provided storage, returns count.
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline size_t InRadiusInto(Vector center, Distance radius,
                           std::span<CCampBox> out) noexcept {
  if (out.empty())
    return 0;
  CCampBox buf[32]{};
  const size_t n = AllInto(std::span<CCampBox>(buf, 32));
  size_t count = 0;
  for (size_t i = 0; i < n && count < out.size(); ++i) {
    if (buf[i].DistTo(center) <= radius.units) {
      out[count++] = buf[i];
    }
  }
  return count;
}

// Value variant: fully caller-owned, no aliasing across calls.
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline fn::Vec<CCampBox, 32> InRadiusStream(Vector center,
                                            Distance radius) noexcept {
  fn::Vec<CCampBox, 32> s;
  CCampBox buf[32]{};
  const size_t n = InRadiusInto(center, radius, std::span<CCampBox>(buf, 32));
  for (size_t i = 0; i < n; ++i)
    s.Push(buf[i]);
  return s;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
[[deprecated("Use Camps::InRadiusInto(center, radius, out) or "
             "Camps::InRadiusStream(center, radius): shared static buffer is "
             "racy under fn::par")]]
inline std::span<const CCampBox> InRadius(Vector center,
                                          Distance radius) noexcept {
  // legacy: shared static buffer, kept for source compatibility only.
  DOTA_SCRATCH_TLS std::array<CCampBox, 32> s_filtered{};
  const size_t n = InRadiusInto(
      center, radius, std::span<CCampBox>(s_filtered.data(), 32));
  return {s_filtered.data(), n};
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline fn::Option<CCampBox> NearestUnclear(Vector from) noexcept {
  fn::Option<CCampBox> best{};
  float best_dist = 1e9f;
  CCampBox buf[32]{};
  const size_t n = AllInto(std::span<CCampBox>(buf, 32));
  for (size_t i = 0; i < n; ++i) {
    if (buf[i].IsKnownClear())
      continue;
    float d = buf[i].DistTo(from);
    if (d < best_dist) {
      best_dist = d;
      best = buf[i];
    }
  }
  return best;
}

} // namespace Camps

namespace Camp = Camps;

namespace CustomEntities {

inline CNPC GetSpiritBear(CEntity owner = {}) noexcept {
  return (detail::g_Api && detail::g_Api->CustomEntities_GetSpiritBear)
             ? CNPC(detail::g_Api->CustomEntities_GetSpiritBear(owner.Id()))
             : CNPC{};
}

inline CHero GetTempestDouble(CEntity owner = {}) noexcept {
  return (detail::g_Api && detail::g_Api->CustomEntities_GetTempestDouble)
             ? CHero(detail::g_Api->CustomEntities_GetTempestDouble(owner.Id()))
             : CHero{};
}

inline CHero GetVengeIllusion(CEntity owner = {}) noexcept {
  return (detail::g_Api && detail::g_Api->CustomEntities_GetVengeIllusion)
             ? CHero(detail::g_Api->CustomEntities_GetVengeIllusion(owner.Id()))
             : CHero{};
}

inline CNPC GetTetheredUnit(CEntity owner = {}) noexcept {
  return (detail::g_Api && detail::g_Api->CustomEntities_GetTetheredUnit)
             ? CNPC(detail::g_Api->CustomEntities_GetTetheredUnit(owner.Id()))
             : CNPC{};
}

inline int32_t GetMeepoIndex(CEntity hero = {}) noexcept {
  return (detail::g_Api && detail::g_Api->CustomEntities_GetMeepoIndex)
             ? detail::g_Api->CustomEntities_GetMeepoIndex(hero.Id())
             : -1;
}

} // namespace CustomEntities

} // namespace dota
