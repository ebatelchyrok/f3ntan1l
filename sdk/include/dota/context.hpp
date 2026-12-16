#pragma once

// Unified high-level dota::ctx API facade for rapid, ergonomic plugin development.
// Zero CRT dependencies, CRT-free COFF .obj compatible, powered by dota::db & dota::schema.

#include "dota/awareness.hpp"
#include "dota/combat.hpp"
#include "dota/data_host.hpp"
#include "dota/player_economy.hpp"
#include "dota/prediction.hpp"
#include "dota/query.hpp"
#include "dota/tactical_intelligence.hpp"
#include "dota/world_objects.hpp"

namespace dota::ctx {

namespace Db        = ::dota::db;
namespace Aim       = ::dota::aim;
namespace Defense   = ::dota::defense;
namespace Saves     = ::dota::saves;
namespace Timing    = ::dota::timing;
namespace Channel   = ::dota::ChannelGate;
namespace World     = ::dota::World;
namespace Shop      = ::dota::Shop;
namespace Team      = ::dota::TeamActions;
namespace Awareness = ::dota::awareness;
namespace Game      = ::dota::GameRules;

inline CHero Me() noexcept {
    return ::dota::Heroes::GetLocal();
}

// What: local hero narrowed to a generated hero type (heroes::Lion, ...);
// empty when there is no local hero or you are on another hero.
// Low-level: Heroes::GetLocal plus the runtime-name-hash check of As<HeroT>().
// Cost: one verb per call; no allocation, no locks.
// Thread: game thread, any tick phase that may read entities.
template <typename HeroT> inline fn::Option<HeroT> Me() noexcept {
    return ::dota::World::Me<HeroT>();
}

// What: game entry point (plan_v3 D-16): g.Me<heroes::Lion>() narrows the
// local hero to its generated type; g.Me() returns it untyped (CHero,
// empty when there is no local hero or you are on another hero).
// Low-level: same verbs as World::Me; no extra cost, no dynamic init.
// Cost: no allocation, no locks.
// Thread: game thread, any tick phase that may read entities.
struct GameCtx {
    // What: local hero narrowed to a generated hero type (heroes::Lion, ...);
    // empty when there is no local hero or you are on another hero.
    // Low-level: World::Me<HeroT> (Heroes::GetLocal plus the runtime-name-hash check of As<HeroT>()).
    // Cost: one verb per call; no allocation, no locks.
    // Thread: game thread, any tick phase that may read entities.
    template <typename HeroT> fn::Option<HeroT> Me() const noexcept {
        return World::Me<HeroT>();
    }
    // What: local hero as CHero; empty when there is no local hero.
    // Low-level: World::Me() (Heroes::GetLocal).
    // Cost: one verb per call; no allocation, no locks.
    // Thread: game thread, any tick phase that may read entities.
    CHero Me() const noexcept { return World::Me(); }
};

inline constexpr GameCtx g{};

inline CHero TempestDouble() noexcept {
    return ::dota::Heroes::GetTempestDouble();
}

inline CPlayer Player() noexcept {
    return ::dota::Players::Local();
}

inline CCourier Courier() noexcept {
    return ::dota::Couriers::Local();
}

inline bool InGame() noexcept {
    return ::dota::Engine::IsInGame();
}

inline float Time() noexcept {
    return ::dota::GameRules::GetGameTime();
}

inline float DotaTime(bool pregame = false, bool negative = false) noexcept {
    return ::dota::GameRules::GetDOTATime(pregame, negative);
}

inline float Ping() noexcept {
    return ::dota::GameRules::GetPing();
}

inline float HalfPing() noexcept {
    float p = Ping();
    return p > 0.0f ? p * 0.5f : 0.0f;
}

inline bool IsDaytime() noexcept {
    return ::dota::GameRules::IsDaytime();
}

inline UnitStream<CHero, 32> Enemies() noexcept {
    return ::dota::Entities::Heroes()
        .Enemies()
        .Alive()
        .ExcludeIllusions()
        .NotDormant();
}

inline UnitStream<CHero, 32> EnemiesAll() noexcept {
    return ::dota::Entities::Heroes()
        .Enemies()
        .Alive()
        .ExcludeIllusions();
}

inline UnitStream<CHero, 32> EnemiesInRadius(Distance radius, Vector center) noexcept {
    return Enemies().InRadius(center, radius);
}

inline UnitStream<CHero, 32> EnemiesInRadius(Distance radius) noexcept {
    return Enemies().InRadiusOf(Me(), radius);
}

inline UnitStream<CHero, 32> Allies() noexcept {
    return ::dota::Entities::Heroes()
        .Allies()
        .Alive()
        .ExcludeIllusions();
}

inline UnitStream<CHero, 32> AlliesInRadius(Distance radius, Vector center) noexcept {
    return Allies().InRadius(center, radius);
}

inline UnitStream<CHero, 32> AlliesInRadius(Distance radius) noexcept {
    return Allies().InRadiusOf(Me(), radius);
}

inline UnitStream<CNPC, 64> CreepsInRadius(Distance radius, Vector center) noexcept {
    return ::dota::Entities::Creeps().Alive().InRadius(center, radius);
}

inline UnitStream<CNPC, 64> CreepsInRadius(Distance radius) noexcept {
    return ::dota::Entities::Creeps().Alive().InRadiusOf(Me(), radius);
}

inline UnitStream<CNPC, 64> EnemyCreepsInRadius(Distance radius) noexcept {
    return CreepsInRadius(radius).Enemies();
}

inline UnitStream<CNPC, 64> AllyCreepsInRadius(Distance radius) noexcept {
    return CreepsInRadius(radius).Allies();
}

inline fn::Option<CHero> SelectTarget(
    Distance range,
    combat::TargetPriority prio = combat::TargetPriority::LowestEffectiveHp) noexcept {
    return ::dota::combat::SelectTarget(Me(), range, prio);
}

namespace Orders {

inline bool Submit(
    const OrderEvent& ev,
    Enum::OrderPriority prio = Enum::OrderPriority::StandardCast,
    uint32_t ttl_ms = detail::kDefaultOrderTtlMs) noexcept {
    if (!detail::g_Api || !detail::g_Api->Order_Submit) return false;
    detail::g_Api->Order_Submit(ev, static_cast<int32_t>(prio), ttl_ms);
    return true;
}

inline bool MoveTo(
    Vector pos,
    Enum::OrderPriority prio = Enum::OrderPriority::Move,
    bool queue = false) noexcept {
    CHero me = Me();
    if (!me || !me.IsAlive()) return false;
    me.MoveTo(pos, prio, queue);
    return true;
}

inline bool AttackMove(Vector pos, bool queue = false) noexcept {
    CHero me = Me();
    if (!me || !me.IsAlive()) return false;
    me.AttackMoveTo(WorldPos{pos.x, pos.y, pos.z}, queue);
    return true;
}

inline bool Attack(
    const CNPC& target,
    Enum::OrderPriority prio = Enum::OrderPriority::Patrol,
    bool queue = false) noexcept {
    CHero me = Me();
    if (!me || !me.IsAlive() || !target || !target.IsAlive()) return false;
    me.Attack(target, prio, queue);
    return true;
}

inline bool Hold(Enum::OrderPriority prio = Enum::OrderPriority::Hold, bool queue = false) noexcept {
    CHero me = Me();
    if (!me || !me.IsAlive()) return false;
    me.HoldPosition(prio, queue);
    return true;
}

inline bool CastNoTarget(
    const CAbility& ab,
    Enum::OrderPriority prio = Enum::OrderPriority::StandardCast,
    bool queue = false) noexcept {
    if (!ab || !ab.IsReady()) return false;
    ab.CastNoTarget(prio, queue);
    return true;
}

inline bool CastPosition(
    const CAbility& ab,
    Vector pos,
    Enum::OrderPriority prio = Enum::OrderPriority::StandardCast,
    bool queue = false) noexcept {
    if (!ab || !ab.IsReady()) return false;
    ab.CastPosition(pos, prio, queue);
    return true;
}

inline bool CastTarget(
    const CAbility& ab,
    const CNPC& target,
    Enum::OrderPriority prio = Enum::OrderPriority::StandardCast,
    bool queue = false) noexcept {
    if (!ab || !ab.IsReady() || !target) return false;
    ab.CastTarget(target, prio, queue);
    return true;
}

inline bool CastSmart(
    const CAbility& ab,
    const CNPC& target,
    Enum::OrderPriority prio = Enum::OrderPriority::StandardCast,
    bool queue = false) noexcept {
    if (!ab || !ab.IsReady()) return false;
    Enum::AbilityBehavior beh = ab.Behavior();
    if (beh == Enum::AbilityBehavior::None) {
        if (const auto* spec = host_data::FindAbility(static_cast<AbilityId>(ab.NameHash()))) {
            beh = spec->behavior;
        }
    }
    if (Enum::HasFlag(beh, Enum::AbilityBehavior::UnitTarget) && target) {
        ab.CastTarget(target, prio, queue);
        return true;
    }
    if (Enum::HasFlag(beh, Enum::AbilityBehavior::Point) && target) {
        ab.CastPosition(target.Pos().ValueOr(Vector{}), prio, queue);
        return true;
    }
    if (Enum::HasFlag(beh, Enum::AbilityBehavior::NoTarget)) {
        ab.CastNoTarget(prio, queue);
        return true;
    }
    return false;
}

} // namespace Orders

} // namespace dota::ctx

namespace dota {

// What: the game entry point at dota scope, so the documented
// g.Me<heroes::Lion>() form resolves under a plain `using namespace dota;`
// without spelling dota::ctx::g or adding a using-declaration.
// Low-level: same constexpr GameCtx object as ctx::g; no extra cost.
// Cost: no allocation, no verbs, no locks.
// Thread: game thread, any tick phase that may read entities.
inline constexpr const ctx::GameCtx& g = ctx::g;

} // namespace dota
