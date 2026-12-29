// SAM-243 (plan_v3 I-26…I-29, I-31, I-33…I-35): эталонный плагин «ИИ целиком».
//
// Один тик — три стадии, как в sam239: восприятие (мир -> факты доски),
// решение (факты -> заявка; мир и вербы не читаются по типу), ордера
// (заявка -> Flush -> вербы). Слои решения:
//   - параметры из пресета роли (I-26/I-34): автор берёт Tuning из
//     ai::PresetTuning(Role::Mid) и может менять числа сам, хост не подбирает;
//   - utility-выбор по кривым и весам: Retreat / Cast / Attack;
//   - ансамбль из двух мозгов (Mid и Support) голосует с весами по своей
//     калибровке на похожих ситуациях (I-31); нет голосов — берётся выбор
//     основного мозга;
//   - структурированная причина (I-27): все факторы/голоса, margin и
//     «почему не X»; в OnUpdate уходит строкой в журнал Log::Info и следом
//     решения через g.Rec().Decision в своей цепочке (ордер той же цепочки),
//     в OnDraw рисуется поверх игры, поля доступны инспектору без разбора
//     текста.
// Мир читается только легальными запросами; приказы — только через
// decide::Flush в конце тика. Новых вербов и ABI не вводит.

#include <dota/ai_review.hpp>
#include <dota/decide.hpp>
#include <dota/low.hpp>
#include <dota/reliability.hpp>
#include <dota/script.hpp>
#include <dota/ui_overlay.hpp>
#include <dota/utility.hpp>

using namespace dota;
using namespace dota::literals;

using Sam243Brain =
    decide::Board<decide::NearestFoe, decide::FoeCount, decide::Threat,
                  decide::CanCast, decide::SelfHp, decide::SelfPos,
                  decide::SelfMana>;

enum class Sam243Act : uint64_t { None = 0, Retreat = 1, Cast = 2, Attack = 3 };

// Метки факторов и голосов автора (I-27/I-31): не строки игры, а id для
// объяснения и инспектора.
inline constexpr uint64_t kSam243FactorReady = 1;
inline constexpr uint64_t kSam243FactorThreat = 2;
inline constexpr uint64_t kSam243FactorSafety = 3;
inline constexpr uint64_t kSam243VoterMid = 10;
inline constexpr uint64_t kSam243VoterSupport = 11;

// Коэффициенты автора (I-26): видны и правятся здесь, хост их не меняет.
inline constexpr float kSam243Radius = 900.0f;
inline constexpr float kSam243RetreatHp = 0.35f;
inline constexpr float kSam243CastThreat = 0.3f;
inline constexpr float kSam243AttackThreat = 0.1f;
inline constexpr float kSam243SoftReady = 0.5f;
inline constexpr uint32_t kSam243EmitDelayMs = 250;
inline constexpr float kSam243MidEce = 0.10f;
inline constexpr float kSam243SupportEce = 0.35f;
inline constexpr uint32_t kSam243CalibrationSamples = 8;

struct Sam243Decision {
  bool has = false;
  Sam243Act action = Sam243Act::None;
  ai::DecisionReason reason{};
  Handle foe{};
  Handle ability{};
  Vector foe_pos{};
  Vector my_pos{};
  float hp = 1.0f;
  float threat = 0.0f;
  float dist = 0.0f;
  bool cast_ready = false;
  bool has_foe = false;
  bool has_pos = false;
};

class Sam243FullAi {
  Sam243Brain brain_{};
  Sam243Decision last_{};
  uint64_t current_ = 0;
  UI::Var<bool> enabled_{"sam243/enabled", true};

  static utility::Scorer MakeScorer(const ai::Tuning &t) noexcept {
    utility::Curve id{};
    (void)id.Push(0.0f, 0.0f);
    (void)id.Push(1.0f, 1.0f);
    utility::Curve soft{};
    (void)soft.Push(0.0f, 0.0f);
    (void)soft.Push(0.5f, 0.25f);
    (void)soft.Push(1.0f, 1.0f);
    utility::Scorer s{};
    (void)s.Push(
        t.weight[static_cast<uint32_t>(ai::Consideration::KillChance)], id);
    (void)s.Push(t.weight[static_cast<uint32_t>(ai::Consideration::Danger)],
                 soft);
    (void)s.Push(t.weight[static_cast<uint32_t>(ai::Consideration::Safety)],
                 id);
    return s;
  }

  static void EmitOrder(const decide::Order &o, CHero me) noexcept {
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
                     kSam243EmitDelayMs);
      break;
    case decide::Order::Kind::Attack:
      ev.order = OrderType::AttackTarget;
      ev.target_unit = o.target;
      ev.queue = false;
      low::EmitOrder(ev,
                     static_cast<int32_t>(Enum::OrderPriority::StandardCast),
                     kSam243EmitDelayMs);
      break;
    case decide::Order::Kind::Cast:
      ev.order = OrderType::CastTarget;
      ev.target_unit = o.target;
      ev.ability = o.ability;
      ev.queue = false;
      low::EmitOrder(ev,
                     static_cast<int32_t>(Enum::OrderPriority::StandardCast),
                     kSam243EmitDelayMs);
      break;
    case decide::Order::Kind::None:
      break;
    }
  }

public:
  bool OnLoad() {
    Log::Info("sam243 full ai loaded");
    return true;
  }

  void OnUnload() {}

  // Чистое решение по текущему миру (доступно сценарию MockWorld): факты
  // -> utility двух пресетов -> ансамбль -> причина. Мир читается только
  // в восприятии, ордеров здесь нет.
  Sam243Decision Evaluate(CHero me, float now) noexcept {
    Sam243Decision out{};
    decide::PerceiveCtx<Sam243Brain> pc(brain_, now);
    decide::ObserveFoes(pc, me, Distance{kSam243Radius});
    pc.Publish<decide::SelfHp>(me.HealthPct(), 1.0f, 0.5f);
    pc.Publish<decide::SelfMana>(me.Mana().ValueOr(0.0f), 1.0f, 0.5f);
    if (const auto here = me.Pos())
      pc.Publish<decide::SelfPos>(here.Value(), 1.0f, 0.5f);
    if (auto ab = me.FindAbility(
            [](const CAbility &a) noexcept { return a.Ready(); }))
      pc.Publish<decide::CanCast>(ab.Value(), 1.0f, 0.5f);

    decide::OrderBuf orders{};
    decide::DecideCtx<Sam243Brain> dc(brain_, now, orders);
    const auto foe = dc.Get<decide::NearestFoe>();
    const float hp = dc.Get<decide::SelfHp>().ValueOr(1.0f);
    const float threat = dc.Get<decide::Threat>().ValueOr(0.0f);
    const auto can_ab = dc.Get<decide::CanCast>();
    const bool can = can_ab.HasValue();
    out.hp = hp;
    out.threat = threat;
    out.cast_ready = can;
    out.has_foe = foe.HasValue();
    if (foe.HasValue()) {
      out.foe = foe.Value().foe;
      out.foe_pos = foe.Value().pos;
      out.dist = foe.Value().dist;
    }
    if (can_ab.HasValue())
      out.ability = can_ab.Value().Id();
    if (const auto here = dc.Get<decide::SelfPos>(); here.HasValue()) {
      out.my_pos = here.ValueOr(Vector{});
      out.has_pos = true;
    }

    utility::UtilOption opts[3]{};
    opts[0].action = static_cast<uint64_t>(Sam243Act::Retreat);
    opts[0].feats[0] = hp < kSam243RetreatHp ? 1.0f : 0.0f;
    opts[0].feats[1] = 1.0f - hp;
    opts[0].feats[2] = 1.0f - threat;
    opts[1].action = static_cast<uint64_t>(Sam243Act::Cast);
    opts[1].feats[0] = can && threat > kSam243CastThreat ? 1.0f : 0.0f;
    opts[1].feats[1] = threat;
    opts[1].feats[2] = 1.0f - threat;
    opts[2].action = static_cast<uint64_t>(Sam243Act::Attack);
    opts[2].feats[0] = threat > kSam243AttackThreat ? kSam243SoftReady : 0.0f;
    opts[2].feats[1] = threat;
    opts[2].feats[2] = 1.0f - threat;

    const ai::Tuning mid =
        ai::SanitizeTuning(ai::PresetTuning(ai::Role::Mid));
    const utility::Scorer main_scorer = MakeScorer(mid);
    utility::UtilScored sc[3]{};
    utility::ScoreOptions(main_scorer, opts, sc, 3);
    utility::NormalizeMinMax(sc, sc + 3);
    utility::UtilChooseCfg cfg{};
    cfg.min_score = mid.min_score;
    cfg.current = current_;
    cfg.hysteresis = mid.hysteresis;
    const utility::UtilPick pick = utility::ChooseUtil(sc, sc + 3, cfg);

    const ai::Tuning sup =
        ai::SanitizeTuning(ai::PresetTuning(ai::Role::Support));
    const utility::Scorer alt_scorer = MakeScorer(sup);
    utility::UtilScored alt_sc[3]{};
    utility::ScoreOptions(alt_scorer, opts, alt_sc, 3);
    utility::NormalizeMinMax(alt_sc, alt_sc + 3);
    utility::UtilChooseCfg alt_cfg{};
    alt_cfg.min_score = sup.min_score;
    alt_cfg.current = current_;
    alt_cfg.hysteresis = sup.hysteresis;
    const utility::UtilPick alt_pick =
        utility::ChooseUtil(alt_sc, alt_sc + 3, alt_cfg);

    ai::EnsembleVoter voters[2]{};
    voters[0].id = kSam243VoterMid;
    voters[0].base_weight = 1.0f;
    voters[0].similar_ece = kSam243MidEce;
    voters[0].similar_samples = kSam243CalibrationSamples;
    voters[1].id = kSam243VoterSupport;
    voters[1].base_weight = 1.0f;
    voters[1].similar_ece = kSam243SupportEce;
    voters[1].similar_samples = kSam243CalibrationSamples;
    const uint64_t votes[2] = {
        pick.has ? pick.action : static_cast<uint64_t>(Sam243Act::None),
        alt_pick.has ? alt_pick.action
                     : static_cast<uint64_t>(Sam243Act::None)};
    const float conf[2] = {pick.has ? pick.score : 0.0f,
                           alt_pick.has ? alt_pick.score : 0.0f};
    const ai::EnsembleResult ens =
        ai::EnsembleVote(voters, votes, conf, 2);

    uint64_t chosen = pick.has ? pick.action : 0u;
    if (ens.has)
      chosen = ens.action;
    if (ens.has) {
      out.reason = ai::ExplainEnsemble(ens);
    } else {
      const uint64_t names[3] = {kSam243FactorReady, kSam243FactorThreat,
                                 kSam243FactorSafety};
      out.reason = ai::ExplainUtil(pick, main_scorer, names, sc, sc + 3);
    }
    out.action = static_cast<Sam243Act>(chosen);
    out.has = chosen != 0u && foe.HasValue();
    return out;
  }

  // Записать решение в рекордер (A-19, I-27, Z-02 волна 6): причина строкой
  // в лог и след решения через g.Rec().Decision в своей цепочке. Ордер той
  // же цепочки пишет OnUpdate. Возвращает chain_id (0 — записывать нечего).
  FlightRecorder::ChainId RecordDecision(CHero me, const Sam243Decision &d) {
    if (!d.reason.has)
      return 0;
    char line[768]{};
    const uint32_t n = ai::FormatReason(d.reason, line, sizeof(line));
    if (n > 0u)
      Log::Info(std::string_view(line, n));
    if (const auto here = me.Pos()) {
      const auto chain = g.Rec().OpenChain<"sam243.decide">(me);
      g.Rec().Decision<"sam243.decide">(me, here.Value(), 0, 100, chain);
      return chain;
    }
    return 0;
  }

  void OnUpdate() {
    if (!script::Playing())
      return;
    if (!enabled_.Get())
      return;
    CHero me = script::Me();
    if (!me || !me.IsAlive())
      return;
    const Sam243Decision d = Evaluate(me, GameRules::GetGameTime());
    last_ = d;
    const FlightRecorder::ChainId chain = RecordDecision(me, d);
    if (!d.has)
      return;

    decide::OrderBuf orders{};
    decide::Order o{};
    o.reason = d.reason.action;
    if (d.action == Sam243Act::Retreat && d.has_pos) {
      const Vector here = d.my_pos;
      const Vector danger = d.foe_pos;
      o.kind = decide::Order::Kind::Move;
      o.point = Vector{here.x * 2.0f - danger.x,
                       here.y * 2.0f - danger.y, here.z};
    } else if (d.action == Sam243Act::Cast && d.cast_ready) {
      o.kind = decide::Order::Kind::Cast;
      o.target = d.foe;
      o.ability = d.ability;
    } else if (d.action == Sam243Act::Attack) {
      o.kind = decide::Order::Kind::Attack;
      o.target = d.foe;
    }
    if (o.kind == decide::Order::Kind::None)
      return;
    current_ = static_cast<uint64_t>(d.action);
    if (orders.Push(o)) {
      decide::Flush(orders, [&](const decide::Order &ord) noexcept {
        EmitOrder(ord, me);
      });
      if (chain != 0) {
        if (const auto here = me.Pos())
          g.Rec().Order("sam243.order", me, here.Value(), chain);
      }
    }
  }

  void OnDraw() {
    if (!last_.reason.has)
      return;
    char line[768]{};
    const uint32_t n = ai::FormatReason(last_.reason, line, sizeof(line));
    if (n == 0u)
      return;
    if (ui::Window win{"Sam243 AI reason"})
      ui::Text(std::string_view(line, n));
  }
};

DOTA_SCRIPT(Sam243FullAi)
