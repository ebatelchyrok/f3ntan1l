#pragma once

#include "dota/entities.hpp"

namespace dota {

namespace detail_world {

inline Duration RemainingFromGameTime(float expire_time) noexcept {
    if (expire_time <= 0.0f) return Duration{0.0f};
    float now = (detail::g_Api && detail::g_Api->GameRules_GetGameTime)
                    ? detail::g_Api->GameRules_GetGameTime()
                    : 0.0f;
    float rem = expire_time - now;
    return Duration{rem > 0.0f ? rem : 0.0f};
}

} // namespace detail_world

class CTree {
    TreeInfoAbi raw_{};

public:
    constexpr CTree() noexcept = default;
    constexpr explicit CTree(const TreeInfoAbi& abi) noexcept : raw_(abi) {}

    constexpr bool operator==(const CTree& o) const noexcept {
        return raw_.id == o.raw_.id && raw_.tree_id == o.raw_.tree_id;
    }
    constexpr bool IsValid() const noexcept { return raw_.id.IsValid() || raw_.tree_id != 0u; }
    constexpr explicit operator bool() const noexcept { return IsValid(); }

    constexpr Handle             Id() const noexcept { return raw_.id; }
    CEntity                      Entity() const noexcept { return CEntity(raw_.id); }
    constexpr uint32_t           TreeId() const noexcept { return raw_.tree_id; }
    constexpr Vector             Pos() const noexcept { return raw_.pos; }
    constexpr Vector             GetAbsOrigin() const noexcept { return raw_.pos; }
    constexpr bool               IsStanding() const noexcept { return raw_.is_alive; }
    constexpr bool               IsActive() const noexcept { return IsStanding(); }
    constexpr bool               IsTemporary() const noexcept { return raw_.is_temp; }
    constexpr const TreeInfoAbi& Abi() const noexcept { return raw_; }

    bool IsMangoTree() const noexcept {
        if (!raw_.is_temp || !raw_.id.IsValid()) return false;
        return Entity().ReadSchemaField<bool>(Hash("m_bIsMangoTree"), false);
    }

    float ExpireTime() const noexcept {
        if (!raw_.is_temp || !raw_.id.IsValid()) return 0.0f;
        return Entity().ReadSchemaField<float>(Hash("m_fExpireTime"), 0.0f);
    }

    Distance DistanceTo(CEntity other) const noexcept {
        return other ? DistanceTo(other.GetAbsOrigin()) : Distance{0.0f};
    }
    Distance DistanceTo(Vector pt) const noexcept {
        return Distance{raw_.pos.Dist2D(pt)};
    }

    void CutWith(CNPC unit, CAbility cutter = {}, bool queue = false) const noexcept {
        if (!unit) return;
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
    constexpr explicit CRune(const RuneInfoAbi& abi) noexcept : raw_(abi) {}

    constexpr bool operator==(const CRune& o) const noexcept {
        return raw_.id == o.raw_.id && raw_.type == o.raw_.type;
    }
    constexpr bool IsValid() const noexcept {
        return raw_.id.IsValid() || raw_.type != Enum::RuneType::Invalid;
    }
    constexpr explicit operator bool() const noexcept { return IsValid(); }

    constexpr Handle             Id() const noexcept { return raw_.id; }
    CEntity                      Entity() const noexcept { return CEntity(raw_.id); }
    constexpr Enum::RuneType     Type() const noexcept { return raw_.type; }
    constexpr bool               IsBounty() const noexcept { return raw_.type == Enum::RuneType::Bounty; }
    constexpr bool               IsWater() const noexcept { return raw_.type == Enum::RuneType::Water; }
    constexpr bool               IsWisdom() const noexcept { return raw_.type == Enum::RuneType::Wisdom; }
    constexpr bool               IsShield() const noexcept { return raw_.type == Enum::RuneType::Shield; }
    constexpr Vector             Pos() const noexcept { return raw_.pos; }
    constexpr Vector             GetAbsOrigin() const noexcept { return raw_.pos; }
    constexpr float              SpawnTime() const noexcept { return raw_.spawn_time; }
    constexpr const RuneInfoAbi& Abi() const noexcept { return raw_; }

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

    Distance DistanceTo(CEntity other) const noexcept {
        return other ? DistanceTo(other.GetAbsOrigin()) : Distance{0.0f};
    }
    Distance DistanceTo(Vector pt) const noexcept {
        return Distance{raw_.pos.Dist2D(pt)};
    }

    void PickUp(CNPC unit, bool queue = false) const noexcept {
        if (unit && raw_.id.IsValid()) unit.PickUpRune(Entity(), queue);
    }
};

class CPhysicalItem {
    PhysicalItemInfoAbi raw_{};

public:
    constexpr CPhysicalItem() noexcept = default;
    constexpr explicit CPhysicalItem(const PhysicalItemInfoAbi& abi) noexcept : raw_(abi) {}

    constexpr bool operator==(const CPhysicalItem& o) const noexcept {
        return raw_.id == o.raw_.id;
    }
    constexpr bool IsValid() const noexcept { return raw_.id.IsValid(); }
    constexpr explicit operator bool() const noexcept { return IsValid(); }

    constexpr Handle                     Id() const noexcept { return raw_.id; }
    CEntity                              Entity() const noexcept { return CEntity(raw_.id); }
    constexpr Vector                     Pos() const noexcept { return raw_.pos; }
    constexpr Vector                     GetAbsOrigin() const noexcept { return raw_.pos; }
    constexpr float                      DropTime() const noexcept { return raw_.spawn_time; }
    constexpr const PhysicalItemInfoAbi& Abi() const noexcept { return raw_; }

    CItem ContainedItem() const noexcept {
        if (raw_.item_handle.IsValid()) return CItem(raw_.item_handle);
        if (!raw_.id.IsValid()) return CItem{};
        return CItem(Entity().ReadSchemaField<Handle>(Hash("m_hItem"), Handle{}));
    }

    ItemId ItemType() const noexcept {
        if (raw_.item_id_hash != 0u) return static_cast<ItemId>(raw_.item_id_hash);
        if (CItem it = ContainedItem(); it) return static_cast<ItemId>(it.NameHash());
        return ItemId{};
    }

    Distance DistanceTo(CEntity other) const noexcept {
        return other ? DistanceTo(other.GetAbsOrigin()) : Distance{0.0f};
    }
    Distance DistanceTo(Vector pt) const noexcept {
        return Distance{raw_.pos.Dist2D(pt)};
    }

    void PickUp(CNPC unit, bool queue = false) const noexcept {
        if (unit && raw_.id.IsValid()) unit.PickUpItem(Entity(), queue);
    }
};

class CThinker {
    ThinkerInfoAbi raw_{};

public:
    constexpr CThinker() noexcept = default;
    constexpr explicit CThinker(const ThinkerInfoAbi& abi) noexcept : raw_(abi) {}

    constexpr bool operator==(const CThinker& o) const noexcept {
        return raw_.id == o.raw_.id && raw_.modifier_hash == o.raw_.modifier_hash;
    }
    constexpr bool IsValid() const noexcept {
        return raw_.id.IsValid() || raw_.modifier_hash != 0u;
    }
    constexpr explicit operator bool() const noexcept { return IsValid(); }

    constexpr Handle                Id() const noexcept { return raw_.id; }
    CEntity                         Entity() const noexcept { return CEntity(raw_.id); }
    CNPC                            Caster() const noexcept { return CNPC(raw_.caster); }
    CAbility                        Ability() const noexcept { return CAbility(raw_.ability); }
    constexpr BuffId                ModifierId() const noexcept { return static_cast<BuffId>(raw_.modifier_hash); }
    constexpr Vector                Pos() const noexcept { return raw_.pos; }
    constexpr Vector                GetAbsOrigin() const noexcept { return raw_.pos; }
    constexpr Distance              Radius() const noexcept { return Distance{raw_.radius}; }
    constexpr float                 CreateTime() const noexcept { return raw_.create_time; }
    constexpr const ThinkerInfoAbi& Abi() const noexcept { return raw_; }

    Enum::TeamNum Team() const noexcept {
        if (CNPC c = Caster(); c) {
            Enum::TeamNum t = c.GetTeamNum();
            if (t != Enum::TeamNum::None) return t;
        }
        return raw_.id.IsValid() ? Entity().GetTeamNum() : Enum::TeamNum::None;
    }

    Duration Remaining() const noexcept {
        return detail_world::RemainingFromGameTime(raw_.expire_time);
    }

    bool Contains(WorldPos pos) const noexcept {
        return raw_.radius > 0.0f &&
               raw_.pos.IsInRange2D(Vec3{pos.x, pos.y, pos.z}, raw_.radius);
    }

    bool IsHostileTo(CEntity unit) const noexcept {
        if (!unit) return false;
        Enum::TeamNum my_team    = Team();
        Enum::TeamNum other_team = unit.GetTeamNum();
        return my_team != Enum::TeamNum::None && other_team != Enum::TeamNum::None &&
               my_team != other_team;
    }

    Distance DistanceTo(CEntity other) const noexcept {
        return other ? DistanceTo(other.GetAbsOrigin()) : Distance{0.0f};
    }
    Distance DistanceTo(Vector pt) const noexcept {
        return Distance{raw_.pos.Dist2D(pt)};
    }
};

class CWard {
    static constexpr float kDefaultObserverVision = 1600.0f;
    static constexpr float kSentryTrueSight       = 1000.0f;

    WardInfoAbi raw_{};

public:
    constexpr CWard() noexcept = default;
    constexpr explicit CWard(const WardInfoAbi& abi) noexcept : raw_(abi) {}

    constexpr bool operator==(const CWard& o) const noexcept { return raw_.id == o.raw_.id; }
    constexpr bool IsValid() const noexcept { return raw_.id.IsValid(); }
    constexpr explicit operator bool() const noexcept { return IsValid(); }

    constexpr Handle             Id() const noexcept { return raw_.id; }
    CEntity                      Entity() const noexcept { return CEntity(raw_.id); }
    CNPC                         Owner() const noexcept { return CNPC(raw_.owner); }
    constexpr Enum::TeamNum      Team() const noexcept { return raw_.team; }
    constexpr Vector             Pos() const noexcept { return raw_.pos; }
    constexpr Vector             GetAbsOrigin() const noexcept { return raw_.pos; }
    constexpr bool               IsObserver() const noexcept { return !raw_.is_sentry; }
    constexpr bool               IsSentry() const noexcept { return raw_.is_sentry; }
    constexpr float              SpawnTime() const noexcept { return raw_.spawn_time; }
    constexpr const WardInfoAbi& Abi() const noexcept { return raw_; }

    constexpr Distance VisionRadius() const noexcept {
        if (raw_.vision_range > 0.0f) return Distance{raw_.vision_range};
        return Distance{raw_.is_sentry ? 0.0f : kDefaultObserverVision};
    }

    constexpr Distance TrueSightRadius() const noexcept {
        return Distance{raw_.is_sentry ? kSentryTrueSight : 0.0f};
    }

    Duration Remaining() const noexcept {
        return detail_world::RemainingFromGameTime(raw_.expire_time);
    }

    bool IsEnemyOf(CEntity unit) const noexcept {
        if (!unit) return false;
        Enum::TeamNum other = unit.GetTeamNum();
        return raw_.team != Enum::TeamNum::None && other != Enum::TeamNum::None &&
               raw_.team != other;
    }

    Distance DistanceTo(CEntity other) const noexcept {
        return other ? DistanceTo(other.GetAbsOrigin()) : Distance{0.0f};
    }
    Distance DistanceTo(Vector pt) const noexcept {
        return Distance{raw_.pos.Dist2D(pt)};
    }
};

// ==================== Typed Map Objective Facades ====================

class CLotusPool : public CNPC {
public:
    static constexpr UnitClassId kClassId = UnitClassId::LotusPool;
    using CNPC::CNPC;

    int32_t LotusCount() const noexcept {
        int32_t c = ReadSchemaField<int32_t>(Hash("m_nLotusCount"), -1);
        if (c >= 0) return c;
        if (CModifier m = GetModifierById(static_cast<Hash32>(BuffId::Modifier_PassiveLotusPool))) {
            return m.ReadSchemaField<int32_t>(Hash("m_nLotusesAvailable"), 0);
        }
        return 0;
    }

    int32_t MaxLotuses() const noexcept {
        return ReadSchemaField<int32_t>(Hash("m_nLotusMax"), 6);
    }

    bool HasLotuses() const noexcept { return LotusCount() > 0; }
    bool InVision() const noexcept { return ReadSchemaField<bool>(Hash("m_bInVision"), false); }
    int32_t Intervals() const noexcept { return ReadSchemaField<int32_t>(Hash("m_nIntervals"), 0); }
};

class CWisdomShrine : public CNPC {
public:
    static constexpr UnitClassId kClassId = UnitClassId::XPFountain;
    using CNPC::CNPC;

    bool    IsActive() const noexcept { return ReadSchemaField<bool>(Hash("m_bActive"), false); }
    bool    IsBeingGranted() const noexcept { return ReadSchemaField<bool>(Hash("m_bIsBeingGranted"), false); }
    int32_t Intervals() const noexcept { return ReadSchemaField<int32_t>(Hash("m_nIntervals"), 0); }
};

class CTormentor : public CNPC {
public:
    static constexpr UnitClassId kClassId = UnitClassId::Miniboss;
    using CNPC::CNPC;

    int32_t VisualTeam() const noexcept { return ReadSchemaField<int32_t>(Hash("m_nVisualTeam"), 0); }
    bool    HasShield() const noexcept {
        return HasModifierById(static_cast<Hash32>(BuffId::Modifier_MinibossUnyieldingShield));
    }
    bool    HasReflect() const noexcept {
        return HasModifierById(static_cast<Hash32>(BuffId::Modifier_MinibossReflect));
    }
    int32_t ReflectStacks() const noexcept {
        CModifier m = GetModifierById(static_cast<Hash32>(BuffId::Modifier_MinibossReflect));
        return m ? m.GetStackCount() : 0;
    }
    float ShieldAbsorbed() const noexcept {
        CModifier m = GetModifierById(static_cast<Hash32>(BuffId::Modifier_MinibossUnyieldingShield));
        return m ? m.ReadSchemaField<float>(Hash("m_flDamageAbsorbed"), 0.0f) : 0.0f;
    }
    float BarrierAmount() const noexcept { return GetBarrier(Enum::DamageType::Physical); }
};

class CWatcher : public CNPC {
public:
    static constexpr UnitClassId kClassId = UnitClassId::Lantern;
    using CNPC::CNPC;

    Enum::TeamNum OwningTeam() const noexcept {
        int32_t t = ReadSchemaField<int32_t>(Hash("m_nCurrentOwningTeam"), -1);
        if (t >= 0) return static_cast<Enum::TeamNum>(t);
        if (CModifier m = GetModifierById(static_cast<Hash32>(BuffId::Modifier_WatcherState))) {
            int32_t mt = m.ReadSchemaField<int32_t>(Hash("m_nOwningTeamNumber"), -1);
            if (mt >= 0) return static_cast<Enum::TeamNum>(mt);
        }
        return GetTeamNum();
    }

    bool IsCaptured() const noexcept {
        Enum::TeamNum t = OwningTeam();
        return t == Enum::TeamNum::Radiant || t == Enum::TeamNum::Dire;
    }

    bool IsCapturedBy(Enum::TeamNum team) const noexcept {
        return team != Enum::TeamNum::None && OwningTeam() == team;
    }

    bool    CanBeCaptured() const noexcept { return ReadSchemaField<bool>(Hash("m_bCanBeCaptured"), false); }
    int32_t CurrentActivity() const noexcept { return ReadSchemaField<int32_t>(Hash("m_nCurrentActivity"), 0); }
};

class CTwinGate : public CNPC {
public:
    static constexpr UnitClassId kClassId = UnitClassId::TwinGate;
    using CNPC::CNPC;

    CTwinGate OtherPortal() const noexcept {
        return CTwinGate(ReadSchemaField<Handle>(Hash("m_hOtherPortal"), Handle{}));
    }

    bool CanWarp() const noexcept {
        return IsAlive() && OtherPortal().Id().IsValid();
    }

    void Warp(CNPC unit, bool queue = false) const noexcept {
        if (!unit || !h_.IsValid() || !detail::g_Api || !detail::g_Api->Order_Submit) return;
        OrderEvent ev{};
        ev.order       = OrderType::MoveToTarget;
        ev.issuer      = unit.Id();
        ev.target_unit = h_;
        ev.target_pos  = GetAbsOrigin();
        ev.queue       = queue;
        detail::g_Api->Order_Submit(ev, static_cast<int32_t>(Enum::OrderPriority::StandardCast),
                                    detail::kDefaultOrderTtlMs);
    }
};

} // namespace dota
