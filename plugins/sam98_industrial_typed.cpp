// SAM-98 порт 3/3 (сложный, шоукейс с ордерами и отрисовкой):
// IndustrialShowcase через типизированный API.
//
// Было (plugins/industrial_showcase.cpp): `std::snprintf` из <cstdio> для
// HP-подписи; `query::Within(pos, radius.units)` с утечкой `.units`;
// сравнения `(t - last).seconds >= kPeriod.seconds` вместо сильных типов.
// Стало: `fn::Fmt` для подписи, UnitStream-цепочка с `InRadiusOf(me, Distance)`
// вместо ranges+Within, проекция часов в `Duration` один раз на границе и
// типизированное сравнение дальше. Поведение то же: orbwalk-микро,
// скан раз в тик, heartbeat и запись решений.
//
// Ноль строк-имён игры, ноль смещений, ноль std-контейнеров (их не было и до).

#include <dota/omni.hpp>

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
    // SAM-191 (Q-30): no time budgets; the fixed 250 ms / 3 s watchdog
    // (docs/recovery.md) watches every plugin instead.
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

class Sam98IndustrialTyped {
    rx::Signal<Color> accent_color_{Color::AccentPink()};
    rx::Signal<float> hazard_alpha_{ShowcaseConfig::kAlphaVisible};
    rx::Computed<Color> badge_color_{[this] {
        return accent_color_.Get().AlphaModulate(hazard_alpha_.Get());
    }};
    rx::BakedCanvas canvas_{rx::BakedCanvas::Create("industrial_hud_badge", ShowcaseConfig::kCanvasSize)};

    // Recorder annotation for the orbwalk decision: movement order plus the
    // instant Phase Boots trigger issued on the same tick.
    static constexpr Enum::ResourceChannel kOrbwalkChannels =
        Enum::ResourceChannel::Movement | Enum::ResourceChannel::InstantAction;
    fn::StopSource      stop_{};
    Task<void>          orbwalk_{};
    GuardTelemetryService telemetry_{};
    GameTime              last_decision_gt_{0.0f};
    EngineTime            last_heartbeat_et_{0.0f};
    Render::FontHandle    font_ = Render::LoadSystemFont(
        Enum::FontFamily::MuseoSansEx, Enum::FontCreate::AntiAlias, Enum::FontWeight::Medium);

    // SAM-98 gap: типизированных агрегатов ордеров (CastTargetOrder/Submit) в SDK
    // пока нет, поэтому билдер и SubmitAsync остаются как в оригинале.
    Task<void> RunOrbwalkMicro(CHero me, CHero target, fn::StopToken stop) {
        while (!stop.stop_requested() && me.IsAlive() && target.IsAlive()) {
            if (auto phase = me.Item<items::PhaseBoots>(); phase && phase->CanTrigger()) {
                orders::OrderBuilder trigger{};
                trigger.order = Enum::UnitOrder::CastNoTarget;
                trigger.issuer = me;
                trigger.ability = phase->RawAbility();
                trigger.priority = Enum::OrderPriority::InstantPhase;
                (void)co_await orders::SubmitAsync(trigger);
            }
            WorldPos move_goal = target.Pos().ValueOr(Vector{});
            orders::OrderBuilder step{};
            step.order = Enum::UnitOrder::MoveToPosition;
            step.issuer = me;
            step.pos = move_goal;
            step.priority = Enum::OrderPriority::OrbwalkMove;
            (void)co_await orders::SubmitAsync(step);
            FlightRecorder::RecordDecision(
                "orbwalk_step", me, move_goal, static_cast<uint8_t>(kOrbwalkChannels),
                static_cast<uint16_t>(Enum::OrderPriority::OrbwalkMove));
            co_await WaitTicks{1};
        }
    }

public:
    bool OnLoad() {
        SDK::ExposeVersioned(&telemetry_, SemVer{1, 2, 0});
        last_heartbeat_et_ = Clocks::Engine();
        return true;
    }

    void OnUnload() {
        stop_.request_stop(); // кооперативный сигнал orbwalk-циклу на stop-токен
        orbwalk_.Cancel(); // бросок кадра + abandon pending-диспатча (см. Task::Step/Cancel)
    }

    void OnUpdate() {
        ::dota::profiler::ScopedZone profile_zone;
        if (orbwalk_.IsRunning()) orbwalk_.Step();

        GameTime now_g = Clocks::Game();
        EngineTime now_e = Clocks::Engine();
        // SAM-98 gap: часы Game/Engine и dota::Duration не унифицированы (P1-D1),
        // проекция в Duration один раз здесь, сравнение ниже типизированное.
        const Duration since_heartbeat{(now_e - last_heartbeat_et_).seconds};
        if (since_heartbeat >= ShowcaseConfig::kHeartbeatPeriod) {
            last_heartbeat_et_ = now_e;
        }

        CHero me = World::LocalHero();
        if (!me || !me.IsAlive()) {
            orbwalk_.Cancel();
            return;
        }

        WorldPos my_pos = me.Pos().ValueOr(Vector{});
        auto scratch = FrameArena::AllocSpan<WorldPos>(ShowcaseConfig::kMaxScratchTargets);
        size_t count = 0;

        for (CHero enemy : World::Heroes()
                                .EnemiesOf(me)
                                .Alive()
                                .NotDormant()
                                .ExcludeIllusions()
                                // RealHeroes без клонов: в UnitStream фильтра клонов нет.
                                .Where([](const CHero &h) { return !h.IsClone(); })
                                .InRadiusOf(me, ShowcaseConfig::kEnemyScanRadius)) {
            if (count < scratch.size()) {
                scratch[count++] = enemy.Pos().ValueOr(Vector{});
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

        const Duration since_decision{(now_g - last_decision_gt_).seconds};
        if (since_decision >= ShowcaseConfig::kDecisionInterval) {
            last_decision_gt_ = now_g;
            FlightRecorder::RecordDecision(
                "scan_tick", me, my_pos, 0,
                static_cast<uint16_t>(Enum::OrderPriority::PanicInterrupt));
        }
    }

    void OnDraw() {
        ::dota::profiler::ScopedZone profile_zone;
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
                    auto hp_text = fn::Fmt<24>("HP {}", enemy.Health().ValueOr(0));
                    Render::Text(font_, ShowcaseConfig::kFontSize, hp_text.View(),
                                 Vec2{sp->x, sp->y - ShowcaseConfig::kHpLabelOffsetY}, Color::White());
                });
            }
        }
    }
};

DOTA_SCRIPT(Sam98IndustrialTyped)
