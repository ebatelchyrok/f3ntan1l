#include <dota/omni.hpp>
#include <sdk/tinker_services.hpp>

#include <fn/algo.hpp>
#include <fn/math.hpp>
#include <fn/strbuf.hpp>

#include <array>

using namespace dota;
using namespace dota::literals;
using namespace dota::TinkerTuning;

namespace {

struct TinkerBrainPolicy {
    static constexpr Distance kFountainOuterRadius = 1200_u;
    static constexpr Distance kFountainInnerRadius = 900_u;
    static constexpr Distance kLandVerifyRadius    = 600_u;
    static constexpr Distance kDestArriveRadius    = 150_u;
    static constexpr Distance kBlinkRangeBuffer    = 50_u;
    static constexpr Distance kMarchRangeBuffer    = 20_u;
    static constexpr Distance kThreatRetreatDist   = 300_u;
    static constexpr Distance kStackFleeDist       = 1150_u;
    static constexpr Distance kWaveRaidBlinkMin    = 800_u;
    static constexpr Distance kWaveJitterEps       = 30_u;
    static constexpr Distance kStepOutMargin       = 30_u;

    static constexpr Mana     kBottleManaPerCharge = 60_mp;
    static constexpr Mana     kArcaneManaFallback  = 150_mp;
    static constexpr Mana     kSoulRingMana        = 170_mp;
    static constexpr Mana     kBottleLowMana       = 200_mp;
    static constexpr Mana     kRearmCostFallback   = 225_mp;
    static constexpr Mana     kKeenCostFallback    = 75_mp;
    static constexpr Mana     kMarchCostFallback   = 120_mp;
    static constexpr Mana     kDefaultEscapeReserve= 150_mp;
    static constexpr Mana     kMaxEscapeReserve    = 400_mp;

    static constexpr float    kSoulRingMinHpFrac   = 0.55f;
    static constexpr float    kFountainRefillEps   = 5.0f;
    static constexpr float    kTravelSafeRisk      = 0.35f;
    static constexpr float    kMarchRobotsPerCast  = 24.0f;
    static constexpr std::array<float, 4> kMarchTableDmg = {13.0f, 22.0f, 31.0f, 40.0f};

    static constexpr Duration kDecideInterval      = 400_ms;
    static constexpr Duration kBlinkCooldownPad    = 500_ms;
    static constexpr Duration kRearmCancelLockout  = 6.0_s;
    static constexpr Duration kPendingVerifyWindow = 1500_ms;
    static constexpr Duration kEmptyCampGrace      = 1200_ms;
    static constexpr Duration kPanicHold           = 1.0_s;
    static constexpr Duration kStackPullDelay      = 700_ms;
    static constexpr Duration kChannelExtraWait    = 200_ms;
    static constexpr Duration kKeenExtraWait       = 300_ms;
    static constexpr Duration kNofundRecentWindow  = 1.0_s;
    static constexpr Duration kCdResetThreshold    = 500_ms;
    static constexpr Duration kCdLongThreshold     = 4.0_s;
    static constexpr Duration kCdJitterEps         = 50_ms;

    static constexpr float    kSpeedClamp          = 450.0f;
    static constexpr float    kEmaKeep             = 0.6f;
    static constexpr float    kEmaNew              = 0.4f;
    static constexpr float    kMinClosingSpeed     = 80.0f;
    static constexpr int32_t  kMinWaveLeadCreeps   = 3;
    static constexpr uint8_t  kClipPairBonusCasts  = 2;
    static constexpr uint8_t  kMaxFountainRearms   = 2;

    static constexpr float    kStandCircleRadius   = 110.0f;
    static constexpr float    kStandCircleThick    = 2.2f;
    static constexpr float    kPathLineThick       = 1.8f;
    static constexpr float    kOverlayFontSize     = 15.0f;
};

} // namespace

class TinkerBrainPlugin : public PluginBase {
    UI::KeyBind    ui_enable_      {"Heroes/Tinker/Brain/Farm/Auto farm", Enum::KeyCode::None, UI::KeyMode::Toggle};
    UI::Var<bool>  ui_jungle_      {"Heroes/Tinker/Brain/Farm/Farm jungle camps", true};
    UI::Var<bool>  ui_lane_        {"Heroes/Tinker/Brain/Farm/Farm lane (shove)", true};
    UI::Var<bool>  ui_side_lanes_  {"Heroes/Tinker/Brain/Farm/Side-lane waves", true};
    UI::Var<bool>  ui_stack_large_ {"Heroes/Tinker/Brain/Farm/Stack large camps", true};
    UI::Var<int>   ui_m_small_     {"Heroes/Tinker/Brain/Farm/Marches: small", 2, 1, 5};
    UI::Var<int>   ui_m_medium_    {"Heroes/Tinker/Brain/Farm/Marches: medium", 2, 1, 5};
    UI::Var<int>   ui_m_large_     {"Heroes/Tinker/Brain/Farm/Marches: large", 2, 1, 5};
    UI::Var<int>   ui_m_ancient_   {"Heroes/Tinker/Brain/Farm/Marches: ancient", 4, 1, 5};
    UI::Var<int>   ui_wave_max_w_  {"Heroes/Tinker/Brain/Farm/Marches: lane wave (max W)", 2, 1, 2};
    UI::Var<float> ui_escape_mana_ {
        "Heroes/Tinker/Brain/Farm/Escape mana reserve",
        TinkerBrainPolicy::kDefaultEscapeReserve.value,
        0.0f,
        TinkerBrainPolicy::kMaxEscapeReserve.value
    };
    UI::Var<bool>  ui_blink_esc_   {"Heroes/Tinker/Brain/Farm/Use Blink: escape", true};
    UI::Var<bool>  ui_blink_trv_   {"Heroes/Tinker/Brain/Farm/Use Blink: travel", true};
    UI::Var<bool>  ui_defense_     {"Heroes/Tinker/Brain/Defense/Defense (saves)", true};
    UI::Var<bool>  ui_debug_draw_  {"Heroes/Tinker/Brain/Diagnostics/Debug overlay", true};

    const ITinkerBrainService* srv_    = nullptr;
    const IOrderService*       orders_ = nullptr;

    FSMState   fsm_            = FSMState::Decide;
    FarmSpot   spot_{};
    bool       has_spot_       = false;

    abilities::TinkerMarch        march_{};
    abilities::TinkerRearm        rearm_{};
    abilities::TinkerKeenTeleport keen_{};
    abilities::TinkerLaser        laser_{};

    uint8_t  march_casts_      = 0;
    uint8_t  w_arm_            = 1;
    uint8_t  fountain_rearms_  = 0;
    bool     keened_spot_      = false;

    GameTime next_decide_      = 0.0f;
    GameTime channel_until_    = 0.0f;
    GameTime panic_until_      = 0.0f;
    GameTime low_hp_since_     = 0.0f;
    GameTime move_since_       = 0.0f;
    GameTime empty_since_      = 0.0f;
    GameTime shove_leave_by_   = 0.0f;
    GameTime last_blink_t_     = -99.0f;
    GameTime rearm_cancel_t_   = -99.0f;

    struct PendingCast {
        bool     active     = false;
        float    cd_before  = 0.0f;
        GameTime due        = 0.0f;
        Vec3     land_pos{};
        Vec3     origin_pos{};
    };
    PendingCast march_pending_{};
    PendingCast keen_pending_{};
    PendingCast rearm_pending_{};

    GameTime rearm_nofund_t_   = -99.0f;
    float    rearm_nofund_gap_ = 0.0f;
    GameTime keen_nofund_t_    = -99.0f;
    float    keen_nofund_gap_  = 0.0f;

    Vec3     wg_prev_hero_{};
    float    wg_prev_dref_     = 0.0f;
    GameTime wg_prev_t_        = 0.0f;
    float    wg_close_ema_     = 0.0f;
    uint8_t  wg_samples_       = 0;

public:
    bool OnLoad() {
        srv_    = static_cast<const ITinkerBrainService*>(g_Host->QueryService(ITinkerBrainService::ID));
        orders_ = static_cast<const IOrderService*>(g_Host->QueryService(IOrderService::ID));
        return srv_ != nullptr && orders_ != nullptr;
    }

    void OnUpdate(float /*dt*/) {
        if (!srv_ || !orders_) return;
        auto me_opt = World::LocalHero().As<heroes::Tinker>();
        if (!me_opt) return;
        heroes::Tinker me = *me_opt;

        float now_t = Clocks::Game().value;
        if (!ui_enable_.IsActive() || !me.IsAlive()) {
            fsm_ = FSMState::Return;
            has_spot_ = false;
            return;
        }

        RefreshAbilityHandles(me);
        CheckRearmCanceled(now_t);

        if (HandlePanic(me, now_t)) return;

        if (IsChanneling(me, now_t)) {
            move_since_ = now_t;
            return;
        }

        BottleTick(me, now_t);
        ManaItemsTick(me, now_t);

        if (me.Mana().ValueOr(0.0f) < ui_escape_mana_ && fsm_ != FSMState::Return) {
            GoReturn();
        }

        switch (fsm_) {
            case FSMState::Decide: FsmDecide(me, now_t); break;
            case FSMState::Move:   FsmMove(me, now_t);   break;
            case FSMState::Engage: FsmEngage(me, now_t); break;
            case FSMState::Return: FsmReturn(me, now_t); break;
        }

        if (ui_debug_draw_) DrawDebugOverlay(me);
    }

private:
    void RefreshAbilityHandles(heroes::Tinker me) noexcept {
        if (!march_) march_ = me.March();
        if (!rearm_) rearm_ = me.Rearm();
        if (!keen_)  keen_  = me.KeenConveyance();
        if (!laser_) laser_ = me.Laser();
    }

    template <typename AbT>
    bool CanCastSpell(heroes::Tinker me, const AbT& ab) const noexcept {
        return ab && ab.IsCastable(me.Mana().ValueOr(0.0f)) && !me.IsDisabled();
    }

    template <typename ItemT>
    bool CanUseItem(heroes::Tinker me, const ItemT& item) const noexcept {
        return item && item.IsCastable(me.Mana().ValueOr(0.0f)) && !me.IsStunned() && !me.IsHexed();
    }

    float EffectiveMana(heroes::Tinker me) const noexcept {
        float m = me.Mana().ValueOr(0.0f);
        if (auto bt = me.Item<items::Bottle>()) {
            float per_ch = bt->ManaPerCharge().value;
            if (per_ch <= 0.0f) per_ch = TinkerBrainPolicy::kBottleManaPerCharge.value;
            m += static_cast<float>(bt->Charges()) * per_ch;
        }
        if (auto arc = me.Item<items::ArcaneBoots>(); arc && CanUseItem(me, *arc)) {
            float gain = arc->ManaPerCast().value;
            m += (gain > 0.0f) ? gain : TinkerBrainPolicy::kArcaneManaFallback.value;
        }
        if (auto sr = me.Item<items::SoulRing>(); sr && CanUseItem(me, *sr)) {
            int32_t max_hp = (fn::Max)(1, me.MaxHealth().ValueOr(0));
            if (static_cast<float>(me.Health().ValueOr(0)) >= static_cast<float>(max_hp) * TinkerBrainPolicy::kSoulRingMinHpFrac) {
                m += TinkerBrainPolicy::kSoulRingMana.value;
            }
        }
        return m;
    }

    float EffectiveMarchDmg(heroes::Tinker me) const noexcept {
        int32_t lvl = march_.Level();
        if (lvl < 1) return 0.0f;
        float per_robot = march_.DamagePerRobot();
        if (per_robot <= 0.0f) {
            per_robot = TinkerBrainPolicy::kMarchTableDmg[fn::Clamp(lvl - 1, 0, 3)];
        }
        return per_robot * TinkerBrainPolicy::kMarchRobotsPerCast * (1.0f + me.SpellAmplification());
    }

    float RearmChannelTime() const noexcept {
        int32_t lvl = fn::Clamp(rearm_.Level(), 1, 3);
        return kRearmChannel[lvl - 1];
    }

    bool IsChanneling(heroes::Tinker me, float now_t) noexcept {
        if (me.IsChanneling()) return true;

        if (keen_pending_.active) {
            if (me.Pos().ValueOr(Vector{}).Dist2D(keen_pending_.land_pos) < TinkerBrainPolicy::kLandVerifyRadius.units) {
                keen_pending_.active = false;
            } else if (now_t < keen_pending_.due) {
                return true;
            }
        }
        if (rearm_pending_.active) {
            if (rearm_pending_.cd_before > TinkerBrainPolicy::kCdLongThreshold.seconds &&
                march_.Cooldown() < TinkerBrainPolicy::kCdResetThreshold) {
                rearm_pending_.active = false;
            } else if (now_t < rearm_pending_.due) {
                return true;
            }
        }
        return now_t < channel_until_;
    }

    void CheckRearmCanceled(float now_t) noexcept {
        if (!rearm_pending_.active || now_t < rearm_pending_.due) return;
        rearm_pending_.active = false;
        if (now_t > rearm_pending_.due + TinkerBrainPolicy::kPendingVerifyWindow.seconds) return;

        if (rearm_pending_.cd_before > TinkerBrainPolicy::kCdLongThreshold.seconds &&
            march_.Cooldown() > TinkerBrainPolicy::kCdResetThreshold) {
            rearm_cancel_t_ = now_t;
        }
    }

    void CheckKeenCanceled(heroes::Tinker me, float now_t) noexcept {
        if (!keen_pending_.active || now_t < keen_pending_.due) return;
        keen_pending_.active = false;
        if (now_t > keen_pending_.due + TinkerBrainPolicy::kPendingVerifyWindow.seconds) return;

        if (me.Pos().ValueOr(Vector{}).Dist2D(keen_pending_.origin_pos) < TinkerBrainPolicy::kLandVerifyRadius.units) {
            keened_spot_ = false;
        }
    }

    bool TryRearm(heroes::Tinker me, float now_t, bool safe_gated) {
        if (!CanCastSpell(me, rearm_)) return false;

        bool at_fountain = me.Pos().ValueOr(Vector{}).Dist2D(srv_->FriendlyFountainPos()) < TinkerBrainPolicy::kFountainOuterRadius.units;
        if (!at_fountain) {
            if (now_t - rearm_cancel_t_ < TinkerBrainPolicy::kRearmCancelLockout.seconds) return false;
            if (safe_gated && srv_->LaneUnsafe(me.Pos().ValueOr(Vector{}), false, 0.0f)) return false;
            if (srv_->ChannelThreatNear(me.Pos().ValueOr(Vector{}), nullptr)) return false;
        }

        float rcost = rearm_.ManaCost() > 0.0f ? rearm_.ManaCost().value : TinkerBrainPolicy::kRearmCostFallback.value;
        float need  = ui_escape_mana_ + rcost;
        if (me.Mana().ValueOr(0.0f) < need) {
            rearm_nofund_t_   = now_t;
            rearm_nofund_gap_ = need - me.Mana().ValueOr(0.0f);
            return false;
        }

        orders_->SubmitNoTarget(me, rearm_.Id(), Enum::OrderPriority::ComboCast);
        channel_until_ = now_t + RearmChannelTime() + kChannelPad;
        rearm_pending_ = {
            true,
            march_.Cooldown().seconds,
            channel_until_ + TinkerBrainPolicy::kChannelExtraWait.seconds,
            {},
            {}
        };
        return true;
    }

    bool TryEscapeBlink(heroes::Tinker me, float now_t) {
        if (!ui_blink_esc_) return false;
        if (now_t - last_blink_t_ < TinkerBrainPolicy::kBlinkCooldownPad.seconds) return false;
        auto blink = me.Item<items::BlinkDagger>();
        if (!blink || !CanUseItem(me, *blink)) return false;

        Vec3 hide{};
        if (srv_->FindTreeHideSpot(me.Pos().ValueOr(Vector{}), kBlinkClamp, &hide)) {
            orders_->SubmitPosition(me, blink->Id(), hide, Enum::OrderPriority::PanicInterrupt);
            last_blink_t_ = now_t;
            return true;
        }
        return false;
    }

    bool TryTravelBlink(heroes::Tinker me, Vec3 aim, float now_t) {
        if (!ui_blink_trv_ || now_t - last_blink_t_ < TinkerBrainPolicy::kBlinkCooldownPad.seconds) return false;
        auto blink = me.Item<items::BlinkDagger>();
        if (!blink || !CanUseItem(me, *blink)) return false;
        if (srv_->EnemyRiskAt(me.Pos().ValueOr(Vector{}), 0.0f) >= kShoveSafeRisk) return false;

        float d = me.Pos().ValueOr(Vector{}).Dist2D(aim);
        if (d < kBlinkTravelMin) return false;

        float maxr = kBlinkRange - TinkerBrainPolicy::kBlinkRangeBuffer.units;
        Vec3 land = aim;
        if (d > maxr) {
            float k = maxr / d;
            const Vector me_pos = me.Pos().ValueOr(Vector{});
            land = {me_pos.x + (aim.x - me_pos.x) * k, me_pos.y + (aim.y - me_pos.y) * k, me_pos.z};
        }
        land = srv_->SnapWalkable(land, me.Pos().ValueOr(Vector{}));
        if (srv_->EnemyRiskAt(land, 0.0f) >= TinkerBrainPolicy::kTravelSafeRisk) return false;

        orders_->SubmitPosition(me, blink->Id(), land, Enum::OrderPriority::StandardCast);
        last_blink_t_ = now_t;
        return true;
    }

    bool KeenToAnchor(heroes::Tinker me, Vec3 stand, bool include_creeps, float now_t) {
        if (!CanCastSpell(me, keen_)) return false;
        if (srv_->ChannelThreatNear(me.Pos().ValueOr(Vector{}), nullptr)) return false;

        float kc = keen_.ManaCost()  > 0.0f ? keen_.ManaCost().value  : TinkerBrainPolicy::kKeenCostFallback.value;
        float mc = march_.ManaCost() > 0.0f ? march_.ManaCost().value : TinkerBrainPolicy::kMarchCostFallback.value;
        float rc = rearm_.ManaCost() > 0.0f ? rearm_.ManaCost().value : TinkerBrainPolicy::kRearmCostFallback.value;
        float chain = CanCastSpell(me, march_) ? mc : (fn::Max)(ui_escape_mana_.Get() + rc, rc + mc);
        float short_mana = chain - (me.Mana().ValueOr(0.0f) - kc);

        if (short_mana > 0.0f) {
            keen_nofund_t_   = now_t;
            keen_nofund_gap_ = short_mana;
            return false;
        }

        Vec3 land{};
        float resid = 0.0f;
        if (!srv_->FindBestKeenLanding(stand, include_creeps, &land, &resid)) return false;
        if (me.Pos().ValueOr(Vector{}).Dist2D(stand) - resid < kKeenGainMin) return false;

        orders_->SubmitPosition(me, keen_.Id(), land, Enum::OrderPriority::ComboCast);
        channel_until_ = now_t + kKeenChannel + kChannelPad;
        keen_pending_  = {
            true,
            0.0f,
            channel_until_ + TinkerBrainPolicy::kKeenExtraWait.seconds,
            land,
            me.Pos().ValueOr(Vector{})
        };
        return true;
    }

    void LaneGo(heroes::Tinker me, Vec3 dest, bool raid, float now_t) {
        Vec3 sdest = srv_->SnapWalkable(dest, me.Pos().ValueOr(Vector{}));
        float d = me.Pos().ValueOr(Vector{}).Dist2D(sdest);
        if (d <= TinkerBrainPolicy::kDestArriveRadius.units) return;

        if (d > kKeenTravelMin && !keened_spot_) {
            if (CanCastSpell(me, keen_)) {
                if (KeenToAnchor(me, sdest, raid, now_t)) {
                    keened_spot_ = true;
                    return;
                }
            } else {
                if ((!raid || d >= TinkerBrainPolicy::kWaveRaidBlinkMin.units) && TryTravelBlink(me, sdest, now_t)) return;
                if (TryRearm(me, now_t, true)) return;
            }
        }
        if ((keened_spot_ || d <= kKeenTravelMin) && TryTravelBlink(me, sdest, now_t)) return;
        orders_->SubmitMoveTo(me, sdest, Enum::OrderPriority::Move);
    }

    Vec3 MarchCrossTarget(Vec3 me_pos, Vec3 aim) const noexcept {
        float maxr = kMarchCastRange - TinkerBrainPolicy::kMarchRangeBuffer.units;
        AngleDeg theta{(w_arm_ == 2) ? kWXArmB : kWXArmA};
        float dx = aim.x - me_pos.x, dy = aim.y - me_pos.y;
        float dl = fn::Sqrt(dx * dx + dy * dy);
        if (dl <= 1.0f) return aim;

        float rad = theta.AsRadians().value();
        float ct = fn::Cos(rad), st = fn::Sin(rad);
        float ux = dx / dl, uy = dy / dl;
        float d  = (fn::Min)(maxr, dl);
        return {me_pos.x + (ux * ct - uy * st) * d, me_pos.y + (ux * st + uy * ct) * d, aim.z};
    }

    Vec3 MarchCampTarget(Vec3 me_pos, const FarmSpot& s, uint8_t cast_idx) const noexcept {
        const StandSpot& ss = s.stand_spot;
        Vec3 aim = ss.aim;
        float ux = ss.paired ? (ss.partner_center.x - aim.x) : (aim.x - me_pos.x);
        float uy = ss.paired ? (ss.partner_center.y - aim.y) : (aim.y - me_pos.y);
        float ul = fn::Sqrt(ux * ux + uy * uy);
        if (ul < 1.0f) { ux = 1.0f; uy = 0.0f; } else { ux /= ul; uy /= ul; }

        AngleDeg spin{90.0f * static_cast<float>(cast_idx)};
        float rad = spin.AsRadians().value();
        float rx = ux * fn::Cos(rad) - uy * fn::Sin(rad);
        float ry = ux * fn::Sin(rad) + uy * fn::Cos(rad);
        return {me_pos.x + rx * kMultiWOffset, me_pos.y + ry * kMultiWOffset, aim.z};
    }

    void BottleTick(heroes::Tinker me, float now_t) {
        auto bottle = me.Item<items::Bottle>();
        if (!bottle || !CanUseItem(me, *bottle) || bottle->Charges() <= 0) return;

        bool at_fountain = me.Pos().ValueOr(Vector{}).Dist2D(srv_->FriendlyFountainPos()) < TinkerBrainPolicy::kFountainOuterRadius.units;
        float max_hp     = static_cast<float>((fn::Max)(1, me.MaxHealth().ValueOr(0)));
        float max_mana   = (fn::Max)(1.0f, me.MaxMana().ValueOr(0.0f));

        if (at_fountain) {
            if (me.Mana().ValueOr(0.0f) < max_mana - TinkerBrainPolicy::kFountainRefillEps ||
                static_cast<float>(me.Health().ValueOr(0)) < max_hp - TinkerBrainPolicy::kFountainRefillEps) {
                orders_->SubmitNoTarget(me, bottle->Id(), Enum::OrderPriority::Refill);
            }
            return;
        }

        if (srv_->EnemyRiskAt(me.Pos().ValueOr(Vector{}), 0.0f) >= kShoveSafeRisk) return;

        bool low_m = me.Mana().ValueOr(0.0f) < TinkerBrainPolicy::kBottleLowMana;
        bool low_h = static_cast<float>(me.Health().ValueOr(0)) < max_hp * TinkerBrainPolicy::kSoulRingMinHpFrac;
        bool want_rearm = (now_t - rearm_nofund_t_ < TinkerBrainPolicy::kNofundRecentWindow.seconds) && rearm_nofund_gap_ > 0.0f;
        bool want_keen  = (now_t - keen_nofund_t_  < TinkerBrainPolicy::kNofundRecentWindow.seconds) && keen_nofund_gap_  > 0.0f;

        if (low_m || low_h || want_rearm || want_keen) {
            orders_->SubmitNoTarget(me, bottle->Id(), Enum::OrderPriority::StandardCast);
        }
    }

    void ManaItemsTick(heroes::Tinker me, float now_t) {
        (void)now_t;
        float deficit = me.MaxMana().ValueOr(0.0f) - me.Mana().ValueOr(0.0f);

        if (auto arc = me.Item<items::ArcaneBoots>(); arc && CanUseItem(me, *arc)) {
            float arc_gain = arc->ManaPerCast().value;
            if (arc_gain <= 0.0f) arc_gain = TinkerBrainPolicy::kArcaneManaFallback.value;
            if (deficit >= arc_gain) {
                orders_->SubmitNoTarget(me, arc->Id(), Enum::OrderPriority::StandardCast);
                return;
            }
        }
        float max_hp = static_cast<float>((fn::Max)(1, me.MaxHealth().ValueOr(0)));
        if (fsm_ == FSMState::Engage &&
            deficit >= TinkerBrainPolicy::kSoulRingMana.value &&
            static_cast<float>(me.Health().ValueOr(0)) >= max_hp * TinkerBrainPolicy::kSoulRingMinHpFrac) {
            if (auto sr = me.Item<items::SoulRing>(); sr && CanUseItem(me, *sr)) {
                orders_->SubmitNoTarget(me, sr->Id(), Enum::OrderPriority::StandardCast);
            }
        }
    }

    bool HandlePanic(heroes::Tinker me, float now_t) {
        float max_hp = static_cast<float>((fn::Max)(1, me.MaxHealth().ValueOr(0)));
        float frac = static_cast<float>(me.Health().ValueOr(0)) / max_hp;

        if (frac < kPanicHp) {
            if (low_hp_since_ <= 0.0f) low_hp_since_ = now_t;
            if (now_t - low_hp_since_ >= kPanicArmS) {
                panic_until_ = now_t + TinkerBrainPolicy::kPanicHold.seconds;
                TryEscapeBlink(me, now_t);
                GoReturn();
            }
        } else {
            low_hp_since_ = 0.0f;
        }

        if (now_t < panic_until_) {
            Vec3 fpos = srv_->FriendlyFountainPos();
            if (!IsChanneling(me, now_t) && me.Pos().ValueOr(Vector{}).Dist2D(fpos) > TinkerBrainPolicy::kFountainOuterRadius.units) {
                if (CanCastSpell(me, keen_)) {
                    orders_->SubmitPosition(me, keen_.Id(), fpos, Enum::OrderPriority::PanicInterrupt);
                    channel_until_ = now_t + kKeenChannel + kChannelPad;
                } else {
                    orders_->SubmitMoveTo(me, fpos, Enum::OrderPriority::EscapeMove);
                }
            }
            return true;
        }
        return false;
    }

    void GoReturn() noexcept {
        has_spot_    = false;
        march_casts_ = 0;
        fsm_         = FSMState::Return;
    }

    void EngageReplan() noexcept {
        has_spot_    = false;
        march_casts_ = 0;
        fsm_         = FSMState::Decide;
    }

    void FsmDecide(heroes::Tinker me, float now_t) {
        if (now_t < next_decide_) return;
        next_decide_ = now_t + TinkerBrainPolicy::kDecideInterval.seconds;

        FarmSpot next_spot{};
        FSMState next_state = FSMState::Decide;
        if (srv_->EvaluateScheduleAndRoute(
                EffectiveMana(me), EffectiveMarchDmg(me), RearmChannelTime(),
                ui_lane_, ui_side_lanes_, ui_jungle_, ui_stack_large_,
                &next_spot, &next_state, &shove_leave_by_)) {
            spot_          = next_spot;
            has_spot_      = (next_state == FSMState::Move);
            fsm_           = next_state;
            march_casts_   = 0;
            keened_spot_   = false;
            move_since_    = now_t;
            empty_since_   = 0.0f;
            march_pending_ = {};
            wg_samples_    = 0;
        }
    }

    void FsmMove(heroes::Tinker me, float now_t) {
        CheckKeenCanceled(me, now_t);
        if (!has_spot_) { fsm_ = FSMState::Decide; return; }

        if (spot_.kind == TargetKind::Wave) {
            FsmMoveWave(me, now_t);
            return;
        }

        if (srv_->EnemyRiskAt(spot_.stand_spot.stand, 0.0f) >= kFarmSafeRisk) {
            TryEscapeBlink(me, now_t);
            GoReturn();
            return;
        }

        Vec3 stand = spot_.stand_spot.stand;
        Vec3 aim   = spot_.stand_spot.aim;
        float d    = me.Pos().ValueOr(Vector{}).Dist2D(stand);

        bool engage_ok = false;
        if (spot_.stand_spot.paired) {
            float ux = spot_.stand_spot.partner_center.x - spot_.center.x;
            float uy = spot_.stand_spot.partner_center.y - spot_.center.y;
            float ul = (fn::Max)(1.0f, fn::Sqrt(ux * ux + uy * uy));
            ux /= ul; uy /= ul;
            const Vector me_pos = me.Pos().ValueOr(Vector{});
            float ox = me_pos.x - aim.x, oy = me_pos.y - aim.y;
            float along = fn::Abs(ox * ux + oy * uy);
            float perp  = fn::Abs(-ox * uy + oy * ux);
            engage_ok = (d <= kArriveDist) || (along <= kBoxAlong && perp <= kBoxPerp);
        } else {
            engage_ok = (d <= kArriveDist) || (me.Pos().ValueOr(Vector{}).Dist2D(aim) <= kEngageCoverDist);
        }

        if (engage_ok) {
            fsm_         = FSMState::Engage;
            empty_since_ = 0.0f;
            return;
        }

        LaneGo(me, stand, false, now_t);
    }

    void FsmMoveWave(heroes::Tinker me, float now_t) {
        if (srv_->LaneUnsafe(me.Pos().ValueOr(Vector{}), true, 0.0f)) {
            TryEscapeBlink(me, now_t);
            EngageReplan();
            return;
        }

        float march_cd = march_.Cooldown().seconds;
        bool march_rdy = CanCastSpell(me, march_);

        if (march_pending_.active) {
            if (!march_rdy || march_cd > march_pending_.cd_before + TinkerBrainPolicy::kCdJitterEps.seconds) {
                march_casts_++;
                march_pending_.active = false;
            } else if (now_t > march_pending_.due) {
                march_pending_.active = false;
            }
        }

        if (march_casts_ <= 1 && !march_pending_.active && !march_rdy &&
            (march_casts_ == 1 || march_cd > TinkerBrainPolicy::kCdLongThreshold.seconds) &&
            me.Pos().ValueOr(Vector{}).Dist2D(spot_.stand_spot.stand) <= kWPreLeadR &&
            TryRearm(me, now_t, true)) {
            return;
        }

        int32_t live_creeps = 0;
        bool nocover = false;
        bool is_live = srv_->UpdateLiveWaveSpot(spot_, &live_creeps, &nocover);
        bool raid_ok = spot_.shove && (keen_.Level() >= 2);

        if (!is_live) {
            float d0 = me.Pos().ValueOr(Vector{}).Dist2D(spot_.stand_spot.stand);
            if (d0 > kWPreStandR) {
                LaneGo(me, spot_.stand_spot.stand, raid_ok, now_t);
            }
            return;
        }

        const Vector me_pos_w = me.Pos().ValueOr(Vector{});
        float dref = me_pos_w.Dist2D(spot_.stand_spot.aim);

        if (fn::Abs(me_pos_w.x - wg_prev_hero_.x) + fn::Abs(me_pos_w.y - wg_prev_hero_.y) > TinkerBrainPolicy::kWaveJitterEps.units) {
            wg_samples_ = 0;
            wg_close_ema_ = 0.0f;
        } else if (now_t > wg_prev_t_ && wg_prev_t_ > 0.0f) {
            float rate = (wg_prev_dref_ - dref) / (now_t - wg_prev_t_);
            if (fn::Abs(rate) <= TinkerBrainPolicy::kSpeedClamp) {
                wg_close_ema_ = (wg_samples_ > 0)
                    ? (wg_close_ema_ * TinkerBrainPolicy::kEmaKeep + rate * TinkerBrainPolicy::kEmaNew)
                    : rate;
                wg_samples_++;
            }
        }
        wg_prev_hero_ = me.Pos().ValueOr(Vector{});
        wg_prev_dref_ = dref;
        wg_prev_t_    = now_t;

        if (march_casts_ == 1 && !march_pending_.active && march_rdy && dref <= kMarchReach) {
            Vec3 cp = MarchCrossTarget(me.Pos().ValueOr(Vector{}), spot_.stand_spot.aim);
            orders_->SubmitPosition(me, march_.Id(), cp, Enum::OrderPriority::ComboCast);
            march_pending_ = {true, march_cd, now_t + TinkerBrainPolicy::kPendingVerifyWindow.seconds, {}, {}};
            w_arm_ = (w_arm_ == 2) ? 1 : 2;
            return;
        }

        if (march_casts_ == 0 && !march_pending_.active && march_rdy &&
            live_creeps >= TinkerBrainPolicy::kMinWaveLeadCreeps &&
            dref > kWaveEngageRange && dref <= kWLeadCap &&
            wg_close_ema_ >= TinkerBrainPolicy::kMinClosingSpeed && wg_samples_ >= 2 &&
            me.Pos().ValueOr(Vector{}).Dist2D(spot_.stand_spot.stand) <= kWPreLeadR) {
            float tarr = (dref - kAnticipRangedReach) / wg_close_ema_;
            if (tarr <= kWLeadS) {
                Vec3 cp = MarchCrossTarget(me.Pos().ValueOr(Vector{}), spot_.stand_spot.aim);
                orders_->SubmitPosition(me, march_.Id(), cp, Enum::OrderPriority::ComboCast);
                march_pending_ = {true, march_cd, now_t + TinkerBrainPolicy::kPendingVerifyWindow.seconds, {}, {}};
                w_arm_ = (w_arm_ == 2) ? 1 : 2;
                return;
            }
        }

        if (dref <= kWaveEngageRange) {
            fsm_ = FSMState::Engage;
            return;
        }

        if (march_casts_ >= 1 && !march_pending_.active && !march_rdy) {
            Vec3 threat_pos{};
            if (srv_->ChannelThreatNear(me.Pos().ValueOr(Vector{}), &threat_pos)) {
                const Vector me_pos_t = me.Pos().ValueOr(Vector{});
                float dx = me_pos_t.x - threat_pos.x, dy = me_pos_t.y - threat_pos.y;
                float dl = (fn::Max)(1.0f, fn::Sqrt(dx * dx + dy * dy));
                float step = TinkerBrainPolicy::kThreatRetreatDist.units;
                orders_->SubmitMoveTo(me, {me_pos_t.x + dx / dl * step, me_pos_t.y + dy / dl * step, me_pos_t.z}, Enum::OrderPriority::StandardCast);
                return;
            }
        }

        if (me.Pos().ValueOr(Vector{}).Dist2D(spot_.stand_spot.stand) > kWPreStandR) {
            LaneGo(me, spot_.stand_spot.stand, raid_ok, now_t);
        }
    }

    void FsmEngage(heroes::Tinker me, float now_t) {
        if (!has_spot_) { GoReturn(); return; }

        if (spot_.kind == TargetKind::Wave) {
            FsmEngageWave(me, now_t);
            return;
        }

        if (shove_leave_by_ > 0.0f && now_t >= shove_leave_by_) {
            EngageReplan();
            return;
        }

        if (spot_.kind == TargetKind::Stack) {
            FsmEngageStack(me, now_t);
            return;
        }

        if (srv_->EnemyRiskAt(spot_.stand_spot.stand, 0.0f) >= kFarmSafeRisk) {
            TryEscapeBlink(me, now_t);
            GoReturn();
            return;
        }

        bool occupied = false, visible = false;
        srv_->ReadLiveCampEhp(spot_, &occupied, &visible);

        if (!occupied) {
            if (empty_since_ <= 0.0f) empty_since_ = now_t;
            if ((march_casts_ == 0 && visible && now_t - empty_since_ > TinkerBrainPolicy::kEmptyCampGrace.seconds) ||
                (march_casts_ >= 2 && now_t - empty_since_ > TinkerBrainPolicy::kEmptyCampGrace.seconds)) {
                EngageReplan();
                return;
            }
        } else {
            empty_since_ = 0.0f;
        }

        float march_cd = march_.Cooldown().seconds;
        bool march_rdy = CanCastSpell(me, march_);

        if (march_pending_.active) {
            if (!march_rdy || march_cd > march_pending_.cd_before + TinkerBrainPolicy::kCdJitterEps.seconds) {
                march_casts_++;
                march_pending_.active = false;
            } else if (now_t > march_pending_.due) {
                march_pending_.active = false;
            } else {
                return;
            }
        }

        uint8_t budget = MarchesForTier(spot_.Tier());
        if (spot_.stand_spot.paired) {
            budget = (fn::Max)(budget, MarchesForTier(spot_.PartnerTier()));
            if (spot_.stand_spot.is_clip_pair) budget += TinkerBrainPolicy::kClipPairBonusCasts;
        }
        if (march_casts_ >= budget) {
            EngageReplan();
            return;
        }

        if (spot_.HasAncient() && CanCastSpell(me, laser_)) {
            float ldmg = laser_.LaserDamage();
            if (Handle las_tgt = srv_->FindAncientLaserTarget(spot_, ldmg)) {
                orders_->SubmitTarget(me, laser_.Id(), las_tgt, Enum::OrderPriority::StandardCast);
                return;
            }
        }

        if (march_rdy) {
            Vec3 cp = MarchCampTarget(me.Pos().ValueOr(Vector{}), spot_, march_casts_);
            orders_->SubmitPosition(me, march_.Id(), cp, Enum::OrderPriority::StandardCast);
            march_pending_ = {true, march_cd, now_t + TinkerBrainPolicy::kPendingVerifyWindow.seconds, {}, {}};
        } else {
            TryRearm(me, now_t, false);
        }
    }

    void FsmEngageWave(heroes::Tinker me, float now_t) {
        int32_t live_creeps = 0;
        bool nocover = false;
        if (!srv_->UpdateLiveWaveSpot(spot_, &live_creeps, &nocover)) {
            if (empty_since_ <= 0.0f) empty_since_ = now_t;
            if (now_t - empty_since_ > TinkerBrainPolicy::kEmptyCampGrace.seconds) EngageReplan();
            return;
        }
        empty_since_ = 0.0f;

        if (srv_->LaneUnsafe(me.Pos().ValueOr(Vector{}), false, 0.0f)) {
            TryEscapeBlink(me, now_t);
            GoReturn();
            return;
        }

        float march_cd = march_.Cooldown().seconds;
        bool march_rdy = CanCastSpell(me, march_);

        if (march_pending_.active) {
            if (!march_rdy || march_cd > march_pending_.cd_before + TinkerBrainPolicy::kCdJitterEps.seconds) {
                march_casts_++;
                march_pending_.active = false;
            } else if (now_t > march_pending_.due) {
                march_pending_.active = false;
            } else {
                return;
            }
        }

        uint8_t wbudget = (fn::Min)((fn::Min)(spot_.shove_casts, static_cast<uint8_t>(ui_wave_max_w_.Get())), uint8_t{2});
        if (march_casts_ >= wbudget) {
            EngageReplan();
            return;
        }

        if (march_rdy) {
            const Vector me_pos_e = me.Pos().ValueOr(Vector{});
            float dref0 = me_pos_e.Dist2D(spot_.stand_spot.aim);
            if (march_casts_ == 0 && dref0 > kWCastReach) {
                float step = dref0 - kWCastReach + TinkerBrainPolicy::kStepOutMargin.units;
                float dx = (spot_.stand_spot.aim.x - me_pos_e.x) / dref0;
                float dy = (spot_.stand_spot.aim.y - me_pos_e.y) / dref0;
                Vec3 tgt = {me_pos_e.x + dx * step, me_pos_e.y + dy * step, me_pos_e.z};
                if (srv_->TowerSafe(tgt)) orders_->SubmitMoveTo(me, tgt, Enum::OrderPriority::Reposition);
                return;
            }
            Vec3 cp = MarchCrossTarget(me.Pos().ValueOr(Vector{}), spot_.stand_spot.aim);
            orders_->SubmitPosition(me, march_.Id(), cp, Enum::OrderPriority::ComboCast);
            march_pending_ = {true, march_cd, now_t + TinkerBrainPolicy::kPendingVerifyWindow.seconds, {}, {}};
            w_arm_ = (w_arm_ == 2) ? 1 : 2;
        } else {
            TryRearm(me, now_t, true);
        }
    }

    void FsmEngageStack(heroes::Tinker me, float now_t) {
        if (now_t >= spot_.flee_until) {
            EngageReplan();
            return;
        }
        if (now_t < spot_.aggro_at) {
            if (me.Pos().ValueOr(Vector{}).Dist2D(spot_.stand_spot.stand) > TinkerBrainPolicy::kDestArriveRadius.units) {
                orders_->SubmitMoveTo(me, spot_.stand_spot.stand, Enum::OrderPriority::Patrol);
            }
            return;
        }
        if (!spot_.arrived) {
            if (Handle creep = srv_->FindCampAggroTarget(spot_)) {
                orders_->SubmitAttack(me, creep, Enum::OrderPriority::ComboCast);
                spot_.arrived  = true;
                spot_.wave_eta = now_t + TinkerBrainPolicy::kStackPullDelay.seconds;
            } else {
                EngageReplan();
            }
            return;
        }
        if (now_t < spot_.wave_eta) return;

        Vec3 fpos = srv_->FriendlyFountainPos();
        float dx = fpos.x - spot_.center.x, dy = fpos.y - spot_.center.y;
        float dl = (fn::Max)(1.0f, fn::Sqrt(dx * dx + dy * dy));
        float flee = TinkerBrainPolicy::kStackFleeDist.units;
        orders_->SubmitMoveTo(me, {spot_.center.x + dx / dl * flee, spot_.center.y + dy / dl * flee, me.Pos().ValueOr(Vector{}).z}, Enum::OrderPriority::Refill);
    }

    void FsmReturn(heroes::Tinker me, float now_t) {
        Vec3 fpos = srv_->FriendlyFountainPos();
        float dist_fountain = me.Pos().ValueOr(Vector{}).Dist2D(fpos);
        bool in_fountain = dist_fountain < TinkerBrainPolicy::kFountainInnerRadius.units;

        float max_hp   = static_cast<float>((fn::Max)(1, me.MaxHealth().ValueOr(0)));
        float max_mana = (fn::Max)(1.0f, me.MaxMana().ValueOr(0.0f));

        if (in_fountain) {
            if (!CanCastSpell(me, keen_) && fountain_rearms_ < TinkerBrainPolicy::kMaxFountainRearms) {
                if (TryRearm(me, now_t, false)) {
                    fountain_rearms_++;
                    return;
                }
            }
            float mthresh = (fn::Min)(max_mana, (fn::Max)(max_mana * kRefillFrac, ui_escape_mana_.Get()));
            if (static_cast<float>(me.Health().ValueOr(0)) >= max_hp * kRefillFrac && me.Mana().ValueOr(0.0f) >= mthresh) {
                fountain_rearms_ = 0;
                fsm_ = FSMState::Decide;
            }
            return;
        }

        fountain_rearms_ = 0;

        if (me.Mana().ValueOr(0.0f) >= max_mana * kRefillFrac &&
            static_cast<float>(me.Health().ValueOr(0)) >= max_hp * kRefillFrac &&
            srv_->EnemyRiskAt(me.Pos().ValueOr(Vector{}), 0.0f) < kFarmSafeRisk) {
            fsm_ = FSMState::Decide;
            return;
        }

        if (dist_fountain <= TinkerBrainPolicy::kFountainOuterRadius.units) {
            orders_->SubmitMoveTo(me, fpos, Enum::OrderPriority::Refill);
            return;
        }

        bool pressured = srv_->LaneUnsafe(me.Pos().ValueOr(Vector{}), false, 0.0f) || srv_->ChannelThreatNear(me.Pos().ValueOr(Vector{}), nullptr);
        if (!pressured && CanCastSpell(me, keen_)) {
            orders_->SubmitPosition(me, keen_.Id(), fpos, Enum::OrderPriority::ComboCast);
            channel_until_ = now_t + kKeenChannel + kChannelPad;
        } else if (!pressured && TryRearm(me, now_t, false)) {
            return;
        } else if (!TryTravelBlink(me, fpos, now_t)) {
            orders_->SubmitMoveTo(me, fpos, Enum::OrderPriority::Hold);
        }
    }

    uint8_t MarchesForTier(Enum::CampTier tier) const noexcept {
        switch (tier) {
            case Enum::CampTier::Small:   return static_cast<uint8_t>(ui_m_small_.Get());
            case Enum::CampTier::Medium:  return static_cast<uint8_t>(ui_m_medium_.Get());
            case Enum::CampTier::Large:   return static_cast<uint8_t>(ui_m_large_.Get());
            case Enum::CampTier::Ancient: return static_cast<uint8_t>(ui_m_ancient_.Get());
            default:                      return 2;
        }
    }

    void DrawDebugOverlay(heroes::Tinker me) const {
        if (has_spot_) {
            Draw::Circle3D(spot_.stand_spot.stand, TinkerBrainPolicy::kStandCircleRadius, Color::TinkerGreen(), TinkerBrainPolicy::kStandCircleThick);
            Draw::Line3D(me.Pos().ValueOr(Vector{}), spot_.stand_spot.stand, Color::TinkerCyan(), TinkerBrainPolicy::kPathLineThick);
        }
        if (auto scr = Draw::WorldToScreen(me.Pos().ValueOr(Vector{}))) {
            static constexpr std::array<const char*, 4> kStateNames = {"DECIDE", "MOVE", "ENGAGE", "RETURN"};
            fn::StrBuf<64> sb;
            sb << "TINKER [" << kStateNames[static_cast<size_t>(fsm_)] << "] | MP: ";
            sb.AppendFloatFmt(me.Mana().ValueOr(0.0f), 0);
            Draw::Text(*scr, sb.View(), Color::TinkerText(), TinkerBrainPolicy::kOverlayFontSize);
        }
    }
};

DOTA_DECLARE_PLUGIN(TinkerBrainPlugin, "Tinker Brain (C++20 Dual-Target)", 500)