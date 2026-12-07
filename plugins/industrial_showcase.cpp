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

    async::TaskScope      scope_{};
    GuardTelemetryService telemetry_{};
    GameTime              last_decision_gt_{0.0f};
    EngineTime            last_heartbeat_et_{0.0f};
    Render::FontHandle    font_ = Render::LoadSystemFont(
        Enum::FontFamily::MuseoSansEx, Enum::FontCreate::AntiAlias, Enum::FontWeight::Medium);

    async::CancelToken token_ = scope_.Token();

    Task<void> RunOrbwalkMicro(CHero me, CHero target) {
        while (token_ && me.IsAlive() && target.IsAlive()) {
            if (auto phase = me.Item<items::PhaseBoots>(); phase && phase->CanTrigger()) {
                async::ActionPlanner::CastInstant(me, *phase, Enum::OrderPriority::InstantPhase, scope_);
            }
            WorldPos move_goal = target.Pos().ValueOr(Vector{});
            async::ActionPlanner::MoveTo(me, move_goal, Enum::OrderPriority::OrbwalkMove, scope_);
            FlightRecorder::RecordDecision(
                "orbwalk_step", me, move_goal,
                static_cast<uint8_t>(async::ResourceChannel::Movement | async::ResourceChannel::InstantAction),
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
        scope_.Tick();

        GameTime now_g = Clocks::Game();
        EngineTime now_e = Clocks::Engine();
        if ((now_e - last_heartbeat_et_).seconds >= ShowcaseConfig::kHeartbeatPeriod.seconds) {
            last_heartbeat_et_ = now_e;
        }

        CHero me = World::LocalHero();
        if (!me || !me.IsAlive()) {
            scope_.CancelAll();
            return;
        }

        WorldPos my_pos = me.Pos().ValueOr(Vector{});
        auto scratch = FrameArena::AllocSpan<WorldPos>(ShowcaseConfig::kMaxScratchTargets);
        size_t count = 0;

        for (CHero enemy : World::EnemyHeroes()
                               | query::Alive
                               | query::Visible
                               | query::RealHeroes
                               | query::Within(my_pos, ShowcaseConfig::kEnemyScanRadius.units)) {
            if (count < scratch.size()) {
                scratch[count++] = enemy.Pos().ValueOr(Vector{});
            }
            if (scope_.ActiveCount() == 0) {
                scope_.SpawnGuarded(
                    [me, enemy]() noexcept { return me.IsAlive() && enemy.IsAlive(); },
                    RunOrbwalkMicro(me, enemy),
                    Enum::OrderPriority::OrbwalkMove);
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
            WorldPos wp = enemy.Pos().ValueOr(Vector{});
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
                    std::snprintf(buf, sizeof(buf), "HP %d", enemy.Health().ValueOr(0));
                    Render::Text(font_, ShowcaseConfig::kFontSize, buf,
                                 Vec2{sp->x, sp->y - ShowcaseConfig::kHpLabelOffsetY}, Color::White());
                });
            }
        }
    }
};

DOTA_SCRIPT(IndustrialShowcase)