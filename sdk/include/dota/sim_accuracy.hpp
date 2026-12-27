#pragma once

// SAM-234 [plan v3 W-14; В6-5]: проверка точности модели мира на записи.
//
// Прогон модели на записи: вызывающий код берёт записанный снимок `before`,
// накатывает в форке те же ордера (Attack/Cast/MoveTo уже лежат в строках или
// подаются до Advance) и двигает время; итог сверяется с тем, что случилось
// на самом деле (`actual`) через CheckAccuracy. Отчёт — расхождения по
// здоровью, позиции, времени горизонта, доля промахов «убил или нет» и
// разбивка по способностям (AbilityAccuracy: id, расхождение описания,
// тайминга ready_at, unknown, худшие hp/pos/kill строк с этой способностью).
// Калибровка уверенности («0.8 сбывается в 80% случаев») считается пачкой
// CalibrationBatch поверх многих прогонов как взвешенная по бинам
// калибровочная ошибка (ECE, 10 бинов), а не как MAE одного прогноза.
// CheckAllFidelities прогоняет ту же основу на Coarse/Normal/Fine и показывает,
// где модель врёт на каждой точности (W-04; после патча — прогон patch-day).
//
// shortcut: время события — это разница горизонтов Time() при фиксированном
// dt; приход точки каста/снаряда внутри горизонта виден как hp_err на срезе,
// отдельного тайминга событий нет (апгрейд — журнал событий ветви).
// shortcut: unknown снижает уверенность потребителя (W-03), а не валит
// AccuracyPasses: unknown_marks в отчёте есть, в отказе — нет.
// shortcut: в строке World пока только слоты способностей (Unit не хранит
// предметы), поэтому отчёт по способностям — AbilityAccuracy по id из
// AbilitySpec; атрибуция предметов появится вместе с полями предметов строки.
//
// Zero-Hardcode, Dual-Backend, COFF-чистота (AGENTS.md §2-3): только Handle,
// типизированные enum-ID, Duration, fn::Option; без исключений/RTTI/
// STL-контейнеров, без статики, всё noexcept. Макросов нет (AGENTS.md §5).
// Все функции ниже — с 4-полевым doc-блоком (гейт tools/api_docs.py).

#include "dota/sim.hpp"

namespace dota::sim {

// What: допуски сравнения прогноза с реальностью (W-14): здоровье, позиция,
// время горизонта. Значения по умолчанию — kDefaultAccuracyTolerance
// (единственный источник: у полей нет собственных инициализаторов).
// Low-level: plain data, ни во что не lowers.
// Cost: ноль; без аллокаций и локов.
// Thread: any.
struct AccuracyTolerance {
  float hp;
  float pos;
  float time;
};

// What: допуски по умолчанию: 1 hp, 1 юнит позиции, 1 мс горизонта.
// Low-level: константа, ни во что не lowers.
// Cost: ноль; без аллокаций и локов.
// Thread: any.
inline constexpr AccuracyTolerance kDefaultAccuracyTolerance{1.0f, 1.0f, 0.001f};

// What: максимум записей по способностям в одном отчёте (по id из
// AbilitySpec; переполнение — счётчик ability_overflow, не затирание).
// Low-level: константа, ни во что не lowers.
// Cost: ноль; без аллокаций и локов.
// Thread: any.
inline constexpr uint32_t kMaxAccuracyAbilities = 32u;

// What: расхождение одной строки: |hp|, дистанция позиций (2D), флаг
// «убил/не убил». compared — строка сравнивалась (ложь не ставится: отчёт
// считает только пары в пересечении размеров).
// Low-level: plain data, ни во что не lowers.
// Cost: ноль; без аллокаций и локов.
// Thread: any.
struct AccuracySample {
  float hp_err = 0.0f;
  float pos_err = 0.0f;
  bool kill_mismatch = false;
  bool compared = false;
};

// What: расхождения по одной способности (W-14): id, число строк с ней,
// несовпадения AbilitySpec (id/урон/кулдаун/точка каста/мана/радиус/дальность/
// вид/known), несовпадения ready_at сверх tol.time с худшей ошибкой, число
// unknown-описаний, худшие hp/pos/kill-ошибки строк, где способность стоит.
// Low-level: plain data, ни во что не lowers.
// Cost: ноль; без аллокаций и локов.
// Thread: any.
struct AbilityAccuracy {
  Hash32 id = 0u;
  uint32_t rows = 0u;
  uint32_t spec_mismatches = 0u;
  uint32_t ready_mismatches = 0u;
  float max_ready_err = 0.0f;
  uint32_t unknown = 0u;
  float max_hp_err = 0.0f;
  float max_pos_err = 0.0f;
  uint32_t kill_mismatches = 0u;
};

// What: отчёт точности одного прогона (W-14): сколько строк сверено, худшие
// ошибки hp/позиции/времени, число промахов «убил или нет», меток
// «неизвестного» модели и строк вне допуска; size_mismatch — размеры миров
// разошлись (сверено пересечение); abilities/ability_count — разбивка по
// способностям (id из AbilitySpec строк).
// Low-level: plain data, ни во что не lowers.
// Cost: ноль; без аллокаций и локов.
// Thread: any.
struct AccuracyReport {
  uint32_t compared = 0u;
  float max_hp_err = 0.0f;
  float max_pos_err = 0.0f;
  float time_err = 0.0f;
  uint32_t kill_mismatches = 0u;
  uint32_t unknown_marks = 0u;
  uint32_t over_tolerance = 0u;
  bool size_mismatch = false;
  AbilityAccuracy abilities[kMaxAccuracyAbilities]{};
  uint32_t ability_count = 0u;
  uint32_t ability_overflow = 0u;
};

// What: расхождение одной строки прогноза с реальностью.
// Low-level: арифметика + fn::Sqrt, вербов нет.
// Cost: O(1), без аллокаций и локов.
// Thread: any.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — O(1), без аллокаций и локов.
// Source: —
// Since: —
inline AccuracySample CompareUnit(const Unit& predicted, const Unit& actual) noexcept {
  AccuracySample s{};
  const float dhp = predicted.hp - actual.hp;
  s.hp_err = dhp < 0.0f ? -dhp : dhp;
  const float dx = predicted.pos.x - actual.pos.x;
  const float dy = predicted.pos.y - actual.pos.y;
  s.pos_err = ::fn::Sqrt(dx * dx + dy * dy);
  s.kill_mismatch = (predicted.alive != actual.alive);
  s.compared = true;
  return s;
}

// What: сверяет прогноз модели с тем, что случилось (W-14): построчно hp,
// позиции, флаг смерти; время — разница горизонтов; unknown — счётчик
// модели, не отказ; разбивка по способностям строк (spec/ready_at/unknown и
// худшие ошибки строки). NaN в данных не теряется: ошибка остаётся NaN,
// попадает в over_tolerance и валит AccuracyPasses.
// Low-level: цикл по строкам + CompareUnit + скан слотов способностей.
// Cost: O(строк x слотов), без аллокаций и локов.
// Thread: owning thread (миры — свои копии вызывающего).
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — O(строк x слотов), без аллокаций и локов.
// Source: —
// Since: —
inline AccuracyReport CheckAccuracy(const World& predicted, const World& actual,
                                    AccuracyTolerance tol = kDefaultAccuracyTolerance) noexcept {
  AccuracyReport r{};
  r.size_mismatch = (predicted.Size() != actual.Size());
  const uint32_t n =
      predicted.Size() < actual.Size() ? predicted.Size() : actual.Size();
  r.compared = n;
  auto note_ability = [&](Hash32 id, const AbilitySpec* pa,
                          const AbilitySpec* aa, uint32_t slot,
                          const Unit& up, const Unit& ua,
                          const AccuracySample& s) {
    AbilityAccuracy* e = nullptr;
    for (uint32_t k = 0u; k < r.ability_count; ++k) {
      if (r.abilities[k].id == id) {
        e = &r.abilities[k];
        break;
      }
    }
    if (e == nullptr) {
      if (r.ability_count >= kMaxAccuracyAbilities) {
        ++r.ability_overflow;
        return;
      }
      e = &r.abilities[r.ability_count];
      *e = AbilityAccuracy{};
      e->id = id;
      ++r.ability_count;
    }
    ++e->rows;
    if (pa == nullptr || aa == nullptr) {
      ++e->spec_mismatches;
    } else {
      if (pa->id != aa->id || pa->mana_cost != aa->mana_cost ||
          pa->cooldown != aa->cooldown || pa->cast_point != aa->cast_point ||
          pa->damage != aa->damage || pa->kind != aa->kind ||
          pa->radius != aa->radius || pa->range != aa->range ||
          pa->known != aa->known)
        ++e->spec_mismatches;
      const float dr = up.ability_ready_at[slot] - ua.ability_ready_at[slot];
      const float re = dr < 0.0f ? -dr : dr;
      if (!(re <= tol.time))
        ++e->ready_mismatches;
      if (!(re == re) || re > e->max_ready_err)
        e->max_ready_err = re;
      if (!pa->known || !aa->known)
        ++e->unknown;
    }
    if (!(s.hp_err == s.hp_err) || s.hp_err > e->max_hp_err)
      e->max_hp_err = s.hp_err;
    if (!(s.pos_err == s.pos_err) || s.pos_err > e->max_pos_err)
      e->max_pos_err = s.pos_err;
    if (s.kill_mismatch)
      ++e->kill_mismatches;
  };
  for (uint32_t i = 0u; i < n; ++i) {
    const Unit& up = predicted.Get(i);
    const Unit& ua = actual.Get(i);
    const AccuracySample s = CompareUnit(up, ua);
    // NaN-safe max: NaN кладётся и не затирается последующими строками.
    if (!(s.hp_err == s.hp_err) || s.hp_err > r.max_hp_err)
      r.max_hp_err = s.hp_err;
    if (!(s.pos_err == s.pos_err) || s.pos_err > r.max_pos_err)
      r.max_pos_err = s.pos_err;
    if (s.kill_mismatch)
      ++r.kill_mismatches;
    if (!(s.hp_err <= tol.hp) || !(s.pos_err <= tol.pos))
      ++r.over_tolerance;
    for (uint32_t slot = 0u; slot < kAbilitySlots; ++slot) {
      const Hash32 pid = up.abilities[slot].id;
      const Hash32 aid = ua.abilities[slot].id;
      if (pid == 0u && aid == 0u)
        continue;
      if (pid != 0u && pid == aid) {
        note_ability(pid, &up.abilities[slot], &ua.abilities[slot], slot, up, ua,
                     s);
      } else {
        if (pid != 0u)
          note_ability(pid, &up.abilities[slot], nullptr, slot, up, ua, s);
        if (aid != 0u)
          note_ability(aid, nullptr, &ua.abilities[slot], slot, up, ua, s);
      }
    }
  }
  const float dt = predicted.Time().seconds - actual.Time().seconds;
  r.time_err = dt < 0.0f ? -dt : dt;
  r.unknown_marks = predicted.UnknownCount();
  return r;
}

// What: проходит ли отчёт допуски: худшие hp/позиция/время в пределах,
// ноль промахов «убил или нет», размеры сошлись. unknown_marks не валит:
// неизвестное снижает уверенность (W-03), а не точность известного. NaN в
// ошибке даёт ложь (сравнение <= с NaN ложно).
// Low-level: сравнения полей, вербов нет.
// Cost: O(1), без аллокаций и локов.
// Thread: any.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — O(1), без аллокаций и локов.
// Source: —
// Since: —
inline bool AccuracyPasses(const AccuracyReport& r, AccuracyTolerance tol = kDefaultAccuracyTolerance) noexcept {
  return !r.size_mismatch && r.kill_mismatches == 0u && r.max_hp_err <= tol.hp &&
         r.max_pos_err <= tol.pos && r.time_err <= tol.time;
}

// What: прогноз основы на заданной точности (W-04): форк, точность, горизонт.
// Вызывающий код до этого кладёт в основу те же ордеры, что на записи.
// Low-level: Fork/SetFidelity/Advance, вербов нет.
// Cost: копия мира (8 КиБ) + O(горизонт x (строки + strikes)), без аллокаций.
// Thread: owning thread ветви.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — копия мира (8 КиБ) + O(горизонт x (строки + strikes)), без аллокаций.
// Source: —
// Since: —
inline World Predict(const World& base, Fidelity fidelity, Duration horizon) noexcept {
  World b = base.Fork();
  b.SetFidelity(fidelity);
  b.Advance(horizon);
  return b;
}

// What: отчёт расхождений по уровням точности (W-04/W-14): один и тот же
// прогноз основы на Coarse/Normal/Fine против одной реальности.
// Low-level: plain data, ни во что не lowers.
// Cost: ноль; без аллокаций и локов.
// Thread: any.
struct FidelityReport {
  AccuracyReport coarse{};
  AccuracyReport normal{};
  AccuracyReport fine{};
};

// What: прогоняет основу на всех точностях и сверяет каждую с реальностью
// (W-14): видно, где врёт Coarse и ловит ли Fine то, что роняет Normal.
// Low-level: три Predict + три CheckAccuracy, вербов нет.
// Cost: 3 копии мира + 3 прогона, без аллокаций и локов.
// Thread: owning thread (миры — свои копии вызывающего).
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — 3 копии мира + 3 прогона, без аллокаций и локов.
// Source: —
// Since: —
inline FidelityReport CheckAllFidelities(const World& base, const World& actual,
                                         Duration horizon,
                                         AccuracyTolerance tol = kDefaultAccuracyTolerance) noexcept {
  FidelityReport r{};
  r.coarse = CheckAccuracy(Predict(base, Fidelity::Coarse, horizon), actual, tol);
  r.normal = CheckAccuracy(Predict(base, Fidelity::Normal, horizon), actual, tol);
  r.fine = CheckAccuracy(Predict(base, Fidelity::Fine, horizon), actual, tol);
  return r;
}

// What: одна точка калибровки уверенности (W-14): предсказанный шанс исхода
// и факт (сбылось или нет).
// Low-level: plain data, ни во что не lowers.
// Cost: ноль; без аллокаций и локов.
// Thread: any.
struct CalibrationPoint {
  float predicted_chance = 0.0f;
  bool actual_hit = false;
};

// What: максимум точек калибровки в одной пачке (покрывает серию прогонов
// patch-day; переполнение — отказ AddCalibration, не затирание).
// Low-level: константа, ни во что не lowers.
// Cost: ноль; без аллокаций и локов.
// Thread: any.
inline constexpr uint32_t kMaxCalibrationPoints = 64u;

// What: число бинов калибровочной ошибки ECE (шаг 0.1 по шансу [0, 1]).
// Low-level: константа, ни во что не lowers.
// Cost: ноль; без аллокаций и локов.
// Thread: any.
inline constexpr uint32_t kCalibrationBins = 10u;

// What: пачка точек калибровки: «говорим 0.8 — сбывается в 80% случаев»
// проверяется только серией, не одним отчётом.
// Low-level: plain data, ни во что не lowers.
// Cost: ноль; без аллокаций и локов.
// Thread: any.
struct CalibrationBatch {
  CalibrationPoint points[kMaxCalibrationPoints]{};
  uint32_t count = 0u;
};

// What: кладёт точку калибровки в пачку; ложь (без записи) — пачка полна.
// Low-level: копия точки в хвост, вербов нет.
// Cost: O(1), без аллокаций и локов.
// Thread: owning thread пачки.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — O(1), без аллокаций и локов.
// Source: —
// Since: —
inline bool AddCalibration(CalibrationBatch& batch, float predicted_chance, bool actual_hit) noexcept {
  if (batch.count >= kMaxCalibrationPoints)
    return false;
  batch.points[batch.count] = CalibrationPoint{predicted_chance, actual_hit};
  ++batch.count;
  return true;
}

// What: калибровочная ошибка уверенности ECE по пачке (W-14): по каждому из
// kCalibrationBins бинов |средний шанс − доля сбывшихся|, взвешенно по числу
// точек; 0 — идеальная калибровка («0.8 сбывается в 80%»), пустая пачка —
// None (калибровать нечего). Шанс клампится в [0, 1], NaN уходит в 0 и
// учитывается как ошибка, а не разносит отчёт в NaN.
// Low-level: два прохода по точкам (бины + сумма), вербов нет.
// Cost: O(точек + бинов), без аллокаций и локов.
// Thread: any.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — O(точек + бинов), без аллокаций и локов.
// Source: —
// Since: —
inline ::fn::Option<float> CalibrationError(const CalibrationBatch& batch) noexcept {
  if (batch.count == 0u)
    return ::fn::Option<float>{};
  float sum_pred[kCalibrationBins]{};
  float hits[kCalibrationBins]{};
  uint32_t counts[kCalibrationBins]{};
  for (uint32_t i = 0u; i < batch.count; ++i) {
    float p = batch.points[i].predicted_chance;
    if (!(p >= 0.0f))
      p = 0.0f;
    if (p > 1.0f)
      p = 1.0f;
    uint32_t b = static_cast<uint32_t>(p * static_cast<float>(kCalibrationBins));
    if (b >= kCalibrationBins)
      b = kCalibrationBins - 1u;
    sum_pred[b] += p;
    if (batch.points[i].actual_hit)
      hits[b] += 1.0f;
    ++counts[b];
  }
  float err = 0.0f;
  for (uint32_t b = 0u; b < kCalibrationBins; ++b) {
    if (counts[b] == 0u)
      continue;
    const float n = static_cast<float>(counts[b]);
    const float d = sum_pred[b] / n - hits[b] / n;
    const float ad = d < 0.0f ? -d : d;
    err += ad * n;
  }
  return ::fn::Option<float>{err / static_cast<float>(batch.count)};
}

static_assert(std::is_trivially_copyable_v<dota::sim::AccuracyTolerance>,
              "sim_accuracy::AccuracyTolerance must stay trivially copyable (AGENTS.md p.4)");
static_assert(std::is_trivially_copyable_v<dota::sim::AccuracySample>,
              "sim_accuracy::AccuracySample must stay trivially copyable (AGENTS.md p.4)");
static_assert(std::is_trivially_copyable_v<dota::sim::AbilityAccuracy>,
              "sim_accuracy::AbilityAccuracy must stay trivially copyable (AGENTS.md p.4)");
static_assert(std::is_trivially_copyable_v<dota::sim::AccuracyReport>,
              "sim_accuracy::AccuracyReport must stay trivially copyable (AGENTS.md p.4)");
static_assert(std::is_trivially_copyable_v<dota::sim::FidelityReport>,
              "sim_accuracy::FidelityReport must stay trivially copyable (AGENTS.md p.4)");
static_assert(std::is_trivially_copyable_v<dota::sim::CalibrationBatch>,
              "sim_accuracy::CalibrationBatch must stay trivially copyable (AGENTS.md p.4)");

}  // namespace dota::sim
