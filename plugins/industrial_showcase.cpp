#include <dota/omni.hpp>

#include <cstdio>
#include <type_traits>

using namespace dota;
using namespace dota::literals;

// Compile-time invariants for Phantom Clocks & Spaces
static_assert(sizeof(GameTime) == sizeof(float));
static_assert(sizeof(EngineTime) == sizeof(float));
static_assert(!std::is_constructible_v<ScreenPos, WorldPos>);
static_assert(!std::is_constructible_v<MinimapPos, ScreenPos>);
static_assert(!std::is_convertible_v<float, EngineTime>);
static_assert(!std::is_convertible_v<GameTime, EngineTime>);

namespace {

struct ShowcaseConfig {
    static constexpr uint32_t kWatchdogBudgetUs  = 3500;
    static constexpr Duration kHeartbeatPeriod   = 1.0_s;
    static constexpr Duration kDecisionInterval  = 500_ms;
    static constexpr Distance kEnemyScanRadius   = 1200_u;
    static constexpr size_t   kMaxScratchTargets = 10;
    static constexpr Vec2     kCanvasSize        = {72.0f, 24.0f};
    static constexpr float    kSlotPadding       = 2.0f;
    static constexpr float    kHalfSplit         = 0.5f;
    static constexpr float    kBadgeGapY         = 4.0f;
    static constexpr float    kBadgeHeight       = 24.0f;
    static constexpr float    kBadgeRounding     = 3.0f;
    static constexpr float    kHpLabelOffsetY    = 24.0f;
    static constexpr float    kFontSize          = 11.0f;
    static constexpr float    kAlphaVisible      = 0.85f;
};

struct GuardTelemetryService {
    static constexpr Hash64 kServiceId = Hash64Str("Fentanyl.IndustrialTelemetry");
    uint32_t active_targets = 0;
};

} // namespace

class IndustrialShowcase {
    rx::Signal<Color> accent_color_{Color::AccentPink()};
    rx::Signal<float> hazard_alpha_{ShowcaseConfig::kAlphaVisible};
    rx::Computed<Color> badge_color_{[this] {
        return accent_color_.Get().AlphaModulate(hazard_alpha_.Get());
    }};
    rx::BakedCanvas canvas_{rx::BakedCanvas::Create("industrial_hud_badge", ShowcaseConfig::kCanvasSize)};

    fn::StopSource      stop_{};
    Task<void>          orbwalk_{};
    GuardTelemetryService telemetry_{};
    GameTime              last_decision_gt_{0.0f};
    EngineTime            last_heartbeat_et_{0.0f};
    Render::FontHandle    font_ = Render::LoadSystemFont(
        Enum::FontFamily::MuseoSansEx, Enum::FontCreate::AntiAlias, Enum::FontWeight::Medium);

    // SAM-59: host Planner intent verbs have no SDK wrapper anymore — the L0
    // verb is called directly (same transport, same arbitration). Channel bits
    // mirror the verb's mask: Movement=1, Rotation=2, CastAnimation=4,
    // InstantAction=8. Scope id 0: no planner scope; reload cancels via
    // stop_ + orbwalk_ destruction instead of scope preemption.
    static void SubmitIntentL0(const CNPC& unit, uint8_t channels, int32_t priority,
                               const OrderEvent& order) noexcept {
        if (detail::g_Api && detail::g_Api->Planner_SubmitIntent) {
            detail::g_Api->Planner_SubmitIntent(unit.Id(), channels, priority, 0, order);
        }
    }

    Task<void> RunOrbwalkMicro(CHero me, CHero target, fn::StopToken stop) {
        while (!stop.stop_requested() && me.IsAlive() && target.IsAlive()) {
            if (auto phase = me.Item<items::PhaseBoots>(); phase && phase->CanTrigger()) {
                OrderEvent ev{};
                ev.order = OrderType::CastNoTarget;
                ev.issuer = me.Id();
                ev.ability = phase->Id();
                ev.execute_fast = true;
                SubmitIntentL0(me, 8, static_cast<int32_t>(Enum::OrderPriority::InstantPhase), ev);
            }
            WorldPos move_goal = target.GetAbsOrigin();
            OrderEvent mv{};
            mv.order = OrderType::MoveToPosition;
            mv.issuer = me.Id();
            mv.target_pos = Vec3{move_goal.x, move_goal.y, move_goal.z};
            SubmitIntentL0(me, 1 | 2,
                           static_cast<int32_t>(Enum::OrderPriority::OrbwalkMove), mv);
            FlightRecorder::RecordDecision(
                "orbwalk_step", me, move_goal, static_cast<uint8_t>(1 | 8),
                static_cast<uint16_t>(Enum::OrderPriority::OrbwalkMove));
            co_await WaitTicks{1};
        }
    }

public:
    bool OnLoad() {
        Watchdog::SetBudgetUs(ShowcaseConfig::kWatchdogBudgetUs);
        SDK::ExposeVersioned(&telemetry_, SemVer{1, 2, 0});
        last_heartbeat_et_ = Clocks::Engine();
        return true;
    }

    void OnUpdate() {
        DOTA_ZONE_SCOPED();
        if (orbwalk_.IsRunning()) orbwalk_.Step();

        GameTime now_g = Clocks::Game();
        EngineTime now_e = Clocks::Engine();
        if ((now_e - last_heartbeat_et_).seconds >= ShowcaseConfig::kHeartbeatPeriod.seconds) {
            last_heartbeat_et_ = now_e;
        }

        CHero me = World::LocalHero();
        if (!me || !me.IsAlive()) {
            orbwalk_.Cancel();
            return;
        }

        WorldPos my_pos = me.GetAbsOrigin();
        auto scratch = FrameArena::AllocSpan<WorldPos>(ShowcaseConfig::kMaxScratchTargets);
        size_t count = 0;

        for (CHero enemy : World::EnemyHeroes()
                               | query::Alive
                               | query::Visible
                               | query::RealHeroes
                               | query::Within(my_pos, ShowcaseConfig::kEnemyScanRadius.units)) {
            if (count < scratch.size()) {
                scratch[count++] = enemy.GetAbsOrigin();
            }
            if (!orbwalk_.IsRunning()) {
                if (!me.IsAlive() || !enemy.IsAlive()) continue;
                stop_.reset();
                orbwalk_ = RunOrbwalkMicro(me, enemy, stop_.token());
                orbwalk_.SetStopToken(stop_.token());
                orbwalk_.Step();
            }
        }

        if (auto* srv = const_cast<GuardTelemetryService*>(SDK::UseVersioned<GuardTelemetryService>(SemVer{1, 1, 0}))) {
            srv->active_targets = static_cast<uint32_t>(count);
        }

        if ((now_g - last_decision_gt_).seconds >= ShowcaseConfig::kDecisionInterval.seconds) {
            last_decision_gt_ = now_g;
            FlightRecorder::RecordDecision(
                "scan_tick", me, my_pos, 0,
                static_cast<uint16_t>(Enum::OrderPriority::PanicInterrupt));
        }
    }

    void OnDraw() {
        DOTA_ZONE_SCOPED();
        for (CHero enemy : World::EnemyHeroes() | query::Alive | query::RealHeroes) {
            WorldPos wp = enemy.GetAbsOrigin();
            if (auto sp = Project::ToScreen(wp)) {
                ui::LayoutBox slot = ui::ResolveAnchor(ui::HudAnchor::TopBarHeroSlot, enemy.PlayerID());
                ui::LayoutBox padded = slot.Pad(ShowcaseConfig::kSlotPadding);
                auto [left_box, right_box] = padded.SplitHorizontal(ShowcaseConfig::kHalfSplit);

                canvas_.Render(ScreenPos{left_box.min.x, left_box.max.y + ShowcaseConfig::kBadgeGapY}, [&] {
                    Color c = badge_color_.Get();
                    Render::FilledRect(Vec2{left_box.min.x, left_box.max.y + ShowcaseConfig::kBadgeGapY},
                                       Vec2{right_box.max.x, right_box.max.y + ShowcaseConfig::kBadgeHeight},
                                       c, ShowcaseConfig::kBadgeRounding);
                    char buf[24]{};
                    std::snprintf(buf, sizeof(buf), "HP %d", enemy.Health());
                    Render::Text(font_, ShowcaseConfig::kFontSize, buf,
                                 Vec2{sp->x, sp->y - ShowcaseConfig::kHpLabelOffsetY}, Color::White());
                });
            }
        }
    }
};

DOTA_SCRIPT(IndustrialShowcase)