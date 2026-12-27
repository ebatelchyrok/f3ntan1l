#pragma once

#include "dota/async.hpp"
#include "dota/entities.hpp"
#include "fn/option.hpp"

#include <cmath>
#include <cstdint>

namespace dota::combat {

enum class TargetPriority : uint8_t {
    LowestEffectiveHp = 0,
    LowestTimeToKill,
    HighestThreat,
    ClosestToHero,
    ClosestToCursor,
};

namespace detail_combat {

inline float NowTime() noexcept {
    return (detail::g_Api && detail::g_Api->GameRules_GetGameTime)
               ? detail::g_Api->GameRules_GetGameTime()
               : 0.0f;
}

inline float HalfPing() noexcept {
    const float ping = (detail::g_Api && detail::g_Api->GameRules_GetPing)
                           ? detail::g_Api->GameRules_GetPing()
                           : 0.0f;
    return ping > 0.0f ? ping * 0.5f : 0.0f;
}

inline float ScoreCandidate(
    CHero self,
    CHero enemy,
    TargetPriority prio,
    Vec3 cursor_pos) noexcept {
    switch (prio) {
        case TargetPriority::LowestEffectiveHp:
            return enemy.EffectiveHP(Enum::DamageType::Physical);

        case TargetPriority::LowestTimeToKill: {
            const float aspd = self.AttackSpeed();
            const float safe_aspd = aspd > 0.2f ? aspd : 0.2f;
            const float interval = self.BaseAttackTime().seconds / safe_aspd;
            float per_hit = self.EstimatedAttackDamageTo(enemy, false).value;
            if (per_hit < 1.0f) per_hit = 1.0f;
            const float hp_pool =
                static_cast<float>(enemy.Hp().ValueOr(0)) +
                enemy.GetBarrier(Enum::DamageType::Physical);
            const float dist_beyond_range =
                self.Pos().ValueOr(Vector{}).Dist2D(
                    enemy.Pos().ValueOr(Vector{})) -
                self.AttackRange().units;
            const float ms = self.MoveSpeed();
            const float approach =
                dist_beyond_range > 0.0f
                    ? (dist_beyond_range / (ms > 100.0f ? ms : 300.0f))
                    : 0.0f;
            return (hp_pool / per_hit) * interval + approach;
        }

        case TargetPriority::HighestThreat: {
            const float threat = enemy.AttackDamageAvg().value +
                                 static_cast<float>(enemy.GetCurrentLevel()) * 15.0f;
            return -threat;
        }

        case TargetPriority::ClosestToHero:
            return self.Pos().ValueOr(Vector{}).DistanceSqr2D(
                enemy.Pos().ValueOr(Vector{}));

        case TargetPriority::ClosestToCursor:
            return cursor_pos.DistanceSqr2D(
                enemy.Pos().ValueOr(Vector{}));
    }
    return enemy.EffectiveHP(Enum::DamageType::Physical);
}

} // namespace detail_combat

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline fn::Option<CHero> SelectTarget(
    CHero self,
    Distance range,
    TargetPriority prio = TargetPriority::LowestEffectiveHp) noexcept {
    if (!self || range.units < 0.0f) return {};

    const auto enemies = self.GetHeroesInRadius(range, Enum::TeamType::Enemy, true, true);
    if (enemies.empty()) return {};

    Vec3 cursor_pos = self.Pos().ValueOr(Vector{});
    if (prio == TargetPriority::ClosestToCursor && detail::g_Api && detail::g_Api->Input_GetCursorWorldPos) {
        cursor_pos = detail::g_Api->Input_GetCursorWorldPos();
    }

    CHero best{};
    float best_score = 0.0f;
    for (const CHero& e : enemies) {
        if (!e || !e.IsAlive() || e.IsDormant() || e.IsInvulnerable() || e.IsUnkillable()) {
            continue;
        }
        const float score = detail_combat::ScoreCandidate(self, e, prio, cursor_pos);
        if (!(score == score)) continue; // skip NaN
        if (!best || score < best_score) {
            best = e;
            best_score = score;
        }
    }

    return best ? fn::Option<CHero>(best) : fn::Option<CHero>{};
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline bool TryPopLinkens(
    CHero self,
    const CNPC& target,
    Enum::OrderPriority prio = Enum::OrderPriority::ComboCast) noexcept {
    if (!self || !target || !target.HasLinkensProtected()) return false;
    auto popper = self.BestLinkensPopper(target);
    if (!popper) return false;
    popper->CastTarget(target, prio);
    return true;
}

class Orbwalker {
    static constexpr float kMoveOrderThrottleSec = 0.05f;
    static constexpr float kUnsetTimeSec         = -10.0f;

    float last_attack_order_time_ = kUnsetTimeSec;
    float last_move_order_time_   = kUnsetTimeSec;
    float attack_windup_until_    = kUnsetTimeSec;

public:
    enum class Action : uint8_t {
        None     = 0,
        Attack   = 1,
        KiteMove = 2,
        Approach = 3,
    };

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    Action Step(CHero hero, CNPC target, WorldPos kite_pos) noexcept {
        if (!hero || !hero.CanAct() || !target || !target.IsAlive() || target.IsInvulnerable()) {
            return Action::None;
        }

        const float now = detail_combat::NowTime();
        if (now < attack_windup_until_) {
            return Action::None;
        }

        const float aspd = hero.AttackSpeed();
        const float safe_aspd = aspd > 0.2f ? aspd : 0.2f;
        const float swing_time = hero.AttackPoint().seconds / safe_aspd;
        const float interval = hero.BaseAttackTime().seconds / safe_aspd;
        const float latency = detail_combat::HalfPing();

        if (hero.CanAttack() && !target.IsAttackImmune() &&
            now >= last_attack_order_time_ + interval - latency &&
            hero.IsInAttackRange(target)) {
            const float turn =
                hero.TurnTime(target.Pos().ValueOr(Vector{})).seconds;
            hero.AttackTarget(target, Enum::OrderPriority::OrbwalkMove);
            last_attack_order_time_ = now;
            attack_windup_until_ = now + swing_time + turn + latency;
            return Action::Attack;
        }

        if (!hero.IsInAttackRange(target) && now >= last_move_order_time_ + kMoveOrderThrottleSec) {
            hero.MoveTo(target.Pos().ValueOr(Vector{}),
                          Enum::OrderPriority::OrbwalkMove);
            last_move_order_time_ = now;
            return Action::Approach;
        }

        if (now >= last_move_order_time_ + kMoveOrderThrottleSec) {
            hero.MoveTo(kite_pos, Enum::OrderPriority::OrbwalkMove);
            last_move_order_time_ = now;
            return Action::KiteMove;
        }

        return Action::None;
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    bool CanMoveNow() const noexcept {
        return detail_combat::NowTime() >= attack_windup_until_;
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    bool CanAttackNow(const CHero& hero) const noexcept {
        if (!hero || !hero.CanAttack()) return false;
        const float now = detail_combat::NowTime();
        if (now < attack_windup_until_) return false;
        const float aspd = hero.AttackSpeed();
        const float safe_aspd = aspd > 0.2f ? aspd : 0.2f;
        const float interval = hero.BaseAttackTime().seconds / safe_aspd;
        const float latency = detail_combat::HalfPing();
        return now >= last_attack_order_time_ + interval - latency;
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    void Reset() noexcept {
        last_attack_order_time_ = kUnsetTimeSec;
        last_move_order_time_   = kUnsetTimeSec;
        attack_windup_until_    = kUnsetTimeSec;
    }
};

} // namespace dota::combat
