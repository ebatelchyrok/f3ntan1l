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

namespace dota::predict {

// What: идентификатор линейной модели прогноза (скорость × время).
// Low-level: константа dota::Hash("predict.linear"); та же, что в CNPC::PosIn.
// Cost: нет.
// Thread: any.
inline constexpr uint32_t kModelLinear = Hash("predict.linear");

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
  } else if (b > 1e-6f) {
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

} // namespace dota::predict
