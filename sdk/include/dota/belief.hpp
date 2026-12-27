#pragma once

// SAM-241 (plan_v3 I-05/I-06/I-07/I-30: убеждения под туманом).
//
// Только данные, доступные игроку по правилам игры: все входы (позиции,
// скорости, моменты кастов/смертей, признаки намерений) передаёт вызыватель
// из легальных чтений (Pos/Velocity/LastSeen/GameTime). Скрытое состояние
// сервера никогда не читается; там, где данных нет, возвращается честное
// «неизвестно» (нулевое доверие, окно {-1,-1}, prior 0.5), а не выдумка.
//
// Три части одним заголовком без новых ABI-вербов (kCurrentApiVersion
// не тронута), header-only, CRT-free: фиксированные поля, без исключений
// и RTTI, без пользовательских макросов, HotState-совместимо (тривиально
// копируемые POD без vtable и указателей).
//
// - Ghost<T>: распределение скрытого положения/состояния. Параметрическая
//   модель вместо фильтра частиц: линейный дрейф от последнего наблюдения
//   + расширяющийся диск неопределённости (I-05) и затухание доверия для
//   скаляров (I-06). Диск — это и доверительный интервал позиции.
// - Intent: намерения врага из наблюдаемых признаков явными правилами
//   (I-07, I-25: без ML). Веса — в IntentCfg, настраивает автор.
// - PredictedTimer + CooldownBelief/RespawnBelief/EventTimer: предсказанные
//   значения с окном [lo, hi] и вероятностью готовности (I-30).

#include "dota/spaces.hpp"
#include "dota/types.hpp"
#include "dota/units.hpp"
#include "fn/estimate.hpp"
#include "fn/math.hpp"
#include "fn/rand.hpp"

#include <cstddef>
#include <cstdint>
#include <type_traits>

namespace dota::belief {

// What: provenance-метка оценок убеждений (та же роль, что predict::kModelLinear).
// Low-level: константа dota::Hash("belief.ghost"), ни во что не lowers.
// Cost: нет.
// Thread: any.
// Unit: —
// Thread level: Any
// Phase: —
// Price: нет.
// Source: —
// Since: —
inline constexpr uint32_t kModelGhost = Hash("belief.ghost");
// What: provenance-метка намерений (источник смеси правил, не трекинга).
// Low-level: константа dota::Hash("belief.intent"), ни во что не lowers.
// Cost: нет.
// Thread: any.
// Unit: —
// Thread level: Any
// Phase: —
// Price: нет.
// Source: —
// Since: —
inline constexpr uint32_t kModelIntent = Hash("belief.intent");
// What: provenance-метка предсказанных таймеров (наблюдение + период).
// Low-level: константа dota::Hash("belief.timer"), ни во что не lowers.
// Cost: нет.
// Thread: any.
// Unit: —
// Thread level: Any
// Phase: —
// Price: нет.
// Source: —
// Since: —
inline constexpr uint32_t kModelTimer = Hash("belief.timer");

namespace detail_belief {

// What: зажать долю в [0, 1] (NaN даёт 0: сравнение ложно).
// Low-level: два сравнения, ни во что не lowers.
// Cost: регистры; без аллокаций.
// Thread: any.
constexpr float Clamp01(float v) noexcept {
  if (!(v >= 0.0f))
    return 0.0f;
  if (v > 1.0f)
    return 1.0f;
  return v;
}

// What: возраст наблюдения в секундах (сброс часов мира даёт 0, не минус).
// Low-level: вычитание + max с нулём, ни во что не lowers.
// Cost: регистры; без аллокаций.
// Thread: any.
constexpr float AgeSec(float now, float seen_at) noexcept {
  const float age = now - seen_at;
  return age > 0.0f ? age : 0.0f;
}

// What: линейное затухание доверия 1 -> 0 за forget_sec (0 — всё забыто).
// Low-level: арифметика, ни во что не lowers.
// Cost: регистры; без аллокаций.
// Thread: any.
constexpr float DecayConf(float conf_at, float age, float forget_sec) noexcept {
  if (forget_sec <= 0.0f)
    return conf_at;
  if (age >= forget_sec)
    return 0.0f;
  return conf_at * (1.0f - age / forget_sec);
}

} // namespace detail_belief

// Скаляры, для которых Ghost умеет интервал и выборку: значение целиком
// в секундах (float) или строго типизированная длительность (Duration).
// Позиции идут отдельной веткой (WorldPos), остальные игровые единицы
// caller переводит явно — молчаливых преобразований единиц нет.
template <typename U>
concept ScalarBelief =
    std::is_same_v<U, float> || std::is_same_v<U, Duration>;

// What: конфигурация модели Ghost (I-05/I-06): кап скорости для радиуса,
// базовый радиус при нулевом возрасте, время полного забывания.
// Low-level: чистые данные, ни во что не lowers.
// Cost: нет.
// Thread: any.
struct GhostCfg {
  Speed max_speed{550.0f};
  Distance base_radius{150.0f};
  Duration forget_after{30.0f};
};

// Hidden position/state of one unseen unit (I-05/I-06): last observation
// plus drift, explicit age, confidence at observation time. Predict
// extrapolates linearly (positions) or holds (scalars) with decaying
// confidence; Radius is the confidence interval for positions.
// What: скрытое значение одного невидимого юнита: последнее наблюдение,
// дрейф, время и доверие в момент наблюдения.
// Low-level: только память экземпляра, вербов хоста нет (входы даёт caller).
// Cost: все методы O(1); без аллокаций.
// Thread: owning thread (обычно игровой тик).
template <typename T> class Ghost {
public:
  // What: пустое убеждение (Has() ложно, Predict — нулевое доверие).
  // Low-level: обнуление полей, ни во что не lowers.
  // Cost: нет.
  // Thread: any.
  constexpr Ghost() noexcept = default;

  // What: есть ли хоть одно наблюдение.
  // Low-level: чтение флага, ни во что не lowers.
  // Cost: нет.
  // Thread: any.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: нет.
  // Source: —
  // Since: —
  constexpr bool Has() const noexcept { return has_; }

  // What: возраст убеждения в секундах (0 без наблюдений и при сбросе часов).
  // Low-level: вычитание + max, ни во что не lowers.
  // Cost: регистры; без аллокаций.
  // Thread: any.
  // Unit: Duration (тип возврата)
  // Thread level: Any
  // Phase: —
  // Price: Cheap — регистры; без аллокаций.
  // Source: —
  // Since: —
  constexpr Duration Age(float now) const noexcept {
    if (!has_)
      return Duration{0.0f};
    return Duration{detail_belief::AgeSec(now, seen_at_)};
  }

  // What: записать наблюдение скаляра (виден: позиция/состояние + доверие).
  // Low-level: запись полей, ни во что не lowers.
  // Cost: одна копия T; без аллокаций.
  // Thread: owning thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — одна копия T; без аллокаций.
  // Source: —
  // Since: —
  constexpr void Observe(const T &v, float now, float conf) noexcept {
    anchor_ = v;
    drift_ = WorldVec{};
    seen_at_ = now;
    conf_at_ = detail_belief::Clamp01(conf);
    has_ = true;
  }

  // What: записать наблюдение позиции со скоростью (виден: Pos + Velocity).
  // Дрейф режется капом cfg при прогнозе, а не здесь (сырое наблюдение цело).
  // Low-level: запись полей, ни во что не lowers.
  // Cost: без аллокаций.
  // Thread: owning thread.
  template <typename U = T>
  requires(std::is_same_v<U, WorldPos>)
  constexpr void ObservePos(WorldPos p, WorldVec vel, float now,
                            float conf) noexcept {
    anchor_ = p;
    drift_ = vel;
    seen_at_ = now;
    conf_at_ = detail_belief::Clamp01(conf);
    has_ = true;
  }

  // What: точечная оценка скрытого значения с затухающим доверием
  // (I-05/I-06: позиции — линейный дрейф, скаляры — удержание).
  // Low-level: арифметика над полями, ни во что не lowers.
  // Cost: O(1); без аллокаций.
  // Thread: any.
  fn::Estimate<T> Predict(float now,
                          const GhostCfg &cfg = GhostCfg{}) const noexcept {
    if (!has_)
      return fn::Estimate<T>{T{}, 0.0f, kModelGhost};
    const float age = detail_belief::AgeSec(now, seen_at_);
    const float conf =
        detail_belief::DecayConf(conf_at_, age, cfg.forget_after.seconds);
    if constexpr (std::is_same_v<T, WorldPos>) {
      WorldVec v = drift_;
      const float spd2 = v.x * v.x + v.y * v.y;
      const float cap = cfg.max_speed.ups;
      if (spd2 > cap * cap && spd2 > 0.0f) {
        // Дрейф быстрее капа — ошибка наблюдения: режем до капа, длина
        // через детерминированный fn::Sqrt (без libm в .obj).
        const float k = cap / fn::Sqrt(spd2);
        v = WorldVec{v.x * k, v.y * k, v.z * k};
      }
      const WorldPos p = anchor_ + WorldVec{v.x * age, v.y * age, 0.0f};
      return fn::Estimate<T>{p, conf, kModelGhost};
    } else {
      return fn::Estimate<T>{anchor_, conf, kModelGhost};
    }
  }

  // What: радиус диска неопределённости позиции (доверительный интервал,
  // I-05): база + кап скорости × возраст. Только для WorldPos.
// Low-level: умножение Speed × Duration + сложение, ни во что не lowers.
  // Cost: регистры; без аллокаций.
  // Thread: any.
  template <typename U = T>
  requires(std::is_same_v<U, WorldPos>)
  Distance Radius(float now,
                 const GhostCfg &cfg = GhostCfg{}) const noexcept {
    if (!has_)
      return cfg.base_radius;
    const float age = detail_belief::AgeSec(now, seen_at_);
    return cfg.base_radius + cfg.max_speed * Duration{age};
  }

  // What: вероятность, что скрытая позиция внутри круга (center, radius)
  // при равномерной массе в диске (I-05: P(в зоне)): 1 — диск целиком
  // внутри, 0 — не пересекаются, иначе линейный спад. Без наблюдений — 0.
  // Low-level: Dist + арифметика, ни во что не lowers.
  // Cost: один корень (Dist); без аллокаций.
  // Thread: any.
  template <typename U = T>
  requires(std::is_same_v<U, WorldPos>)
  float ChanceWithin(WorldPos center, Distance radius, float now,
                     const GhostCfg &cfg = GhostCfg{}) const noexcept {
    if (!has_)
      return 0.0f;
    const WorldPos p = Predict(now, cfg).Raw();
    const float d = Dist(p, center).units;
    const float reach = Radius(now, cfg).units;
    const float r = radius.units;
    if (reach <= 0.0f)
      return d <= r ? 1.0f : 0.0f;
    if (d + reach <= r)
      return 1.0f;
    if (d >= reach + r)
      return 0.0f;
    return detail_belief::Clamp01(1.0f - (d + reach - r) / (2.0f * reach));
  }

  // What: случайная точка из диска неопределённости для ветвей поиска
  // (I-12 ISMCTS: Sample скрытого мира). Детерминирована сидом; квадратная
  // выборка с до 4 попыток (без тригонометрии и libm), fallback — центр.
  // Low-level: fn::Pcg32 + арифметика, ни во что не lowers.
  // Cost: до 4 проб; без аллокаций.
  // Thread: any (генератор принадлежит вызывающему).
  template <typename U = T>
  requires(std::is_same_v<U, WorldPos>)
  WorldPos Sample(fn::Pcg32 &rng, float now,
                  const GhostCfg &cfg = GhostCfg{}) const noexcept {
    const WorldPos center =
        has_ ? Predict(now, cfg).Raw() : WorldPos{};
    const float reach = has_ ? Radius(now, cfg).units : 0.0f;
    if (!(reach > 0.0f))
      return center;
    for (int i = 0; i < 4; ++i) {
      const float dx = rng.NextFloat(-reach, reach);
      const float dy = rng.NextFloat(-reach, reach);
      if (dx * dx + dy * dy <= reach * reach)
        return WorldPos{center.x + dx, center.y + dy, center.z};
    }
    return center;
  }

  // What: сбросить убеждение (юнит подтверждён мёртвым/нерелевантным).
  // Low-level: сброс флага, ни во что не lowers.
  // Cost: нет.
  // Thread: owning thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: нет.
  // Source: —
  // Since: —
  constexpr void Clear() noexcept { has_ = false; }

  constexpr bool operator==(const Ghost &) const noexcept = default;

private:
  T anchor_{};
  WorldVec drift_{};
  float seen_at_ = 0.0f;
  float conf_at_ = 0.0f;
  bool has_ = false;
};

// Явный интервал скаляра отдельно от Predict (оценка — точка с доверием,
// окно — пара границ): caller задаёт допуск в единицах T.
template <typename T>
requires ScalarBelief<T>
struct ScalarWindow {
  T lo{};
  T hi{};

  constexpr bool operator==(const ScalarWindow &) const noexcept = default;
};

// What: окно скалярного убеждения [v - hw, v + hw] (I-06), где
// hw = tol + grow_per_sec × возраст; без наблюдений окно — точка T{}.
// Low-level: арифметика T + возраст, ни во что не lowers.
// Cost: O(1); без аллокаций.
// Thread: any.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — O(1); без аллокаций.
// Source: —
// Since: —
template <typename T>
requires ScalarBelief<T>
inline ScalarWindow<T> GhostInterval(const Ghost<T> &g, float now, T tol,
                                     T grow_per_sec) noexcept {
  if (!g.Has())
    return ScalarWindow<T>{T{}, T{}};
  const float age = g.Age(now).seconds;
  const T v = g.Predict(now).Raw();
  const T hw = static_cast<T>(tol + grow_per_sec * age);
  return ScalarWindow<T>{static_cast<T>(v - hw), static_cast<T>(v + hw)};
}

// What: равномерная выборка скаляра из окна (I-12: Sample для ветвей).
// Low-level: GhostInterval + fn::Pcg32, ни во что не lowers.
// Cost: O(1); без аллокаций.
// Thread: any (генератор принадлежит вызывающему).
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — O(1); без аллокаций.
// Source: —
// Since: —
template <typename T>
requires ScalarBelief<T>
inline T GhostSample(const Ghost<T> &g, fn::Pcg32 &rng, float now, T tol,
                     T grow_per_sec) noexcept {
  const ScalarWindow<T> w = GhostInterval(g, now, tol, grow_per_sec);
  if constexpr (std::is_same_v<T, float>) {
    return rng.NextFloat(w.lo, w.hi);
  } else {
    const float f = rng.NextFloat(w.lo.seconds, w.hi.seconds);
    return T{f};
  }
}

// Намерения врага (I-07): распределение поверх позиций и состояния.
// Набор намерений — минимальный рабочий: Unknown держит остаточную массу,
// чтобы слабые улики не превращались в уверенность; Defend отдельно нет —
// геометрия «рядом с нами/далеко» уже различает Farm и Push через зону
// (Ghost::ChanceWithin), второе имя для того же было бы шумом.

// What: гипотеза о намерении врага (I-07); Unknown — «улик мало».
// Low-level: байт-перечисление, ни во что не lowers.
// Cost: нет.
// Thread: any.
enum class Intent : uint8_t {
  Unknown = 0,
  Farm = 1,
  Push = 2,
  Gank = 3,
  Roshan = 4,
  Retreat = 5,
};

// What: число гипотез намерений (размер массива вероятностей).
// Low-level: константа, ни во что не lowers.
// Cost: нет.
// Thread: any.
inline constexpr size_t kIntentCount = 6;

// What: наблюдаемые признаки из легальных данных (I-04 -> I-07):
// возраст последнего видения, дистанция последнего видения до наших,
// направление движения (-1 от нас, +1 к нам), фактор инициации (Blink/BKB
// caller свёл к bool — строк и ItemId внутри нет), ночь, минута игры,
// число наших рядом с угрожаемой точкой.
// Low-level: чистые данные, ни во что не lowers.
// Cost: нет.
// Thread: any.
struct IntentFeatures {
  float missing_sec = 0.0f;
  float dist_to_ally = 0.0f;
  float approach = 0.0f;
  bool has_initiation = false;
  bool night = false;
  float game_min = 0.0f;
  uint8_t allies_near = 0;
};

// What: веса явных правил ScoreIntents (I-26: настраивает автор, хост
// ничего не подбирает). Поля — вклады 0..1 и база Unknown.
// Low-level: чистые данные, ни во что не lowers.
// Cost: нет.
// Thread: any.
struct IntentCfg {
  float unknown_base = 0.6f;
  float gank_missing = 0.45f;
  float gank_approach = 0.35f;
  float gank_near = 0.20f;
  float gank_init = 0.35f;
  float gank_night = 0.12f;
  float farm_seen = 0.50f;
  float farm_early = 0.30f;
  float farm_far = 0.20f;
  float push_near = 0.50f;
  float push_alone = 0.40f;
  float push_late = 0.20f;
  float rosh_late = 0.50f;
  float rosh_missing = 0.30f;
  float rosh_far = 0.20f;
  float retreat_away = 0.50f;
  float retreat_seen = 0.30f;
  float retreat_far = 0.20f;
  float miss_horizon = 20.0f;
  float near_horizon = 6000.0f;
  float late_start = 15.0f;
  float late_span = 25.0f;
  float early_span = 30.0f;
};

// What: распределение вероятностей по Intent (сумма 1, порядок enum).
// Low-level: плоский массив, ни во что не lowers.
// Cost: нет.
// Thread: any.
struct IntentScores {
  float p[kIntentCount]{};

  constexpr float operator[](Intent i) const noexcept {
    return p[static_cast<size_t>(i)];
  }

  constexpr bool operator==(const IntentScores &) const noexcept = default;
};

// What: индекс argmax (ничья — меньший enum: Unknown бьёт ничью,
// слабые улики не превращаются в действие).
// Low-level: линейный проход, ни во что не lowers.
// Cost: O(намерений); без аллокаций.
// Thread: any.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — O(намерений); без аллокаций.
// Source: —
// Since: —
constexpr Intent BestIntent(const IntentScores &s) noexcept {
  size_t best = 0;
  for (size_t i = 1; i < kIntentCount; ++i) {
    if (s.p[i] > s.p[best])
      best = i;
  }
  return static_cast<Intent>(best);
}

// What: оценка намерений явными правилами без ML (I-07, I-25): вклады
// признаков суммируются по весам cfg, остаточная масса — Unknown,
// затем нормировка. Детерминирована: те же признаки — те же вероятности.
// Low-level: только арифметика признаков, вербов хоста нет.
// Cost: O(намерений); без аллокаций.
// Thread: any.
constexpr IntentScores ScoreIntents(const IntentFeatures &f,
                                    const IntentCfg &cfg = IntentCfg{}) noexcept {
  const float miss_h = cfg.miss_horizon > 0.0f ? cfg.miss_horizon : 1.0f;
  const float near_h = cfg.near_horizon > 0.0f ? cfg.near_horizon : 1.0f;
  float miss = f.missing_sec / miss_h;
  miss = miss < 0.0f ? 0.0f : (miss > 1.0f ? 1.0f : miss);
  float nearness = 1.0f - f.dist_to_ally / near_h;
  nearness = nearness < 0.0f ? 0.0f : (nearness > 1.0f ? 1.0f : nearness);
  float toward = (f.approach + 1.0f) * 0.5f;
  toward = toward < 0.0f ? 0.0f : (toward > 1.0f ? 1.0f : toward);
  const float away = 1.0f - toward;
  const float seen = 1.0f - miss;
  const float farness = 1.0f - nearness;
  float early = 1.0f - f.game_min / cfg.early_span;
  early = early < 0.0f ? 0.0f : (early > 1.0f ? 1.0f : early);
  float late = (f.game_min - cfg.late_start) / cfg.late_span;
  late = late < 0.0f ? 0.0f : (late > 1.0f ? 1.0f : late);
  const float alone =
      f.allies_near == 0 ? 1.0f : (f.allies_near == 1 ? 0.4f : 0.0f);

  IntentScores s{};
  s.p[static_cast<size_t>(Intent::Unknown)] = cfg.unknown_base;
  s.p[static_cast<size_t>(Intent::Farm)] =
      cfg.farm_seen * seen + cfg.farm_early * early + cfg.farm_far * farness;
  s.p[static_cast<size_t>(Intent::Push)] =
      cfg.push_near * nearness + cfg.push_alone * alone + cfg.push_late * late;
  s.p[static_cast<size_t>(Intent::Gank)] =
      cfg.gank_missing * miss + cfg.gank_approach * toward +
      cfg.gank_near * nearness + (f.has_initiation ? cfg.gank_init : 0.0f) +
      (f.night ? cfg.gank_night : 0.0f);
  s.p[static_cast<size_t>(Intent::Roshan)] =
      cfg.rosh_late * late + cfg.rosh_missing * miss + cfg.rosh_far * farness;
  s.p[static_cast<size_t>(Intent::Retreat)] =
      cfg.retreat_away * away * seen + cfg.retreat_seen * seen +
      cfg.retreat_far * farness;
  float total = 0.0f;
  for (size_t i = 0; i < kIntentCount; ++i)
    total += s.p[i];
  if (!(total > 0.0f)) {
    s.p[static_cast<size_t>(Intent::Unknown)] = 1.0f;
    return s;
  }
  for (size_t i = 0; i < kIntentCount; ++i)
    s.p[i] /= total;
  return s;
}

// Сглаженная история намерений одного врага (I-07: частоты с байесовским
// сглаживанием — экспоненциальное среднее вместо подсчёта категорий).
// What: сглаживание оценок намерений во времени (I-07): экспоненциальное
// среднее, первое наблюдение копируется, дальше — смесь со старым.
// Low-level: только память экземпляра, вербов нет.
// Cost: Update O(намерений); без аллокаций.
// Thread: owning thread.
class IntentFilter {
public:
  // What: пустой фильтр (Best — Unknown, пока нет наблюдений).
  // Low-level: обнуление, ни во что не lowers.
  // Cost: нет.
  // Thread: any.
  constexpr IntentFilter() noexcept = default;

  // What: есть ли хоть одно обновление.
  // Low-level: чтение флага, ни во что не lowers.
  // Cost: нет.
  // Thread: any.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: нет.
  // Source: —
  // Since: —
  constexpr bool Has() const noexcept { return has_; }

  // What: подмешать новое наблюдение (alpha — вес нового, 0..1 с зажимом).
  // Low-level: взвешенная сумма массивов, ни во что не lowers.
  // Cost: O(намерений); без аллокаций.
  // Thread: owning thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(намерений); без аллокаций.
  // Source: —
  // Since: —
  constexpr void Update(const IntentScores &obs, float alpha) noexcept {
    const float a =
        alpha < 0.0f ? 0.0f : (alpha > 1.0f ? 1.0f : alpha);
    if (!has_) {
      cur_ = obs;
      has_ = true;
      return;
    }
    for (size_t i = 0; i < kIntentCount; ++i)
      cur_.p[i] = cur_.p[i] * (1.0f - a) + obs.p[i] * a;
  }

  // What: текущее сглаженное распределение (пусто — все нули).
  // Low-level: чтение полей, ни во что не lowers.
  // Cost: копия 6 чисел.
  // Thread: any.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: копия 6 чисел.
  // Source: —
  // Since: —
  IntentScores Scores() const noexcept { return cur_; }

  // What: лидирующее намерение сглаженной истории.
  // Low-level: BestIntent над cur_, ни во что не lowers.
  // Cost: O(намерений); без аллокаций.
  // Thread: any.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(намерений); без аллокаций.
  // Source: —
  // Since: —
  Intent Best() const noexcept { return BestIntent(cur_); }

  // What: отрыв лидера от второго (мера уверенности модели, I-14:
  // доля эксплуатации растёт с уверенностью).
  // Low-level: один проход, ни во что не lowers.
  // Cost: O(намерений); без аллокаций.
  // Thread: any.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(намерений); без аллокаций.
  // Source: —
  // Since: —
  float Margin() const noexcept {
    float top = 0.0f;
    float second = 0.0f;
    for (size_t i = 0; i < kIntentCount; ++i) {
      const float v = cur_.p[i];
      if (v > top) {
        second = top;
        top = v;
      } else if (v > second) {
        second = v;
      }
    }
    return top - second;
  }

  // What: сбросить историю (матч/герой сменился).
  // Low-level: сброс флага и массива, ни во что не lowers.
  // Cost: нет.
  // Thread: owning thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: нет.
  // Source: —
  // Since: —
  constexpr void Clear() noexcept {
    has_ = false;
    cur_ = IntentScores{};
  }

  constexpr bool operator==(const IntentFilter &) const noexcept = default;

private:
  IntentScores cur_{};
  bool has_ = false;
};

// Таймеры событий (I-30): предсказанное значение с окном и вероятностью
// готовности. Видели событие — точный отсчёт; не видели — честное
// «неизвестно» с prior готовности, а не выдуманный тайминг патча.

// What: prior готовности, когда событие ни разу не видели (I-30):
// данных нет — 0.5, а не 0/1.
// Low-level: константа, ни во что не lowers.
// Cost: нет.
// Thread: any.
inline constexpr float kUnseenReadyPrior = 0.5f;

// What: предсказание таймера (I-30): точечный остаток с доверием,
// окно [lo, hi] (Duration{-1} — граница неизвестна) и P(уже готово).
// Low-level: чистые данные, ни во что не lowers.
// Cost: нет.
// Thread: any.
struct PredictedTimer {
  fn::Estimate<Duration> remaining{};
  Duration lo{Duration{-1.0f}};
  Duration hi{Duration{-1.0f}};
  float ready_prob = kUnseenReadyPrior;

  constexpr bool operator==(const PredictedTimer &) const noexcept = default;
};

// What: неизвестный таймер одной строкой (нет наблюдений).
// Low-level: конструкт значения, ни во что не lowers.
// Cost: нет.
// Thread: any.
// Unit: —
// Thread level: Any
// Phase: —
// Price: нет.
// Source: —
// Since: —
inline PredictedTimer UnknownTimer() noexcept {
  PredictedTimer t{};
  t.remaining = fn::Estimate<Duration>{Duration{-1.0f}, 0.0f, kModelTimer};
  t.lo = Duration{-1.0f};
  t.hi = Duration{-1.0f};
  t.ready_prob = kUnseenReadyPrior;
  return t;
}

// Убеждение о перезарядке врага (I-06/I-30): видели каст — точный остаток
// (момент + полный откат известны); не видели — UnknownTimer.
// What: скрытый откат способности врага по моменту видимого каста.
// Low-level: только память экземпляра, вербов нет.
// Cost: все методы O(1); без аллокаций.
// Thread: owning thread.
class CooldownBelief {
public:
  // What: пустое убеждение (Predict — UnknownTimer).
  // Low-level: обнуление, ни во что не lowers.
  // Cost: нет.
  // Thread: any.
  constexpr CooldownBelief() noexcept = default;

  // What: есть ли наблюдённый каст.
  // Low-level: чтение флага, ни во что не lowers.
  // Cost: нет.
  // Thread: any.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: нет.
  // Source: —
  // Since: —
  constexpr bool Has() const noexcept { return has_; }

  // What: записать видимый каст (момент + полный откат из спец-значений).
  // Low-level: запись полей, ни во что не lowers.
  // Cost: нет.
  // Thread: owning thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: нет.
  // Source: —
  // Since: —
  constexpr void ObserveCast(float now, Duration cd_total) noexcept {
    cast_at_ = now;
    cd_total_ = cd_total.seconds > 0.0f ? cd_total.seconds : 0.0f;
    has_ = true;
  }

  // What: предсказать остаток отката (I-30): остаток > 0 — не готова
  // (ready 0, окно-точка), иначе готова (ready 1, остаток 0).
  // Low-level: арифметика, ни во что не lowers.
  // Cost: O(1); без аллокаций.
  // Thread: any.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(1); без аллокаций.
  // Source: —
  // Since: —
  PredictedTimer Predict(float now) const noexcept {
    if (!has_)
      return UnknownTimer();
    const float age = detail_belief::AgeSec(now, cast_at_);
    const float rem = cd_total_ - age;
    PredictedTimer t{};
    if (rem <= 0.0f) {
      t.remaining = fn::Estimate<Duration>{Duration{0.0f}, 1.0f, kModelTimer};
      t.lo = Duration{0.0f};
      t.hi = Duration{0.0f};
      t.ready_prob = 1.0f;
    } else {
      t.remaining =
          fn::Estimate<Duration>{Duration{rem}, 1.0f, kModelTimer};
      t.lo = Duration{rem};
      t.hi = Duration{rem};
      t.ready_prob = 0.0f;
    }
    return t;
  }

  // What: сбросить убеждение (способность изучена заново/герой сменился).
  // Low-level: сброс флага, ни во что не lowers.
  // Cost: нет.
  // Thread: owning thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: нет.
  // Source: —
  // Since: —
  constexpr void Clear() noexcept { has_ = false; }

  constexpr bool operator==(const CooldownBelief &) const noexcept = default;

private:
  float cast_at_ = 0.0f;
  float cd_total_ = 0.0f;
  bool has_ = false;
};

// Убеждение о возрождении врага (I-30): видели смерть — точный остаток
// (момент + длительность из табло); не видели — UnknownTimer.
// What: скрытый таймер возрождения врага по моменту видимой смерти.
// Low-level: только память экземпляра, вербов нет.
// Cost: все методы O(1); без аллокаций.
// Thread: owning thread.
class RespawnBelief {
public:
  // What: пустое убеждение (Predict — UnknownTimer).
  // Low-level: обнуление, ни во что не lowers.
  // Cost: нет.
  // Thread: any.
  constexpr RespawnBelief() noexcept = default;

  // What: есть ли наблюдённая смерть.
  // Low-level: чтение флага, ни во что не lowers.
  // Cost: нет.
  // Thread: any.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: нет.
  // Source: —
  // Since: —
  constexpr bool Has() const noexcept { return has_; }

  // What: записать видимую смерть (момент + длительность возрождения).
  // Low-level: запись полей, ни во что не lowers.
  // Cost: нет.
  // Thread: owning thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: нет.
  // Source: —
  // Since: —
  constexpr void ObserveDeath(float now, Duration respawn_len) noexcept {
    died_at_ = now;
    respawn_len_ = respawn_len.seconds > 0.0f ? respawn_len.seconds : 0.0f;
    has_ = true;
  }

  // What: предсказать остаток возрождения (I-30): остаток > 0 — мёртв
  // (ready 0 = ещё не жив), иначе жив (ready 1, остаток 0).
  // Low-level: арифметика, ни во что не lowers.
  // Cost: O(1); без аллокаций.
  // Thread: any.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(1); без аллокаций.
  // Source: —
  // Since: —
  PredictedTimer Predict(float now) const noexcept {
    if (!has_)
      return UnknownTimer();
    const float age = detail_belief::AgeSec(now, died_at_);
    const float rem = respawn_len_ - age;
    PredictedTimer t{};
    if (rem <= 0.0f) {
      t.remaining = fn::Estimate<Duration>{Duration{0.0f}, 1.0f, kModelTimer};
      t.lo = Duration{0.0f};
      t.hi = Duration{0.0f};
      t.ready_prob = 1.0f;
    } else {
      t.remaining =
          fn::Estimate<Duration>{Duration{rem}, 1.0f, kModelTimer};
      t.lo = Duration{rem};
      t.hi = Duration{rem};
      t.ready_prob = 0.0f;
    }
    return t;
  }

  // What: сбросить убеждение (ошибка наблюдения/герой выкуплен).
  // Low-level: сброс флага, ни во что не lowers.
  // Cost: нет.
  // Thread: owning thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: нет.
  // Source: —
  // Since: —
  constexpr void Clear() noexcept { has_ = false; }

  constexpr bool operator==(const RespawnBelief &) const noexcept = default;

private:
  float died_at_ = 0.0f;
  float respawn_len_ = 0.0f;
  bool has_ = false;
};

// Периодическое событие матча (руны, I-30): видели забор — следующий спавн
// через период; периода нет или наблюдений нет — UnknownTimer.
// What: таймер периодического события по моменту наблюдения и периоду.
// Low-level: только память экземпляра, вербов нет.
// Cost: все методы O(1); без аллокаций.
// Thread: owning thread.
class EventTimer {
public:
  // What: пустой таймер (Predict — UnknownTimer).
  // Low-level: обнуление, ни во что не lowers.
  // Cost: нет.
  // Thread: any.
  constexpr EventTimer() noexcept = default;

  // What: есть ли наблюдённое событие.
  // Low-level: чтение флага, ни во что не lowers.
  // Cost: нет.
  // Thread: any.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: нет.
  // Source: —
  // Since: —
  constexpr bool Has() const noexcept { return has_; }

  // What: задать период спавна (типизированный; <= 0 — «период неизвестен»).
  // Low-level: запись поля, ни во что не lowers.
  // Cost: нет.
  // Thread: owning thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: нет.
  // Source: —
  // Since: —
  constexpr void SetPeriod(Duration period) noexcept {
    period_ = period.seconds > 0.0f ? period.seconds : 0.0f;
  }

  // What: записать наблюдённое событие (забор руны, падение Рошана).
  // Low-level: запись полей, ни во что не lowers.
  // Cost: нет.
  // Thread: owning thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: нет.
  // Source: —
  // Since: —
  constexpr void ObserveEvent(float now) noexcept {
    last_at_ = now;
    has_ = true;
  }

  // What: предсказать время до следующего события (I-30): остаток > 0 —
  // ждём (ready 0), иначе событие должно было случиться (ready 1).
  // Low-level: арифметика, ни во что не lowers.
  // Cost: O(1); без аллокаций.
  // Thread: any.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(1); без аллокаций.
  // Source: —
  // Since: —
  PredictedTimer Predict(float now) const noexcept {
    if (!has_ || !(period_ > 0.0f))
      return UnknownTimer();
    const float age = detail_belief::AgeSec(now, last_at_);
    const float rem = period_ - age;
    PredictedTimer t{};
    if (rem <= 0.0f) {
      t.remaining = fn::Estimate<Duration>{Duration{0.0f}, 1.0f, kModelTimer};
      t.lo = Duration{0.0f};
      t.hi = Duration{0.0f};
      t.ready_prob = 1.0f;
    } else {
      t.remaining =
          fn::Estimate<Duration>{Duration{rem}, 1.0f, kModelTimer};
      t.lo = Duration{rem};
      t.hi = Duration{rem};
      t.ready_prob = 0.0f;
    }
    return t;
  }

  // What: сбросить таймер (событие больше не отслеживается).
  // Low-level: сброс флага, ни во что не lowers.
  // Cost: нет.
  // Thread: owning thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: нет.
  // Source: —
  // Since: —
  constexpr void Clear() noexcept { has_ = false; }

  constexpr bool operator==(const EventTimer &) const noexcept = default;

private:
  float last_at_ = 0.0f;
  float period_ = 0.0f;
  bool has_ = false;
};

namespace belief_checks {
// Нулевая цена в .obj: убеждения — плоские POD без vtable.
static_assert(std::is_trivially_copyable_v<Ghost<WorldPos>>);
static_assert(std::is_trivially_copyable_v<Ghost<float>>);
static_assert(std::is_trivially_copyable_v<Ghost<Duration>>);
static_assert(std::is_trivially_copyable_v<IntentFilter>);
static_assert(std::is_trivially_copyable_v<CooldownBelief>);
static_assert(std::is_trivially_copyable_v<RespawnBelief>);
static_assert(std::is_trivially_copyable_v<EventTimer>);
// Пустые признаки: Unknown держит остаточную массу (слабые улики
// не превращаются в уверенность), нормировка не делит на ноль.
// Одной строкой со static_assert первым словом: api_docs-парсер пропускает
// такие строки целиком (как в fn::estimate_checks).
static_assert(ScoreIntents(IntentFeatures{}).p[static_cast<size_t>(Intent::Unknown)] > 0.0f);
} // namespace belief_checks

} // namespace dota::belief
