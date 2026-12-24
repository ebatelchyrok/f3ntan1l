#pragma once

#include "dota/data_host.hpp"
#include "dota/engine_io.hpp"
#include "dota/entities.hpp"
#include "dota/generated/schema_enums_server.gen.hpp"
#include "dota/monitors.hpp"
#include "dota/player_economy.hpp"
#include "dota/simd_soa.hpp"
#include "dota/world_objects.hpp"
#include "fn/frame_arena.hpp"
#include <cmath>
#include <span>

namespace dota {

namespace detail_query {
// Score as float: plain numbers cast, strong units (Percent, Distance...)
// expose their single float field.
template <typename S> constexpr float ScoreOf(const S &s) noexcept {
  if constexpr (requires { static_cast<float>(s); })
    return static_cast<float>(s);
  else if constexpr (requires { s.value; })
    return static_cast<float>(s.value);
  else if constexpr (requires { s.units; })
    return s.units;
  else
    return s.seconds;
}
} // namespace detail_query

// Data-parallel цепочки (определены в dota/par_query.hpp). Нулевой предикат
// и шаблон запроса — только имена: этот заголовок их не материализует.
template <typename T> struct IdentityPred;
template <typename T, typename Pred> class ParQuery;

template <typename TUnit = CNPC, size_t MaxCap = 64> class UnitStream {
  std::array<TUnit, MaxCap> items_{};
  size_t count_ = 0;
  bool overflowed_ = false;
  // SAM-124 fused snapshot path: fusable filters (InRadius, Enemies/Allies,
  // Alive, NotDormant, ExcludeIllusions) record into spec_; any other Where()
  // clears fuse_ok_. FilterSnapshotRows()/FilterSnapshot() run one fused pass.
  FilterSpec spec_{};
  bool fuse_ok_ = true;

  // Where() that keeps fusion: records the FilterSpec projection, but only if
  // the chain was still fusable before this call (plain Where() clears it).
  // What: records the FilterSpec projection while keeping the chain fused (plain Where() clears fusion).
  // Low-level: Where() plus FilterSpec apply; flips fuse_ok_ back when it was set.
  // Cost: O(1) bookkeeping, no allocation.
  // Thread: any; pure chain builder.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(1) bookkeeping, no allocation.
  // Source: —
  template <typename Pred, typename Apply>
UnitStream &WhereTracked(Pred &&pred, Apply &&apply) noexcept {
    const bool was = fuse_ok_;
    Where(std::forward<Pred>(pred));
    fuse_ok_ = was;
    if (was)
      apply(spec_);
    return *this;
  }

  // Fused snapshot path (SAM-124): one pass over SoA columns via
  // dota::simd::SnapshotFilterRows (host verb AVX2/SSE2, else grid, else SSE2).
  // Valid only for fully fused chains — check Fused() first; a broken chain
  // (plain Where/Push-mix/empty-by-construction) returns 0, never partial.
  // What: reports whether the chain is still fully fused.
  // Low-level: reads fuse_ok_.
  // Cost: O(1) field read.
  // Thread: any.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(1) field read.
  // Source: —
public:
bool Fused() const noexcept { return fuse_ok_; }
    // What: returns the recorded filter projection for the fused path.
  // Low-level: reads spec_.
  // Cost: O(1) field read.
  // Thread: any.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: Cheap — O(1) field read.
    // Source: —
const FilterSpec &Spec() const noexcept { return spec_; }

    // What: runs one fused filter pass over snapshot SoA columns into row indices.
  // Low-level: simd::SnapshotFilterRows (host AVX2/SSE2 verb, else grid, else SSE2).
  // Cost: no allocation; one pass over columns.
  // Thread: any; reads a tick snapshot, emits nothing.
    // Unit: —
    // Thread level: Any
    // Phase: any; reads a tick snapshot, emits nothing.
    // Price: Cheap — no allocation; one pass over columns.
    // Source: —
size_t FilterSnapshotRows(const SoAEntityView &view, uint32_t *out_rows,
                            size_t cap,
                            const SpatialGrid *grid = nullptr) const noexcept {
    if (!fuse_ok_ || out_rows == nullptr || cap == 0)
      return 0;
    return simd::SnapshotFilterRows(view, spec_, out_rows, cap, grid);
  }

  // Same fused pass, result as tick-bound indices into the caller's buffer.
  // What: same fused pass, result as tick-bound indices into the caller buffer.
  // Low-level: FilterSnapshotRows plus tick-bound fn::FrameSpan.
  // Cost: no allocation beyond the caller buffer.
  // Thread: tick-bound result; emits nothing.
  // Unit: —
  // Thread level: Any
  // Phase: tick-bound result; emits nothing.
  // Price: Cheap — no allocation beyond the caller buffer.
  // Source: —
  fn::FrameSpan<uint32_t>
FilterSnapshot(const SnapshotView &snap, std::span<uint32_t> out,
                 const SpatialGrid *grid = nullptr) const noexcept {
    const size_t n = FilterSnapshotRows(snap.cols, out.data(), out.size(), grid);
    return fn::FrameSpan<uint32_t>(out.data(), n, snap.tick);
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  template <typename ScoreFn>
  fn::Option<TUnit> MinOptionBy(ScoreFn &&score_fn) const noexcept {
    if (count_ == 0)
      return {};
    size_t best_i = 0;
    float best_s = detail_query::ScoreOf(score_fn(items_[0]));
    for (size_t i = 1; i < count_; ++i) {
      float s = detail_query::ScoreOf(score_fn(items_[i]));
      if (s < best_s) {
        best_s = s;
        best_i = i;
      }
    }
    return items_[best_i];
  }

  constexpr UnitStream() noexcept = default;

  // Кап верба: сверх MaxCap дропает и ставит Overflowed() (не молча).
  // Возвращает false, если элемент не влез или пустой.
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  bool Push(TUnit u) noexcept {
    if (!static_cast<bool>(u))
      return false;
    // Конкретные элементы: fused-перезапуск по снапшоту им не соответствует
    // (только скалярный путь), fusion разомкнута любым Push.
    fuse_ok_ = false;
    if (count_ >= MaxCap) {
      overflowed_ = true;
      return false;
    }
    items_[count_++] = u;
    return true;
  }

  // true = часть выборки отрезана капом: .par() покрывает только префикс.
  // Полный набор без капа — dota::ParFromSpan над спаном вызывающего.
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  bool Overflowed() const noexcept { return overflowed_; }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  UnitStream &EnemiesOf(CEntity me) noexcept {
    auto my_team = me.Team();
    if (my_team == Enum::TeamNum::None) {
      count_ = 0;
      fuse_ok_ = false; // empty by construction; fused rerun would not be
      return *this;
    }
    if (fuse_ok_ && spec_.team_mode != FilterSpec::kTeamAny) {
      // Повторный фильтр команды: скаляр даёт пересечение, один FilterSpec
      // его не выражает. Только скалярно, spec_ не трогаем.
      return Where([my_team](const TUnit &u) {
        auto t = u.Team();
        return t != my_team && t != Enum::TeamNum::None;
      });
    }
    return WhereTracked(
        [my_team](const TUnit &u) {
          auto t = u.Team();
          return t != my_team && t != Enum::TeamNum::None;
        },
        [my_team](FilterSpec &s) noexcept {
          s.team_mode = FilterSpec::kTeamNotEqual;
          s.team = static_cast<uint8_t>(my_team);
          s.exclude_none_team = true; // scalar also drops TeamNum::None
        });
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  UnitStream &AlliesOf(CEntity me) noexcept {
    auto my_team = me.Team();
    if (my_team == Enum::TeamNum::None) {
      count_ = 0;
      fuse_ok_ = false; // empty by construction; fused rerun would not be
      return *this;
    }
    if (fuse_ok_ && spec_.team_mode != FilterSpec::kTeamAny) {
      // Повторный фильтр команды: скаляр даёт пересечение, один FilterSpec
      // его не выражает. Только скалярно, spec_ не трогаем.
      return Where(
          [my_team](const TUnit &u) { return u.Team() == my_team; });
    }
    return WhereTracked(
        [my_team](const TUnit &u) { return u.Team() == my_team; },
        [my_team](FilterSpec &s) noexcept {
          s.team_mode = FilterSpec::kTeamEqual;
          s.team = static_cast<uint8_t>(my_team);
        });
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  inline UnitStream &Enemies() noexcept;
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  inline UnitStream &Allies() noexcept;

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  UnitStream &InRadius(Vector center, float radius) noexcept {
    if (fuse_ok_ && spec_.has_radius) {
      // Повторный радиус: скаляр даёт пересечение кругов, один FilterSpec
      // его не выражает. Только скалярно, spec_ не трогаем.
      fuse_ok_ = false;
      if (radius < 0.0f) {
        count_ = 0;
        return *this;
      }
      float r2 = radius * radius;
      return Where([center, r2](const TUnit &u) {
        return u.Pos().ValueOr(Vector{}).DistanceSqr2D(center) <= r2;
      });
    }
    if (radius < 0.0f) {
      count_ = 0;
      // Negative radius fails ValidateSpec too, so the fused rerun is also 0.
      if (fuse_ok_) {
        spec_.has_radius = true;
        spec_.center_x = center.x;
        spec_.center_y = center.y;
        spec_.radius = radius;
      }
      return *this;
    }
    float r2 = radius * radius;
    return WhereTracked(
        [center, r2](const TUnit &u) {
          return u.Pos().ValueOr(Vector{}).DistanceSqr2D(center) <= r2;
        },
        [center, radius](FilterSpec &s) noexcept {
          s.has_radius = true;
          s.center_x = center.x;
          s.center_y = center.y;
          s.radius = radius;
        });
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  UnitStream &InRadius(Vector center, Distance radius) noexcept {
    return InRadius(center, radius.units);
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  UnitStream &InRadiusOf(CEntity center_ent, Distance radius) noexcept {
    if (!center_ent) {
      count_ = 0;
      fuse_ok_ = false; // empty by construction; fused rerun would not be
      return *this;
    }
    return InRadius(center_ent.Pos().ValueOr(Vector{}), radius.units);
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  UnitStream &ExcludeIllusions() noexcept {
    return WhereTracked(
        [](const TUnit &u) {
          if constexpr (requires { u.IsIllusion(); }) {
            return !u.IsIllusion();
          } else {
            return true;
          }
        },
        [](FilterSpec &s) noexcept {
          s.forbidden_flags |= SoAEntityView::kFlagIllusion;
        });
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  UnitStream &Exclude(CEntity other) noexcept {
    return Where([other](const TUnit &u) { return u.Id() != other.Id(); });
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  UnitStream &Alive() noexcept {
    return WhereTracked(
        [](const TUnit &u) { return u.IsAlive(); },
        [](FilterSpec &s) noexcept {
          s.required_flags |= SoAEntityView::kFlagAlive;
        });
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  UnitStream &NotDormant() noexcept {
    return WhereTracked(
        [](const TUnit &u) { return !u.IsDormant(); },
        [](FilterSpec &s) noexcept {
          s.forbidden_flags |= SoAEntityView::kFlagDormant;
        });
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  UnitStream &VisibleToEnemies() noexcept {
    return Where([](const TUnit &u) {
      if constexpr (requires { u.IsVisibleToEnemies(); }) {
        return u.IsVisibleToEnemies();
      } else {
        return !u.IsDormant();
      }
    });
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  UnitStream &CanBeAttacked() noexcept {
    return Where([](const TUnit &u) {
      if (!u.IsAlive() || u.IsDormant())
        return false;
      if constexpr (requires {
                      u.IsInvulnerable();
                      u.IsAttackImmune();
                    }) {
        return !u.IsInvulnerable() && !u.IsAttackImmune();
      } else {
        return true;
      }
    });
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  UnitStream &Stunned() noexcept {
    return Where([](const TUnit &u) {
      if constexpr (requires { u.IsStunned(); }) {
        return u.IsStunned();
      } else {
        return false;
      }
    });
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  UnitStream &Channeling() noexcept {
    return Where([](const TUnit &u) {
      if constexpr (requires { u.IsChanneling(); }) {
        return u.IsChanneling();
      } else {
        return false;
      }
    });
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  UnitStream &BelowHealthPct(float pct_0_to_1) noexcept {
    return Where([pct_0_to_1](const TUnit &u) {
      return u.MaxHealth().ValueOr(0) > 0 && u.HealthPct() < pct_0_to_1;
    });
  }

  UnitStream &LastHittableBy(const CNPC &attacker,
                             Damage safety_margin = Damage{0.0f}) noexcept {
    return Where([&attacker, safety_margin](const TUnit &u) {
      if constexpr (std::is_base_of_v<CNPC, TUnit>) {
        return attacker.CanOneShotByAttack(u, safety_margin);
      } else {
        return attacker.CanOneShotByAttack(CNPC(u.Id()), safety_margin);
      }
    });
  }

  UnitStream &DenyableBy(const CNPC &attacker,
                         Damage safety_margin = Damage{0.0f}) noexcept {
    return Where([&attacker, safety_margin](const TUnit &u) {
      CNPC target = [&]() noexcept {
        if constexpr (std::is_base_of_v<CNPC, TUnit>)
          return u;
        else
          return CNPC(u.Id());
      }();
      return target.IsDenyable() &&
             attacker.CanOneShotByAttack(target, safety_margin);
    });
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  template <typename BuffT> UnitStream &WithBuff() noexcept {
    return Where([](const TUnit &u) {
      if constexpr (requires { u.template HasBuff<BuffT>(); }) {
        return u.template HasBuff<BuffT>();
      } else {
        return false;
      }
    });
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  template <typename BuffT> UnitStream &WithoutBuff() noexcept {
    return Where([](const TUnit &u) {
      if constexpr (requires { u.template HasBuff<BuffT>(); }) {
        return !u.template HasBuff<BuffT>();
      } else {
        return true;
      }
    });
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  template <typename Pred> UnitStream &Where(Pred &&pred) noexcept {
    fuse_ok_ = false; // ad-hoc predicate has no FilterSpec projection
    size_t write_idx = 0;
    for (size_t i = 0; i < count_; ++i) {
      if (pred(items_[i]))
        items_[write_idx++] = items_[i];
    }
    count_ = write_idx;
    return *this;
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  fn::Option<TUnit> First() const noexcept {
    if (count_ == 0)
      return {};
    return items_[0];
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  fn::Option<TUnit> ClosestTo(Vector pt) const noexcept {
    return MinOptionBy([pt](const TUnit &u) noexcept {
      return u.Pos().ValueOr(Vector{}).DistanceSqr2D(pt);
    });
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  fn::Option<TUnit> ClosestTo(CEntity ref) const noexcept {
    if (!ref)
      return {};
    return ClosestTo(ref.Pos().ValueOr(Vector{}));
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  fn::Option<TUnit> LowestHP() const noexcept {
    return MinOptionBy([](const TUnit &u) noexcept {
      return static_cast<float>(u.Health().ValueOr(0));
    });
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  fn::Option<TUnit> LowestEffectiveHP(
      Enum::DamageType dmg_type = Enum::DamageType::Magical) const noexcept {
    return MinOptionBy([dmg_type](const TUnit &u) noexcept {
      if constexpr (requires { u.EffectiveHP(dmg_type); }) {
        return u.EffectiveHP(dmg_type);
      } else {
        return static_cast<float>(u.Health().ValueOr(0));
      }
    });
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  fn::Option<TUnit> HighestBounty() const noexcept {
    if (count_ == 0)
      return {};
    size_t best_i = 0;
    int32_t best_b = items_[0].GoldBountyAvg();
    for (size_t i = 1; i < count_; ++i) {
      int32_t b = items_[i].GoldBountyAvg();
      if (b > best_b) {
        best_b = b;
        best_i = i;
      }
    }
    return items_[best_i];
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  template <typename ScoreFn>
  std::optional<TUnit> BestBy(ScoreFn &&score_fn) const noexcept {
    if (count_ == 0)
      return std::nullopt;
    size_t best_i = 0;
    float best_s = detail_query::ScoreOf(score_fn(items_[0]));
    for (size_t i = 1; i < count_; ++i) {
      float s = detail_query::ScoreOf(score_fn(items_[i]));
      if (s > best_s) {
        best_s = s;
        best_i = i;
      }
    }
    return items_[best_i];
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  template <typename ScoreFn> TUnit MinBy(ScoreFn &&score_fn) const noexcept {
    return MinOptionBy(std::forward<ScoreFn>(score_fn)).ValueOr(TUnit{});
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  fn::TempVec<TUnit> ToVec() const {
    fn::TempVec<TUnit> out;
    out.Reserve(static_cast<uint32_t>(count_));
    for (size_t i = 0; i < count_; ++i)
      out.Push(items_[i]);
    return out;
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  std::span<const TUnit> Collect() const noexcept {
    return {items_.data(), count_};
  }
  // Caller-provided-buffer friendly accessors (COFF-safe, race-free):
  // value semantics, no shared static storage.
  const TUnit &operator[](size_t i) const noexcept { return items_[i]; }
  TUnit &operator[](size_t i) noexcept { return items_[i]; }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  const TUnit *Data() const noexcept { return items_.data(); }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  TUnit *Data() noexcept { return items_.data(); }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  std::span<const TUnit> AsSpan() const noexcept {
    return {items_.data(), count_};
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  std::span<TUnit> AsMutSpan() noexcept { return {items_.data(), count_}; }
  operator std::span<const TUnit>() const noexcept {
    return {items_.data(), count_};
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  auto begin() const noexcept { return items_.begin(); }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  auto end() const noexcept { return items_.begin() + count_; }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  size_t Size() const noexcept { return count_; }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  bool Empty() const noexcept { return count_ == 0; }

  // Одна точка перехода в параллельную цепочку (dota/par_query.hpp):
  // последовательные Where-интерфейсы остаются, .par() — тот же набор над
  // тем же пулом. Покрывает буферизованный префикс (см. Overflowed());
  // полный набор без капа — dota::ParFromSpan.
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  ParQuery<TUnit, IdentityPred<TUnit>> par() const noexcept;
};

template <typename T, size_t MaxCap = 128> class ObjectStream {
  std::array<T, MaxCap> items_{};
  size_t count_ = 0;
  bool overflowed_ = false;

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  static Vector ExtractPos(const T &obj) noexcept {
    // Units return fn::Option<Vector>; world objects return a plain Vector.
    if constexpr (requires { obj.Pos().ValueOr(Vector{}); })
      return obj.Pos().ValueOr(Vector{});
    else
      return obj.Pos();
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  template <typename ScoreFn>
  fn::Option<T> MinOptionBy(ScoreFn &&score_fn) const noexcept {
    if (count_ == 0)
      return {};
    size_t best_i = 0;
    float best_s = detail_query::ScoreOf(score_fn(items_[0]));
    for (size_t i = 1; i < count_; ++i) {
      float s = detail_query::ScoreOf(score_fn(items_[i]));
      if (s < best_s) {
        best_s = s;
        best_i = i;
      }
    }
    return items_[best_i];
  }

public:
  constexpr ObjectStream() noexcept = default;

  // Кап верба: сверх MaxCap дропает и ставит Overflowed() (не молча).
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  bool Push(const T &obj) noexcept {
    if (!static_cast<bool>(obj))
      return false;
    if (count_ >= MaxCap) {
      overflowed_ = true;
      return false;
    }
    items_[count_++] = obj;
    return true;
  }

  // true = часть выборки отрезана капом: .par() покрывает только префикс.
  // Полный набор без капа — dota::ParFromSpan над спаном вызывающего.
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  bool Overflowed() const noexcept { return overflowed_; }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  template <typename Pred> ObjectStream &Where(Pred &&pred) noexcept {
    size_t write_idx = 0;
    for (size_t i = 0; i < count_; ++i) {
      if (pred(items_[i]))
        items_[write_idx++] = items_[i];
    }
    count_ = write_idx;
    return *this;
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  ObjectStream &InRadius(Vector center, float radius) noexcept {
    if (radius < 0.0f) {
      count_ = 0;
      return *this;
    }
    float r2 = radius * radius;
    return Where([center, r2](const T &obj) noexcept {
      return ExtractPos(obj).DistanceSqr2D(center) <= r2;
    });
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  ObjectStream &InRadius(Vector center, Distance radius) noexcept {
    return InRadius(center, radius.units);
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  ObjectStream &InRadiusOf(CEntity center_ent, Distance radius) noexcept {
    if (!center_ent) {
      count_ = 0;
      return *this;
    }
    return InRadius(center_ent.Pos().ValueOr(Vector{}), radius.units);
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  fn::Option<T> ClosestTo(Vector pt) const noexcept {
    return MinOptionBy([pt](const T &obj) noexcept {
      return ExtractPos(obj).DistanceSqr2D(pt);
    });
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  fn::Option<T> ClosestTo(CEntity ref) const noexcept {
    if (!ref)
      return {};
    return ClosestTo(ref.Pos().ValueOr(Vector{}));
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  fn::Option<T> First() const noexcept {
    if (count_ == 0)
      return {};
    return items_[0];
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  std::span<const T> Collect() const noexcept {
    return {items_.data(), count_};
  }
  // Caller-provided-buffer friendly accessors (COFF-safe, race-free):
  // value semantics, no shared static storage.
  const T &operator[](size_t i) const noexcept { return items_[i]; }
  T &operator[](size_t i) noexcept { return items_[i]; }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  const T *Data() const noexcept { return items_.data(); }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  T *Data() noexcept { return items_.data(); }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  std::span<const T> AsSpan() const noexcept { return {items_.data(), count_}; }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  std::span<T> AsMutSpan() noexcept { return {items_.data(), count_}; }
  operator std::span<const T>() const noexcept {
    return {items_.data(), count_};
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  auto begin() const noexcept { return items_.begin(); }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  auto end() const noexcept { return items_.begin() + count_; }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  size_t Size() const noexcept { return count_; }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  bool Empty() const noexcept { return count_ == 0; }

  // Одна точка перехода в параллельную цепочку (dota/par_query.hpp).
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  ParQuery<T, IdentityPred<T>> par() const noexcept;
};

namespace detail {

// Value variant of entities.hpp FetchNpcHandlesInto (UnitStream lives here).
// Fully caller-owned, no aliasing across calls.
template <typename WrapT, size_t Cap = 64, typename FnT>
inline UnitStream<WrapT, Cap> FetchNpcHandlesStream(Handle h, FnT fn) noexcept {
  UnitStream<WrapT, Cap> s;
  WrapT buf[Cap]{};
  size_t n = FetchNpcHandlesInto<WrapT, Cap>(h, fn, std::span<WrapT>(buf, Cap));
  for (size_t i = 0; i < n; ++i)
    s.Push(buf[i]);
  return s;
}

} // namespace detail

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
inline UnitStream<CAbility, 64> CNPC::AbilitiesStream() const noexcept {
  UnitStream<CAbility, 64> s;
  CAbility buf[64]{};
  const size_t n = AbilitiesInto(std::span<CAbility>(buf, 64));
  for (size_t i = 0; i < n; ++i)
    s.Push(buf[i]);
  return s;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
inline UnitStream<CItem, 64> CNPC::ItemsStream() const noexcept {
  UnitStream<CItem, 64> s;
  CItem buf[64]{};
  const size_t n = ItemsInto(std::span<CItem>(buf, 64));
  for (size_t i = 0; i < n; ++i)
    s.Push(buf[i]);
  return s;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
inline UnitStream<CModifier, 64> CNPC::ModifiersStream() const noexcept {
  UnitStream<CModifier, 64> s;
  CModifier buf[64]{};
  const size_t n = ModifiersInto(std::span<CModifier>(buf, 64));
  for (size_t i = 0; i < n; ++i)
    s.Push(buf[i]);
  return s;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
inline UnitStream<CHero, 64>
CEntity::GetHeroesInRadiusStream(float radius, Enum::TeamType type,
                                 bool omit_illusions,
                                 bool omit_dormant) const noexcept {
  UnitStream<CHero, 64> s;
  CHero buf[64]{};
  const size_t n = GetHeroesInRadiusInto(std::span<CHero>(buf, 64), radius,
                                         type, omit_illusions, omit_dormant);
  for (size_t i = 0; i < n; ++i)
    s.Push(buf[i]);
  return s;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
inline UnitStream<CHero, 64>
CEntity::GetHeroesInRadiusStream(Distance radius, Enum::TeamType type,
                                 bool omit_illusions,
                                 bool omit_dormant) const noexcept {
  return GetHeroesInRadiusStream(radius.units, type, omit_illusions,
                                 omit_dormant);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
inline UnitStream<CNPC, 64> CPlayer::SelectedUnitsStream() const noexcept {
  UnitStream<CNPC, 64> s;
  CNPC buf[64]{};
  const size_t n = SelectedUnitsInto(std::span<CNPC>(buf, 64));
  for (size_t i = 0; i < n; ++i)
    s.Push(buf[i]);
  return s;
}

namespace Heroes {

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
inline CHero GetLocal() noexcept {
  return detail::g_Api ? CHero(detail::g_Api->Heroes_GetLocal()) : CHero{};
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
inline CHero GetTempestDouble() noexcept {
  return detail::g_Api ? CHero(detail::g_Api->Heroes_GetTempestDouble())
                       : CHero{};
}

// COFF-safe core: writes into caller-provided storage, returns count.
// No shared static buffer — safe under fn::par and re-entrant calls.
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
inline size_t GetAllInto(std::span<CHero> out) noexcept {
  if (!detail::g_Api || !detail::g_Api->Heroes_GetAll || out.empty())
    return 0;
  auto raw = detail::g_Api->Heroes_GetAll();
  size_t n = raw.size() < out.size() ? raw.size() : out.size();
  for (size_t i = 0; i < n; ++i)
    out[i] = CHero(raw[i]);
  return n;
}

// Value variant: fully caller-owned, no aliasing across calls.
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
inline UnitStream<CHero, 32> All() noexcept {
  UnitStream<CHero, 32> s;
  CHero buf[32]{};
  size_t n = GetAllInto(std::span<CHero>(buf, 32));
  for (size_t i = 0; i < n; ++i)
    s.Push(buf[i]);
  return s;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
[[deprecated("Use Heroes::GetAllInto(out) or Heroes::All() — shared static "
             "buffer is racy under fn::par")]]
inline std::span<const CHero> GetAll() noexcept {
  // legacy: shared static buffer, kept for source compatibility only.
  DOTA_SCRATCH_TLS std::array<CHero, 32> s_buf{};
  if (!detail::g_Api || !detail::g_Api->Heroes_GetAll)
    return {};
  auto raw = detail::g_Api->Heroes_GetAll();
  size_t n = raw.size() < 32 ? raw.size() : 32;
  for (size_t i = 0; i < n; ++i)
    s_buf[i] = CHero(raw[i]);
  return {s_buf.data(), n};
}

// COFF-safe core for radius queries.
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
inline size_t InRadiusInto(Vector pos, float radius, Enum::TeamNum team,
                           Enum::TeamType type, std::span<CHero> out,
                           bool omit_illusions = false,
                           bool omit_dormant = true) noexcept {
  if (!detail::g_Api || !detail::g_Api->Heroes_InRadius || out.empty())
    return 0;
  Handle raw[32]{};
  size_t n = detail::g_Api->Heroes_InRadius(
      pos, radius, team, type, omit_illusions, omit_dormant, raw, 32);
  if (n > 32)
    n = 32;
  if (n > out.size())
    n = out.size();
  for (size_t i = 0; i < n; ++i)
    out[i] = CHero(raw[i]);
  return n;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
inline size_t InRadiusInto(Vector pos, Distance radius, Enum::TeamNum team,
                           Enum::TeamType type, std::span<CHero> out,
                           bool omit_illusions = false,
                           bool omit_dormant = true) noexcept {
  return InRadiusInto(pos, radius.units, team, type, out, omit_illusions,
                      omit_dormant);
}

// Value variant: fully caller-owned, no aliasing across calls.
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
inline UnitStream<CHero, 32> InRadiusStream(Vector pos, float radius,
                                            Enum::TeamNum team,
                                            Enum::TeamType type,
                                            bool omit_illusions = false,
                                            bool omit_dormant = true) noexcept {
  UnitStream<CHero, 32> s;
  CHero buf[32]{};
  size_t n = InRadiusInto(pos, radius, team, type, std::span<CHero>(buf, 32),
                          omit_illusions, omit_dormant);
  for (size_t i = 0; i < n; ++i)
    s.Push(buf[i]);
  return s;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
inline UnitStream<CHero, 32> InRadiusStream(Vector pos, Distance radius,
                                            Enum::TeamNum team,
                                            Enum::TeamType type,
                                            bool omit_illusions = false,
                                            bool omit_dormant = true) noexcept {
  return InRadiusStream(pos, radius.units, team, type, omit_illusions,
                        omit_dormant);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
[[deprecated("Use Heroes::InRadiusInto(...) or Heroes::InRadiusStream(...) — "
             "shared static buffer is racy under fn::par")]]
inline std::span<const CHero>
InRadius(Vector pos, float radius, Enum::TeamNum team, Enum::TeamType type,
         bool omit_illusions = false, bool omit_dormant = true) noexcept {
  // legacy: shared static buffer, kept for source compatibility only.
  DOTA_SCRATCH_TLS std::array<CHero, 32> s_buf{};
  size_t n = InRadiusInto(pos, radius, team, type,
                          std::span<CHero>(s_buf.data(), s_buf.size()),
                          omit_illusions, omit_dormant);
  return {s_buf.data(), n};
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
[[deprecated("Use Heroes::InRadiusInto(...) or Heroes::InRadiusStream(...) — "
             "shared static buffer is racy under fn::par")]]
inline std::span<const CHero>
InRadius(Vector pos, Distance radius, Enum::TeamNum team, Enum::TeamType type,
         bool omit_illusions = false, bool omit_dormant = true) noexcept {
  // legacy: shared static buffer, kept for source compatibility only.
  DOTA_SCRATCH_TLS std::array<CHero, 32> s_buf{};
  size_t n = InRadiusInto(pos, radius.units, team, type,
                          std::span<CHero>(s_buf.data(), s_buf.size()),
                          omit_illusions, omit_dormant);
  return {s_buf.data(), n};
}

} // namespace Heroes

namespace CustomEntities {

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
inline CHero GetTempestDouble(CAbility /*tempest_ability*/) noexcept {
  return Heroes::GetTempestDouble();
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
inline CNPC GetSpiritBear(CAbility /*bear_ability*/) noexcept {
  if (!detail::g_Api || !detail::g_Api->Control_GetUnits)
    return CNPC{};
  Handle buf[16]{};
  size_t n =
      detail::g_Api->Control_GetUnits(Enum::UnitRole::CreepHero, buf, 16);
  return n > 0 ? CNPC(buf[0]) : CNPC{};
}

} // namespace CustomEntities

namespace Entities {

namespace detail_ent {

template <typename UnitT, size_t Cap, typename FnT>
inline UnitStream<UnitT, Cap> FetchHandleStream(FnT fn) noexcept {
  UnitStream<UnitT, Cap> s;
  if (!fn)
    return s;
  Handle buf[Cap]{};
  size_t n = fn(buf, Cap);
  if (n > Cap)
    n = Cap;
  for (size_t i = 0; i < n; ++i)
    s.Push(UnitT(buf[i]));
  return s;
}

inline void AppendUniqueByClassId(UnitStream<CNPC, 64> &dst,
                                  UnitClassId class_id) noexcept {
  if (!detail::g_Api || !detail::g_Api->Schema_FindEntitiesByClass)
    return;
  static constexpr Hash32 kClientMod = Hash("client");
  Handle buf[64]{};
  size_t n = detail::g_Api->Schema_FindEntitiesByClass(
      kClientMod, static_cast<Hash32>(class_id), std::span<Handle>(buf, 64));
  if (n > 64)
    n = 64;
  for (size_t i = 0; i < n; ++i) {
    Handle h = buf[i];
    if (!h.IsValid())
      continue;
    bool seen = false;
    for (const CNPC &cur : dst) {
      if (cur.Id() == h) {
        seen = true;
        break;
      }
    }
    if (!seen)
      dst.Push(CNPC(h));
  }
}

} // namespace detail_ent

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
inline UnitStream<CHero, 32> Heroes() noexcept { return ::dota::Heroes::All(); }

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
inline UnitStream<CNPC, 64> ByClassId(UnitClassId class_id) noexcept {
  UnitStream<CNPC, 64> s;
  detail_ent::AppendUniqueByClassId(s, class_id);
  return s;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
template <typename UnitT, size_t Cap = 64>
inline UnitStream<UnitT, Cap> OfClass() noexcept {
  UnitStream<UnitT, Cap> s;
  if (!detail::g_Api || !detail::g_Api->Schema_FindEntitiesByClass)
    return s;
  static constexpr Hash32 kClientMod = Hash("client");
  Handle buf[Cap]{};
  size_t n = detail::g_Api->Schema_FindEntitiesByClass(
      kClientMod, static_cast<Hash32>(UnitT::kClassId),
      std::span<Handle>(buf, Cap));
  if (n > Cap)
    n = Cap;
  for (size_t i = 0; i < n; ++i) {
    UnitT u(buf[i]);
    if (u.NameHash() == static_cast<Hash32>(UnitT::kClassId)) {
      s.Push(u);
    }
  }
  return s;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
inline UnitStream<CNPC, 64> Creeps() noexcept {
  if (detail::g_Api && detail::g_Api->World_GetCreeps) {
    return detail_ent::FetchHandleStream<CNPC, 64>(
        detail::g_Api->World_GetCreeps);
  }
  UnitStream<CNPC, 64> s;
  detail_ent::AppendUniqueByClassId(s, UnitClassId::CreepLane);
  detail_ent::AppendUniqueByClassId(s, UnitClassId::CreepSiege);
  detail_ent::AppendUniqueByClassId(s, UnitClassId::CreepNeutral);
  detail_ent::AppendUniqueByClassId(s, UnitClassId::Creep);
  return s.Where([](const CNPC &u) { return u.IsCreep(); });
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
inline UnitStream<CNPC, 64> LaneCreeps() noexcept {
  if (detail::g_Api && detail::g_Api->World_GetCreeps) {
    return Creeps().Where([](const CNPC &u) { return !u.IsNeutralCreep(); });
  }
  UnitStream<CNPC, 64> s;
  detail_ent::AppendUniqueByClassId(s, UnitClassId::CreepLane);
  detail_ent::AppendUniqueByClassId(s, UnitClassId::CreepSiege);
  detail_ent::AppendUniqueByClassId(s, UnitClassId::Creep);
  return s.Where([](const CNPC &u) { return u.IsLaneCreep(); });
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
inline UnitStream<CNPC, 64> NeutralCreeps() noexcept {
  if (detail::g_Api && detail::g_Api->World_GetCreeps) {
    return Creeps().Where([](const CNPC &u) {
      return u.IsNeutralCreep() ||
             u.NameHash() == static_cast<Hash32>(UnitClassId::CreepNeutral);
    });
  }
  UnitStream<CNPC, 64> s;
  detail_ent::AppendUniqueByClassId(s, UnitClassId::CreepNeutral);
  detail_ent::AppendUniqueByClassId(s, UnitClassId::Creep);
  return s.Where([](const CNPC &u) { return u.IsNeutralCreep(); });
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
inline UnitStream<CNPC, 64> Towers() noexcept {
  if (detail::g_Api && detail::g_Api->World_GetTowers) {
    return detail_ent::FetchHandleStream<CNPC, 64>(
        detail::g_Api->World_GetTowers);
  }
  return ByClassId(UnitClassId::Tower).Where([](const CNPC &u) {
    return u.IsTower();
  });
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
inline UnitStream<CNPC, 64> Buildings() noexcept {
  if (detail::g_Api && detail::g_Api->World_GetBuildings) {
    return detail_ent::FetchHandleStream<CNPC, 64>(
        detail::g_Api->World_GetBuildings);
  }
  UnitStream<CNPC, 64> s;
  detail_ent::AppendUniqueByClassId(s, UnitClassId::Tower);
  detail_ent::AppendUniqueByClassId(s, UnitClassId::Barracks);
  detail_ent::AppendUniqueByClassId(s, UnitClassId::Fort);
  detail_ent::AppendUniqueByClassId(s, UnitClassId::Building);
  return s.Where([](const CNPC &u) {
    Hash32 nh = u.NameHash();
    return nh == static_cast<Hash32>(UnitClassId::Tower) ||
           nh == static_cast<Hash32>(UnitClassId::Barracks) ||
           nh == static_cast<Hash32>(UnitClassId::Fort) ||
           nh == static_cast<Hash32>(UnitClassId::Building);
  });
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
inline UnitStream<CCourier, 32> Couriers() noexcept {
  if (detail::g_Api && detail::g_Api->World_GetCouriers) {
    return detail_ent::FetchHandleStream<CCourier, 32>(
        detail::g_Api->World_GetCouriers);
  }
  UnitStream<CCourier, 32> s;
  if (!detail::g_Api || !detail::g_Api->Schema_FindEntitiesByClass)
    return s;
  static constexpr Hash32 kClientMod = Hash("client");
  Handle buf[32]{};
  size_t n = detail::g_Api->Schema_FindEntitiesByClass(
      kClientMod, static_cast<Hash32>(UnitClassId::Courier),
      std::span<Handle>(buf, 32));
  if (n > 32)
    n = 32;
  for (size_t i = 0; i < n; ++i)
    s.Push(CCourier(buf[i]));
  return s;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
inline UnitStream<CNPC, 64>
ControllableUnits(Enum::UnitRole role_mask = Enum::kAllUnitRoles) noexcept {
  UnitStream<CNPC, 64> s;
  if (!detail::g_Api || !detail::g_Api->Control_GetUnits)
    return s;
  Handle buf[64]{};
  size_t n = detail::g_Api->Control_GetUnits(role_mask, buf, 64);
  if (n > 64)
    n = 64;
  for (size_t i = 0; i < n; ++i)
    s.Push(CNPC(buf[i]));
  return s;
}

} // namespace Entities

namespace Engine {

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
inline bool IsInGame() noexcept {
  return detail::g_Api ? detail::g_Api->Engine_IsInGame() : false;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
inline void ExecuteCommand(std::string_view cmd) noexcept {
  if (detail::g_Api && detail::g_Api->Engine_ExecuteCommand) {
    detail::g_Api->Engine_ExecuteCommand(cmd);
  }
}

} // namespace Engine

namespace ConCommand {

// Typed console-command invocation: the command name comes from the
// generated registry (never a script-side literal). Extra arguments are
// appended verbatim, exactly as the engine console would tokenize them.
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
inline void Run(Enum::ConCommandId id) noexcept {
  Engine::ExecuteCommand(ConCommandName(id));
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
inline void Run(Enum::ConCommandId id, std::string_view args) noexcept {
  if (args.empty()) {
    Run(id);
    return;
  }
  char buf[256]{};
  const std::string_view name = ConCommandName(id);
  size_t n = name.size();
  if (n >= sizeof(buf) - 1)
    return;
  for (size_t i = 0; i < n; ++i)
    buf[i] = name[i];
  buf[n++] = ' ';
  const size_t room = sizeof(buf) - 1 - n;
  const size_t m = args.size() < room ? args.size() : room;
  for (size_t i = 0; i < m; ++i)
    buf[n + i] = args[i];
  buf[n + m] = '\0';
  Engine::ExecuteCommand(std::string_view(buf, n + m));
}

} // namespace ConCommand

namespace GameRules {

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
inline float GetGameTime() noexcept {
  return detail::g_Api ? detail::g_Api->GameRules_GetGameTime() : 0.0f;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
inline float GetDOTATime(bool pregame = false, bool negative = false) noexcept {
  return detail::g_Api ? detail::g_Api->GameRules_GetDOTATime(pregame, negative)
                       : 0.0f;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
inline float GetPing() noexcept {
  return detail::g_Api ? detail::g_Api->GameRules_GetPing() : 0.0f;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
inline uint32_t GetTick() noexcept {
  return detail::g_Api ? detail::g_Api->GameRules_GetTick() : 0u;
}

// Unit: Duration (тип возврата)
// Thread level: —
// Phase: —
// Price: —
// Source: —
inline Duration MinutePhase() noexcept {
  float t = GetDOTATime(false, false);
  if (t <= 0.0f)
    return Duration{0.0f};
  float p = std::fmod(t, 60.0f);
  return Duration{p >= 0.0f ? p : 0.0f};
}

inline bool IsInStackPullWindow(Duration pull_start = Duration{53.0f},
                                Duration pull_end = Duration{55.5f}) noexcept {
  if (GetDOTATime(false, false) < 60.0f)
    return false;
  Duration ph = MinutePhase();
  return ph >= pull_start && ph <= pull_end;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
inline Enum::GameState State() noexcept {
  return (detail::g_Api && detail::g_Api->GameRules_GetState)
             ? detail::g_Api->GameRules_GetState()
             : Enum::GameState::Init;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
inline bool IsGameInProgress() noexcept {
  return State() == Enum::GameState::GameInProgress;
}

// Канон §4.2: единственное имя — Mode(); GetGameMode удалён (раунд 1).
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
inline Enum::GameMode Mode() noexcept {
  return (detail::g_Api && detail::g_Api->GameRules_GetGameMode)
             ? detail::g_Api->GameRules_GetGameMode()
             : Enum::GameMode::None;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
inline bool IsDaytime() noexcept {
  return (detail::g_Api && detail::g_Api->GameRules_IsDaytime)
             ? detail::g_Api->GameRules_IsDaytime()
             : false;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
inline bool IsNightstalkerNight() noexcept {
  return (detail::g_Api && detail::g_Api->GameRules_IsNightstalkerNight)
             ? detail::g_Api->GameRules_IsNightstalkerNight()
             : false;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
inline bool IsNighttime() noexcept {
  if (!detail::g_Api || !detail::g_Api->GameRules_IsDaytime)
    return false;
  return !IsDaytime() || IsNightstalkerNight();
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
inline float TimeOfDay() noexcept {
  return (detail::g_Api && detail::g_Api->GameRules_GetTimeOfDay)
             ? detail::g_Api->GameRules_GetTimeOfDay()
             : 0.0f;
}

namespace detail_rules {

inline Duration NextIntervalCountdown(float first_spawn_sec,
                                      float period_sec) noexcept {
  if (!detail::g_Api || !detail::g_Api->GameRules_GetDOTATime ||
      period_sec <= 0.0f) {
    return Duration{0.0f};
  }
  float t = GetDOTATime(false, true);
  if (t < first_spawn_sec) {
    return Duration{first_spawn_sec - t};
  }
  float mod = std::fmod(t - first_spawn_sec, period_sec);
  float rem = period_sec - mod;
  if (rem <= 0.0f || rem > period_sec)
    rem = period_sec;
  return Duration{rem};
}

} // namespace detail_rules

// Unit: Duration (тип возврата)
// Thread level: —
// Phase: —
// Price: —
// Source: —
inline Duration NextBountyRuneIn() noexcept {
  static constexpr float kBountyPeriodSec = 240.0f;
  return detail_rules::NextIntervalCountdown(0.0f, kBountyPeriodSec);
}

// Unit: Duration (тип возврата)
// Thread level: —
// Phase: —
// Price: —
// Source: —
inline Duration NextPowerRuneIn() noexcept {
  static constexpr float kPowerFirstSec = 360.0f;
  static constexpr float kPowerPeriodSec = 120.0f;
  return detail_rules::NextIntervalCountdown(kPowerFirstSec, kPowerPeriodSec);
}

// Unit: Duration (тип возврата)
// Thread level: —
// Phase: —
// Price: —
// Source: —
inline Duration NextLotusIn() noexcept {
  static constexpr float kLotusPeriodSec = 180.0f;
  return detail_rules::NextIntervalCountdown(kLotusPeriodSec, kLotusPeriodSec);
}

// Unit: Duration (тип возврата)
// Thread level: —
// Phase: —
// Price: —
// Source: —
inline Duration NextWisdomIn() noexcept {
  static constexpr float kWisdomPeriodSec = 420.0f;
  return detail_rules::NextIntervalCountdown(kWisdomPeriodSec,
                                             kWisdomPeriodSec);
}

// Unit: Duration (тип возврата)
// Thread level: —
// Phase: —
// Price: —
// Source: —
inline Duration
GlyphCooldown(Enum::TeamNum team = Enum::TeamNum::None) noexcept {
  return ::dota::TeamActions::GlyphCooldown(team);
}

// Unit: Duration (тип возврата)
// Thread level: —
// Phase: —
// Price: —
// Source: —
inline Duration
ScanCooldown(Enum::TeamNum team = Enum::TeamNum::None) noexcept {
  return ::dota::TeamActions::ScanCooldown(team);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
inline int32_t ScanCharges(Enum::TeamNum team = Enum::TeamNum::None) noexcept {
  return ::dota::TeamActions::ScanCharges(team);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
inline bool IsPaused() noexcept {
  if (detail::g_Api && detail::g_Api->GameRules_IsPaused)
    return detail::g_Api->GameRules_IsPaused();
  return false;
}

// Match id from C_DOTAGamerules::m_unMatchID64 (BLOB-8, uint64_t) via the
// typed FieldId registry. 0 when the GameRules singleton is unavailable.
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: offline FieldId::m_unMatchID64 (server)
inline uint64_t MatchId() noexcept {
  if (!detail::g_Api || !detail::g_Api->GameRules_GetSingleton)
    return 0u;
  Handle gr = detail::g_Api->GameRules_GetSingleton(SingletonId::GameRules);
  if (!gr.IsValid())
    return 0u;
  return CObject(gr).ReadField<uint64_t>(schema::FieldId::m_unMatchID64, 0u);
}

// Unit: Duration (тип возврата)
// Thread level: —
// Phase: —
// Price: —
// Source: —
inline Duration FrameTime() noexcept {
  float dt = (detail::g_Api && detail::g_Api->GameRules_GetFrameTime)
                 ? detail::g_Api->GameRules_GetFrameTime()
                 : 0.0f;
  return Duration{dt > 0.0f ? dt : (1.0f / 30.0f)};
}

// ---- Pause / draft reads over the C_DOTAGamerules singleton -------------
// No new ABI: every read goes through Schema_ReadField with a generated
// FieldId/FieldArrayId. All return 0/false/empty when the singleton or the
// API is unavailable (same contract as MatchId() above).
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
inline CObject RulesObject() noexcept {
  if (!detail::g_Api || !detail::g_Api->GameRules_GetSingleton)
    return CObject{};
  return CObject(
      detail::g_Api->GameRules_GetSingleton(SingletonId::GameRules));
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: offline FieldId::m_bGamePaused (server)
inline bool GamePausedFlag() noexcept {
  return RulesObject().ReadField<bool>(schema::FieldId::m_bGamePaused,
                                       false);
}
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: offline FieldId::m_pausingPlayerId (server)
inline int32_t PausingPlayerId() noexcept {
  return RulesObject().ReadField<int32_t>(
      schema::FieldId::m_pausingPlayerId, -1);
}
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: offline FieldId::m_unpausingPlayerId (server)
inline int32_t UnpausingPlayerId() noexcept {
  return RulesObject().ReadField<int32_t>(
      schema::FieldId::m_unpausingPlayerId, -1);
}
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
inline fn::Option<int32_t> PausesRemaining(uint32_t player_id) noexcept {
  return RulesObject()
      .ArrayAt<schema::FieldArrayId::m_nPausesRemaining>(player_id);
}
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
inline fn::Option<float> LastPauseTime(uint32_t player_id) noexcept {
  return RulesObject()
      .ArrayAt<schema::FieldArrayId::m_nLastPauseTime>(player_id);
}
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: offline FieldId::m_nHeroPickState (server)
inline schema_enum::server::DOTA_HeroPickState
HeroPickPhase() noexcept {
  return static_cast<schema_enum::server::DOTA_HeroPickState>(
      RulesObject().ReadField<int32_t>(schema::FieldId::m_nHeroPickState,
                                       0));
}
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: offline FieldId::m_flHeroPickStateTransitionTime (server)
inline float HeroPickStateTransitionTime() noexcept {
  return RulesObject().ReadField<float>(
      schema::FieldId::m_flHeroPickStateTransitionTime, 0.0f);
}
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: offline FieldId::m_nAllDraftPhase (server)
inline int32_t AllDraftPhase() noexcept {
  return RulesObject().ReadField<int32_t>(schema::FieldId::m_nAllDraftPhase,
                                          0);
}
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: offline FieldId::m_bAllDraftRadiantFirst (server)
inline bool AllDraftRadiantFirst() noexcept {
  return RulesObject().ReadField<bool>(
      schema::FieldId::m_bAllDraftRadiantFirst, false);
}
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: offline FieldId::m_nAbilityDraftPhase (server)
inline int32_t AbilityDraftPhase() noexcept {
  return RulesObject().ReadField<int32_t>(
      schema::FieldId::m_nAbilityDraftPhase, 0);
}
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: offline FieldId::m_nAbilityDraftRoundNumber (server)
inline int32_t AbilityDraftRound() noexcept {
  return RulesObject().ReadField<int32_t>(
      schema::FieldId::m_nAbilityDraftRoundNumber, 0);
}
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: offline FieldId::m_nAbilityDraftAdvanceSteps (server)
inline int32_t AbilityDraftAdvanceSteps() noexcept {
  return RulesObject().ReadField<int32_t>(
      schema::FieldId::m_nAbilityDraftAdvanceSteps, 0);
}
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: offline FieldId::m_nAbilityDraftPlayerTracker (server)
inline int32_t AbilityDraftPlayerTracker() noexcept {
  return RulesObject().ReadField<int32_t>(
      schema::FieldId::m_nAbilityDraftPlayerTracker, 0);
}
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: offline FieldId::m_bAbilityDraftCurrentPlayerHasPicked (server)
inline bool AbilityDraftCurrentPlayerPicked() noexcept {
  return RulesObject().ReadField<bool>(
      schema::FieldId::m_bAbilityDraftCurrentPlayerHasPicked, false);
}
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: offline FieldId::m_bIsPlayerDraft (server)
inline bool IsPlayerDraft() noexcept {
  return RulesObject().ReadField<bool>(schema::FieldId::m_bIsPlayerDraft,
                                       false);
}
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: offline FieldId::m_ePlayerDraftState (server)
inline schema_enum::server::DOTA_PlayerDraftState
PlayerDraftPhase() noexcept {
  return static_cast<schema_enum::server::DOTA_PlayerDraftState>(
      RulesObject().ReadField<int32_t>(schema::FieldId::m_ePlayerDraftState,
                                       0));
}
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: offline FieldId::m_nPlayerDraftPick (server)
inline int32_t PlayerDraftPick() noexcept {
  return RulesObject().ReadField<int32_t>(
      schema::FieldId::m_nPlayerDraftPick, 0);
}
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: offline FieldId::m_nPlayerDraftActiveTeam (server)
inline int32_t PlayerDraftActiveTeam() noexcept {
  return RulesObject().ReadField<int32_t>(
      schema::FieldId::m_nPlayerDraftActiveTeam, 0);
}
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: offline FieldId::m_fPlayerDraftChooseTime (server)
inline float PlayerDraftChooseTime() noexcept {
  return RulesObject().ReadField<float>(
      schema::FieldId::m_fPlayerDraftChooseTime, 0.0f);
}
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
inline fn::Option<float>
PlayerDraftTimeBank(uint32_t team_index) noexcept {
  return RulesObject()
      .ArrayAt<schema::FieldArrayId::m_flPlayerDraftTimeBank>(team_index);
}
// Match-vote value decode. No live schema backing exists (no vote fields
// in the dump, no vote game event), so this maps a caller-supplied
// match-vote payload integer onto the generated DOTAMatchVote domain
// enum; unknown values collapse to INVALID.
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
inline schema_enum::server::DOTAMatchVote
DecodeMatchVote(int32_t raw_vote) noexcept {
  using Vote = schema_enum::server::DOTAMatchVote;
  if (raw_vote == static_cast<int32_t>(Vote::DOTAMatchVote_POSITIVE))
    return Vote::DOTAMatchVote_POSITIVE;
  if (raw_vote == static_cast<int32_t>(Vote::DOTAMatchVote_NEGATIVE))
    return Vote::DOTAMatchVote_NEGATIVE;
  return Vote::DOTAMatchVote_INVALID;
}

} // namespace GameRules

// Team scoreboard readers (C_DOTATeam/CTeam fields, typed FieldIds).
// The ABI exposes no C_DOTATeam enumerator, so these take an explicit
// team-entity handle; they return 0 for invalid handles. Resolve a team
// entity first (e.g. by scanning Entity_FromIndex for the C_DOTATeam class).
namespace Teams {

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: offline FieldId::m_iScore (server)
inline int32_t Score(Handle team) noexcept {
  return CObject(team).ReadField<int32_t>(schema::FieldId::m_iScore, 0);
}
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: offline FieldId::m_iHeroKills (server)
inline int32_t HeroKills(Handle team) noexcept {
  return CObject(team).ReadField<int32_t>(schema::FieldId::m_iHeroKills, 0);
}
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: offline FieldId::m_iTowerKills (server)
inline int32_t TowerKills(Handle team) noexcept {
  return CObject(team).ReadField<int32_t>(schema::FieldId::m_iTowerKills, 0);
}
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: offline FieldId::m_iBarracksKills (server)
inline int32_t BarracksKills(Handle team) noexcept {
  return CObject(team).ReadField<int32_t>(schema::FieldId::m_iBarracksKills, 0);
}

// Typed scoreboard snapshot resolved by the host from C_DOTATeam/C_Team.
// `IsValid()` is true ONLY when the host resolved the team entity and every
// counter from a resolved schema offset on the same tick; otherwise all
// numbers stay 0 and `ReadMask()` reports which fields (if any) resolved.
// This is exact data, never a sum over player KDA.
class TeamStats {
  dota::TeamStatsAbi abi_{};

public:
  constexpr TeamStats() noexcept = default;
  constexpr explicit TeamStats(const dota::TeamStatsAbi &abi) noexcept
      : abi_(abi) {}

  static TeamStats Of(Enum::TeamNum team) noexcept {
    dota::TeamStatsAbi abi{};
    if (!detail::g_Api || !detail::g_Api->Team_GetStats)
      return TeamStats{};
    detail::g_Api->Team_GetStats(team, &abi);
    return TeamStats(abi);
  }

  // COFF-safe core: writes into caller storage, returns true when valid.
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  static bool OfInto(Enum::TeamNum team, TeamStats *out) noexcept {
    if (!out)
      return false;
    *out = Of(team);
    return out->IsValid();
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  constexpr bool IsValid() const noexcept { return abi_.valid; }
  constexpr explicit operator bool() const noexcept { return IsValid(); }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  constexpr Enum::TeamNum Team() const noexcept { return abi_.team; }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  constexpr dota::Handle Entity() const noexcept { return abi_.team_entity; }
  // TeamStatField bits that actually resolved this tick.
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  constexpr uint8_t ReadMask() const noexcept { return abi_.read_mask; }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  constexpr int32_t ScoreValue() const noexcept { return abi_.score; }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  constexpr int32_t HeroKillsValue() const noexcept { return abi_.hero_kills; }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  constexpr int32_t TowerKillsValue() const noexcept {
    return abi_.tower_kills;
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  constexpr int32_t BarracksKillsValue() const noexcept {
    return abi_.barracks_kills;
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  constexpr Hash32 NameHash() const noexcept { return abi_.name_hash; }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  constexpr const dota::TeamStatsAbi &Abi() const noexcept { return abi_; }
};

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
inline TeamStats Stats(Enum::TeamNum team) noexcept {
  return TeamStats::Of(team);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
inline bool StatsInto(Enum::TeamNum team, TeamStats *out) noexcept {
  return TeamStats::OfInto(team, out);
}

} // namespace Teams

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
template <typename TUnit, size_t MaxCap>
inline UnitStream<TUnit, MaxCap> &
UnitStream<TUnit, MaxCap>::Enemies() noexcept {
  return EnemiesOf(::dota::Heroes::GetLocal());
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
template <typename TUnit, size_t MaxCap>
inline UnitStream<TUnit, MaxCap> &UnitStream<TUnit, MaxCap>::Allies() noexcept {
  return AlliesOf(::dota::Heroes::GetLocal());
}

namespace World {

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
[[deprecated("Legacy static entry (SAM-198): use g.Me()/dota::q; removal in "
             "V3-24, see docs/api_migration.md")]]
inline CHero LocalHero() noexcept { return ::dota::Heroes::GetLocal(); }

// What: Local hero as an untyped handle (short sugar over LocalHero()).
// Low-level: Heroes::GetLocal, same verb as LocalHero().
// Cost: one verb per call; no allocation, no locks.
// Thread: game thread, any tick phase that may read entities.
// Unit: —
// Thread level: Game
// Phase: game thread, any tick phase that may read entities.
// Price: Cheap — one verb per call; no allocation, no locks.
// Source: —
[[deprecated("Legacy static entry (SAM-198): use g.Me()/dota::q; removal in "
             "V3-24, see docs/api_migration.md")]]
inline CHero Me() noexcept { return ::dota::Heroes::GetLocal(); }

// What: Local hero narrowed to a generated hero type (heroes::Lion, ...);
// empty when there is no local hero or you are on another hero.
// Low-level: LocalHero() plus the runtime-name-hash check of As<HeroT>().
// Cost: one verb per call; no allocation, no locks.
// Thread: game thread, any tick phase that may read entities.
// NOTE (SAM-198 fix 4): [[deprecated]] sits after the template-head —
// MSVC 19.44 rejects the attribute before `template <...>` (C2059).
// Unit: —
// Thread level: Game
// Phase: game thread, any tick phase that may read entities. NOTE (SAM-198 fix 4): [[deprecated]] sits after the template-head — MSVC 19.44 rejects the attribute before `template <...>` (C2059).
// Price: Cheap — one verb per call; no allocation, no locks.
// Source: —
template <typename HeroT>
[[deprecated("Legacy static entry (SAM-198): use g.Me() + As<HeroT>/dota::q; "
             "removal in V3-24, see docs/api_migration.md")]]
inline fn::Option<HeroT> Me() noexcept {
  CHero me = ::dota::Heroes::GetLocal();
  if (!me)
    return {};
  return me.As<HeroT>();
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
[[deprecated("Legacy list entry (SAM-197): use g.Heroes()/dota::q; removal in V3-24")]]
inline UnitStream<CHero, 32> Heroes() noexcept {
  return ::dota::Entities::Heroes();
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
[[deprecated("Legacy list entry (SAM-197): use g.Creeps()/dota::q; removal in V3-24")]]
inline UnitStream<CNPC, 64> Creeps() noexcept {
  return ::dota::Entities::Creeps();
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
[[deprecated("Legacy list entry (SAM-197): use g.Creeps()/dota::q; removal in V3-24")]]
inline UnitStream<CNPC, 64> LaneCreeps() noexcept {
  return ::dota::Entities::LaneCreeps();
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
[[deprecated("Legacy list entry (SAM-197): use g.Creeps()/dota::q; removal in V3-24")]]
inline UnitStream<CNPC, 64> NeutralCreeps() noexcept {
  return ::dota::Entities::NeutralCreeps();
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
[[deprecated("Legacy list entry (SAM-197): use dota::q; removal in V3-24")]]
inline UnitStream<CNPC, 64> Towers() noexcept {
  return ::dota::Entities::Towers();
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
[[deprecated("Legacy list entry (SAM-197): use dota::q; removal in V3-24")]]
inline UnitStream<CNPC, 64> Buildings() noexcept {
  return ::dota::Entities::Buildings();
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
template <typename UnitT, size_t Cap = 64>
[[deprecated("Legacy list entry (SAM-197): use dota::q; removal in V3-24")]]
inline UnitStream<UnitT, Cap> OfClass() noexcept {
  return ::dota::Entities::OfClass<UnitT, Cap>();
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
[[deprecated("Legacy list entry (SAM-197): use dota::q; removal in V3-24")]]
inline UnitStream<CNPC, 64>
ControllableUnits(Enum::UnitRole role_mask = Enum::kAllUnitRoles) noexcept {
  return ::dota::Entities::ControllableUnits(role_mask);
}

namespace detail_q {

template <typename WrapT, typename AbiT, size_t Cap, typename FnT>
inline ObjectStream<WrapT, Cap> FetchAbiObjects(FnT fn) noexcept {
  ObjectStream<WrapT, Cap> s;
  if (!fn)
    return s;
  AbiT raw[Cap]{};
  size_t n = fn(raw, Cap);
  if (n > Cap)
    n = Cap;
  for (size_t i = 0; i < n; ++i)
    s.Push(WrapT(raw[i]));
  return s;
}

template <typename ObjT, size_t Cap>
inline UnitStream<ObjT, Cap> FetchMapObjectives(UnitClassId class_id) noexcept {
  UnitStream<ObjT, Cap> s;
  if (!detail::g_Api)
    return s;
  Handle buf[Cap]{};
  size_t n = 0;
  if (detail::g_Api->World_GetMapObjectives) {
    n = detail::g_Api->World_GetMapObjectives(static_cast<Hash32>(class_id),
                                              buf, Cap);
  } else if (detail::g_Api->Schema_FindEntitiesByClass) {
    static constexpr Hash32 kClientMod = Hash("client");
    n = detail::g_Api->Schema_FindEntitiesByClass(
        kClientMod, static_cast<Hash32>(class_id), std::span<Handle>(buf, Cap));
  }
  if (n > Cap)
    n = Cap;
  for (size_t i = 0; i < n; ++i)
    s.Push(ObjT(buf[i]));
  return s;
}

} // namespace detail_q

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
[[deprecated("Legacy list entry (SAM-197): use dota::q; removal in V3-24")]]
inline ObjectStream<CTree, 128> Trees() noexcept {
  return detail_q::FetchAbiObjects<CTree, TreeInfoAbi, 128>(
      detail::g_Api ? detail::g_Api->World_GetTrees : nullptr);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
[[deprecated("Legacy list entry (SAM-197): use dota::q; removal in V3-24")]]
inline ObjectStream<CTree, 128> TempTrees() noexcept {
  ObjectStream<CTree, 128> s = detail_q::FetchAbiObjects<CTree, TreeInfoAbi, 128>(
      detail::g_Api ? detail::g_Api->World_GetTrees : nullptr);
  s.Where([](const CTree &t) noexcept { return t.IsTemporary(); });
  return s;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
[[deprecated("Legacy list entry (SAM-197): use g.Runes()/dota::q; removal in V3-24")]]
inline ObjectStream<CRune, 32> Runes() noexcept {
  return detail_q::FetchAbiObjects<CRune, RuneInfoAbi, 32>(
      detail::g_Api ? detail::g_Api->World_GetRunes : nullptr);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
[[deprecated("Legacy list entry (SAM-197): use g.Items()/dota::q; removal in V3-24")]]
inline ObjectStream<CPhysicalItem, 64> DroppedItems() noexcept {
  return detail_q::FetchAbiObjects<CPhysicalItem, PhysicalItemInfoAbi, 64>(
      detail::g_Api ? detail::g_Api->World_GetPhysicalItems : nullptr);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
[[deprecated("Legacy list entry (SAM-197): use dota::q; removal in V3-24")]]
inline ObjectStream<CThinker, 64> Thinkers() noexcept {
  return detail_q::FetchAbiObjects<CThinker, ThinkerInfoAbi, 64>(
      detail::g_Api ? detail::g_Api->World_GetThinkers : nullptr);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
[[deprecated("Legacy list entry (SAM-197): use dota::q; removal in V3-24")]]
inline ObjectStream<CWard, 64> Wards() noexcept {
  return detail_q::FetchAbiObjects<CWard, WardInfoAbi, 64>(
      detail::g_Api ? detail::g_Api->World_GetWards : nullptr);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
[[deprecated("Legacy list entry (SAM-197): use dota::q; removal in V3-24")]]
inline UnitStream<CCourier, 32> Couriers() noexcept {
  return ::dota::Entities::Couriers();
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
[[deprecated("Legacy list entry (SAM-197): use dota::q; removal in V3-24")]]
inline UnitStream<CWatcher, 32> Watchers() noexcept {
  return detail_q::FetchMapObjectives<CWatcher, 32>(UnitClassId::Lantern);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
[[deprecated("Legacy list entry (SAM-197): use dota::q; removal in V3-24")]]
inline UnitStream<CLotusPool, 16> LotusPools() noexcept {
  return detail_q::FetchMapObjectives<CLotusPool, 16>(UnitClassId::LotusPool);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
[[deprecated("Legacy list entry (SAM-197): use dota::q; removal in V3-24")]]
inline UnitStream<CWisdomShrine, 16> WisdomShrines() noexcept {
  return detail_q::FetchMapObjectives<CWisdomShrine, 16>(
      UnitClassId::XPFountain);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
[[deprecated("Legacy list entry (SAM-197): use dota::q; removal in V3-24")]]
inline UnitStream<CTwinGate, 16> TwinGates() noexcept {
  return detail_q::FetchMapObjectives<CTwinGate, 16>(UnitClassId::TwinGate);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
[[deprecated("Legacy list entry (SAM-197): use dota::q; removal in V3-24")]]
inline UnitStream<CTormentor, 16> Tormentors() noexcept {
  return detail_q::FetchMapObjectives<CTormentor, 16>(UnitClassId::Miniboss);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
inline Vector AlliedFountainPos(CEntity me) noexcept {
  // Canonical map geometry lives in dota::map (types.hpp): no local copies.
  return (me.Team() == Enum::TeamNum::Dire)
             ? ::dota::map::kDireFountain
             : ::dota::map::kRadiantFountain;
}

inline bool IsUnderEnemyTower(Vector pos, CEntity me,
                              Distance safety_buffer = Distance{
                                  150.0f}) noexcept {
  return !::dota::Entities::Towers()
              .EnemiesOf(me)
              .Alive()
              .Where([pos, safety_buffer](const CNPC &t) {
                float tr = t.AttackRange().units;
                if (tr <= 0.0f)
                  tr = ::dota::map::kTowerAttackRange;
                return t.Pos().ValueOr(Vector{}).IsInRange2D(
                    pos, tr + safety_buffer.units);
              })
              .Empty();
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
inline size_t EnemyHeroesNearCount(Vector pos, CEntity me,
                                   Distance danger_radius) noexcept {
  return ::dota::Entities::Heroes()
      .EnemiesOf(me)
      .Alive()
      .NotDormant()
      .ExcludeIllusions()
      .InRadius(pos, danger_radius)
      .Size();
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
inline bool HasIncomingEnemyTeleportNear(Vector pos, CEntity me,
                                         Distance danger_radius) noexcept {
  auto tps = monitors::GetActiveTeleportsStream();
  for (const auto &tp : tps) {
    if (!tp.hero || !me.IsEnemy(tp.hero))
      continue;
    if (tp.end_pos.IsInRange2D(pos, danger_radius.units))
      return true;
  }
  return false;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
inline float GroundZ(Vector pos) noexcept {
  if (detail::g_Api && detail::g_Api->World_GroundZ)
    return detail::g_Api->World_GroundZ(pos);
  return pos.z;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
inline bool HasLineOfSight(Vector from, Vector to) noexcept {
  if (detail::g_Api && detail::g_Api->World_HasLineOfSight)
    return detail::g_Api->World_HasLineOfSight(from, to);
  return true;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
inline ObjectStream<CTree, 128> TreesInRadius(Vector pos,
                                              Distance radius) noexcept {
  auto trees = detail_q::FetchAbiObjects<CTree, TreeInfoAbi, 128>(
      detail::g_Api ? detail::g_Api->World_GetTrees : nullptr);
  trees.InRadius(pos, radius).Where([](const CTree &tree) noexcept {
    return tree.IsStanding();
  });
  return trees;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: offline fields::DayVision (server); offline fields::NightVision (server)
inline int32_t VisionRangeOf(const CNPC &unit) noexcept {
  if (!unit)
    return 0;
  int32_t range = GameRules::IsNighttime() ? unit.Field<fields::NightVision>()
                                           : unit.Field<fields::DayVision>();
  if (range > 0)
    return range;
  if (const auto *spec = host_data::FindHero(static_cast<HeroId>(unit.NameHash()))) {
    return GameRules::IsNighttime() ? static_cast<int32_t>(spec->vision_night)
                                    : static_cast<int32_t>(spec->vision_day);
  }
  return GameRules::IsNighttime() ? 800 : 1800;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
inline bool IsPointVisible(Vector pos,
                           Enum::TeamNum team = Enum::TeamNum::None) noexcept {
  CHero local = ::dota::Heroes::GetLocal();
  if (team == Enum::TeamNum::None && local)
    team = local.Team();
  auto heroes = ::dota::Entities::Heroes();
  heroes.Alive().NotDormant().Where([team](const CHero &hero) noexcept {
    return team == Enum::TeamNum::None || hero.Team() == team;
  });
  for (const CHero &hero : heroes) {
    float range = static_cast<float>(VisionRangeOf(hero));
    if (hero.Pos().ValueOr(Vector{}).IsInRange2D(pos, range) &&
        HasLineOfSight(hero.Pos().ValueOr(Vector{}), pos))
      return true;
  }
  return false;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
inline CHero
NearestHeroToCursor(Enum::TeamType side = Enum::TeamType::Enemy) noexcept {
  Vector cursor = Input::CursorWorldPos();
  auto heroes = ::dota::Entities::Heroes();
  if (side == Enum::TeamType::Enemy)
    heroes.EnemiesOf(::dota::Heroes::GetLocal());
  else if (side == Enum::TeamType::Friend)
    heroes.AlliesOf(::dota::Heroes::GetLocal());
  heroes.Alive().NotDormant().ExcludeIllusions();
  if (auto nearest = heroes.ClosestTo(cursor))
    return CHero(nearest->Id());
  return {};
}

inline CHero FacingHero(const CNPC &from,
                        AngleDeg half = AngleDeg{30.0f}) noexcept {
  CHero best{};
  float best_d = 1.0e18f;
  auto heroes = ::dota::Entities::Heroes();
  heroes.EnemiesOf(from).Alive().NotDormant().ExcludeIllusions();
  for (const CHero &hero : heroes) {
    if (!from.IsFacing(hero, half))
      continue;
    float dist = from.DistanceTo(hero).units;
    if (dist < best_d) {
      best_d = dist;
      best = hero;
    }
  }
  return best;
}

inline bool
IsPositionSafeForFarming(Vector pos, CEntity me,
                         Distance hero_danger_radius = Distance{1400.0f},
                         Distance tp_danger_radius = Distance{1800.0f},
                         Distance tower_buffer = Distance{150.0f}) noexcept {
  if (IsUnderEnemyTower(pos, me, tower_buffer))
    return false;
  if (EnemyHeroesNearCount(pos, me, hero_danger_radius) > 0)
    return false;
  if (HasIncomingEnemyTeleportNear(pos, me, tp_danger_radius))
    return false;
  return true;
}

} // namespace World

// Live entity class census. The host derives it from the same per-tick
// CEntityIdentity walk that feeds every other world query: class names are
// hashed once per schema class (cached by CSchemaClassInfo*), the table is
// bounded, and there is no full string-table or 100 MB scan per frame.
//
// `WorldCensusAbi::unclassified_entities` counts identities whose schema class
// info could not be resolved - the metric to watch for unknown-class share.
namespace Census {

// COFF-safe core: writes into caller storage, returns rows written.
// The row type is the ABI struct itself, so a caller with a large buffer can
// retrieve the whole bounded table in one call.
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
inline size_t ClassesInto(std::span<ClassCensusEntryAbi> out) noexcept {
  if (out.empty() || !detail::g_Api || !detail::g_Api->World_GetClassCensus)
    return 0;
  return detail::g_Api->World_GetClassCensus(out.data(), out.size());
}

// Value variant: fully caller-owned, no aliasing across calls.
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
inline fn::Vec<ClassCensusEntryAbi, 32> ClassesValue() noexcept {
  fn::Vec<ClassCensusEntryAbi, 32> v;
  ClassCensusEntryAbi buf[32]{};
  const size_t n = ClassesInto(std::span<ClassCensusEntryAbi>(buf, 32));
  for (size_t i = 0; i < n; ++i)
    v.Push(buf[i]);
  return v;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
inline bool Get(WorldCensusAbi *out) noexcept {
  if (!out || !detail::g_Api || !detail::g_Api->World_GetCensus)
    return false;
  return detail::g_Api->World_GetCensus(out);
}

// Number of distinct classes seen this tick (bounded-table rows plus dropped).
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
inline uint32_t ClassCount() noexcept {
  WorldCensusAbi c{};
  return Get(&c) ? c.distinct_classes : 0u;
}

// True when the host tracked this exact class hash this tick.
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
inline bool HasClass(Hash32 class_hash) noexcept {
  if (class_hash == 0)
    return false;
  ClassCensusEntryAbi buf[64]{};
  const size_t n = ClassesInto(std::span<ClassCensusEntryAbi>(buf, 64));
  for (size_t i = 0; i < n; ++i) {
    if (buf[i].class_hash == class_hash)
      return true;
  }
  return false;
}

// Sample handles recorded for one class hash (up to 4 per the census bound).
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
inline size_t EntitiesInto(Hash32 class_hash, std::span<Handle> out) noexcept {
  if (class_hash == 0 || out.empty())
    return 0;
  ClassCensusEntryAbi buf[64]{};
  const size_t n = ClassesInto(std::span<ClassCensusEntryAbi>(buf, 64));
  for (size_t i = 0; i < n; ++i) {
    if (buf[i].class_hash != class_hash)
      continue;
    const size_t copy =
        (std::min)(out.size(), static_cast<size_t>(buf[i].sample_count));
    for (size_t s = 0; s < copy; ++s)
      out[s] = buf[i].samples[s];
    return copy;
  }
  return 0;
}

} // namespace Census

// Плоский фасад Player::GetSelectedUnitsStream — тело здесь: только тут
// одновременно полны UnitStream (этот заголовок) и Players/CPlayer
// (dota/player_economy.hpp). Объявление — в player_economy.hpp.
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
inline UnitStream<CNPC, 64> Player::GetSelectedUnitsStream() noexcept {
  UnitStream<CNPC, 64> s;
  CNPC buf[64]{};
  const size_t n = GetSelectedUnitsInto(std::span<CNPC>(buf, 64));
  for (size_t i = 0; i < n; ++i)
    if (!s.Push(buf[i]))
      break;
  return s;
}

} // namespace dota
