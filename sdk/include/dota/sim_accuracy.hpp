#pragma once

// SAM-234 [plan v3 W-14; В6-5]: проверка точности модели мира на записи.
//
// Прогон модели на записи: вызывающий код берёт записанный снимок `before`,
// накатывает в форке те же ордеры (Attack/Cast/MoveTo уже лежат в строках или
// подаются до Advance) и двигает время; итог сверяется с тем, что случилось
// на самом деле (`actual`) через CheckAccuracy. Отчёт — расхождения по
// здоровью, позиции, времени горизонта и доля промахов «убил или нет»;
// калибровка уверенности («0.8 сбывается в 80% случаев») считается пачкой
// CalibrationBatch поверх многих прогонов, а не одного отчёта.
// CheckAllFidelities прогоняет ту же основу на Coarse/Normal/Fine и показывает,
// где модель врёт на каждой точности (W-04; после патча — прогон patch-day).
//
// shortcut: время события — это разница горизонтов Time() при фиксированном
// dt; приход точки каста/снаряда внутри горизонта виден как hp_err на срезе,
// отдельного тайминга событий нет (апгрейд — журнал событий ветви).
// shortcut: unknown снижает уверенность потребителя (W-03), а не валит
// AccuracyPasses: unknown_marks в отчёте есть, в отказе — нет.
//
// Zero-Hardcode, Dual-Backend, COFF-чистота (AGENTS.md §2-3): только Handle,
// типизированные enum-ID, Duration, fn::Option; без исключений/RTTI/
// STL-контейнеров, без статики, всё noexcept. Макросов нет (AGENTS.md §5).
// Все функции ниже — с 4-полевым doc-блоком (гейт tools/api_docs.py).

#include "dota/sim.hpp"

namespace dota::sim {

// What: допуски сравнения прогноза с реальностью (W-14): здоровье, позиция,
// время горизонта. Механика — только через именованную структуру (AGENTS.md
// §2), не литералы в коде.
// Low-level: plain data, ни во что не lowers.
// Cost: ноль; без аллокаций и локов.
// Thread: any.
struct AccuracyTolerance {
  float hp = 1.0f;
  float pos = 1.0f;
  float time = 0.001f;
};

// What: допуски по умолчанию: 1 hp, 1 юнит позиции, 1 мс горизонта.
// Low-level: константа, ни во что не lowers.
// Cost: ноль; без аллокаций и локов.
// Thread: any.
inline constexpr AccuracyTolerance kDefaultAccuracyTolerance{1.0f, 1.0f, 0.001f};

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

// What: отчёт точности одного прогона (W-14): сколько строк сверено, худшие
// ошибки hp/позиции/времени, число промахов «убил или нет», меток
// «неизвестного» модели и строк вне допуска; size_mismatch — размеры миров
// разошлись (сверено пересечение).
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
// модели, не отказ.
// Low-level: цикл по строкам + CompareUnit, вербов нет.
// Cost: O(строк), без аллокаций и локов.
// Thread: owning thread (миры — свои копии вызывающего).
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — O(строк), без аллокаций и локов.
// Source: —
// Since: —
inline AccuracyReport CheckAccuracy(const World& predicted, const World& actual,
                                    AccuracyTolerance tol = kDefaultAccuracyTolerance) noexcept {
  AccuracyReport r{};
  r.size_mismatch = (predicted.Size() != actual.Size());
  const uint32_t n =
      predicted.Size() < actual.Size() ? predicted.Size() : actual.Size();
  r.compared = n;
  for (uint32_t i = 0u; i < n; ++i) {
    const AccuracySample s = CompareUnit(predicted.Get(i), actual.Get(i));
    if (s.hp_err > r.max_hp_err)
      r.max_hp_err = s.hp_err;
    if (s.pos_err > r.max_pos_err)
      r.max_pos_err = s.pos_err;
    if (s.kill_mismatch)
      ++r.kill_mismatches;
    if (s.hp_err > tol.hp || s.pos_err > tol.pos)
      ++r.over_tolerance;
  }
  const float dt = predicted.Time().seconds - actual.Time().seconds;
  r.time_err = dt < 0.0f ? -dt : dt;
  r.unknown_marks = predicted.UnknownCount();
  return r;
}

// What: проходит ли отчёт допуски: худшие hp/позиция/время в пределах,
// ноль промахов «убил или нет», размеры сошлись. unknown_marks не валит:
// неизвестное снижает уверенность (W-03), а не точность известного.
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

// What: средняя |шанс − факт| по пачке (0 — идеальная калибровка); пустая
// пачка — None (калибровать нечего).
// Low-level: цикл по точкам, вербов нет.
// Cost: O(точек), без аллокаций и локов.
// Thread: any.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — O(точек), без аллокаций и локов.
// Source: —
// Since: —
inline ::fn::Option<float> CalibrationError(const CalibrationBatch& batch) noexcept {
  if (batch.count == 0u)
    return ::fn::Option<float>{};
  float sum = 0.0f;
  for (uint32_t i = 0u; i < batch.count; ++i) {
    const float d = batch.points[i].predicted_chance - (batch.points[i].actual_hit ? 1.0f : 0.0f);
    sum += d < 0.0f ? -d : d;
  }
  return ::fn::Option<float>{sum / static_cast<float>(batch.count)};
}

static_assert(std::is_trivially_copyable_v<dota::sim::AccuracyTolerance>,
              "sim_accuracy::AccuracyTolerance must stay trivially copyable (AGENTS.md p.4)");
static_assert(std::is_trivially_copyable_v<dota::sim::AccuracySample>,
              "sim_accuracy::AccuracySample must stay trivially copyable (AGENTS.md p.4)");
static_assert(std::is_trivially_copyable_v<dota::sim::AccuracyReport>,
              "sim_accuracy::AccuracyReport must stay trivially copyable (AGENTS.md p.4)");
static_assert(std::is_trivially_copyable_v<dota::sim::FidelityReport>,
              "sim_accuracy::FidelityReport must stay trivially copyable (AGENTS.md p.4)");
static_assert(std::is_trivially_copyable_v<dota::sim::CalibrationBatch>,
              "sim_accuracy::CalibrationBatch must stay trivially copyable (AGENTS.md p.4)");

}  // namespace dota::sim
