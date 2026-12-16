#pragma once

// Unified high-level dota::ctx API facade for rapid, ergonomic plugin development.
// Zero CRT dependencies, CRT-free COFF .obj compatible, powered by dota::db & dota::schema.

#include "dota/awareness.hpp"
#include "dota/combat.hpp"
#include "dota/data_host.hpp"
#include "dota/live.hpp"
#include "dota/player_economy.hpp"
#include "dota/prediction.hpp"
#include "dota/query.hpp"
#include "dota/tactical_intelligence.hpp"
#include "dota/world_objects.hpp"

#include "fn/vec.hpp"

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

// SAM-183: фасад отдаёт только поколенческие ручки Live<T>; тиковый вид —
// через live.Now(g). Старые CHero/Option<CHero> возвраты удалены (Q-02).
inline Live<CHero> Me() noexcept {
    return Live<CHero>(::dota::Heroes::GetLocal());
}

// What: local hero narrowed to a generated hero type (heroes::Lion, ...);
// empty Live when there is no local hero or you are on another hero.
// Low-level: Heroes::GetLocal plus the runtime-name-hash check of As<HeroT>().
// Cost: one verb per call; no allocation, no locks.
// Thread: game thread, any tick phase that may read entities.
template <typename HeroT> inline Live<HeroT> Me() noexcept {
    if (auto o = ::dota::World::Me<HeroT>())
        return Live<HeroT>(*o);
    return Live<HeroT>{};
}

// What: game entry point (plan_v3 D-16): g.Me<heroes::Lion>() narrows the
// local hero to its generated type; g.Me() returns it untyped (Live<CHero>,
// empty when there is no local hero or you are on another hero).
// Low-level: same verbs as World::Me; no extra cost, no dynamic init.
// Cost: no allocation, no locks.
// Thread: game thread, any tick phase that may read entities.
struct GameCtx {
    // What: local hero narrowed to a generated hero type (heroes::Lion, ...);
    // empty Live when there is no local hero or you are on another hero.
    // Low-level: World::Me<HeroT> (Heroes::GetLocal plus the runtime-name-hash check of As<HeroT>()).
    // Cost: one verb per call; no allocation, no locks.
    // Thread: game thread, any tick phase that may read entities.
    template <typename HeroT> Live<HeroT> Me() const noexcept {
        if (auto o = World::Me<HeroT>())
            return Live<HeroT>(*o);
        return Live<HeroT>{};
    }
    // What: local hero as Live<CHero>; empty when there is no local hero.
    // Low-level: World::Me() (Heroes::GetLocal).
    // Cost: one verb per call; no allocation, no locks.
    // Thread: game thread, any tick phase that may read entities.
    Live<CHero> Me() const noexcept {
        return Live<CHero>(World::Me());
    }
};

inline constexpr GameCtx g{};

inline Live<CHero> TempestDouble() noexcept {
    return Live<CHero>(::dota::Heroes::GetTempestDouble());
}

inline CPlayer Player() noexcept {
    return ::dota::Players::Local();
}

inline Live<CCourier> Courier() noexcept {
    return Live<CCourier>(::dota::Couriers::Local());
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

// SAM-183: запросы отдают только Live<T> (Q-02). Вид — через live.Now(g).
inline fn::Vec<Live<CHero>, 32> Enemies() noexcept {
    fn::Vec<Live<CHero>, 32> out;
    for (CHero e : ::dota::Entities::Heroes()
                        .Enemies()
                        .Alive()
                        .ExcludeIllusions()
                        .NotDormant())
        out.Push(Live<CHero>(e));
    return out;
}

inline fn::Vec<Live<CHero>, 32> EnemiesAll() noexcept {
    fn::Vec<Live<CHero>, 32> out;
    for (CHero e :
         ::dota::Entities::Heroes().Enemies().Alive().ExcludeIllusions())
        out.Push(Live<CHero>(e));
    return out;
}

inline fn::Vec<Live<CHero>, 32> EnemiesInRadius(Distance radius, Vector center) noexcept {
    fn::Vec<Live<CHero>, 32> out;
    for (CHero e : ::dota::Entities::Heroes()
                        .Enemies()
                        .Alive()
                        .ExcludeIllusions()
                        .NotDormant()
                        .InRadius(center, radius))
        out.Push(Live<CHero>(e));
    return out;
}

inline fn::Vec<Live<CHero>, 32> EnemiesInRadius(Distance radius) noexcept {
    const Vector c = ::dota::Heroes::GetLocal().Pos().ValueOr(Vector{});
    return EnemiesInRadius(radius, c);
}

inline fn::Vec<Live<CHero>, 32> Allies() noexcept {
    fn::Vec<Live<CHero>, 32> out;
    for (CHero e :
         ::dota::Entities::Heroes().Allies().Alive().ExcludeIllusions())
        out.Push(Live<CHero>(e));
    return out;
}

inline fn::Vec<Live<CHero>, 32> AlliesInRadius(Distance radius, Vector center) noexcept {
    fn::Vec<Live<CHero>, 32> out;
    for (CHero e : ::dota::Entities::Heroes()
                        .Allies()
                        .Alive()
                        .ExcludeIllusions()
                        .InRadius(center, radius))
        out.Push(Live<CHero>(e));
    return out;
}

inline fn::Vec<Live<CHero>, 32> AlliesInRadius(Distance radius) noexcept {
    const Vector c = ::dota::Heroes::GetLocal().Pos().ValueOr(Vector{});
    return AlliesInRadius(radius, c);
}

inline fn::Vec<Live<CNPC>, 64> CreepsInRadius(Distance radius, Vector center) noexcept {
    fn::Vec<Live<CNPC>, 64> out;
    for (CNPC e : ::dota::Entities::Creeps().Alive().InRadius(center, radius))
        out.Push(Live<CNPC>(e));
    return out;
}

inline fn::Vec<Live<CNPC>, 64> CreepsInRadius(Distance radius) noexcept {
    const Vector c = ::dota::Heroes::GetLocal().Pos().ValueOr(Vector{});
    return CreepsInRadius(radius, c);
}

inline fn::Vec<Live<CNPC>, 64> EnemyCreepsInRadius(Distance radius) noexcept {
    fn::Vec<Live<CNPC>, 64> out;
    for (CNPC e : ::dota::Entities::Creeps()
                        .Alive()
                        .Enemies()
                        .InRadiusOf(::dota::Heroes::GetLocal(), radius))
        out.Push(Live<CNPC>(e));
    return out;
}

inline fn::Vec<Live<CNPC>, 64> AllyCreepsInRadius(Distance radius) noexcept {
    fn::Vec<Live<CNPC>, 64> out;
    for (CNPC e : ::dota::Entities::Creeps()
                        .Alive()
                        .Allies()
                        .InRadiusOf(::dota::Heroes::GetLocal(), radius))
        out.Push(Live<CNPC>(e));
    return out;
}

// SAM-183: тиковые снаряды, летящие в цель, как поколенческие ручки.
// Произведены из видимых записей стора — вид не пуст уже при рождении.
// What: incoming tracking projectiles on a unit as Live handles.
// Low-level: Projectiles::IncomingToStream (up to 64 of the 128-entry scan
// window that IsLive also reads, so every produced handle starts in-window).
// Cost: one verb batch + one Vec; no allocation, no locks.
// Thread: game thread, any tick phase that may read projectiles.
inline fn::Vec<Live<CProjectile>, 64> IncomingProjectiles(CEntity target) noexcept {
    fn::Vec<Live<CProjectile>, 64> out;
    for (const TrackingProjectile &p : ::dota::Projectiles::IncomingToStream(target))
        out.Push(Live<CProjectile>(CProjectile{p}));
    return out;
}

inline Live<CHero> SelectTarget(
    Distance range,
    combat::TargetPriority prio = combat::TargetPriority::LowestEffectiveHp) noexcept {
    if (auto o = ::dota::combat::SelectTarget(::dota::Heroes::GetLocal(),
                                              range, prio))
        return Live<CHero>(*o);
    return Live<CHero>{};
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
    CHero me = ::dota::Heroes::GetLocal();
    if (!me || !me.IsAlive()) return false;
    me.MoveTo(pos, prio, queue);
    return true;
}

inline bool AttackMove(Vector pos, bool queue = false) noexcept {
    CHero me = ::dota::Heroes::GetLocal();
    if (!me || !me.IsAlive()) return false;
    me.AttackMoveTo(WorldPos{pos.x, pos.y, pos.z}, queue);
    return true;
}

inline bool Attack(
    const CNPC& target,
    Enum::OrderPriority prio = Enum::OrderPriority::Patrol,
    bool queue = false) noexcept {
    CHero me = ::dota::Heroes::GetLocal();
    if (!me || !me.IsAlive() || !target || !target.IsAlive()) return false;
    me.Attack(target, prio, queue);
    return true;
}

inline bool Hold(Enum::OrderPriority prio = Enum::OrderPriority::Hold, bool queue = false) noexcept {
    CHero me = ::dota::Heroes::GetLocal();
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
