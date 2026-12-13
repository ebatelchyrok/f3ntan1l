#pragma once

#include "dota/fentanyl.hpp"

namespace sdk {

using ::dota::Hash32;
using ::dota::Hash64;
using ::dota::TopicId;
using ::dota::GameTime;
using ::dota::Seconds;
using ::dota::Radians;
using ::dota::Hash;
using ::dota::Hash64Str;
using ::dota::Handle;
using ::dota::EntityId;
using ::dota::UnitId;
using ::dota::HeroId;
using ::dota::ActionId;
using ::dota::ItemId;
using ::dota::Team;
using ::dota::TeamType;
using ::dota::UnitState;
using ::dota::AbilityBehavior;
using ::dota::OrderType;
using ::dota::DamageType;
using ::dota::HumanizerMode;
using ::dota::EntityKind;
using ::dota::UnitRole;
using ::dota::Flow;
using ::dota::EventResult;
using ::dota::HasFlag;
using ::dota::OrderEvent;
using ::dota::RiskProfile;
using ::dota::EvalMetrics;
using ::dota::HeroInfo;
using ::dota::UnitInfo;
using ::dota::EntityInfo;
using ::dota::ActionInfo;
using ::dota::Object;
using ::dota::g_Host;
using ::dota::IOrderService;

namespace UI    = ::dota::UI;
namespace Draw  = ::dota::Draw;
namespace Render= ::dota::Render;

using ::dota::PluginBase;

class TransformTrait : public Object {
public:
    using Object::Object;
    static bool IsSupported(const Object& o) noexcept { return o.IsA(::dota::schema_class::kBaseEntity); }

    Vec3 Pos() const noexcept {
        if (::dota::detail::g_Api && ::dota::detail::g_Api->Entity_GetAbsOrigin) {
            return ::dota::detail::g_Api->Entity_GetAbsOrigin(h_);
        }
        return {};
    }

    float Dist2D(const TransformTrait& other) const noexcept {
        return Pos().Dist2D(other.Pos());
    }
};

class VitalityTrait : public TransformTrait {
public:
    using TransformTrait::TransformTrait;
    static bool IsSupported(const Object& o) noexcept { return o.IsA(::dota::schema_class::kBaseNPC); }

    int32_t Health() const noexcept { return ReadField<int32_t>(::dota::schema::FieldId::m_iHealth, 0); }
    float Mana() const noexcept { return ReadField<float>(::dota::schema::FieldId::m_flMana, 0.0f); }
    uint8_t TeamNum() const noexcept { return ReadField<uint8_t>(::dota::schema::FieldId::m_iTeamNum, 0); }
    bool IsAlive() const noexcept { return ReadField<uint8_t>(::dota::schema::FieldId::m_lifeState, 2) == 0 && Health() > 0; }
    bool IsDormant() const noexcept {
        if (::dota::detail::g_Api && ::dota::detail::g_Api->Entity_IsDormant) {
            return ::dota::detail::g_Api->Entity_IsDormant(h_);
        }
        return false;
    }

    UnitState States() const noexcept {
        return static_cast<UnitState>(ReadField<uint64_t>(::dota::schema::FieldId::m_nUnitState64, 0));
    }

    bool HasState(UnitState s) const noexcept { return HasFlag(States(), s); }
};

class ActionTrait : public Object {
public:
    using Object::Object;
    static bool IsSupported(const Object& o) noexcept { return o.IsA(::dota::schema_class::kBaseAbility); }

    int32_t Level() const noexcept { return ReadField<int32_t>(::dota::schema::FieldId::m_iLevel, 0); }
    float ManaCost() const noexcept { return static_cast<float>(ReadField<int32_t>(::dota::schema::FieldId::m_iManaCost, 0)); }
    float CastRange() const noexcept {
        if (::dota::detail::g_Api && ::dota::detail::g_Api->Ability_GetCastRange) {
            return ::dota::detail::g_Api->Ability_GetCastRange(h_);
        }
        return 0.0f;
    }
    bool IsHidden() const noexcept { return ReadField<bool>(::dota::schema::FieldId::m_bHidden, false); }

    AbilityBehavior Behavior() const noexcept {
        if (::dota::detail::g_Api && ::dota::detail::g_Api->Ability_GetBehavior) {
            return static_cast<AbilityBehavior>(::dota::detail::g_Api->Ability_GetBehavior(h_));
        }
        return AbilityBehavior::None;
    }

    bool IsReady(const VitalityTrait& owner, float game_time) const noexcept {
        if (Level() <= 0 || IsHidden()) return false;
        if (HasFlag(Behavior(), AbilityBehavior::Passive)) return false;

        float cd_end = ReadField<float>(::dota::schema::FieldId::m_fCooldown, 0.0f);
        if (cd_end > game_time || owner.Mana() < ManaCost()) return false;

        bool is_item = HasFlag(Behavior(), AbilityBehavior::Item);
        if (is_item && owner.HasState(UnitState::Muted)) return false;
        if (!is_item && owner.HasState(UnitState::Silenced)) return false;
        return !owner.HasState(UnitState::Stunned) && !owner.HasState(UnitState::Hexed);
    }

    [[deprecated("Use typed ItemId/AbilityId/BuffId/SpecialKey or generated "
               "dota:: classes instead of magic strings")]]
    float Special(std::string_view key) const noexcept {
        return g_Host && g_Host->data ? g_Host->data->EvalAbilitySpecial(h_, Hash(key), -1) : 0.0f;
    }
};

class InventoryTrait : public Object {
public:
    using Object::Object;
    static bool IsSupported(const Object& o) noexcept { return o.IsA(::dota::schema_class::kBaseNPC); }

    ActionTrait ItemAtSlot(size_t slot) const noexcept {
        const Hash32 path[] = {Hash("m_Inventory"), Hash("m_hItems")};
        Handle item_h{};
        if (g_Host && g_Host->reflect && g_Host->reflect->ReadContainerElement) {
            g_Host->reflect->ReadContainerElement(h_, mod_, path, slot, &item_h, sizeof(Handle));
        }
        return ActionTrait(item_h, mod_);
    }
};

class SpellbookTrait : public Object {
public:
    using Object::Object;
    static bool IsSupported(const Object& o) noexcept { return o.IsA(::dota::schema_class::kBaseNPC); }

    size_t Count() const noexcept {
        const Hash32 p[1] = {Hash("m_vecAbilities")};
        return g_Host && g_Host->reflect ? g_Host->reflect->GetContainerSize(h_, mod_, p) : 0;
    }

    Object AbilityAt(size_t idx) const noexcept {
        const Hash32 p[1] = {Hash("m_vecAbilities")};
        Handle abil_h{};
        if (g_Host && g_Host->reflect && g_Host->reflect->ReadContainerElement) {
            g_Host->reflect->ReadContainerElement(h_, mod_, p, idx, &abil_h, sizeof(Handle));
        }
        return Object(abil_h, mod_);
    }
};

} // namespace sdk
