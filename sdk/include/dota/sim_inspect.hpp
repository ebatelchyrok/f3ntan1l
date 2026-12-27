#pragma once

// SAM-234 [plan v3 W-15; В6-5]: инспектор ветвей поиска.
//
// Read-only вид дерева последнего поиска: варианты (хеш плана), значения
// (mean/worst/chance/unknown из Outcome), причина выбора (BranchVerdict:
// победа, уточнение, очередь, скоринг, отсечение грубым проходом, дубликат
// плана, визит не дошёл). Подключение к отладчику/рисованию — через эти
// данные: оверлей
// рисует призраки лучшей ветви, лог — BranchVerdictName; новых вербов и
// бампа ABI нет (AGENTS.md §4: ABI только через X-таблицу).
//
// Значения берутся из SearchState как есть: mean — из coarse-таблицы всегда;
// worst/chance/unknown/samples — из таблицы дедупликации (только движковые
// политики врага при runs == 1) либо из итога победителя; у не дедупли-
// цированных проигравших — нули кроме mean. Не-дедуплицированные повторы
// одного плана показывают один и тот же Winner-вердикт на каждом повторе.
//
// shortcut: инспектор — срез состояния, живёт пока жив SearchState; union
// истории тиков нет (апгрейд — рекордер W-15: «сохранить ветвь в файл»);
// Ghost<T>-оверлей рисует отладчик по BranchTree, файловый рекордер ветви
// в объём SAM-234 не входит.
//
// Zero-Hardcode, Dual-Backend, COFF-чистота (AGENTS.md §2-3): только Handle,
// типизированные enum-ID, Duration, хеши планов; без исключений/RTTI/
// STL-контейнеров, без статики, всё noexcept. Макросов нет (AGENTS.md §5).
// Все функции ниже — с 4-полевым doc-блоком (гейт tools/api_docs.py).

#include "dota/sim_search.hpp"

#include <string_view>

namespace dota::sim {

// What: причина выбора ветви в дереве поиска (W-15): победа, уточнение на
// refine-точности, очередь уточнения, скоринг (при refine_top == 0 — сразу
// на refine-точности), отсечение грубым проходом (в refine-набор не вошла),
// дубликат плана (дедупликация свела его к первому вхождению), визит не
// дошёл.
// Low-level: plain enum, ни во что не lowers.
// Cost: ноль; без аллокаций и локов.
// Thread: any.
enum class BranchVerdict : uint8_t {
  Winner = 0,
  Refined = 1,
  QueuedForRefine = 2,
  Scored = 3,
  CutByCoarse = 4,
  Unvisited = 5,
  Duplicate = 6
};

// What: имя причины для лога и оверлея отладчика (W-15).
// Low-level: таблица литералов, ни во что не lowers.
// Cost: ноль; без аллокаций и локов.
// Thread: any.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — ноль; без аллокаций и локов.
// Source: —
// Since: —
constexpr std::string_view BranchVerdictName(BranchVerdict v) noexcept {
  switch (v) {
  case BranchVerdict::Winner:
    return "winner";
  case BranchVerdict::Refined:
    return "refined";
  case BranchVerdict::QueuedForRefine:
    return "queued_for_refine";
  case BranchVerdict::Scored:
    return "scored";
  case BranchVerdict::CutByCoarse:
    return "cut_by_coarse";
  case BranchVerdict::Unvisited:
    return "unvisited";
  case BranchVerdict::Duplicate:
    return "duplicate";
  }
  return "?";
}

// What: вид одной ветви дерева (W-15): хеш плана, значения оценки, причина.
// Low-level: plain data, ни во что не lowers.
// Cost: ноль; без аллокаций и локов.
// Thread: any.
struct BranchView {
  uint64_t plan_hash = 0u;
  float mean = 0.0f;
  float worst = 0.0f;
  float chance = 0.0f;
  float unknown_share = 0.0f;
  uint32_t samples = 0u;
  BranchVerdict verdict = BranchVerdict::Unvisited;
};

// What: дерево последнего поиска (W-15): вид на каждую комбинацию, число
// отсечённых грубым проходом, хеш ветви-победителя. Пустое дерево при
// нуле комбинаций — но победитель recheck (W-10) всё равно виден.
// Low-level: plain data, ни во что не lowers.
// Cost: ноль; без аллокаций и локов.
// Thread: any.
struct BranchTree {
  BranchView nodes[kMaxCandidates]{};
  uint32_t count = 0u;
  uint32_t cut = 0u;
  uint64_t best_hash = 0u;
  bool has_best = false;
};

// What: срез дерева поиска: варианты, значения, причины выбора (W-15).
// Read-only: состояние не меняется, вербов нет, аллокаций нет.
// Low-level: ComboPlan/PlanHash + сканы таблиц состояния, вербов нет.
// Cost: O(комбинаций x (план + refine-набор + dedupe-таблица + дубликаты)),
// без аллокаций и локов.
// Thread: owning thread поиска (SearchState — не shared).
// Unit: —
// Thread level: Any
// Phase: —
// Price: Costly — O(комбинаций x (план + refine-набор + dedupe-таблица + дубликаты)), без аллокаций и локов.
// Source: —
// Since: —
inline BranchTree InspectSearch(const SearchState& st) noexcept {
  BranchTree t{};
  t.has_best = st.best.has_plan;
  t.best_hash = st.best.best_hash;
  const uint64_t best_key =
      st.best.has_plan ? detail::PlanHash(st.best.plan) : 0u;
  uint32_t combos = st.combos;
  if (combos > kMaxCandidates)
    combos = kMaxCandidates;
  t.count = combos;
  for (uint32_t j = 0u; j < combos; ++j) {
    Plan plan{};
    detail::ComboPlan(st.own, st.options, st.own_count, j, plan);
    const uint64_t key = detail::PlanHash(plan);
    BranchView v{};
    v.plan_hash = key;
    v.mean = st.coarse[j];
    for (uint32_t k = 0u; k < st.seen_count; ++k) {
      if (st.seen_key[k] == key) {
        v.worst = st.seen_out[k].worst;
        v.chance = st.seen_out[k].chance;
        v.unknown_share = st.seen_out[k].unknown_share;
        v.samples = st.seen_out[k].samples;
        break;
      }
    }
    bool in_refine = false;
    bool refine_done = false;
    for (uint32_t k = 0u; k < st.refine_total; ++k) {
      if (st.refine_idx[k] == j) {
        in_refine = true;
        refine_done = (k < st.refine_done);
        break;
      }
    }
    // Дедупликация как в SearchStep: runs == 1 и движковая политика врага.
    const uint32_t runs = detail::RunCount(st.cfg);
    const bool dedupe = runs == 1u &&
                        (st.cfg.enemy.policy == EnemyPolicy::Passive ||
                         st.cfg.enemy.policy == EnemyPolicy::Likely ||
                         st.cfg.enemy.policy == EnemyPolicy::Worst);
    bool duplicate = false;
    if (dedupe && j > 0u) {
      for (uint32_t i = 0u; i < j; ++i) {
        if (t.nodes[i].plan_hash == key) {
          duplicate = true;
          break;
        }
      }
    }
    bool visited = st.refining;  // refine-набор строится после полного прохода
    if (!visited && st.combos > 0u) {
      for (uint32_t k = 0u; k < st.cursor; ++k) {
        if ((st.scan_origin + k) % st.combos == j) {
          visited = true;
          break;
        }
      }
    }
    if (duplicate) {
      v.verdict = BranchVerdict::Duplicate;
    } else if (st.best.has_plan && key == best_key) {
      v.verdict = BranchVerdict::Winner;
      v.mean = st.best.outcome.mean;
      v.worst = st.best.outcome.worst;
      v.chance = st.best.outcome.chance;
      v.unknown_share = st.best.outcome.unknown_share;
      v.samples = st.best.outcome.samples;
    } else if (!visited) {
      v.verdict = BranchVerdict::Unvisited;
    } else if (in_refine) {
      v.verdict =
          refine_done ? BranchVerdict::Refined : BranchVerdict::QueuedForRefine;
    } else if (st.refining && st.cfg.refine_top != 0u) {
      v.verdict = BranchVerdict::CutByCoarse;
      ++t.cut;
    } else {
      v.verdict = BranchVerdict::Scored;
    }
    t.nodes[j] = v;
  }
  return t;
}

// What: вид ветви по хешу плана; nullptr — такого варианта в дереве нет.
// Low-level: линейный скан видов, вербов нет.
// Cost: O(ветвей дерева), без аллокаций и локов.
// Thread: any.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — O(ветвей дерева), без аллокаций и локов.
// Source: —
// Since: —
inline const BranchView* FindBranch(const BranchTree& tree, uint64_t plan_hash) noexcept {
  for (uint32_t i = 0u; i < tree.count; ++i) {
    if (tree.nodes[i].plan_hash == plan_hash)
      return &tree.nodes[i];
  }
  return nullptr;
}

static_assert(std::is_trivially_copyable_v<dota::sim::BranchView>,
              "sim_inspect::BranchView must stay trivially copyable (AGENTS.md p.4)");
static_assert(std::is_trivially_copyable_v<dota::sim::BranchTree>,
              "sim_inspect::BranchTree must stay trivially copyable (AGENTS.md p.4)");

}  // namespace dota::sim
