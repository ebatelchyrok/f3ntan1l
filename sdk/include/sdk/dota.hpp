#pragma once

#include "sdk/traits.hpp"
#include "sdk/core.hpp"
#include "sdk/rx.hpp"
#include "sdk/async.hpp"
#include "sdk/ui.hpp"
#include "sdk/reliability.hpp"

namespace sdk {

namespace Runtime = ::dota::Runtime;

class SimWorld : public ::dota::SimWorld {
public:
    using ::dota::SimWorld::SimWorld;

    static SimWorld Capture(Handle center, float radius = 2200.0f) noexcept {
        SimWorld s;
        static_cast<::dota::SimWorld&>(s) = ::dota::SimWorld::Capture(::dota::CEntity(center), radius);
        return s;
    }

    SimWorld Fork() const noexcept {
        SimWorld s;
        static_cast<::dota::SimWorld&>(s) = ::dota::SimWorld::Fork();
        return s;
    }

    EvalMetrics Evaluate(Handle target, const RiskProfile& prof = {}) const noexcept {
        return ::dota::SimWorld::Evaluate(::dota::CEntity(target), prof);
    }
};

class Entity {
protected:
    Handle raw_{};

public:
    constexpr Entity(Handle h = {}) noexcept : raw_(h) {}
    constexpr Handle Id() const noexcept { return raw_; }
    constexpr operator Handle() const noexcept { return raw_; }
    constexpr explicit operator bool() const noexcept { return raw_.IsValid(); }
    constexpr bool operator==(const Entity&) const noexcept = default;

    const HeroInfo& Info() const noexcept {
        static const HeroInfo kEmpty{};
        if (::dota::detail::g_Api && ::dota::detail::g_Api->Entity_GetSnapshot) {
            if (const auto* p = ::dota::detail::g_Api->Entity_GetSnapshot(raw_)) return *p;
        }
        return kEmpty;
    }

    Vec3 Pos() const noexcept { return Info().pos; }
    float DistTo(const Entity& o) const noexcept { return Pos().Dist2D(o.Pos()); }

#if defined(DOTA_BACKEND_DIRECT)
    template <typename RawSchemaClass>
    RawSchemaClass* RawSchema() const noexcept {
        if (!::dota::detail::g_Api || !::dota::detail::g_Api->Schema_ResolveRawPtr) return nullptr;
        return static_cast<RawSchemaClass*>(::dota::detail::g_Api->Schema_ResolveRawPtr(raw_));
    }
#endif
};

class Unit : public Entity {
public:
    using Entity::Entity;

    bool IsStunned() const noexcept {
        const auto st = Info().states;
        return HasFlag(st, UnitState::Stunned) || HasFlag(st, UnitState::Hexed);
    }
    bool IsInvulnerable() const noexcept { return HasFlag(Info().states, UnitState::Invulnerable); }
    bool IsAttackImmune() const noexcept { return HasFlag(Info().states, UnitState::AttackImmune); }

    Vec3 PredictPos(float time_ahead, bool clamp_path = false) const noexcept {
        if (::dota::detail::g_Api && ::dota::detail::g_Api->NPC_PredictPos) {
            return ::dota::detail::g_Api->NPC_PredictPos(raw_, time_ahead, clamp_path);
        }
        return Pos();
    }

    std::span<const ActionInfo> AllActions() const noexcept {
        if (::dota::detail::g_Api && ::dota::detail::g_Api->NPC_GetAllActions) {
            return ::dota::detail::g_Api->NPC_GetAllActions(raw_);
        }
        return {};
    }

    void Attack(const Unit& target, int priority = 50, bool queue = false) const noexcept {
        if (!::dota::detail::g_Api) return;
        OrderEvent ev{};
        ev.order = OrderType::AttackTarget;
        ev.issuer = raw_;
        ev.target_unit = target.Id();
        ev.queue = queue;
        ::dota::detail::g_Api->Order_Submit(ev, priority, 250);
    }

    void MoveTo(Vec3 pos, int priority = 40, bool queue = false) const noexcept {
        if (!::dota::detail::g_Api) return;
        OrderEvent ev{};
        ev.order = OrderType::MoveToPosition;
        ev.issuer = raw_;
        ev.target_pos = pos;
        ev.queue = queue;
        ::dota::detail::g_Api->Order_Submit(ev, priority, 250);
    }
};

class Hero : public Unit {
public:
    using Unit::Unit;
};

class Creep : public Unit {
public:
    using Unit::Unit;
};

class Action {
    Handle id_{};

public:
    constexpr Action(Handle h = {}) noexcept : id_(h) {}
    constexpr Handle Id() const noexcept { return id_; }
    constexpr explicit operator bool() const noexcept { return id_.IsValid(); }

    const ActionInfo& Info() const noexcept {
        static const ActionInfo kEmpty{};
        if (::dota::detail::g_Api && ::dota::detail::g_Api->Ability_GetSnapshot) {
            if (const auto* p = ::dota::detail::g_Api->Ability_GetSnapshot(id_)) return *p;
        }
        return kEmpty;
    }

    void InjectToSim(SimWorld& sim, const Unit& target, Vec3 pos) const noexcept {
        sim.InjectAction(id_, target.Id(), pos);
    }

    bool Cast(int priority = 85, bool queue = false) const noexcept {
        const auto& inf = Info();
        if (!inf.is_ready || !::dota::detail::g_Api) return false;
        OrderEvent ev{};
        ev.order = OrderType::CastNoTarget;
        ev.issuer = inf.owner;
        ev.ability = inf.id;
        ev.queue = queue;
        ::dota::detail::g_Api->Order_Submit(ev, priority, 250);
        return true;
    }

    bool CastOn(const Unit& target, int priority = 85, bool queue = false) const noexcept {
        const auto& inf = Info();
        if (!inf.is_ready || !::dota::detail::g_Api) return false;
        OrderEvent ev{};
        ev.order = OrderType::CastTarget;
        ev.issuer = inf.owner;
        ev.target_unit = target.Id();
        ev.ability = inf.id;
        ev.queue = queue;
        ::dota::detail::g_Api->Order_Submit(ev, priority, 250);
        return true;
    }

    bool CastAt(Vec3 pos, int priority = 85, bool queue = false) const noexcept {
        const auto& inf = Info();
        if (!inf.is_ready || !::dota::detail::g_Api) return false;
        OrderEvent ev{};
        ev.order = OrderType::CastPosition;
        ev.issuer = inf.owner;
        ev.target_pos = pos;
        ev.ability = inf.id;
        ev.queue = queue;
        ::dota::detail::g_Api->Order_Submit(ev, priority, 250);
        return true;
    }

    bool CastSmart(const Unit& target, float min_ev = 0.0f, int priority = 85) const noexcept {
        const auto& inf = Info();
        if (!inf.is_ready) return false;
        (void)min_ev;
        if (HasFlag(inf.behavior, AbilityBehavior::UnitTarget)) {
            return CastOn(target, priority);
        }
        if (HasFlag(inf.behavior, AbilityBehavior::Point)) {
            return CastAt(target.PredictPos(inf.cast_point + inf.delay, true), priority);
        }
        return Cast(priority);
    }
};

template <typename TUnit = Unit, size_t MaxCap = 64>
class UnitQuery {
    std::array<TUnit, MaxCap> items_{};
    size_t count_ = 0;

public:
    UnitQuery() noexcept = default;

    void Push(TUnit u) noexcept {
        if (count_ < MaxCap && static_cast<bool>(u)) items_[count_++] = u;
    }

    template <typename Pred>
    UnitQuery& Where(Pred&& pred) noexcept {
        size_t write_idx = 0;
        for (size_t i = 0; i < count_; ++i) {
            if (pred(items_[i])) items_[write_idx++] = items_[i];
        }
        count_ = write_idx;
        return *this;
    }

    template <typename ScoreFn>
    std::optional<TUnit> BestBy(ScoreFn&& score_fn) const noexcept {
        if (count_ == 0) return std::nullopt;
        size_t best_i = 0;
        float best_s = static_cast<float>(score_fn(items_[0]));
        for (size_t i = 1; i < count_; ++i) {
            float s = static_cast<float>(score_fn(items_[i]));
            if (s > best_s) {
                best_s = s;
                best_i = i;
            }
        }
        return items_[best_i];
    }

    auto begin() const noexcept { return items_.begin(); }
    auto end() const noexcept { return items_.begin() + count_; }
    size_t Size() const noexcept { return count_; }
};

namespace World {

inline Hero Me() noexcept {
    return ::dota::detail::g_Api ? Hero(::dota::detail::g_Api->Heroes_GetLocal()) : Hero{};
}

inline Hero TempestDouble() noexcept {
    return ::dota::detail::g_Api ? Hero(::dota::detail::g_Api->Heroes_GetTempestDouble()) : Hero{};
}

inline float Ping() noexcept {
    return ::dota::GameRules::GetPing();
}

} // namespace World

namespace Query {

inline UnitQuery<Hero, 16> EnemyHeroes(Vec3 from, float radius = 99999.0f) noexcept {
    UnitQuery<Hero, 16> q;
    if (!::dota::detail::g_Api || !::dota::detail::g_Api->Heroes_InRadius) return q;
    Hero local = World::Me();
    Team my_team = local ? local.Info().team : Team::None;
    Handle buf[16]{};
    size_t n = ::dota::detail::g_Api->Heroes_InRadius(
        from, radius, my_team, TeamType::Enemy, false, true, buf, 16);
    for (size_t i = 0; i < n; ++i) q.Push(Hero(buf[i]));
    return q;
}

} // namespace Query

} // namespace sdk
