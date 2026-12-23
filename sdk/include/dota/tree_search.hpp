#pragma once

// SAM-240 [plan v3 I-12, I-15, I-21; В6-9]: поиск по дереву поверх ветки мира
// (В6-1): MCTS с UCT и minimax/expectiminimax с альфа-бета отсечением.
//
// Оба поиска выбирают лучший совместный план (sim::Plan из комбинаций
// sim::UnitOptions) на тех же входах, что W-09: корень sim::World,
// sim::SearchParams (свои + варианты), sim::SearchConfig (горизонт, бюджеты,
// сид, срок, модель врага, оценка). Порядок перечисления комбинаций и хеш
// планов — те же, что у sim_search (переиспользуются sim::detail::ComboPlan,
// ComboTotal, MixSeed, PlanHash, RunCount).
//
// MCTS: UCT-бандит над руками (рука = совместный план), прокрутка — форк
// корня + план + ответ врага + Advance(горизонт) + ScoreCard. Anytime:
// Step порциями, Best валиден после первой прокрутки. NextTick переносит
// точный кэш оценок (ключи содержат хеш корня и отпечаток конфига),
// статистику рук сбрасывает (средние старого корня новому тику не
// наследуются) — повторный тик досчитывает из кэша, а не ищет с нуля (I-21).
//
// Minimax: итеративное углубление до max_depth, горизонт режется на равные
// срезы (сетка фиксирована глубиной TreeCfg — позиции совпадают между
// итерациями и тиками). MAX — свои комбинации; ответ врага — по EnemyMode:
// Perfect (минимум по сэмплам, fail-hard отсечение и на MIN-, и на
// MAX-уровнях), Random (среднее, expectiminimax без отсечения среднего),
// Model (один ответ по cfg.enemy.policy). Порядок ходов — кэш прошлой
// итерации + киллеры, таблица транспозиций/кэш листьев живёт через NextTick.
//
// shortcut: MCTS — одноуровневый (глубокое дерево — задача Minimax);
// shortcut: ветвление узла капается kMaxTreeBranch первыми комбинациями
// (глубокие пространства — макро-действия и обрезка вариантов автором);
// shortcut: значение — скаляр ScoreCard (GoalFn/chance/worst складывает автор
// весами; ScoreKill/ScoreHpLeft из W-08 — готовые слагаемые);
// shortcut: uct_c по умолчанию под оценки масштаба ~[0,1] (веса ScoreCard —
// дело автора); между тиками точен только кэш (ключи с хешем корня и
// отпечатком конфига), статистика рук сбрасывается;
// shortcut: рабочее множество шире 64 записей кэша перемалывается дольше
// (кольцо вытесняет ранние листья, чанки с малым бюджетом переоценивают их);
// держать чанки побольше или max_depth=1 для широких пространств;
// shortcut: Mcts/Minimax ~11-14 КБ (корень World + таблицы): держать в арене
// ветви, статике или поле плагина, не на глубоком стеке; кадр TreeMaxNode —
// до двух форков World (~16 КБ) на уровень, глубина ≤ kMaxTreeDepth (≤4),
// в худшем случае ~64 КБ стека на итерацию;
// shortcut: deadline_sec работает только при bound-часах (fn::HasClock),
// иначе лимит — max_nodes через счётчик evals.
//
// Zero-Hardcode, Dual-Backend, COFF-чистота (AGENTS.md §2-3): только Handle,
// типизированные enum-ID, Duration, fn::Rng-потоки через сиды; пороги — через
// TreeCfg, без исключений/RTTI/STL-контейнеров, без статики, всё noexcept.
// Макросов нет (AGENTS.md §5). Все функции ниже — с 4-полевым doc-блоком
// (гейт tools/api_docs.py); хелперы — в namespace detail (гейт их не требует).

#include "dota/sim_search.hpp"

#include <bit>
#include <cstdint>
#include <cstring>
#include <type_traits>

namespace dota::tree {

// What: максимум совместных планов, рассматриваемых в одном узле (первые
// по порядку перечисления; остальное режет автор вариантами/макросами).
// Low-level: константа, ни во что не lowers.
// Cost: ноль; без аллокаций и локов.
// Thread: any.
inline constexpr uint32_t kMaxTreeBranch = 16u;

// What: максимум записей кэша оценок одного поиска (кольцо с вытеснением
// старейших; ключи содержат хеш корня — чужие тики не бьются).
// Low-level: константа, ни во что не lowers.
// Cost: ноль; без аллокаций и локов.
// Thread: any.
inline constexpr uint32_t kMaxTreeCache = 64u;

// What: максимум глубины minimax (итеративное углубление 1..max_depth).
// Low-level: константа, ни во что не lowers.
// Cost: ноль; без аллокаций и локов.
// Thread: any.
inline constexpr uint32_t kMaxTreeDepth = 4u;

// What: нет комбинации (сентинел киллеров/выбора; плохих индексов строк
// здесь нет — только индексы комбинаций).
// Low-level: константа, ни во что не lowers.
// Cost: ноль; без аллокаций и локов.
// Thread: any.
inline constexpr uint32_t kNoTreeCombo = 0xFFFFFFFFu;

// What: граница окна поиска (альфа-бета с fail-soft возвратом: границы только
// режут ветви, возвращается незажатый лучший; оценки ScoreCard автора
// обязаны оставаться далеко внутри — иначе их масштаб не под uct/окна).
// Low-level: константа, ни во что не lowers.
// Cost: ноль; без аллокаций и локов.
// Thread: any.
inline constexpr float kTreeInf = 1.0e30f;

// What: константа UCB1 для UCT по умолчанию (корень из 2 — теория бандитов,
// не механика игры; под оценки масштаба ~[0,1]).
// Low-level: константа, ни во что не lowers.
// Cost: ноль; без аллокаций и локов.
// Thread: any.
inline constexpr float kDefaultUctC = 1.41421356f;

// What: режим ответа врага в minimax (переключатель expectiminimax I-12:
// идеальный противник, случайный, по модели автора из cfg.enemy).
// Random/Perfect требуют EnemyPolicy::Sampled с samples > 1, иначе тихо
// вырождаются в один прогон (как Model).
// Low-level: plain enum, ни во что не lowers.
// Cost: ноль; без аллокаций и локов.
// Thread: any.
enum class EnemyMode : uint8_t { Perfect = 0, Random = 1, Model = 2 };

// What: настройка дерева (AGENTS.md §2: механика — только через именованную
// структуру, не литералы в коде): глубина minimax, константа UCT, режим
// врага. Лимиты времени/памяти — из sim::SearchConfig (deadline_sec,
// max_nodes через счётчик evals).
// Low-level: plain data, ни во что не lowers.
// Cost: ноль; без аллокаций и локов.
// Thread: any.
struct TreeCfg {
  uint32_t max_depth = 2u;
  float uct_c = kDefaultUctC;
  EnemyMode enemy_mode = EnemyMode::Model;
};

// What: лучший ответ в любой момент (anytime I-19): валиден после первой
// оценки; evals — число симуляций листьев к этому моменту (кэш-хиты и
// отсечения бесплатно).
// Low-level: plain data, ни во что не lowers.
// Cost: ноль; без аллокаций и локов.
// Thread: any.
struct TreeBest {
  bool has = false;
  sim::Plan plan{};
  float value = 0.0f;
  uint64_t evals = 0u;
};

// What: состояние MCTS (I-12/I-21): копия корня, конфиги, свои (для ответа
// врага в прокрутке), руки (первые комбинации + их PlanHash), статистика
// UCT, кэш оценок, хеш корня, счётчики, лучший ответ, срок. Тривиально
// копируемо.
// Low-level: plain data, ни во что не lowers.
// Cost: ноль; без аллокаций и локов.
// Thread: owning thread (шаги — по одному за раз, без воркеров).
struct Mcts {
  sim::World root{};
  sim::SearchConfig cfg{};
  TreeCfg tcfg{};
  uint32_t own[sim::kMaxOwnUnits]{};
  uint32_t own_count = 0u;
  uint8_t own_team = 0u;
  sim::Plan arms[kMaxTreeBranch]{};
  uint64_t arm_key[kMaxTreeBranch]{};
  float arm_total[kMaxTreeBranch]{};
  uint32_t arm_visits[kMaxTreeBranch]{};
  uint32_t arm_count = 0u;
  uint64_t cache_key[kMaxTreeCache]{};
  float cache_val[kMaxTreeCache]{};
  uint32_t cache_next = 0u;
  uint32_t cache_fill = 0u;
  uint64_t root_hash = 0u;
  uint64_t key_base = 0u;
  uint64_t evals = 0u;
  uint64_t hits = 0u;
  bool has_best = false;
  sim::Plan best_plan{};
  float best_value = 0.0f;
  double deadline_at = 0.0;
  bool started = false;
};

// What: состояние minimax (I-12/I-21): копия корня, конфиги, копии входов,
// число комбинаций (кап ветвью), кэш листьев (таблица транспозиций, живёт
// через NextTick), порядок ходов и киллеры, глубина углубления, лучший
// ответ, счётчики (evals — симуляции, pruned — срезанные сэмплы/ветви,
// hits — попадания кэша), срок. Тривиально копируемо.
// Low-level: plain data, ни во что не lowers.
// Cost: ноль; без аллокаций и локов.
// Thread: owning thread (шаги — по одному за раз, без воркеров).
struct Minimax {
  sim::World root{};
  sim::SearchConfig cfg{};
  TreeCfg tcfg{};
  uint32_t own[sim::kMaxOwnUnits]{};
  uint32_t own_count = 0u;
  uint8_t own_team = 0u;
  sim::UnitOptions options[sim::kMaxOwnUnits]{};
  uint32_t combos = 0u;
  uint64_t cache_key[kMaxTreeCache]{};
  float cache_val[kMaxTreeCache]{};
  uint32_t cache_next = 0u;
  uint32_t cache_fill = 0u;
  float order_val[kMaxTreeBranch]{};
  uint32_t killer[kMaxTreeDepth]{};
  uint64_t root_hash = 0u;
  uint64_t key_base = 0u;
  uint32_t cur_depth = 0u;
  uint32_t depth_done = 0u;
  bool has_best = false;
  sim::Plan best_plan{};
  float best_value = 0.0f;
  uint64_t evals = 0u;
  uint64_t hits = 0u;
  uint64_t pruned = 0u;
  double deadline_at = 0.0;
  bool started = false;
};

namespace detail {

// Один шаг FNV-1a по u64 (ключи кэша/потоки — только семантика, без паддинга).
inline uint64_t TreeMix(uint64_t h, uint64_t v) noexcept {
  h ^= v;
  h *= ::fn::kFnv1a64Prime;
  return h;
}

// Поток сэмплирования узла: (сид, хеш позиции после своего плана, глубина,
// сэмпл). От позиции, не от пути — та же позиция из разных путей делит
// поток (транспозиции I-12 сходятся, а не расходятся).
inline uint64_t TreeStream(uint64_t seed, uint64_t pos, uint32_t depth,
                           uint32_t sample) noexcept {
  uint64_t h = ::fn::kFnv1a64Offset;
  h = TreeMix(h, seed);
  h = TreeMix(h, pos);
  h = TreeMix(h, (static_cast<uint64_t>(depth) << 32) | sample);
  return h;
}

// Бит float для отпечатка конфига (точное равенство битов, не ~=).
inline uint64_t TreeBits(float v) noexcept {
  return static_cast<uint64_t>(std::bit_cast<uint32_t>(v));
}

// Указатель (таблица оценки, хук врага, цель) для отпечатка: то же значение —
// тот же код/данные. Через memcpy — годится и для указателей на функции.
template <typename T>
inline uint64_t TreePtr(uint64_t h, T p) noexcept {
  uintptr_t u = 0u;
  static_assert(sizeof(T) <= sizeof(uintptr_t));
  std::memcpy(&u, &p, sizeof(p));
  return TreeMix(h, static_cast<uint64_t>(u));
}

// Отпечаток всего, что определяет значение листа: сид, горизонт, враг
// (политика, прогоны, тюнинг, хук), карточка оценки, контекст, цель и срез
// (max_depth). Лимиты (max_nodes, срок) и uct_c значений не меняют.
inline uint64_t TreeCfgTag(const sim::SearchConfig &cfg, uint32_t max_depth) noexcept {
  uint64_t h = ::fn::kFnv1a64Offset;
  h = TreeMix(h, cfg.seed);
  h = TreeMix(h, TreeBits(cfg.horizon.seconds));
  h = TreeMix(h, static_cast<uint64_t>(cfg.enemy.policy));
  h = TreeMix(h, cfg.enemy.samples);
  h = TreeMix(h, TreeBits(cfg.enemy.tuning.flee_hp_frac));
  h = TreeMix(h, TreeBits(cfg.enemy.tuning.flee_distance));
  h = TreeMix(h, TreeBits(cfg.enemy.tuning.sample_attack_p));
  h = TreeMix(h, TreeBits(cfg.enemy.tuning.sample_flee_p));
  h = TreePtr(h, cfg.enemy.hook);
  h = TreePtr(h, cfg.enemy.hook_ctx);
  h = TreeMix(h, cfg.scores.count);
  {
    const uint32_t n =
        cfg.scores.count < sim::kMaxScoreTerms ? cfg.scores.count : sim::kMaxScoreTerms;
    for (uint32_t k = 0u; k < n; ++k) {
      h = TreePtr(h, cfg.scores.terms[k].fn);
      h = TreeMix(h, TreeBits(cfg.scores.terms[k].weight));
    }
  }
  h = TreePtr(h, cfg.goal);
  h = TreeMix(h, cfg.ctx.target);
  h = TreeMix(h, cfg.ctx.me);
  h = TreeMix(h, TreeBits(cfg.ctx.target_hp_before));
  h = TreeMix(h, TreeBits(cfg.ctx.anchor.x));
  h = TreeMix(h, TreeBits(cfg.ctx.anchor.y));
  h = TreeMix(h, TreeBits(cfg.ctx.anchor.z));
  h = TreeMix(h, TreeBits(cfg.ctx.anchor_range));
  h = TreeMix(h, cfg.ctx.own_count);
  {
    const uint32_t n =
        cfg.ctx.own_count < sim::kMaxOwnUnits ? cfg.ctx.own_count : sim::kMaxOwnUnits;
    for (uint32_t k = 0u; k < n; ++k)
      h = TreeMix(h, cfg.ctx.own[k]);
  }
  h = TreeMix(h, max_depth);
  return h;
}

// Ключ кэша: (база [хеш корня + отпечаток конфига], позиция × сэмпл,
// глубина). Только хеш позиции после своего плана и сэмпл — без пути
// предков: та же позиция на той же глубине значит тот же сим (сетка срезов
// фиксирована max_depth), и сходящиеся транспозиции делят хит.
inline uint64_t TreeKey(uint64_t base, uint64_t pos, uint32_t depth) noexcept {
  uint64_t h = ::fn::kFnv1a64Offset;
  h = TreeMix(h, base);
  h = TreeMix(h, pos);
  h = TreeMix(h, depth);
  return h;
}

// Попадание кэша: линейный скан до 64 записей (кэш маленький, O(1) по сути).
inline bool TreeCacheHit(const uint64_t *keys, const float *vals, uint32_t fill,
                         uint64_t key, float &out) noexcept {
  const uint32_t n = fill < kMaxTreeCache ? fill : kMaxTreeCache;
  for (uint32_t k = 0u; k < n; ++k) {
    if (keys[k] == key) {
      out = vals[k];
      return true;
    }
  }
  return false;
}

// Запись в кэш: заполнение, затем кольцо с вытеснением старейших.
inline void TreeCacheStore(uint64_t *keys, float *vals, uint32_t &next, uint32_t &fill,
                           uint64_t key, float v) noexcept {
  if (fill < kMaxTreeCache) {
    keys[fill] = key;
    vals[fill] = v;
    ++fill;
    return;
  }
  keys[next] = key;
  vals[next] = v;
  next = (next + 1u) % kMaxTreeCache;
}

// Срез горизонта на уровень: сетка фиксирована max_depth (позиции совпадают
// между итерациями углубления и между тиками с тем же корнем).
inline float TreeSliceSec(const sim::SearchConfig &cfg, uint32_t max_depth) noexcept {
  if (max_depth == 0u)
    return cfg.horizon.seconds;
  return cfg.horizon.seconds / static_cast<float>(max_depth);
}

// Чистый сим листа: позиция после своего плана + ответ врага (поток) +
// срез + оценка. Детерминирован входом (та же позиция/поток — то же значение).
inline float TreeSimLeaf(const sim::World &moved, const uint32_t *own, uint32_t own_count,
                         uint8_t own_team, const sim::SearchConfig &cfg, uint64_t stream,
                         float slice_sec) noexcept {
  sim::World b = moved.Fork();
  sim::ApplyEnemyBehavior(b, own, own_count, own_team, cfg.enemy, stream);
  b.Advance(Duration{slice_sec});
  return cfg.scores.Evaluate(b, cfg.ctx);
}

// MAX-узел minimax: перебор своих комбинаций в порядке (киллер, история),
// ответ врага по режиму; fail-hard отсечение обновляет киллера и счётчик
// pruned. done_all — ложь, если бюджет/срок оборвали перебор (частичная
// итерация: готовые комбинации учтены, остальные пропускаются).
inline float TreeMaxNode(Minimax &st, const sim::World &w, uint32_t depth, float alpha,
                         float beta, float slice_sec, uint32_t &budget,
                         bool &stop, bool &done_all) noexcept {
  done_all = true;
  if (stop || depth == 0u || depth > kMaxTreeDepth || st.combos == 0u) {
    done_all = false;
    return 0.0f;
  }
  const uint32_t n = st.combos < kMaxTreeBranch ? st.combos : kMaxTreeBranch;
  // Порядок: киллер глубины первым, остальные — по истории (прошлая итерация).
  uint32_t order[kMaxTreeBranch]{};
  uint32_t m = 0u;
  const uint32_t kill = st.killer[depth - 1u];
  if (kill < n)
    order[m++] = kill;
  for (uint32_t c = 0u; c < n; ++c) {
    if (c == kill)
      continue;
    uint32_t at = m;
    while (at > (kill < n ? 1u : 0u) && st.order_val[order[at - 1u]] < st.order_val[c])
      --at;
    for (uint32_t t = m; t > at; --t)
      order[t] = order[t - 1u];
    order[at] = c;
    ++m;
  }
  const bool is_root = (depth == st.cur_depth);
  const uint32_t runs_all = sim::detail::RunCount(st.cfg);
  const uint32_t runs = (st.tcfg.enemy_mode == EnemyMode::Model || runs_all < 1u) ? 1u : runs_all;
  float best = -kTreeInf;
  for (uint32_t oi = 0u; oi < n; ++oi) {
    // Частичные комбинации накапливаются через кэш между чанками (done < runs
    // пропускается без обновления корня), поэтому стартовать можно при любом
    // ненулевом бюджете: guard budget < runs вешал чанкованный while без
    // прогресса. Безопасность трат — на проверках budget == 0/evals внутри
    // циклов сэмплов и безусловном декременте только при budget >= 1.
    if (stop || budget == 0u || st.evals >= st.cfg.max_nodes) {
      done_all = false;
      break;
    }
    if (st.deadline_at > 0.0 && ::fn::HasClock() && ::fn::NowSeconds() >= st.deadline_at) {
      stop = true;
      done_all = false;
      break;
    }
    const uint32_t c = order[oi];
    sim::Plan plan{};
    sim::detail::ComboPlan(st.own, st.options, st.own_count, c, plan);
    sim::World moved = w.Fork();
    sim::ApplyPlan(moved, plan);
    const uint64_t h1 = moved.Hash();
    float v = 0.0f;
    uint32_t done = 0u;
    if (st.tcfg.enemy_mode == EnemyMode::Random) {
      float sum = 0.0f;
      for (uint32_t s = 0u; s < runs; ++s) {
        if (stop || budget == 0u || st.evals >= st.cfg.max_nodes)
          break;
        const uint64_t stream = TreeStream(st.cfg.seed, h1, depth, s);
        const uint64_t key = TreeKey(st.key_base, TreeMix(h1, s), depth);
        float cv = 0.0f;
        if (TreeCacheHit(st.cache_key, st.cache_val, st.cache_fill, key, cv)) {
          ++st.hits;
        } else {
          if (st.deadline_at > 0.0 && ::fn::HasClock() &&
              ::fn::NowSeconds() >= st.deadline_at) {
            stop = true;
            break;
          }
          if (depth <= 1u) {
            cv = TreeSimLeaf(moved, st.own, st.own_count, st.own_team, st.cfg,
                             stream, slice_sec);
            TreeCacheStore(st.cache_key, st.cache_val, st.cache_next, st.cache_fill, key, cv);
            --budget;
            ++st.evals;
          } else {
            sim::World g = moved.Fork();
            sim::ApplyEnemyBehavior(g, st.own, st.own_count, st.own_team, st.cfg.enemy, stream);
            g.Advance(Duration{slice_sec});
            bool child_done = true;
            cv = TreeMaxNode(st, g, depth - 1u, alpha, beta, slice_sec, budget, stop,
                             child_done);
            if (!child_done)
              break;
          }
        }
        sum += cv;
        ++done;
      }
      if (done < runs) {
        done_all = false;
        continue;
      }
      v = sum / static_cast<float>(runs);
    } else if (st.tcfg.enemy_mode == EnemyMode::Perfect) {
      float cur = kTreeInf;
      bool cut = false;
      for (uint32_t s = 0u; s < runs; ++s) {
        if (stop || budget == 0u || st.evals >= st.cfg.max_nodes || cur <= alpha)
          break;
        const uint64_t stream = TreeStream(st.cfg.seed, h1, depth, s);
        const uint64_t key = TreeKey(st.key_base, TreeMix(h1, s), depth);
        float cv = 0.0f;
        if (TreeCacheHit(st.cache_key, st.cache_val, st.cache_fill, key, cv)) {
          ++st.hits;
        } else {
          if (st.deadline_at > 0.0 && ::fn::HasClock() &&
              ::fn::NowSeconds() >= st.deadline_at) {
            stop = true;
            break;
          }
          if (depth <= 1u) {
            cv = TreeSimLeaf(moved, st.own, st.own_count, st.own_team, st.cfg,
                             stream, slice_sec);
            TreeCacheStore(st.cache_key, st.cache_val, st.cache_next, st.cache_fill, key, cv);
            --budget;
            ++st.evals;
          } else {
            sim::World g = moved.Fork();
            sim::ApplyEnemyBehavior(g, st.own, st.own_count, st.own_team, st.cfg.enemy, stream);
            g.Advance(Duration{slice_sec});
            const float child_beta = cur < beta ? cur : beta;
            bool child_done = true;
            cv = TreeMaxNode(st, g, depth - 1u, alpha, child_beta, slice_sec, budget,
                             stop, child_done);
            if (!child_done)
              break;
          }
        }
        if (cv < cur)
          cur = cv;
        ++done;
        if (cur <= alpha) {
          cut = true;
          st.pruned += (runs - s - 1u);
          break;
        }
      }
      if (done == 0u) {
        done_all = false;
        continue;
      }
      if (done < runs && !cut) {
        done_all = false;
        continue;
      }
      v = cur;
    } else {
      const uint64_t stream = TreeStream(st.cfg.seed, h1, depth, 0u);
      const uint64_t key = TreeKey(st.key_base, TreeMix(h1, 0u), depth);
      float cv = 0.0f;
      if (TreeCacheHit(st.cache_key, st.cache_val, st.cache_fill, key, cv)) {
        ++st.hits;
      } else {
        if (depth <= 1u) {
          cv = TreeSimLeaf(moved, st.own, st.own_count, st.own_team, st.cfg,
                           stream, slice_sec);
          TreeCacheStore(st.cache_key, st.cache_val, st.cache_next, st.cache_fill, key, cv);
          --budget;
          ++st.evals;
        } else {
          sim::World g = moved.Fork();
          sim::ApplyEnemyBehavior(g, st.own, st.own_count, st.own_team, st.cfg.enemy, stream);
          g.Advance(Duration{slice_sec});
          bool child_done = true;
          cv = TreeMaxNode(st, g, depth - 1u, alpha, beta, slice_sec, budget, stop,
                           child_done);
          if (!child_done) {
            done_all = false;
            break;
          }
        }
      }
      done = 1u;
      v = cv;
    }
    if (is_root) {
      if (!st.has_best || v > st.best_value) {
        st.has_best = true;
        st.best_plan = plan;
        st.best_value = v;
      }
      st.order_val[c] = v;
    }
    if (v > best)
      best = v;
    if (v >= beta) {
      st.killer[depth - 1u] = c;
      ++st.pruned;
      break;
    }
    if (v > alpha)
      alpha = v;
  }
  return best;
}

} // namespace detail

// Пустая forward-declaration для tools/api_docs.py: его парсер не снимает
// mid-file namespace на голом } (приём из sim_search.hpp: struct с ;
// роняет глубину и выводит detail из стека). Рантайма нет.
struct TreeSearchDetailSync;

// What: стартует MCTS на копии корня (I-12): руки — первые комбинации
// перечисления (кап kMaxTreeBranch), статистика нулевая, кэш пуст, срок —
// по часам (нет часов — только max_nodes через счётчик evals).
// Low-level: копии + ComboTotal/ComboPlan/PlanHash, вербов нет.
// Cost: копия корня (8 КиБ) + O(ветви), без аллокаций и локов.
// Thread: owning thread.
inline Mcts InitMcts(const sim::World &root, const sim::SearchParams &p,
                     const sim::SearchConfig &cfg, const TreeCfg &tcfg) noexcept {
  Mcts st{};
  st.root = root;
  st.cfg = cfg;
  st.tcfg = tcfg;
  // Клемп uct_c: неположительный/NaN/inf вешает насыщенный while (UCB с c<=0
  // не берёт отстающую руку, а возврат true ждёт её визита).
  if (!(st.tcfg.uct_c > 0.0f) || !(st.tcfg.uct_c < kTreeInf))
    st.tcfg.uct_c = kDefaultUctC;
  if (p.own_count > 0u && p.own_count <= sim::kMaxOwnUnits && p.own != nullptr &&
      p.options != nullptr) {
    st.own_count = p.own_count;
    st.own_team = p.own_team;
    for (uint32_t u = 0u; u < p.own_count; ++u)
      st.own[u] = p.own[u];
    const uint32_t full = sim::detail::ComboTotal(p.options, p.own_count, sim::kMaxCandidates);
    const uint32_t take = full < kMaxTreeBranch ? full : kMaxTreeBranch;
    st.arm_count = take;
    for (uint32_t j = 0u; j < take; ++j) {
      sim::detail::ComboPlan(p.own, p.options, p.own_count, j, st.arms[j]);
      st.arm_key[j] = sim::detail::PlanHash(st.arms[j]);
    }
  }
  st.root_hash = root.Hash();
  st.key_base = detail::TreeMix(st.root_hash, detail::TreeCfgTag(st.cfg, st.tcfg.max_depth));
  if (cfg.deadline_sec > 0.0 && ::fn::HasClock())
    st.deadline_at = ::fn::NowSeconds() + cfg.deadline_sec;
  st.started = true;
  return st;
}

// What: порция прокруток MCTS (I-12/I-19): выбор руки по UCT (невиданные —
// первыми по порядку), сэмпл — детерминированный цикл visits % runs
// (Perfect — все сэмплы за визит, в статистику идёт минимум); повторная
// оценка — из кэша (счётчик hits, бюджет визита тратится); Best обновляется
// строгим максимумом (равенство — первому). Итог — true, пока есть фронт
// (конвенция sim_search): шаг выполнил хотя бы один визит, остался запас
// max_nodes/срок, и либо evals вырос, либо в тике остались руки без визитов
// (статистика тика ещё строится из хитов); насыщенный кэш при покрытых
// руках — ложь, и чанкованный while завершается.
// Low-level: Fork/ApplyPlan/ApplyEnemyBehavior/Advance + ScoreCard, вербов нет.
// Cost: O(budget x (строки + strikes)) на промахах кэша, без аллокаций и локов.
// Thread: owning thread (Reflex-контекст не блокируется: шаг ограничен).
inline bool MctsStep(Mcts &st, uint32_t budget_nodes) noexcept {
  if (!st.started || st.arm_count == 0u || st.cfg.max_nodes == 0u)
    return false;
  if (st.deadline_at > 0.0 && ::fn::HasClock() && ::fn::NowSeconds() >= st.deadline_at)
    return false;
  // Реклемп публичной мутации tcfg (как max_depth в MinimaxStep).
  if (!(st.tcfg.uct_c > 0.0f) || !(st.tcfg.uct_c < kTreeInf))
    st.tcfg.uct_c = kDefaultUctC;
  st.key_base = detail::TreeMix(st.root_hash, detail::TreeCfgTag(st.cfg, st.tcfg.max_depth));
  const uint32_t runs_all = sim::detail::RunCount(st.cfg);
  const uint32_t runs =
      (st.tcfg.enemy_mode == EnemyMode::Model || runs_all < 1u) ? 1u : runs_all;
  const float slice_sec = st.cfg.horizon.seconds;
  const uint32_t cost =
      (st.tcfg.enemy_mode == EnemyMode::Perfect && runs > 1u) ? runs : 1u;
  uint32_t budget = budget_nodes;
  bool did_visit = false;
  const uint64_t evals_before = st.evals;
  while (budget >= cost && st.evals < st.cfg.max_nodes) {
    if (st.deadline_at > 0.0 && ::fn::HasClock() && ::fn::NowSeconds() >= st.deadline_at)
      break;
    // UCT-выбор: невиданные руки — первыми, иначе максимум mean + c·sqrt(ln N/n).
    uint32_t pick = 0u;
    uint64_t total = 0u;
    for (uint32_t k = 0u; k < st.arm_count; ++k)
      total += st.arm_visits[k];
    bool unvisited = false;
    for (uint32_t k = 0u; k < st.arm_count; ++k) {
      if (st.arm_visits[k] == 0u) {
        pick = k;
        unvisited = true;
        break;
      }
    }
    if (!unvisited) {
      float best_ucb = 0.0f;
      bool first = true;
      const float log_n = ::fn::Log(static_cast<float>(total));
      for (uint32_t k = 0u; k < st.arm_count; ++k) {
        const float mean = st.arm_total[k] / static_cast<float>(st.arm_visits[k]);
        const float ucb =
            mean + st.tcfg.uct_c * ::fn::Sqrt(log_n / static_cast<float>(st.arm_visits[k]));
        if (first || ucb > best_ucb) {
          best_ucb = ucb;
          pick = k;
          first = false;
        }
      }
    }
    // Позиция после своего плана: один форк на визит; потоки сэмплов и ключи —
    // от неё (транспозиции рук, сошедшихся в одну позицию, делят поток и хит).
    sim::World moved = st.root.Fork();
    sim::ApplyPlan(moved, st.arms[pick]);
    const uint64_t h1 = moved.Hash();
    const uint64_t path = detail::TreeMix(::fn::kFnv1a64Offset, h1);
    float v = 0.0f;
    if (st.tcfg.enemy_mode == EnemyMode::Perfect && runs > 1u) {
      // Визит атомарен (как runs в sim_search): сначала считаем промахи —
      // не хватает запаса max_nodes, визит пропускается целиком без
      // частичного прогресса и overshoot.
      uint32_t need = 0u;
      for (uint32_t s = 0u; s < runs; ++s) {
        const uint64_t key =
            detail::TreeKey(st.key_base, detail::TreeMix(path, s), 1u);
        float probe = 0.0f;
        if (!detail::TreeCacheHit(st.cache_key, st.cache_val, st.cache_fill, key, probe))
          ++need;
      }
      if (st.evals + need > st.cfg.max_nodes)
        break;
      float cur = kTreeInf;
      uint32_t done = 0u;
      for (uint32_t s = 0u; s < runs; ++s) {
        const uint64_t stream = detail::TreeStream(st.cfg.seed, h1, 1u, s);
        const uint64_t key = detail::TreeKey(st.key_base, detail::TreeMix(path, s), 1u);
        float cv = 0.0f;
        if (detail::TreeCacheHit(st.cache_key, st.cache_val, st.cache_fill, key, cv)) {
          ++st.hits;
        } else {
          if (st.deadline_at > 0.0 && ::fn::HasClock() &&
              ::fn::NowSeconds() >= st.deadline_at)
            break;
          // Кольцо могло вытеснить хит, посчитанный в need, store-ами ранних
          // сэмплов визита: перепроверяем запас перед каждой симуляцией.
          if (st.evals >= st.cfg.max_nodes)
            break;
          cv = detail::TreeSimLeaf(moved, st.own, st.own_count, st.own_team, st.cfg,
                                   stream, slice_sec);
          detail::TreeCacheStore(st.cache_key, st.cache_val, st.cache_next, st.cache_fill,
                                 key, cv);
          ++st.evals;
        }
        if (cv < cur)
          cur = cv;
        ++done;
      }
      if (done < runs)
        break;
      v = cur;
    } else {
      const uint32_t s = runs > 1u ? st.arm_visits[pick] % runs : 0u;
      const uint64_t stream = detail::TreeStream(st.cfg.seed, h1, 1u, s);
      const uint64_t key = detail::TreeKey(st.key_base, detail::TreeMix(path, s), 1u);
      float cv = 0.0f;
      if (detail::TreeCacheHit(st.cache_key, st.cache_val, st.cache_fill, key, cv)) {
        ++st.hits;
      } else {
        cv = detail::TreeSimLeaf(moved, st.own, st.own_count, st.own_team, st.cfg, stream,
                                 slice_sec);
        detail::TreeCacheStore(st.cache_key, st.cache_val, st.cache_next, st.cache_fill,
                               key, cv);
        ++st.evals;
      }
      v = cv;
    }
    st.arm_total[pick] += v;
    ++st.arm_visits[pick];
    // Best — по среднему руки, а не по последней прокрутке (устойчивость
    // anytime-ответа: одиночный выброс не роняет выбор).
    const float mean = st.arm_total[pick] / static_cast<float>(st.arm_visits[pick]);
    if (!st.has_best || mean > st.best_value) {
      st.has_best = true;
      st.best_plan = st.arms[pick];
      st.best_value = mean;
    }
    budget -= cost;
    did_visit = true;
  }
  if (!did_visit)
    return false;
  if (st.evals >= st.cfg.max_nodes)
    return false;
  if (st.deadline_at > 0.0 && ::fn::HasClock() && ::fn::NowSeconds() >= st.deadline_at)
    return false;
  if (st.evals == evals_before) {
    // Насыщенный кэш: новых симуляций нет — фронт остался, только если в тике
    // есть руки без визитов (Random циклит visits % runs и строит среднее
    // несколькими визитами; остальным хватает одного). Иначе статистика тика
    // уже сошлась и чанкованный while обязан завершиться.
    const uint32_t need =
        (st.tcfg.enemy_mode == EnemyMode::Random && runs > 1u) ? runs : 1u;
    for (uint32_t k = 0u; k < st.arm_count; ++k) {
      if (st.arm_visits[k] < need)
        return true;
    }
    return false;
  }
  return true;
}

// What: лучший ответ MCTS в любой момент (I-19 anytime): валиден после первой
// прокрутки; evals — число симуляций к этому моменту.
// Low-level: копия результата, вербов нет.
// Cost: копия плана (~100 Б), без аллокаций и локов.
// Thread: any.
inline TreeBest MctsBest(const Mcts &st) noexcept {
  TreeBest b{};
  b.has = st.has_best;
  b.plan = st.best_plan;
  b.value = st.best_value;
  b.evals = st.evals;
  return b;
}

// What: продолжение между тиками (I-21): корень заменяется свежим (хеш
// корня — новый, старые записи кэша не бьются и вытесняются кольцом),
// статистика рук сбрасывается (средние старого корня чужому тику не
// наследуются: первый Best нового тика — из его же симуляций и хитов),
// счётчики тика сбрасываются, срок обновляется.
// Low-level: копия корня (8 КиБ) + сброс счётчиков, вербов нет.
// Cost: копия корня, без аллокаций и локов.
// Thread: owning thread.
inline void MctsNextTick(Mcts &st, const sim::World &fresh) noexcept {
  if (!st.started)
    return;
  st.root = fresh;
  st.root_hash = fresh.Hash();
  st.key_base =
      detail::TreeMix(st.root_hash, detail::TreeCfgTag(st.cfg, st.tcfg.max_depth));
  for (uint32_t k = 0u; k < st.arm_count; ++k) {
    st.arm_total[k] = 0.0f;
    st.arm_visits[k] = 0u;
  }
  st.evals = 0u;
  st.hits = 0u;
  st.has_best = false;
  st.best_plan = sim::Plan{};
  st.best_value = 0.0f;
  st.deadline_at = 0.0;
  if (st.cfg.deadline_sec > 0.0 && ::fn::HasClock())
    st.deadline_at = ::fn::NowSeconds() + st.cfg.deadline_sec;
}

// What: стартует minimax на копии корня (I-12): копии входов, комбинации
// капаются ветвью (первые по порядку), таблица/киллеры/порядок чистые,
// глубина ограничена kMaxTreeDepth, срок — по часам.
// Low-level: копии + ComboTotal, вербов нет.
// Cost: копия корня (8 КиБ) + O(own_count), без аллокаций и локов.
// Thread: owning thread.
inline Minimax InitMinimax(const sim::World &root, const sim::SearchParams &p,
                           const sim::SearchConfig &cfg, const TreeCfg &tcfg) noexcept {
  Minimax st{};
  st.root = root;
  st.cfg = cfg;
  st.tcfg = tcfg;
  if (st.tcfg.max_depth < 1u)
    st.tcfg.max_depth = 1u;
  if (st.tcfg.max_depth > kMaxTreeDepth)
    st.tcfg.max_depth = kMaxTreeDepth;
  for (uint32_t k = 0u; k < kMaxTreeDepth; ++k)
    st.killer[k] = kNoTreeCombo;
  if (p.own_count > 0u && p.own_count <= sim::kMaxOwnUnits && p.own != nullptr &&
      p.options != nullptr) {
    st.own_count = p.own_count;
    st.own_team = p.own_team;
    for (uint32_t u = 0u; u < p.own_count; ++u) {
      st.own[u] = p.own[u];
      st.options[u] = p.options[u];
      if (st.options[u].count > sim::kMaxOptionsPerUnit)
        st.options[u].count = sim::kMaxOptionsPerUnit;
    }
    const uint32_t full = sim::detail::ComboTotal(st.options, st.own_count, sim::kMaxCandidates);
    st.combos = full < kMaxTreeBranch ? full : kMaxTreeBranch;
  }
  st.root_hash = root.Hash();
  st.key_base = detail::TreeMix(st.root_hash, detail::TreeCfgTag(st.cfg, st.tcfg.max_depth));
  if (cfg.deadline_sec > 0.0 && ::fn::HasClock())
    st.deadline_at = ::fn::NowSeconds() + cfg.deadline_sec;
  st.started = true;
  return st;
}

// What: кусок minimax до budget_nodes промахов листьев (I-12/I-19): промах —
// симуляция, попадание в кэш — бесплатно (ни evals, ни бюджет не тратит,
// иначе чанкованный while с малым бюджетом топчется на хитах первых
// комбинаций и не прогрессирует); итеративное углубление 1..max_depth на
// фиксированной сетке срезов; каждая глубина строит свой argmax с нуля
// (значения разных глубин несравнимы — горизонт d·срез; старшая начатая
// глубина заменяет младшую, а не максимизируется с ней); частичная глубина
// фиксирует готовые комбинации этой глубины, остальные пропускаются; пустая
// глубина (ни одной готовой комбинации) Best не трогает; итог — true, пока
// углубление не завершено И остался запас max_nodes/срок (конвенция
// sim_search: фронт && узлы < max_nodes && !timeout — иначе чанкованный while
// виснет на исчерпанном лимите без прогресса).
// Low-level: TreeMaxNode (форки + ApplyPlan/ApplyEnemyBehavior/Advance),
// вербов нет.
// Cost: O(budget x (строки + strikes)) + рекурсия глубины ≤ 4, без аллокаций.
// Thread: owning thread (Reflex-контекст не блокируется: шаг ограничен).
inline bool MinimaxStep(Minimax &st, uint32_t budget_nodes) noexcept {
  if (!st.started || st.combos == 0u || st.cfg.max_nodes == 0u)
    return false;
  if (st.deadline_at > 0.0 && ::fn::HasClock() && ::fn::NowSeconds() >= st.deadline_at)
    return false;
  // Публичная мутация tcfg между тиками: реклемп, иначе глубина сверх
  // kMaxTreeDepth упирается в guard TreeMaxNode без прогресса на каждом шаге.
  if (st.tcfg.max_depth < 1u)
    st.tcfg.max_depth = 1u;
  if (st.tcfg.max_depth > kMaxTreeDepth)
    st.tcfg.max_depth = kMaxTreeDepth;
  st.key_base = detail::TreeMix(st.root_hash, detail::TreeCfgTag(st.cfg, st.tcfg.max_depth));
  const float slice_sec = detail::TreeSliceSec(st.cfg, st.tcfg.max_depth);
  uint32_t budget = budget_nodes;
  for (uint32_t d = st.depth_done + 1u; d <= st.tcfg.max_depth; ++d) {
    if (budget == 0u || st.evals >= st.cfg.max_nodes)
      break;
    if (st.deadline_at > 0.0 && ::fn::HasClock() && ::fn::NowSeconds() >= st.deadline_at)
      break;
    st.cur_depth = d;
    // Сброс — только перед реальным прогоном глубины: охранники выше уже
    // отсеяли пустой шаг, Best прошлой глубины (или прошлого шага) цел.
    const bool saved_has = st.has_best;
    const sim::Plan saved_plan = st.best_plan;
    const float saved_value = st.best_value;
    st.has_best = false;
    st.best_plan = sim::Plan{};
    st.best_value = 0.0f;
    bool stop = false;
    bool done_all = true;
    (void)detail::TreeMaxNode(st, st.root, d, -kTreeInf, kTreeInf, slice_sec, budget,
                              stop, done_all);
    if (!st.has_best) {
      st.has_best = saved_has;
      st.best_plan = saved_plan;
      st.best_value = saved_value;
    }
    if (stop || !done_all)
      break;
    st.depth_done = d;
  }
  // Запас исчерпан — фронта нет, даже если глубина не закрыта: каждый следующий
  // вызов тоже встанет на том же guard без прогресса (и deadline внутри шага
  // даёт false сразу, а не со следующего вызова).
  if (st.evals >= st.cfg.max_nodes)
    return false;
  if (st.deadline_at > 0.0 && ::fn::HasClock() && ::fn::NowSeconds() >= st.deadline_at)
    return false;
  return st.depth_done < st.tcfg.max_depth;
}

// What: лучший ответ minimax в любой момент (I-19 anytime): валиден после
// первой оценённой комбинации (глубина 1 уже даёт полный ответ, старшая
// начатая глубина его заменяет — значения глубин несравнимы); evals — число
// симуляций к этому моменту.
// Low-level: копия результата, вербов нет.
// Cost: копия плана (~100 Б), без аллокаций и локов.
// Thread: any.
inline TreeBest MinimaxBest(const Minimax &st) noexcept {
  TreeBest b{};
  b.has = st.has_best;
  b.plan = st.best_plan;
  b.value = st.best_value;
  b.evals = st.evals;
  return b;
}

// What: продолжение между тиками (I-21): корень заменяется свежим, таблица
// транспозиций/кэш листьев, порядок ходов и киллеры сохраняются (ключи
// содержат хеш корня, отпечаток конфига и глубину — чужие тики и чужие
// настройки не бьются), углубление начинается заново (дешёво — листья
// берутся из кэша), лучший ответ переоценивается, срок обновляется.
// Low-level: копия корня (8 КиБ) + сброс счётчиков тика, вербов нет.
// Cost: копия корня, без аллокаций и локов.
// Thread: owning thread.
inline void MinimaxNextTick(Minimax &st, const sim::World &fresh) noexcept {
  if (!st.started)
    return;
  st.root = fresh;
  st.root_hash = fresh.Hash();
  st.key_base =
      detail::TreeMix(st.root_hash, detail::TreeCfgTag(st.cfg, st.tcfg.max_depth));
  st.cur_depth = 0u;
  st.depth_done = 0u;
  st.has_best = false;
  st.best_plan = sim::Plan{};
  st.best_value = 0.0f;
  st.evals = 0u;
  st.hits = 0u;
  st.pruned = 0u;
  st.deadline_at = 0.0;
  if (st.cfg.deadline_sec > 0.0 && ::fn::HasClock())
    st.deadline_at = ::fn::NowSeconds() + st.cfg.deadline_sec;
}

} // namespace dota::tree

static_assert(std::is_trivially_copyable_v<dota::tree::TreeCfg>,
              "tree::TreeCfg must stay trivially copyable (AGENTS.md p.4)");
static_assert(std::is_trivially_copyable_v<dota::tree::TreeBest>,
              "tree::TreeBest must stay trivially copyable (AGENTS.md p.4)");
static_assert(std::is_trivially_copyable_v<dota::tree::Mcts>,
              "tree::Mcts must stay trivially copyable (AGENTS.md p.4)");
static_assert(std::is_trivially_copyable_v<dota::tree::Minimax>,
              "tree::Minimax must stay trivially copyable (AGENTS.md p.4)");
