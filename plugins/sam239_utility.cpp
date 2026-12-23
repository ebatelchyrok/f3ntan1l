// SAM-239 (plan_v3 I-11, Y-10): пример-плагин utility + GOAP/HTN.
//
// Один тик — те же три стадии, что в sam229: восприятие (мир -> факты),
// решение (факты -> заявки), ордера (заявки -> вербы через Flush).
// Решение: utility-выбор Retreat/Cast/Attack на кривых и весах автора
// (объяснение — в last_pick_ для инспектора); Cast исполняется первым шагом
// GOAP-плана [MoveIn, StrikeG], Attack — первым примитивом HTN-ганка.
// Вербы (low::EmitOrder) — только из эмиттера Flush.

#include <dota/decide.hpp>
#include <dota/low.hpp>
#include <dota/script.hpp>
#include <dota/utility.hpp>

using namespace dota;
using namespace dota::literals;

// Доска плагина: факты восприятия; CanCast/SelfHp/SelfPos/SelfMana живут
// 0.5 с, решение мир не читает.
using Sam239Brain =
    decide::Board<decide::NearestFoe, decide::FoeCount, decide::Threat,
                  decide::CanCast, decide::SelfHp, decide::SelfPos,
                  decide::SelfMana>;

enum class Sam239Act : uint64_t { None = 0, Retreat = 1, Cast = 2, Attack = 3 };

// Биты фактов планировщиков (ключи доски I-03, позиции 0..5 из 32).
inline constexpr uint32_t kSam239Near = 1u << 0;
inline constexpr uint32_t kSam239Can = 1u << 1;
inline constexpr uint32_t kSam239Hit = 1u << 2;
inline constexpr uint32_t kSam239Disabled = 1u << 3;
inline constexpr uint32_t kSam239Dead = 1u << 4;

// Задачи HTN-ганка (id автора, строк нет — AGENTS.md §2).
inline constexpr uint64_t kSam239Gank = 1;
inline constexpr uint64_t kSam239Approach = 2;
inline constexpr uint64_t kSam239Disable = 3;
inline constexpr uint64_t kSam239Strike = 4;

// Коэффициенты автора (I-26): видны и правятся здесь, хост их не меняет.
inline constexpr float kSam239Radius = 900.0f;
inline constexpr float kSam239NearDist = 300.0f;
inline constexpr float kSam239RetreatHp = 0.35f;
inline constexpr float kSam239MinScore = 0.5f;
inline constexpr float kSam239Hysteresis = 0.15f;
inline constexpr float kSam239CastThreat = 0.3f;
inline constexpr float kSam239AttackThreat = 0.1f;
inline constexpr float kSam239DisableMana = 100.0f;
inline constexpr uint32_t kSam239EmitDelayMs = 250;

class Sam239Utility {
  Sam239Brain brain_{};
  decide::OrderBuf orders_{};
  utility::Scorer scorer_{};
  uint64_t current_ = 0;
  utility::UtilPick last_pick_{};
  utility::GoapPlan last_goap_{};
  utility::HtnPlan last_htn_{};
  UI::Var<bool> enabled_{"sam239/enabled", true};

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
                     kSam239EmitDelayMs);
      break;
    case decide::Order::Kind::Attack:
      ev.order = OrderType::AttackTarget;
      ev.target_unit = o.target;
      ev.queue = false;
      low::EmitOrder(ev,
                     static_cast<int32_t>(Enum::OrderPriority::StandardCast),
                     kSam239EmitDelayMs);
      break;
    case decide::Order::Kind::Cast:
      ev.order = OrderType::CastTarget;
      ev.target_unit = o.target;
      ev.ability = o.ability;
      ev.queue = false;
      low::EmitOrder(ev,
                     static_cast<int32_t>(Enum::OrderPriority::StandardCast),
                     kSam239EmitDelayMs);
      break;
    case decide::Order::Kind::None:
      break;
    }
  }

  void InitScorer() noexcept {
    utility::Curve id{};
    id.Push(0.0f, 0.0f);
    id.Push(1.0f, 1.0f);
    utility::Curve soft{};
    soft.Push(0.0f, 0.0f);
    soft.Push(0.5f, 0.25f);
    soft.Push(1.0f, 1.0f);
    scorer_.Push(0.8f, id);
    scorer_.Push(0.2f, soft);
  }

  static utility::GoapDomain CastDomain() noexcept {
    utility::GoapDomain d{};
    utility::GoapAction move_in{};
    move_in.id = 11;
    move_in.eff_mask = kSam239Near;
    move_in.eff_val = kSam239Near;
    move_in.cost = 1.0f;
    d.Add(move_in);
    utility::GoapAction strike{};
    strike.id = 12;
    strike.pre_mask = kSam239Near | kSam239Can;
    strike.pre_val = kSam239Near | kSam239Can;
    strike.eff_mask = kSam239Hit;
    strike.eff_val = kSam239Hit;
    strike.cost = 1.0f;
    d.Add(strike);
    return d;
  }

  static utility::HtnDomain GankDomain() noexcept {
    utility::HtnDomain d{};
    utility::HtnPrim approach{};
    approach.task = kSam239Approach;
    approach.eff_mask = kSam239Near;
    approach.eff_val = kSam239Near;
    d.AddPrim(approach);
    utility::HtnPrim disable{};
    disable.task = kSam239Disable;
    disable.pre_mask = kSam239Near;
    disable.pre_val = kSam239Near;
    disable.eff_mask = kSam239Disabled;
    disable.eff_val = kSam239Disabled;
    disable.min_mana = kSam239DisableMana;
    disable.mana_cost = kSam239DisableMana;
    d.AddPrim(disable);
    utility::HtnPrim strike{};
    strike.task = kSam239Strike;
    strike.pre_mask = kSam239Near | kSam239Disabled;
    strike.pre_val = kSam239Near | kSam239Disabled;
    strike.eff_mask = kSam239Dead;
    strike.eff_val = kSam239Dead;
    d.AddPrim(strike);
    utility::HtnPrim strike_fast{};
    strike_fast.task = kSam239Strike;
    strike_fast.pre_mask = kSam239Near;
    strike_fast.pre_val = kSam239Near;
    strike_fast.eff_mask = kSam239Dead;
    strike_fast.eff_val = kSam239Dead;
    strike_fast.cost = 3.0f;
    d.AddPrim(strike_fast);
    utility::HtnMethod m0{};
    m0.for_task = kSam239Gank;
    m0.subtasks[0] = kSam239Approach;
    m0.subtasks[1] = kSam239Disable;
    m0.subtasks[2] = kSam239Strike;
    m0.nsub = 3;
    d.AddMethod(m0);
    utility::HtnMethod m1{};
    m1.for_task = kSam239Gank;
    m1.subtasks[0] = kSam239Approach;
    m1.subtasks[1] = kSam239Strike;
    m1.nsub = 2;
    d.AddMethod(m1);
    return d;
  }

public:
  bool OnLoad() {
    InitScorer();
    Log::Info("sam239 utility loaded");
    return true;
  }

  void OnUnload() { Config::Save("sam239"); }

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
    decide::PerceiveCtx<Sam239Brain> pc(brain_, now);
    decide::ObserveFoes(pc, me, Distance{kSam239Radius});
    pc.Publish<decide::SelfHp>(me.HealthPct(), 1.0f, 0.5f);
    pc.Publish<decide::SelfMana>(me.Mana().ValueOr(0.0f), 1.0f, 0.5f);
    if (const auto here = me.Pos())
      pc.Publish<decide::SelfPos>(here.Value(), 1.0f, 0.5f);
    if (auto ab = me.FindAbility(
            [](const CAbility &a) noexcept { return a.IsReady(); })) {
      pc.Publish<decide::CanCast>(ab.Value(), 1.0f, 0.5f);
    }

    // 2. Решение: факты -> заявки. Мира и вербов здесь нет по типу.
    orders_.Clear();
    decide::DecideCtx<Sam239Brain> dc(brain_, now, orders_);
    const auto foe = dc.Get<decide::NearestFoe>();
    const float hp = dc.Get<decide::SelfHp>().ValueOr(1.0f);
    const float threat = dc.Get<decide::Threat>().ValueOr(0.0f);
    const auto can_ab = dc.Get<decide::CanCast>();
    const bool can = can_ab.HasValue();
    const float dist =
        foe.HasValue() ? foe.Value().dist : kSam239Radius;

    utility::UtilOption opts[3]{};
    opts[0].action = static_cast<uint64_t>(Sam239Act::Retreat);
    opts[0].feats[0] = hp < kSam239RetreatHp ? 1.0f : 0.0f;
    opts[0].feats[1] = 1.0f - hp;
    opts[1].action = static_cast<uint64_t>(Sam239Act::Cast);
    opts[1].feats[0] =
        (can && threat > kSam239CastThreat) ? 1.0f : 0.0f;
    opts[1].feats[1] = threat;
    opts[2].action = static_cast<uint64_t>(Sam239Act::Attack);
    opts[2].feats[0] = threat > kSam239AttackThreat ? 0.9f : 0.0f;
    opts[2].feats[1] = threat;
    utility::UtilScored sc[3]{};
    utility::ScoreOptions(scorer_, opts, sc, 3);
    utility::NormalizeMinMax(sc, sc + 3);
    utility::UtilChooseCfg cfg{};
    cfg.min_score = kSam239MinScore;
    cfg.current = current_;
    cfg.hysteresis = kSam239Hysteresis;
    const utility::UtilPick pick =
        utility::ChooseUtil(sc, sc + 3, cfg);
    last_pick_ = pick;
    if (!pick.has || !foe.HasValue())
      return;
    const Sam239Act act = static_cast<Sam239Act>(pick.action);
    const auto my_pos = dc.Get<decide::SelfPos>();

    if (act == Sam239Act::Retreat && my_pos.HasValue()) {
      const Vector here = my_pos.ValueOr(Vector{});
      const Vector danger = foe.Value().pos;
      decide::Order o{};
      o.kind = decide::Order::Kind::Move;
      o.point = Vector{here.x * 2.0f - danger.x,
                       here.y * 2.0f - danger.y, here.z};
      o.reason = pick.action;
      current_ = pick.action;
      dc.Propose(o);
    } else if (act == Sam239Act::Cast && can_ab.HasValue()) {
      // GOAP-план каста из битов мира; исполняется первый шаг.
      uint32_t init = 0;
      if (dist < kSam239NearDist)
        init |= kSam239Near;
      if (can)
        init |= kSam239Can;
      utility::GoapCfg gcfg{};
      last_goap_ = utility::PlanGoap(init, kSam239Hit, kSam239Hit,
                                     CastDomain(), gcfg);
      decide::Order o{};
      o.reason = pick.action;
      if (last_goap_.nsteps > 0 && last_goap_.steps[0] == 12) {
        o.kind = decide::Order::Kind::Cast;
        o.target = foe.Value().foe;
        o.ability = can_ab.Value().Id();
      } else if (last_goap_.nsteps > 0) {
        o.kind = decide::Order::Kind::Move;
        o.point = foe.Value().pos;
      } else {
        // План пуст (нет применимого шага): прямой приказ вместо простоя.
        o.kind = decide::Order::Kind::Attack;
        o.target = foe.Value().foe;
      }
      if (o.kind != decide::Order::Kind::None) {
        current_ = pick.action;
        dc.Propose(o);
      }
    } else if (act == Sam239Act::Attack) {
      // HTN-ганк из фактов доски; исполняется первый невыполненный шаг:
      // ведущий Approach при уже занятой позиции пропускается, иначе
      // Disable/Strike были бы недостижимы (план всегда начинается с
      // Approach без предусловий).
      utility::HtnState ws{};
      if (dist < kSam239NearDist)
        ws.facts |= kSam239Near;
      ws.mana = dc.Get<decide::SelfMana>().ValueOr(0.0f);
      utility::HtnCfg hcfg{};
      last_htn_ = utility::DecomposeHtn(kSam239Gank, ws, GankDomain(),
                                        hcfg);
      decide::Order o{};
      o.reason = pick.action;
      if (last_htn_.complete && last_htn_.nsteps > 0) {
        uint32_t exec_at = 0;
        const bool is_near = (ws.facts & kSam239Near) != 0;
        while (exec_at < last_htn_.nsteps &&
               last_htn_.steps[exec_at] == kSam239Approach && is_near)
          ++exec_at;
        const uint64_t first = exec_at < last_htn_.nsteps
                                   ? last_htn_.steps[exec_at]
                                   : kSam239Strike;
        if (first == kSam239Disable && can_ab.HasValue()) {
          o.kind = decide::Order::Kind::Cast;
          o.target = foe.Value().foe;
          o.ability = can_ab.Value().Id();
        } else if (first == kSam239Strike) {
          o.kind = decide::Order::Kind::Attack;
          o.target = foe.Value().foe;
        } else {
          o.kind = decide::Order::Kind::Move;
          o.point = foe.Value().pos;
        }
      } else {
        o.kind = decide::Order::Kind::Attack;
        o.target = foe.Value().foe;
      }
      if (o.kind != decide::Order::Kind::None) {
        current_ = pick.action;
        dc.Propose(o);
      }
    }

    // 3. Ордера: заявки -> вербы. Единственная точка выхода в игру.
    // last_pick_/last_goap_/last_htn_ остаются для инспектора (I-27).
    decide::Flush(orders_, [&](const decide::Order &o) noexcept {
      EmitOrder(o, me);
    });
  }
};

DOTA_SCRIPT(Sam239Utility)
