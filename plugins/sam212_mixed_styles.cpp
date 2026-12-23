// SAM-212 (plan_v3 B3-17, Y-25): смешанный плагин — автомат + дерево + правила.
//
// До: один большой OnTick с флагами и таймерами, где режимы и реакции
// перемешаны. После: Chart (Farm/Fight/Retreat) держит Tree (бой) как лист
// активного состояния, On-сторона сведена к опросу фактов, правила
// (dota::mind) стреляют только на фронте. Каждая часть видна в одном
// инспекторе: Snapshot() отдаёт styles::StyleNode трёх форм — вложенность
// (Chart → Tree, Chart → Rules) читается без погружения в рантаймы.
//
// Ноль строк-имён игры, ноль смещений, ноль std-контейнеров, ноль вербов
// хоста в логике (только кирпичи + styles); выгрузка уносит POD-рантайм.

#include <dota/omni.hpp>

#include <fn/bt.hpp>
#include <fn/chart.hpp>
#include <fn/type_hash.hpp>

using namespace dota;

namespace {

// Теги — имена в трассах, без строк (fn::TypeId).
struct Root212 {};
struct Farm212 {};
struct Fight212 {};
struct Retreat212 {};
struct EvSee212 {};
struct EvLowHp212 {};
struct Tree212 {};
struct LeafOk212 {};

// What: лист боя (успех сразу; приказ ушёл бы глаголом на GameCtx).
// Low-level: константа, без вербов.
// Cost: нет.
// Thread: игровой тик.
fn::BrickStatus OkLeaf212(void * /*ctx*/, float /*now*/, float /*dt*/) noexcept {
  return fn::BrickStatus::Success;
}

static constexpr fn::chart::StateDesc kBrainStates[] = {
    {.type = fn::TypeId<Root212>(), .parent = -1, .initial = 1},
    {.type = fn::TypeId<Farm212>(), .parent = 0},
    {.type = fn::TypeId<Fight212>(), .parent = 0},
    {.type = fn::TypeId<Retreat212>(), .parent = 0},
};

static constexpr fn::chart::TransDesc kBrainTrans[] = {
    {.from = 1, .to = 2, .event = fn::TypeId<EvSee212>()},
    {.from = 2, .to = 3, .event = fn::TypeId<EvLowHp212>()},
    {.from = 3, .to = 1, .event = fn::TypeId<EvSee212>()},
};

static constexpr fn::bt::NodeDesc kFightTree[] = {
    {.kind = fn::bt::Kind::Sequence,
     .key = fn::TypeId<Tree212>(),
     .first_child = 1,
     .child_count = 2},
    {.kind = fn::bt::Kind::Leaf,
     .key = fn::TypeId<LeafOk212>(),
     .leaf = OkLeaf212},
    {.kind = fn::bt::Kind::Leaf,
     .key = fn::TypeId<LeafOk212>(),
     .leaf = OkLeaf212},
};

} // namespace

class Sam212MixedStyles {
  fn::chart::Chart brain_{kBrainStates, 4, kBrainTrans, 3,
                          dota::Hash64Str("sam212.brain")};
  fn::bt::Tree fight_{kFightTree, 3, dota::Hash64Str("sam212.fight")};
  dota::mind::RuleSet<8, 8, 2> rules_{dota::Hash64Str("sam212.rules")};
  bool armed_ = false;
  uint32_t tick_ = 0;
  int fires_ = 0;
  // Строк в общем инспекторе ровно 3 (Chart, Tree, Rules) — именованная
  // константа вместо магического числа (AGENTS.md §2).
  static constexpr size_t kSnapshotRows = 3;
  styles::StyleNode snapshot_[kSnapshotRows]{};

  void Snapshot() noexcept {
    snapshot_[0] =
        styles::StyleNodeOf(dota::Hash64Str("sam212.brain"),
                            styles::Style::Chart, brain_.Trace());
    snapshot_[1] =
        styles::StyleNodeOf(dota::Hash64Str("sam212.fight"),
                            styles::Style::Tree, fight_.Trace());
    snapshot_[2] =
        styles::StyleNodeOf(dota::Hash64Str("sam212.rules"),
                            styles::Style::Rules, rules_.Trace());
  }

public:
  bool OnLoad() {
    const dota::mind::RuleCond in_fight[] = {
      dota::mind::When(dota::Hash("enemy_visible"))};
    if (!brain_.Validate() || !fight_.Validate() ||
        !rules_.DeclareFact("enemy_visible") ||
        !rules_.AddRule("go_hex", in_fight, 10))
      return false;
    brain_.Reset(nullptr, 0.0f);
    armed_ = true;
    Snapshot();
    return true;
  }

  void OnUnload() {
    // Останавливать нечего: Chart/Tree/RuleSet держат только POD-рантайм
    // без подписок хоста; выгрузка уносит экземпляр целиком. (StopFields
    // обслуживает только владеющие поля Script/UnitScripts/Every/Watch —
    // их здесь нет.)
    armed_ = false;
  }

  void OnUpdate() {
    if (!armed_)
      return;
    ++tick_;
    // Демо-маршрут вложенности: тик 3k+1 — видим врага (Farm→Fight),
    // тик 3k+2 — просели (Fight→Retreat), тик 3k — тишина (kNoEvent,
    // стоим). Полный цикл — 6 тиков: Retreat→Farm тоже ждёт EvSee,
    // поэтому Fight держится 1 тик, Retreat — 2, Farm — 3
    // (t1 Fight, t2–t3 Retreat, t4–t6 Farm, t7 снова Fight).
    // Каденс закреплён тестом блока 12 (Ticks + строки инспектора).
    uint64_t ev = fn::chart::kNoEvent;
    if (tick_ % 3 == 1)
      ev = fn::TypeId<EvSee212>();
    else if (tick_ % 3 == 2)
      ev = fn::TypeId<EvLowHp212>();
    brain_.Tick(ev, nullptr, static_cast<float>(tick_) * 0.033f);
    // Узел дерева — лист активного состояния Fight (Y-19: Chart → Tree).
    if (brain_.IsActive(fn::TypeId<Fight212>()))
      fight_.Tick(0, nullptr, static_cast<float>(tick_) * 0.033f, 0.033f);
    // Правила видят тот же факт, что и автомат (Y-19: сигнал/факт — общий).
    rules_.SetFact("enemy_visible",
                   brain_.IsActive(fn::TypeId<Fight212>()));
    fires_ += rules_.Poll([](uint64_t /*id*/, int32_t /*prio*/) {});
    Snapshot();
  }

  // What: строк снимка в общем инспекторе (всегда 3: мозг, бой, правила).
  // Low-level: константа, без вербов.
  // Cost: нет.
  // Thread: любой.
  size_t SnapshotSize() const noexcept { return kSnapshotRows; }

  // What: i-я строка снимка (порядок: Chart, Tree, Rules).
  // Low-level: чтение слота, без вербов.
  // Cost: нет.
  // Thread: owning thread.
  const styles::StyleNode &SnapshotAt(size_t i) const noexcept {
    FN_ASSERT(i < kSnapshotRows, "Sam212MixedStyles::SnapshotAt: индекс вне "
                                 "строк инспектора (Chart, Tree, Rules)");
    return snapshot_[i < kSnapshotRows ? i : 0];
  }

  // What: тиков OnUpdate прошло (каденс демо-маршрута в тестах).
  // Low-level: чтение счётчика, без вербов.
  // Cost: нет.
  // Thread: любой.
  uint32_t Ticks() const noexcept { return tick_; }
};

DOTA_SCRIPT(Sam212MixedStyles)
