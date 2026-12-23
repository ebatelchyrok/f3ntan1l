// SAM-229 (plan_v3 B6-2): пример-плагин на языке решений.
//
// Один тик — три стадии строго по порядку: восприятие (мир -> факты),
// решение (факты -> заявки), ордера (заявки -> вербы через Flush).
// Стадия восприятия не может выпустить ордер: у PerceiveCtx нет Propose.
// Вербы (low::EmitOrder) вызываются только из эмиттера Flush.

#include <dota/decide.hpp>
#include <dota/low.hpp>
#include <dota/script.hpp>

using namespace dota;
using namespace dota::literals;

// Доска плагина: факты восприятия; CanCast живёт 0.5 с (готовность
// способности перепроверяется каждое восприятие заново); SelfHp/SelfPos —
// собственное состояние для стадии решения (мир она не читает).
using Sam229Brain =
    decide::Board<decide::NearestFoe, decide::FoeCount, decide::Threat,
                  decide::CanCast, decide::SelfHp, decide::SelfPos>;

enum class Sam229Act : uint64_t { None = 0, Retreat = 1, Cast = 2, Attack = 3 };

// Коэффициенты автора (I-26): видны и правятся здесь, хост их не меняет.
inline constexpr float kSam229Radius = 900.0f;
inline constexpr float kSam229RetreatHp = 0.35f;
inline constexpr float kSam229ScoreRetreat = 0.9f;
inline constexpr float kSam229ScoreCast = 0.8f;
inline constexpr float kSam229ScoreAttack = 0.5f;
inline constexpr float kSam229MinScore = 0.5f;
inline constexpr float kSam229Hysteresis = 0.15f;
inline constexpr float kSam229CastThreat = 0.3f;
inline constexpr float kSam229AttackThreat = 0.1f;
inline constexpr uint32_t kSam229EmitDelayMs = 250;

class Sam229Decide {
  Sam229Brain brain_{};
  decide::OrderBuf orders_{};
  uint64_t current_ = 0;
  UI::Var<bool> enabled_{"sam229/enabled", true};

  static void EmitDecideOrder(const decide::Order &o, CHero me) noexcept {
    OrderEvent ev{};
    ev.issuer = me.Id();
    ev.is_from_script = true;
    ev.show_effects = true;
    switch (o.kind) {
    case decide::Order::Kind::Move:
      ev.order = OrderType::MoveToPosition;
      ev.target_pos = o.point;
      ev.queue = false;
      low::EmitOrder(ev, static_cast<int32_t>(Enum::OrderPriority::EscapeMove),
                     kSam229EmitDelayMs);
      break;
    case decide::Order::Kind::Attack:
      ev.order = OrderType::AttackTarget;
      ev.target_unit = o.target;
      ev.queue = false;
      low::EmitOrder(ev, static_cast<int32_t>(Enum::OrderPriority::StandardCast),
                     kSam229EmitDelayMs);
      break;
    case decide::Order::Kind::Cast:
      ev.order = OrderType::CastTarget;
      ev.target_unit = o.target;
      ev.ability = o.ability;
      ev.queue = false;
      low::EmitOrder(ev, static_cast<int32_t>(Enum::OrderPriority::StandardCast),
                     kSam229EmitDelayMs);
      break;
    case decide::Order::Kind::None:
      break;
    }
  }

public:
  bool OnLoad() {
    Log::Info("sam229 decide loaded");
    return true;
  }

  void OnUnload() { Config::Save("sam229"); }

  void OnUpdate() {
    if (!script::Playing())
      return;
    if (!enabled_.Get())
      return;
    CHero me = script::Me();
    if (!me || !me.IsAlive())
      return;
    const float now = GameRules::GetGameTime();

    // 1. Восприятие: мир -> факты. Ордеров здесь нет по построению типа.
    // Собственное состояние тоже идёт в факты — решение мир не читает.
    decide::PerceiveCtx<Sam229Brain> pc(brain_, now);
    decide::ObserveFoes(pc, me, Distance{kSam229Radius});
    pc.Publish<decide::SelfHp>(me.HealthPct(), 1.0f, 0.5f);
    if (const auto here = me.Pos())
      pc.Publish<decide::SelfPos>(here.Value(), 1.0f, 0.5f);
    if (auto ab = me.FindAbility(
            [](const CAbility &a) noexcept { return a.IsReady(); })) {
      pc.Publish<decide::CanCast>(ab.Value(), 1.0f, 0.5f);
    }

    // 2. Решение: факты -> заявки. Мира и вербов здесь нет по типу.
    orders_.Clear();
    decide::DecideCtx<Sam229Brain> dc(brain_, now, orders_);
    const auto foe = dc.Get<decide::NearestFoe>();
    const float hp = dc.Get<decide::SelfHp>().ValueOr(1.0f);
    const float threat = dc.Get<decide::Threat>().ValueOr(0.0f);
    const auto can_ab = dc.Get<decide::CanCast>();
    const bool can = can_ab.HasValue();
    decide::Scored opts[3];
    size_t n = 0;
    opts[n++] = decide::Scored{static_cast<uint64_t>(Sam229Act::Retreat),
                               decide::Score{hp < kSam229RetreatHp
                                                 ? kSam229ScoreRetreat
                                                 : 0.0f,
                                             1.0f}};
    if (foe.HasValue()) {
      opts[n++] = decide::Scored{
          static_cast<uint64_t>(Sam229Act::Cast),
          decide::Score{can && threat > kSam229CastThreat ? kSam229ScoreCast
                                                          : 0.0f,
                        threat}};
      opts[n++] = decide::Scored{
          static_cast<uint64_t>(Sam229Act::Attack),
          decide::Score{threat > kSam229AttackThreat ? kSam229ScoreAttack
                                                     : 0.0f,
                        threat}};
    }
    decide::ChooseCfg cfg{};
    cfg.min_score = kSam229MinScore;
    cfg.current = current_;
    cfg.hysteresis = kSam229Hysteresis;
    const decide::Pick pick = decide::Choose(opts, opts + n, cfg);
    if (pick.has) {
      decide::Order o{};
      o.reason = pick.action;
      const Sam229Act act = static_cast<Sam229Act>(pick.action);
      const auto my_pos = dc.Get<decide::SelfPos>();
      if (act == Sam229Act::Retreat && my_pos.HasValue()) {
        const Vector here = my_pos.ValueOr(Vector{});
        const Vector danger = foe.HasValue() ? foe.Value().pos : here;
        o.kind = decide::Order::Kind::Move;
        o.point = Vector{here.x * 2.0f - danger.x,
                         here.y * 2.0f - danger.y, here.z};
      } else if (act == Sam229Act::Cast && foe.HasValue() &&
                 can_ab.HasValue()) {
        o.kind = decide::Order::Kind::Cast;
        o.target = foe.Value().foe;
        o.ability = can_ab.Value().Id();
      } else if (act == Sam229Act::Attack && foe.HasValue()) {
        o.kind = decide::Order::Kind::Attack;
        o.target = foe.Value().foe;
      }
      if (o.kind != decide::Order::Kind::None) {
        current_ = pick.action;
        dc.Propose(o);
      } else {
        // Факт протух между выбором и сборкой: гистерезис сбрасывается.
        current_ = 0;
      }
    }

    // 3. Ордера: заявки -> вербы. Единственная точка выхода в игру.
    decide::Flush(orders_, [&](const decide::Order &o) noexcept {
      EmitDecideOrder(o, me);
    });
  }
};

DOTA_SCRIPT(Sam229Decide)
