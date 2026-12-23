#include <dota/omni.hpp>

using namespace dota;
using namespace dota::literals;

namespace {

enum class FarmMode : int32_t {
    Balanced  = 0,
    Greedy    = 1,
    Defensive = 2,
};

struct FarmerSessionStats {
    uint32_t ticks            = 0;
    uint32_t orders_issued    = 0;
    uint32_t lasthit_attempts = 0;
};

enum class FarmPhase : uint8_t {
    Idle = 0,
    LaneLastHit,
    LaneWaveClear,
    RunePickup,
    JungleRotate,
    JungleClear,
    StackPull,
    TowerDeaggro,
    Retreat,
};

constexpr const char* PhaseLabel(FarmPhase ph) noexcept {
    switch (ph) {
        case FarmPhase::Idle:          return "IDLE";
        case FarmPhase::LaneLastHit:   return "LAST-HIT";
        case FarmPhase::LaneWaveClear: return "WAVE CLEAR";
        case FarmPhase::RunePickup:    return "RUNE PICKUP";
        case FarmPhase::JungleRotate:  return "ROTATE CAMP";
        case FarmPhase::JungleClear:   return "JUNGLE CLEAR";
        case FarmPhase::StackPull:     return "STACK PULL";
        case FarmPhase::TowerDeaggro:  return "TOWER DEAGGRO";
        case FarmPhase::Retreat:       return "RETREAT";
    }
    return "UNKNOWN";
}

constexpr Color PhaseColor(FarmPhase ph) noexcept {
    switch (ph) {
        case FarmPhase::Retreat:       return Color::Red();
        case FarmPhase::TowerDeaggro:  return Color::Orange();
        case FarmPhase::RunePickup:    [[fallthrough]];
        case FarmPhase::StackPull:     return Color::Gold();
        case FarmPhase::LaneLastHit:   [[fallthrough]];
        case FarmPhase::LaneWaveClear: return Color::Green();
        case FarmPhase::JungleRotate:  [[fallthrough]];
        case FarmPhase::JungleClear:   return Color::Cyan();
        case FarmPhase::Idle:          return Color::White();
    }
    return Color::White();
}

struct FarmTuning {
    static constexpr float    kRetreatHpRatio       = 0.30f;
    static constexpr float    kMinSpellManaRatio    = 0.35f;
    static constexpr float    kTpAvoidTraversalCost = 25.0f;
    static constexpr float    kDangerPenalty        = 5000.0f;
    static constexpr float    kFowCampPenalty       = 650.0f;
    static constexpr float    kFowRecentWindowSec   = 15.0f;
    static constexpr float    kFowHardAvoidWindowSec = 6.0f;
    static constexpr float    kFowMaxReachCapUnits  = 1600.0f;
    static constexpr float    kGreedyDangerScale    = 0.80f;
    static constexpr float    kDefensiveDangerScale = 1.25f;
    static constexpr float    kAncientBonus         = 350.0f;
    static constexpr float    kStackedBonus         = 220.0f;
    static constexpr float    kLargeBonus           = 140.0f;
    static constexpr float    kMinNukeHpThreshold   = 45.0f;
    static constexpr int32_t  kMinAncientHeroLevel  = 6;
    static constexpr int32_t  kMinAoENukeCreeps     = 2;

    static constexpr Distance kDefaultScanRadius    = 1400_u;
    static constexpr Distance kMinScanRadius        = 600_u;
    static constexpr Distance kMaxScanRadius        = 2400_u;
    static constexpr Distance kDefaultDangerRadius  = 1500_u;
    static constexpr Distance kMinDangerRadius      = 900_u;
    static constexpr Distance kMaxDangerRadius      = 2400_u;
    static constexpr Distance kTpDangerRadius       = 1750_u;
    static constexpr Distance kTowerSafetyBuffer    = 175_u;
    static constexpr Distance kAttackExtraBuffer    = 160_u;
    static constexpr Distance kCampArrivalRadius    = 350_u;
    static constexpr Distance kCampStackSearch      = 1100_u;
    static constexpr Distance kMaxRuneSearchRadius  = 1200_u;
    static constexpr Distance kDefaultNukeRange     = 850_u;
    static constexpr Distance kDefaultNukeAoERadius = 325_u;
    static constexpr Distance kTpBlockerRadius      = 850_u;
    static constexpr Distance kCampDrawRadius       = 260_u;
    static constexpr Duration kDefaultOrderThrottle = 120_ms;
    static constexpr Duration kMinThrottle          = 50_ms;
    static constexpr Duration kMaxThrottle          = 400_ms;
    static constexpr Duration kQuickBuyThrottle     = 500_ms;
    static constexpr Duration kCampTaintDuration    = 18.0_s;
    static constexpr Duration kTpBlockerDuration    = 4.0_s;
    static constexpr Damage   kLastHitSafetyMargin  = 3.0_dmg;
    static constexpr Vec2     kHudLabelPos          = {24.0f, 160.0f};
    static constexpr Vec2     kHudIndicatorOffset   = {-14.0f, 8.0f};
    static constexpr float    kHudRingRadius        = 9.0f;
    static constexpr float    kHudArcRadius         = 12.0f;
    static constexpr float    kHudLineThickDp       = 2.0f;
    static constexpr float    kHudLabelSizeDp       = 16.0f;
    static constexpr float    kArcStartDeg          = -90.0f;
};

} // namespace

class SafeAutoFarmer {
    static constexpr size_t kMaxTpObstacles = 4;

    CMenuTab         tab_             = Menu::Create("General", "Farming", "Safe Auto-Farmer").Icon(ui::Icon::Cog);
    CMenuGroup       main_grp_        = tab_.Create("General").CreateGroup("Automation");
    CMenuGroup       safety_grp_      = tab_.Create("Safety").CreateGroup("Danger Avoidance");
    CMenuSwitch      enabled_         = main_grp_.Switch("Enable Auto-Farmer", true, ui::Icon::Check);
    CMenuCombo<FarmMode> farm_mode_   = main_grp_.Combo<FarmMode>(
                                            "Farm Mode",
                                            {"Balanced", "Greedy", "Defensive"},
                                            FarmMode::Balanced);
    CMenuSwitch      allow_deny_      = main_grp_.Switch("Auto Deny Creeps", true, ui::Icon::Check);
    CMenuSwitch      allow_spells_    = main_grp_.Switch("Use AoE Nukes", true, ui::Icon::Check);
    CMenuSwitch      allow_stack_     = main_grp_.Switch("Auto Stack Timing", true, ui::Icon::Check);
    CMenuSwitch      auto_quickbuy_   = main_grp_.Switch("Auto Quick-Buy", true, ui::Icon::Check);
    CMenuSwitch      draw_overlay_    = main_grp_.Switch("Draw Safe Route & Range", true, ui::Icon::Eye);
    CMenuSliderFloat scan_radius_     = main_grp_.SliderDistance(
                                            "Creep Scan Radius",
                                            FarmTuning::kMinScanRadius,
                                            FarmTuning::kMaxScanRadius,
                                            FarmTuning::kDefaultScanRadius)
                                            .Icon(ui::Icon::RadiusRing);
    CMenuSliderFloat danger_radius_   = safety_grp_.SliderDistance(
                                            "Enemy Hero Safe Radius",
                                            FarmTuning::kMinDangerRadius,
                                            FarmTuning::kMaxDangerRadius,
                                            FarmTuning::kDefaultDangerRadius);
    CMenuSliderFloat order_throttle_  = main_grp_.SliderDuration(
                                            "Action Throttle (s)",
                                            FarmTuning::kMinThrottle,
                                            FarmTuning::kMaxThrottle,
                                            FarmTuning::kDefaultOrderThrottle);
    UI::KeyBind      hotkey_{"SafeAutoFarmer/ToggleKey", Enum::KeyCode::F2, UI::KeyMode::Toggle};

    fn::Sleeper                                      action_limiter_{};
    fn::Sleeper                                      quickbuy_limiter_{};
    fn::FlatMap<uint32_t, float>                     tainted_camps_{};
    std::array<nav::ScopedObstacle, kMaxTpObstacles> tp_obstacles_{};
    size_t                                           tp_obstacle_slot_ = 0;

    dota::HotState<FarmerSessionStats> session_stats_{"SafeAutoFarmer/SessionStats"};
    fx::RangeRingParticle              range_ring_{};
    Distance                           last_ring_radius_{0.0f};
    FarmPhase                          phase_               = FarmPhase::Idle;
    Vec3                               active_goal_{};
    bool                               has_active_goal_     = false;
    uint32_t                           active_camp_id_      = 0;
    size_t                             last_nearby_density_ = 0;

    static Distance EffectiveDangerRadius(Distance base_danger, FarmMode mode) noexcept {
        switch (mode) {
            case FarmMode::Greedy:    return base_danger * FarmTuning::kGreedyDangerScale;
            case FarmMode::Defensive: return base_danger * FarmTuning::kDefensiveDangerScale;
            case FarmMode::Balanced:  break;
        }
        return base_danger;
    }

    bool IsCampSafeWithFoW(
        WorldPos camp_pos,
        const CHero& me,
        Distance hero_danger,
        FarmMode mode,
        float& out_penalty) const noexcept {
        out_penalty = 0.0f;
        for (CHero enemy : Heroes::All()) {
            if (!enemy || !enemy.IsAlive() || !me.IsEnemy(enemy)) continue;
            if (dota::awareness::IsSuspectedIllusion(enemy)) continue;

            auto ls_opt = dota::awareness::LastSeen(enemy);
            if (!ls_opt || !ls_opt->is_in_fow) continue;

            const float fow_sec = ls_opt->TimeSinceSeen().seconds;
            if (fow_sec > FarmTuning::kFowRecentWindowSec) continue;

            const float reach_raw = ls_opt->MaxPossibleRadius().units;
            const float capped_reach = reach_raw < FarmTuning::kFowMaxReachCapUnits
                                           ? reach_raw
                                           : FarmTuning::kFowMaxReachCapUnits;
            const float threat_radius = hero_danger.units + capped_reach;
            const float dist_to_last = ls_opt->pos.Dist2D(camp_pos);
            if (dist_to_last > threat_radius) continue;

            if (mode == FarmMode::Defensive) {
                return false;
            }
            if (fow_sec <= FarmTuning::kFowHardAvoidWindowSec &&
                dist_to_last <= (hero_danger.units * 0.5f + capped_reach)) {
                return false;
            }
            const float mode_scale = (mode == FarmMode::Greedy) ? 0.4f : 1.0f;
            out_penalty += FarmTuning::kFowCampPenalty * mode_scale;
        }
        return true;
    }

    void PushTpDangerObstacle(Vector tp_end) noexcept {
        auto zone = gfx::WorldPolygon::FromCircle(tp_end, FarmTuning::kTpBlockerRadius);
        auto h = nav::AddDangerZone(zone, FarmTuning::kTpAvoidTraversalCost, FarmTuning::kTpBlockerDuration);
        tp_obstacles_[tp_obstacle_slot_].Reset(h);
        tp_obstacle_slot_ = (tp_obstacle_slot_ + 1) % kMaxTpObstacles;
    }

    bool IsCampTainted(uint32_t camp_id, float now) const noexcept {
        const float* ts = tainted_camps_.Find(camp_id);
        return ts && (now - *ts) < FarmTuning::kCampTaintDuration.seconds;
    }

    bool IssueMoveSafe(const CHero& me, Vector dest, Enum::OrderPriority prio) noexcept {
        has_active_goal_ = true;
        active_goal_     = dest;
        auto path        = nav::FindSafePath(me, dest);
        Vector step      = !path.empty() ? path.front() : dest;
        me.MoveTo(step, orders::OrderOpts{.prio = prio});
        return true;
    }

    bool TriggerMobilityEscape(const CHero& me, Vector fountain) const noexcept {
        if (auto phase_boots = me.Item<items::PhaseBoots>(); phase_boots && phase_boots->CanTrigger()) {
            phase_boots->Trigger(Enum::OrderPriority::EscapeMove);
        }
        if (auto blink = me.Item<items::BlinkDagger>(); blink && blink->CanCast()) {
            return blink->BlinkTowards(fountain);
        }
        return false;
    }

    void TryAutoQuickBuy() noexcept {
        if (!auto_quickbuy_.Get() || quickbuy_limiter_.Sleeping()) return;
        CPlayer local = Players::Local();
        if (!local.IsValid() || local.TotalGold() <= 0_gold) return;
        if (Shop::PurchaseQuickBuy()) {
            quickbuy_limiter_.Sleep(FarmTuning::kQuickBuyThrottle);
        }
    }

    bool TryDropTowerAggro(const CHero& me, Distance scan_r) noexcept {
        if (me.HealthPct() < FarmTuning::kRetreatHpRatio) return false;
        if (!Aggro::IsTargetedByTower(me)) return false;

        auto allied_creep = ::dota::Entities::Creeps()
                                .AlliesOf(me)
                                .Alive()
                                .InRadiusOf(me, scan_r)
                                .ClosestTo(me);
        if (!allied_creep) return false;

        phase_           = FarmPhase::TowerDeaggro;
        has_active_goal_ = true;
        active_goal_     = allied_creep->Pos().ValueOr(Vector{});
        if (action_limiter_.TryAcquire(Duration{order_throttle_.Get()})) {
            Aggro::DropTowerAggro(me, *allied_creep);
            ++session_stats_->orders_issued;
        }
        return true;
    }

    bool TryRetreat(const CHero& me, Distance hero_danger) noexcept {
        const bool low_hp = me.HealthPct() < FarmTuning::kRetreatHpRatio;
        const bool unsafe = !World::IsPositionSafeForFarming(
            me.Pos().ValueOr(Vector{}), me, hero_danger, FarmTuning::kTpDangerRadius, FarmTuning::kTowerSafetyBuffer);
        if (!low_hp && !unsafe) return false;

        phase_ = FarmPhase::Retreat;
        Vector fountain = World::AlliedFountainPos(me);
        if (!action_limiter_.TryAcquire(Duration{order_throttle_.Get()})) return true;

        if (!TriggerMobilityEscape(me, fountain)) {
            IssueMoveSafe(me, fountain, Enum::OrderPriority::EscapeMove);
        } else {
            has_active_goal_ = true;
            active_goal_     = fountain;
        }
        ++session_stats_->orders_issued;
        return true;
    }

    bool CanPredictedLastHit(const CHero& me, const CNPC& creep) const noexcept {
        const float eff_dmg = (me.EstimatedAttackDamageTo(creep, true) - FarmTuning::kLastHitSafetyMargin).value;
        if (eff_dmg <= 0.0f) return false;
        const float pred_hp = HealthPrediction::PredictHP(creep, me.AttackLandingTime(creep));
        return pred_hp > 0.0f && pred_hp <= eff_dmg;
    }

    bool TryLastHitOrDeny(const CHero& me, Distance scan_r) noexcept {
        if (!me.CanAttack()) return false;

        auto enemy_kill = ::dota::Entities::Creeps()
                              .EnemiesOf(me)
                              .CanBeAttacked()
                              .InRadiusOf(me, scan_r)
                              .Where([&](const CNPC& c) noexcept { return CanPredictedLastHit(me, c); })
                              .HighestBounty();
        if (enemy_kill) {
            phase_           = FarmPhase::LaneLastHit;
            has_active_goal_ = true;
            active_goal_     = enemy_kill->Pos().ValueOr(Vector{});
            if (action_limiter_.TryAcquire(Duration{order_throttle_.Get()})) {
                me.AttackTarget(*enemy_kill, orders::OrderOpts{.prio = Enum::OrderPriority::ComboCast});
                ++session_stats_->lasthit_attempts;
                ++session_stats_->orders_issued;
            }
            return true;
        }

        if (allow_deny_.Get()) {
            auto ally_deny = ::dota::Entities::Creeps()
                                 .AlliesOf(me)
                                 .Alive()
                                 .InRadiusOf(me, scan_r)
                                 .Where([&](const CNPC& c) noexcept {
                                     return c.IsDenyable() && CanPredictedLastHit(me, c);
                                 })
                                 .LowestHP();
            if (ally_deny) {
                phase_           = FarmPhase::LaneLastHit;
                has_active_goal_ = true;
                active_goal_     = ally_deny->Pos().ValueOr(Vector{});
                if (action_limiter_.TryAcquire(Duration{order_throttle_.Get()})) {
                    me.AttackTarget(*ally_deny, orders::OrderOpts{.prio = Enum::OrderPriority::StandardCast});
                    ++session_stats_->lasthit_attempts;
                    ++session_stats_->orders_issued;
                }
                return true;
            }
        }

        auto tower_prep = ::dota::Entities::Creeps()
                              .EnemiesOf(me)
                              .CanBeAttacked()
                              .InRadiusOf(me, me.AttackRange() + FarmTuning::kAttackExtraBuffer)
                              .Where([&](const CNPC& c) noexcept {
                                  return HealthPrediction::CanLastHitAfterTowerHit(me, c);
                              })
                              .LowestHP();
        if (tower_prep) {
            const bool has_other_creep = !::dota::Entities::Creeps()
                                              .EnemiesOf(me)
                                              .CanBeAttacked()
                                              .InRadiusOf(me, me.AttackRange() + FarmTuning::kAttackExtraBuffer)
                                              .Where([&](const CNPC& c) noexcept {
                                                  return !HealthPrediction::CanLastHitAfterTowerHit(me, c);
                                              })
                                              .Empty();
            if (!has_other_creep) {
                phase_           = FarmPhase::LaneLastHit;
                has_active_goal_ = true;
                active_goal_     = tower_prep->Pos().ValueOr(Vector{});
                return true;
            }
        }
        return false;
    }

    bool TryPickUpSafeRune(const CHero& me, Distance scan_r, Distance hero_danger) noexcept {
        const Distance rune_r = scan_r < FarmTuning::kMaxRuneSearchRadius
                                    ? scan_r
                                    : FarmTuning::kMaxRuneSearchRadius;
        auto safe_rune = ::dota::World::detail_q::FetchAbiObjects<CRune, RuneInfoAbi, 32>(
                                 ::dota::detail::g_Api ? ::dota::detail::g_Api->World_GetRunes : nullptr)
                             .InRadiusOf(me, rune_r)
                             .Where([&](const CRune& r) noexcept {
                                 if (!r.IsBounty() && !r.IsWater() && !r.IsWisdom()) return false;
                                 return World::IsPositionSafeForFarming(
                                     r.Pos(), me, hero_danger, FarmTuning::kTpDangerRadius,
                                     FarmTuning::kTowerSafetyBuffer);
                             })
                             .ClosestTo(me);
        if (!safe_rune) return false;

        phase_           = FarmPhase::RunePickup;
        has_active_goal_ = true;
        active_goal_     = safe_rune->Pos();
        if (action_limiter_.TryAcquire(Duration{order_throttle_.Get()})) {
            safe_rune->PickUp(me);
            ++session_stats_->orders_issued;
        }
        return true;
    }

    bool TryStackWindowPull(const CHero& me) noexcept {
        if (!allow_stack_.Get() || !GameRules::IsInStackPullWindow()) return false;
        const Vector my_pos = me.Pos().ValueOr(Vector{});
        for (const auto& camp : monitors::GetNeutralCampsStream()) {
            if (camp.DistanceTo(my_pos) <= FarmTuning::kCampStackSearch) {
                phase_          = FarmPhase::StackPull;
                active_camp_id_ = camp.id;
                if (action_limiter_.TryAcquire(Duration{order_throttle_.Get()})) {
                    IssueMoveSafe(me, World::AlliedFountainPos(me), Enum::OrderPriority::Refill);
                    ++session_stats_->orders_issued;
                }
                return true;
            }
        }
        return false;
    }

    bool TryCastWaveClearNuke(const CHero& me, Distance scan_r) noexcept {
        if (!allow_spells_.Get() || !me.CanCastSpells() || me.ManaPct() < FarmTuning::kMinSpellManaRatio) {
            return false;
        }
        auto creeps = ::dota::Entities::Creeps()
                          .EnemiesOf(me)
                          .CanBeAttacked()
                          .InRadiusOf(me, scan_r);
        if (static_cast<int32_t>(creeps.Size()) < FarmTuning::kMinAoENukeCreeps) return false;

        const auto farmer_nukes = me.QueryCapabilitiesVec<traits::INuke>(true);
        for (const auto& nuke : farmer_nukes) {
            if (nuke.raw_damage_override < FarmTuning::kMinNukeHpThreshold && !nuke.ability.IsReady()) {
                continue;
            }
            float raw_r = nuke.ability.CastRange();
            Distance cast_r{raw_r > 0.0f ? raw_r : FarmTuning::kDefaultNukeRange.units};
            CNPC nuke_targets[64]{};
            auto sol = Spatial::BestCircleAoEInto(me.Pos().ValueOr(Vector{}), cast_r, FarmTuning::kDefaultNukeAoERadius, creeps,
                                                  std::span<CNPC>(nuke_targets, 64));
            if (sol.hit_count >= FarmTuning::kMinAoENukeCreeps) {
                phase_ = ::dota::Entities::NeutralCreeps().InRadiusOf(me, scan_r).Empty()
                             ? FarmPhase::LaneWaveClear
                             : FarmPhase::JungleClear;
                has_active_goal_ = true;
                active_goal_     = sol.cast_pos;
                if (action_limiter_.TryAcquire(Duration{order_throttle_.Get()})) {
                    nuke.ability.CastPosition(sol.cast_pos, Enum::OrderPriority::ComboCast);
                    ++session_stats_->orders_issued;
                }
                return true;
            }
        }
        return false;
    }

    bool TryAttackActiveCreep(const CHero& me, Distance scan_r) noexcept {
        if (!me.CanAttack()) return false;
        auto target = ::dota::Entities::Creeps()
                          .EnemiesOf(me)
                          .CanBeAttacked()
                          .InRadiusOf(me, me.AttackRange() + FarmTuning::kAttackExtraBuffer)
                          .Where([&](const CNPC& c) noexcept {
                              return !HealthPrediction::CanLastHitAfterTowerHit(me, c);
                          })
                          .LowestHP();
        if (!target) {
            target = ::dota::Entities::Creeps()
                         .EnemiesOf(me)
                         .CanBeAttacked()
                         .InRadiusOf(me, scan_r)
                         .Where([&](const CNPC& c) noexcept {
                             return !HealthPrediction::CanLastHitAfterTowerHit(me, c);
                         })
                         .ClosestTo(me);
        }
        if (!target) return false;

        phase_ = target->IsNeutralCreep() ? FarmPhase::JungleClear : FarmPhase::LaneWaveClear;
        has_active_goal_ = true;
        active_goal_     = target->Pos().ValueOr(Vector{});
        if (action_limiter_.TryAcquire(Duration{order_throttle_.Get()})) {
            me.AttackTarget(*target, orders::OrderOpts{.prio = Enum::OrderPriority::StandardCast});
            ++session_stats_->orders_issued;
        }
        return true;
    }

    bool TryRotateToSafeCamp(const CHero& me, Distance hero_danger, FarmMode mode) noexcept {
        const float now = GameRules::GetGameTime();
        const int32_t lvl = me.GetCurrentLevel();
        const Vector my_pos = me.Pos().ValueOr(Vector{});

        const monitors::CCamp* best_camp = nullptr;
        float best_score = -1e9f;

        for (const auto& camp : monitors::GetNeutralCampsStream()) {
            if (camp.IsAncient() && lvl < FarmTuning::kMinAncientHeroLevel) continue;
            if (IsCampTainted(camp.id, now)) continue;
            if (!World::IsPositionSafeForFarming(
                    camp.pos, me, hero_danger, FarmTuning::kTpDangerRadius, FarmTuning::kTowerSafetyBuffer)) {
                continue;
            }

            float fow_penalty = 0.0f;
            if (!IsCampSafeWithFoW(camp.pos, me, hero_danger, mode, fow_penalty)) {
                continue;
            }

            float score = 1000.0f - camp.DistanceTo(my_pos).units * 0.25f - fow_penalty;
            if (camp.IsAncient()) score += FarmTuning::kAncientBonus;
            else if (camp.IsLarge()) score += FarmTuning::kLargeBonus;
            if (camp.is_stacked) score += FarmTuning::kStackedBonus;
            if (World::IsUnderEnemyTower(camp.pos, me, FarmTuning::kTowerSafetyBuffer)) {
                score -= FarmTuning::kDangerPenalty;
            }

            if (score > best_score) {
                best_score = score;
                best_camp  = &camp;
            }
        }

        if (!best_camp) return false;

        phase_          = FarmPhase::JungleRotate;
        active_camp_id_ = best_camp->id;
        if (best_camp->DistanceTo(my_pos) > FarmTuning::kCampArrivalRadius) {
            if (action_limiter_.TryAcquire(Duration{order_throttle_.Get()})) {
                IssueMoveSafe(me, best_camp->pos, Enum::OrderPriority::Move);
                ++session_stats_->orders_issued;
            }
        } else {
            has_active_goal_ = true;
            active_goal_     = best_camp->pos;
        }
        return true;
    }

    void SyncVisualRing(const CHero& me, Distance scan_r) noexcept {
        if (!draw_overlay_.Get() || !me.IsAlive()) {
            range_ring_.Destroy();
            return;
        }
        Color col = PhaseColor(phase_);
        if (!range_ring_) {
            range_ring_.Create(me, scan_r, col);
            last_ring_radius_ = scan_r;
        } else {
            if (last_ring_radius_ != scan_r) {
                range_ring_.SetRadius(scan_r);
                last_ring_radius_ = scan_r;
            }
            range_ring_.SetColor(col);
        }
    }

public:
    bool OnLoad() {
        phase_ = FarmPhase::Idle;
        return true;
    }

    void OnUnload() {
        range_ring_.Destroy();
        for (auto& obs : tp_obstacles_) obs.Reset();
        tainted_camps_.Clear();
    }

    void OnTeleportChanged(const monitors::TeleportInfo& tp, bool started) {
        if (!started || !enabled_.Get()) return;
        CHero me = ::dota::Heroes::GetLocal();
        if (!me || !tp.hero || !me.IsEnemy(tp.hero)) return;

        PushTpDangerObstacle(tp.end_pos);
        if (me.IsInRange(tp.end_pos, FarmTuning::kTpDangerRadius)) {
            phase_ = FarmPhase::Retreat;
            IssueMoveSafe(me, World::AlliedFountainPos(me), Enum::OrderPriority::PanicInterrupt);
        }
    }

    void OnFoWCampActivity(monitors::CCamp camp, CHero enemy, Vector /*pos*/) {
        CHero me = ::dota::Heroes::GetLocal();
        if (me && enemy && me.IsEnemy(enemy)) {
            tainted_camps_.InsertOrAssign(camp.id, GameRules::GetGameTime());
        }
    }

    void OnFocusFire(const monitors::FocusFireAlert& alert) {
        CHero me = ::dota::Heroes::GetLocal();
        if (me && alert.victim.Id() == me.Id()) {
            phase_ = FarmPhase::Retreat;
            IssueMoveSafe(me, World::AlliedFountainPos(me), Enum::OrderPriority::PanicInterrupt);
        }
    }

    void OnUpdate() {
        CHero me = ::dota::Heroes::GetLocal();
        if (!enabled_.Get() || !hotkey_.IsActive() || !me || !me.IsAlive()) {
            phase_           = FarmPhase::Idle;
            has_active_goal_ = false;
            range_ring_.Destroy();
            return;
        }

        ++session_stats_->ticks;
        TryAutoQuickBuy();

        const Distance scan_r{scan_radius_.Get()};
        const FarmMode mode = farm_mode_.Get();
        const Distance hero_danger = EffectiveDangerRadius(Distance{danger_radius_.Get()}, mode);

        dota::ScratchScope tick_scratch;
        const SoAEntityView soa = ::dota::q::detail::LiveView();
        last_nearby_density_ = dota::simd::CountInRadius2D(
            soa, me.Pos().ValueOr(Vector{}), scan_r,
            SoAEntityView::kFlagAlive, SoAEntityView::kFlagDormant);
        auto nearby_buf = tick_scratch.AllocSpan<Handle>(16);
        if (!nearby_buf.empty()) {
            (void)dota::simd::CollectInRadius2D(
                soa, me.Pos().ValueOr(Vector{}), scan_r, nearby_buf.data(), nearby_buf.size(),
                SoAEntityView::kFlagAlive, SoAEntityView::kFlagDormant);
        }

        if (TryDropTowerAggro(me, scan_r) || TryRetreat(me, hero_danger)) {
            SyncVisualRing(me, scan_r);
            return;
        }
        if (TryLastHitOrDeny(me, scan_r) ||
            TryPickUpSafeRune(me, scan_r, hero_danger) ||
            TryStackWindowPull(me) ||
            TryCastWaveClearNuke(me, scan_r) ||
            TryAttackActiveCreep(me, scan_r) ||
            TryRotateToSafeCamp(me, hero_danger, mode)) {
            SyncVisualRing(me, scan_r);
            return;
        }

        phase_           = FarmPhase::Idle;
        has_active_goal_ = false;
        SyncVisualRing(me, scan_r);
    }

    void OnDraw() {
        if (!draw_overlay_.Get()) return;
        CHero me = ::dota::Heroes::GetLocal();
        if (!me || !me.IsAlive()) return;

        Color col = PhaseColor(phase_);
        if (has_active_goal_) {
            Draw::Line3D(me.Pos().ValueOr(Vector{}), active_goal_, col,
                       ui::Dp(FarmTuning::kHudLineThickDp));
            Draw::Circle3D(active_goal_, FarmTuning::kCampDrawRadius, col,
                           ui::Dp(FarmTuning::kHudLineThickDp));
        }

        const Vec2 ind_center = FarmTuning::kHudLabelPos + FarmTuning::kHudIndicatorOffset;
        const float danger_sweep = (phase_ == FarmPhase::Retreat)
                                       ? 360.0f
                                       : (phase_ == FarmPhase::TowerDeaggro ? 270.0f : 120.0f);
        Render::ProgressRing(ind_center, FarmTuning::kHudRingRadius, me.HealthPct(), col);
        Render::Arc2D(ind_center, FarmTuning::kHudArcRadius, FarmTuning::kArcStartDeg,
                        danger_sweep, col, ui::Dp(FarmTuning::kHudLineThickDp));

        fn::StrBuf<128> hud;
        hud << "SafeFarm [" << PhaseLabel(phase_) << "]"
            << " | AtkMin: " << static_cast<int32_t>(me.AttackDamageMin().value)
            << " | Camp#" << active_camp_id_
            << " | Dens:" << last_nearby_density_
            << " | Ord:" << session_stats_->orders_issued;
        Draw::Text(FarmTuning::kHudLabelPos, hud.View(), col,
                   ui::Dp(FarmTuning::kHudLabelSizeDp));
    }
};

DOTA_SCRIPT(SafeAutoFarmer)
