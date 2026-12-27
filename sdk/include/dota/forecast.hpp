#pragma once

// dota/forecast.hpp — перехват цели как обычное значение с доверием
// (SAM-205, план v3 A-11). Линейная модель поверх скорости юнита; интерфейс
// расширяемый: своя модель — любой PredictModel-каллабл
// (unit, ahead) -> Estimate<WorldPos>, без наследования и виртуалов.

#include "dota/entities.hpp"
#include "fn/estimate.hpp"
#include "fn/math.hpp"

#include <concepts>
#include <cstdint>
#include <span>

namespace dota::predict {

// What: идентификатор линейной модели прогноза (скорость × время).
// Low-level: константа dota::Hash("predict.linear"); та же, что в CNPC::PosIn.
// Cost: нет.
// Thread: any.
// Unit: —
// Thread level: Any
// Phase: —
// Price: нет.
// Source: —
// Since: —
inline constexpr uint32_t kModelLinear = Hash("predict.linear");

// What: модель оценки по статическим формулам, а не по позиции:
// урон/лечение из спец-значений (dmg::Predict/PredictHeal). Точке в поле
// model нельзя врать про позиционный трекинг — отдельная provenance.
// Low-level: константа dota::Hash("predict.formula").
// Cost: нет.
// Thread: any.
// Unit: —
// Thread level: Any
// Phase: —
// Price: нет.
// Source: —
// Since: —
inline constexpr uint32_t kModelFormula = Hash("predict.formula");

// What: модель прогноза вдоль навигационного пути (GridNav/Nav-вербы,
// обход препятствий) вместо прямой.
// Low-level: константа dota::Hash("predict.path").
// Cost: нет.
// Thread: any.
// Unit: —
// Thread level: Any
// Phase: —
// Price: нет.
// Source: —
// Since: —
inline constexpr uint32_t kModelPath = Hash("predict.path");

// What: линейная модель со скидкой доверия при развороте цели
// (рыскание отличается от курса: цель меняет направление).
// Low-level: константа dota::Hash("predict.turn").
// Cost: нет.
// Thread: any.
// Unit: —
// Thread level: Any
// Phase: —
// Price: нет.
// Source: —
// Since: —
inline constexpr uint32_t kModelTurn = Hash("predict.turn");

// What: пользовательская модель прогноза: (цель, горизонт) -> точка с доверием.
// Low-level: концепт поверх каллабела, ни во что не lowers.
// Cost: нет.
// Thread: any.
template <typename M>
concept PredictModel =
    requires(const M &m, const CNPC &u, Duration ahead) {
      { m(u, ahead) } -> std::same_as<fn::Estimate<WorldPos>>;
    };

// What: линейный прогноз позиции цели (скорость × время, по следу пути нет
// данных — см. PredictModel для своих моделей).
// Low-level: CNPC::PosIn (NPC_PredictPos + Velocity/IsDormant/Pos).
// Cost: до четырёх вербов; без аллокаций.
// Thread: game thread, любая фаза чтения сущностей.
// Unit: —
// Thread level: Game
// Phase: game thread, любая фаза чтения сущностей.
// Price: Cheap — до четырёх вербов; без аллокаций.
// Source: —
// Since: —
inline fn::Estimate<WorldPos> Linear(const CNPC &target,
                                     Duration ahead) noexcept {
  return target.PosIn(ahead);
}

// What: точка упреждения для снаряда со скоростью speed и задержкой delay:
// наименьшее u >= 0 с |d' + vel·u| = speed·u, где d' — дистанция с учётом
// смещения цели за delay. Без решения (цель уходит) — прогноз на
// delay + dist/speed с половинным доверием.
// Low-level: позиции/скорость обеих сторон + PosIn, без новых вербов.
// Cost: чтение двух позиций и скорости; без аллокаций.
// Thread: game thread, любая фаза чтения сущностей.
template <PredictModel M = decltype([](const CNPC &u, Duration a) noexcept {
           return u.PosIn(a);
         })>
fn::Estimate<WorldPos>
Intercept(const CNPC &caster, const CNPC &target, Speed speed, Duration delay,
          const M &model = {}) noexcept {
  const WorldPos origin =
      caster.Pos().Map([](const Vector &v) noexcept {
        return WorldPos{v.x, v.y, v.z};
      }).ValueOr(WorldPos{});
  const WorldPos tp =
      target.Pos().Map([](const Vector &v) noexcept {
        return WorldPos{v.x, v.y, v.z};
      }).ValueOr(WorldPos{});
  const Vec3 vel = target.Velocity();
  const float dx = (tp.x - origin.x) + vel.x * delay.seconds;
  const float dy = (tp.y - origin.y) + vel.y * delay.seconds;
  const float s = speed.ups;
  const float vv = vel.x * vel.x + vel.y * vel.y;
  const float a = vv - s * s;
  const float b = 2.0f * (dx * vel.x + dy * vel.y);
  const float c = dx * dx + dy * dy;
  float u = -1.0f;
  if (a > 1e-6f || a < -1e-6f) {
    const float disc = b * b - 4.0f * a * c;
    if (disc >= 0.0f) {
      // float sqrt без <cmath>: fn::Sqrt детерминирован (R-18).
      const float root = fn::Sqrt(disc);
      const float u1 = (-b - root) / (2.0f * a);
      const float u2 = (-b + root) / (2.0f * a);
      if (u1 >= 0.0f && u2 >= 0.0f)
        u = u1 < u2 ? u1 : u2;
      else if (u1 >= 0.0f)
        u = u1;
      else if (u2 >= 0.0f)
        u = u2;
    }
  } else if (b < -1e-6f) {
    // a≈0: скорости равны, уравнение вырождается в b·u + c = 0, c ≥ 0 —
    // корень u = -c/b неотрицателен только при b < 0 (цель сближается).
    const float ulin = -c / b;
    if (ulin >= 0.0f)
      u = ulin;
  }
  if (u < 0.0f) {
    const float dist = fn::Sqrt(c);
    const Duration ahead{delay.seconds + (s > 1.0f ? dist / s : 0.0f)};
    const fn::Estimate<WorldPos> fb = model(target, ahead);
    return fn::Estimate<WorldPos>{fb.Raw(), fb.Confidence() * 0.5f,
                                  fb.Model()};
  }
  const Duration ahead{delay.seconds + u};
  return model(target, ahead);
}

// What: прогноз вдоль навигационного пути, а не по прямой: линейная цель
// обрезается в Nav_FindSafePath, дальше идём по ломаной на speed·ahead.
// Без верба/пути — честный fallback на Linear (та же точка, та же модель).
// Доверие ниже линейного: путь длиннее прямой (kPathConfidenceScale).
// Low-level: NPC_PredictPos(clamp) + Nav_FindSafePath, без новых вербов.
// Cost: два верба + проход по вейпоинтам; без аллокаций.
// Thread: game thread, любая фаза чтения сущностей.
// Unit: —
// Thread level: Game
// Phase: game thread, любая фаза чтения сущностей.
// Price: Costly — два верба + проход по вейпоинтам; без аллокаций.
// Source: —
// Since: —
inline fn::Estimate<WorldPos> AlongPath(const CNPC &target,
                                        Duration ahead) noexcept {
  constexpr float kPathConfidenceScale = 0.8f;
  const fn::Estimate<WorldPos> lin = Linear(target, ahead);
  if (!target || lin.Confidence() <= 0.0f)
    return fn::Estimate<WorldPos>{lin.Raw(), 0.0f, kModelPath};
  const WorldPos cur = target.Pos()
                           .Map([](const Vector &v) noexcept {
                             return WorldPos{v.x, v.y, v.z};
                           })
                           .ValueOr(WorldPos{});
  const Vec3 vel = target.Velocity();
  const float speed = fn::Sqrt(vel.x * vel.x + vel.y * vel.y);
  const float travel =
      speed * (ahead.seconds > 0.0f ? ahead.seconds : 0.0f);
  if (!(travel > 0.0f) ||
      !(detail::g_Api && detail::g_Api->Nav_FindSafePath))
    return fn::Estimate<WorldPos>{lin.Raw(), lin.Confidence(), kModelLinear};
  const Vector goal{cur.x + vel.x * ahead.seconds, cur.y + vel.y * ahead.seconds,
                    cur.z};
  const std::span<const Vec3> path =
      detail::g_Api->Nav_FindSafePath(target.Id(), goal, false);
  if (path.empty())
    return fn::Estimate<WorldPos>{lin.Raw(), lin.Confidence(), kModelLinear};
  float left = travel;
  Vec3 prev{cur.x, cur.y, cur.z};
  for (size_t i = 0; i < path.size(); ++i) {
    const float leg =
        fn::Sqrt((path[i].x - prev.x) * (path[i].x - prev.x) +
                 (path[i].y - prev.y) * (path[i].y - prev.y));
    if (leg >= left && leg > 0.0f) {
      const float t = left / leg;
      const WorldPos p{prev.x + (path[i].x - prev.x) * t,
                       prev.y + (path[i].y - prev.y) * t, cur.z};
      return fn::Estimate<WorldPos>{p, lin.Confidence() * kPathConfidenceScale,
                                    kModelPath};
    }
    left -= leg;
    prev = path[i];
  }
  // Путь короче travel: цель упрётся в конец пути раньше горизонта.
  const WorldPos end{prev.x, prev.y, cur.z};
  return fn::Estimate<WorldPos>{end, lin.Confidence() * kPathConfidenceScale,
                                kModelPath};
}

// What: линейный прогноз со скидкой доверия, когда цель в развороте:
// курс скорости отличается от рыскания больше kTurnMisalignDeg —
// направление вот-вот сменится, точке верить меньше. Точка та же,
// что у Linear (хост уже учитывает clamp), меняются confidence и model.
// Low-level: PosIn + Velocity/Yaw, без новых вербов.
// Cost: как Linear плюс два чтения полей; без аллокаций.
// Thread: game thread, любая фаза чтения сущностей.
// Unit: —
// Thread level: Game
// Phase: game thread, любая фаза чтения сущностей.
// Price: Cheap — как Linear плюс два чтения полей; без аллокаций.
// Source: —
// Since: —
inline fn::Estimate<WorldPos> WithTurn(const CNPC &target,
                                       Duration ahead) noexcept {
  constexpr float kMinMoveSpeed = 25.0f;
  constexpr float kTurnMisalignDeg = 30.0f;
  constexpr float kTurningConfidenceScale = 0.5f;
  const fn::Estimate<WorldPos> base = Linear(target, ahead);
  if (base.Confidence() <= 0.0f)
    return fn::Estimate<WorldPos>{base.Raw(), 0.0f, kModelTurn};
  const Vec3 vel = target.Velocity();
  if (!(vel.x * vel.x + vel.y * vel.y >
        kMinMoveSpeed * kMinMoveSpeed))
    return fn::Estimate<WorldPos>{base.Raw(), base.Confidence(), kModelTurn};
  const AngleDeg heading{Radians{fn::Atan2(vel.y, vel.x)}};
  const float delta = target.Yaw().DeltaTo(heading).degrees;
  const float misalign = delta >= 0.0f ? delta : -delta;
  if (misalign <= kTurnMisalignDeg)
    return fn::Estimate<WorldPos>{base.Raw(), base.Confidence(), kModelTurn};
  return fn::Estimate<WorldPos>{base.Raw(),
                                base.Confidence() * kTurningConfidenceScale,
                                kModelTurn};
}

} // namespace dota::predict
