#pragma once

// dota/pred.hpp — opt-in high-слой: алгебра предикатов и скоринга (SAM-75, часть A).
//
// Условия и ранжирование целей пишутся выражением, а не лямбдами, и
// переиспользуются между скриптами:
//
//   using namespace dota::pred;
//   auto target = Enemies(me, 1200_u)
//       .Where(alive && visible && !magic_immune
//              && hp_pct < 40_pct && dist(me) < 900_u)
//       .MinBy(dist(me) / 1200_u + hp_pct);
//
// Слой и разложение (поправка владельца: фасады отвергнуты, high строго opt-in).
// Каждая операция ниже разложима до core/low эквивалента в той же строке логики.
// Low-level эквивалент показанного Where (ручная лямбда, core-методы напрямую):
//
//   Enemies(me, 1200_u)                        // <=> ::dota::Entities::Heroes()
//       .Where(alive && hp_pct < 40_pct);      //   .EnemiesOf(me).InRadiusOf(me, Distance{1200})
//                                              //   .Where([](const CHero& u) noexcept {
//                                              //     return u.IsAlive() && !u.IsDormant()
//                                              //         && Percent::FromRatio(u.HealthPct()) < Percent{40}; });
//   // IsAlive/IsDormant/HealthPct — существующие core-методы, новых verb'ов нет.
//   // Порядок вычисления = порядок записи: && / || short-circuit слева направо.
//
// Инварианты: header-only, без нового ABI; без исключений/RTTI/TLS/statics;
// без аллокаций (все объекты — тривиально копируемые значения, состояние только
// захваченный аргумент вроде dist(me)); только сильные типы единиц, неявных
// float-конверсий нет; сравнения проекции с единицей чужого типа
// (hp_pct < 900_u, dist(me) < 40_pct) НЕ компилируются.
//
// Вне скоупа (зафиксировано для PR): threat — per-unit threat-скора в SDK нет
// (threat::EvalThreat возвращает me-центричный ThreatReport, нового сервиса не
// выдумываем); скор собирается из hp_pct/dist/... явно, веса пишет автор, без
// скрытой нормировки.

#include "dota/query.hpp"

#include <concepts>
#include <cstdint>
#include <type_traits>

namespace dota::pred {

// Шкала значения выражения: Bool — условие, Pct/Dist/Hp/Mp — проекция с
// сильной единицей, Num — безразмерный скор (результат арифметики, float).
enum class Kind : uint8_t { Bool, Pct, Dist, Hp, Mp, Num };

template <Kind K> struct RetOf {
  using T = void;
};
template <> struct RetOf<Kind::Bool> {
  using T = bool;
};
template <> struct RetOf<Kind::Pct> {
  using T = Percent;
};
template <> struct RetOf<Kind::Dist> {
  using T = Distance;
};
template <> struct RetOf<Kind::Hp> {
  using T = Health;
};
template <> struct RetOf<Kind::Mp> {
  using T = Mana;
};
template <> struct RetOf<Kind::Num> {
  using T = float;
};
template <Kind K> using RetOfT = typename RetOf<K>::T;

// Ленивый адаптер проекции к скору (определение ниже, после ScoreOf).
template <typename E> struct ToScore;

// Выражение над юнитом: Kind фиксирует шкалу, F — вычислитель
// (stateless объект либо захват аргумента как dist(me)).
// operator() — чистое чтение core-методов, один вызов на юнит.
template <Kind K, typename F> struct Expr {
  F fn_{};
  static constexpr Kind kKind = K;
  using Ret = RetOfT<K>;

  constexpr Expr() noexcept = default;
  constexpr explicit Expr(F f) noexcept : fn_(f) {}

  template <typename U> constexpr Ret operator()(const U &u) const noexcept {
    return fn_(u);
  }

  // Ступенька к скору (только для проекций с единицей): BestBy(hp_pct) и
  // арифметика скора работают, а сравнения с чужими единицами по-прежнему
  // не компилируются (у Num сравнений нет).
  template <Kind K2 = K>
    requires(K2 == Kind::Pct || K2 == Kind::Dist || K2 == Kind::Hp ||
             K2 == Kind::Mp)
  constexpr operator Expr<Kind::Num, ToScore<Expr>>() const noexcept;
};

template <typename T> struct IsExpr : std::false_type {};
template <Kind K, typename F> struct IsExpr<Expr<K, F>> : std::true_type {};

template <typename T> concept AnyExpr = IsExpr<std::remove_cvref_t<T>>::value;
template <typename T>
concept BoolExpr = AnyExpr<T> && std::remove_cvref_t<T>::kKind == Kind::Bool;
template <typename T>
concept NumExpr = AnyExpr<T> && std::remove_cvref_t<T>::kKind == Kind::Num;
template <typename T>
concept OrderedExpr = AnyExpr<T> && (std::remove_cvref_t<T>::kKind == Kind::Pct ||
                                     std::remove_cvref_t<T>::kKind == Kind::Dist ||
                                     std::remove_cvref_t<T>::kKind == Kind::Hp ||
                                     std::remove_cvref_t<T>::kKind == Kind::Mp);

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
constexpr bool IsOrderedKind(Kind k) noexcept {
  return k == Kind::Pct || k == Kind::Dist || k == Kind::Hp || k == Kind::Mp;
}

// Сильная единица, допустимая в сравнении с проекцией того же Kind.
// float/double/int сюда не входят: hp_pct < 40 обязано не компилироваться.
template <typename T> struct ValueKindOf {
  static constexpr Kind k = Kind::Bool;
  static constexpr bool kIs = false;
};
template <> struct ValueKindOf<Percent> {
  static constexpr Kind k = Kind::Pct;
  static constexpr bool kIs = true;
};
template <> struct ValueKindOf<Distance> {
  static constexpr Kind k = Kind::Dist;
  static constexpr bool kIs = true;
};
template <> struct ValueKindOf<Health> {
  static constexpr Kind k = Kind::Hp;
  static constexpr bool kIs = true;
};
template <> struct ValueKindOf<Mana> {
  static constexpr Kind k = Kind::Mp;
  static constexpr bool kIs = true;
};
template <typename T>
concept StrongValue = ValueKindOf<std::remove_cvref_t<T>>::kIs;

// Проекция сильной единицы в безразмерный скор (документированная шкала:
// Percent -> 0..100, Distance -> юниты, Health -> hp, Mana -> мана).
// Никакой нормировки: веса пишет автор скора.
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
constexpr float ScoreOf(float v) noexcept { return v; }
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
constexpr float ScoreOf(Percent v) noexcept { return v.value; }
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
constexpr float ScoreOf(Distance v) noexcept { return v.units; }
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
constexpr float ScoreOf(Health v) noexcept {
  return static_cast<float>(v.value);
}
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
constexpr float ScoreOf(Mana v) noexcept { return v.value; }

// Ленивый адаптер проекции к скору: BestBy(hp_pct) и арифметика работают,
// а сравнения остаются только same-kind (у Num сравнений нет).
template <typename E> struct ToScore {
  E e_{};
  constexpr ToScore() noexcept = default;
  constexpr explicit ToScore(E e) noexcept : e_(e) {}
  template <typename U> float operator()(const U &u) const noexcept {
    return ScoreOf(e_(u));
  }
};

// ---- Булевы проекции: чтение существующих core-методов, без новых verb'ов --
template <auto M> struct StateOf {
  template <typename U> bool operator()(const U &u) const noexcept {
    if constexpr (requires { (u.*M)(); }) {
      return (u.*M)();
    } else {
      return false;
    }
  }
};

// visible = НЕ dormant (семантика NotDormant; кому нужен IsVisibleToEnemies —
// отдельный visible_to_enemies ниже, не смешивать).
struct NotDormantFn {
  template <typename U> bool operator()(const U &u) const noexcept {
    if constexpr (requires { u.IsDormant(); }) {
      return !u.IsDormant();
    } else {
      return true;
    }
  }
};

inline constexpr Expr<Kind::Bool, StateOf<&CEntity::IsAlive>> alive{};
inline constexpr Expr<Kind::Bool, NotDormantFn> visible{};
inline constexpr Expr<Kind::Bool, StateOf<&CNPC::IsMagicImmune>> magic_immune{};
inline constexpr Expr<Kind::Bool, StateOf<&CNPC::IsStunned>> stunned{};
inline constexpr Expr<Kind::Bool, StateOf<&CNPC::IsSilenced>> silenced{};
inline constexpr Expr<Kind::Bool, StateOf<&CNPC::IsRooted>> rooted{};
inline constexpr Expr<Kind::Bool, StateOf<&CNPC::IsHexed>> hexed{};
inline constexpr Expr<Kind::Bool, StateOf<&CNPC::IsInvulnerable>> invulnerable{};
inline constexpr Expr<Kind::Bool, StateOf<&CNPC::IsAttackImmune>> attack_immune{};
inline constexpr Expr<Kind::Bool, StateOf<&CNPC::IsChanneling>> channeling{};
inline constexpr Expr<Kind::Bool, StateOf<&CNPC::IsIllusion>> illusion{};
inline constexpr Expr<Kind::Bool, StateOf<&CNPC::IsVisibleToEnemies>>
    visible_to_enemies{};

// ---- Числовые проекции с сильными типами -----------------------------------
struct HpPctOf {
  template <typename U> Percent operator()(const U &u) const noexcept {
    if constexpr (requires { u.HealthPct(); }) {
      return Percent::FromRatio(u.HealthPct());
    } else {
      return Percent{};
    }
  }
};
struct HpOf {
  template <typename U> Health operator()(const U &u) const noexcept {
    if constexpr (requires { u.CurrentHealth(); }) {
      return u.CurrentHealth();
    } else if constexpr (requires { u.Hp(); }) {
      return Health{u.Hp().ValueOr(0)};
    } else {
      return Health{};
    }
  }
};
struct MpPctOf {
  template <typename U> Percent operator()(const U &u) const noexcept {
    if constexpr (requires { u.ManaPct(); }) {
      return Percent::FromRatio(u.ManaPct());
    } else {
      return Percent{};
    }
  }
};

inline constexpr Expr<Kind::Pct, HpPctOf> hp_pct{};
inline constexpr Expr<Kind::Hp, HpOf> hp{};
inline constexpr Expr<Kind::Pct, MpPctOf> mp_pct{};

// dist якоря: единственный проектор с состоянием — захваченный аргумент.
struct DistToUnit {
  CEntity anchor_{};
  template <typename U> Distance operator()(const U &u) const noexcept {
    if constexpr (requires { u.DistanceTo(anchor_); }) {
      return u.DistanceTo(anchor_);
    } else if constexpr (requires { u.Pos(); }) {
      const Vector a = anchor_.Pos().ValueOr(Vector{});
      return Distance{a.Dist2D(u.Pos().ValueOr(Vector{}))};
    } else {
      return Distance{};
    }
  }
};
struct DistToPos {
  Vector anchor_{};
  template <typename U> Distance operator()(const U &u) const noexcept {
    if constexpr (requires { u.Pos(); }) {
      return Distance{anchor_.Dist2D(u.Pos().ValueOr(Vector{}))};
    } else {
      return Distance{};
    }
  }
};

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline Expr<Kind::Dist, DistToUnit> dist(CEntity anchor) noexcept {
  return Expr<Kind::Dist, DistToUnit>{DistToUnit{anchor}};
}
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline Expr<Kind::Dist, DistToPos> dist(WorldPos anchor) noexcept {
  return Expr<Kind::Dist, DistToPos>{DistToPos{Vector{anchor}}};
}

// Enemies(me, radius): та же цепочка, что пишут руками.
// <=> ::dota::Entities::Heroes().EnemiesOf(me).InRadiusOf(me, radius).
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline UnitStream<CHero, 32> Enemies(CEntity me, Distance radius) noexcept {
  return ::dota::Entities::Heroes().EnemiesOf(me).InRadiusOf(me, radius);
}

// ---- Комбинаторы: && || ! (порядок записи = порядок вычисления) ------------
template <typename L, typename R> struct AndFn {
  L l_{};
  R r_{};
  constexpr AndFn() noexcept = default;
  constexpr AndFn(L l, R r) noexcept : l_(l), r_(r) {}
  template <typename U> bool operator()(const U &u) const noexcept {
    return l_(u) && r_(u);
  }
};
template <typename L, typename R> struct OrFn {
  L l_{};
  R r_{};
  constexpr OrFn() noexcept = default;
  constexpr OrFn(L l, R r) noexcept : l_(l), r_(r) {}
  template <typename U> bool operator()(const U &u) const noexcept {
    return l_(u) || r_(u);
  }
};
template <typename E> struct NotFn {
  E e_{};
  constexpr NotFn() noexcept = default;
  constexpr explicit NotFn(E e) noexcept : e_(e) {}
  template <typename U> bool operator()(const U &u) const noexcept {
    return !e_(u);
  }
};

template <typename L, typename R>
  requires(BoolExpr<L> && BoolExpr<R>)
constexpr Expr<Kind::Bool, AndFn<L, R>> operator&&(L l, R r) noexcept {
  return Expr<Kind::Bool, AndFn<L, R>>{AndFn<L, R>{l, r}};
}
// Миграционный мостик: сахар комбинируется с существующей ручной лямбдой
// (alive && [](const CNPC& u) { ... }); сырые арифметические типы не принимаем.
template <typename L, typename R>
  requires(BoolExpr<L> && !AnyExpr<R> &&
           !std::is_arithmetic_v<std::remove_cvref_t<R>>)
constexpr Expr<Kind::Bool, AndFn<L, R>> operator&&(L l, R r) noexcept {
  return Expr<Kind::Bool, AndFn<L, R>>{AndFn<L, R>{l, r}};
}
template <typename L, typename R>
  requires(!AnyExpr<L> && !std::is_arithmetic_v<std::remove_cvref_t<L>> &&
           BoolExpr<R>)
constexpr Expr<Kind::Bool, AndFn<L, R>> operator&&(L l, R r) noexcept {
  return Expr<Kind::Bool, AndFn<L, R>>{AndFn<L, R>{l, r}};
}
template <typename L, typename R>
  requires(BoolExpr<L> && BoolExpr<R>)
constexpr Expr<Kind::Bool, OrFn<L, R>> operator||(L l, R r) noexcept {
  return Expr<Kind::Bool, OrFn<L, R>>{OrFn<L, R>{l, r}};
}
template <typename L, typename R>
  requires(BoolExpr<L> && !AnyExpr<R> &&
           !std::is_arithmetic_v<std::remove_cvref_t<R>>)
constexpr Expr<Kind::Bool, OrFn<L, R>> operator||(L l, R r) noexcept {
  return Expr<Kind::Bool, OrFn<L, R>>{OrFn<L, R>{l, r}};
}
template <typename L, typename R>
  requires(!AnyExpr<L> && !std::is_arithmetic_v<std::remove_cvref_t<L>> &&
           BoolExpr<R>)
constexpr Expr<Kind::Bool, OrFn<L, R>> operator||(L l, R r) noexcept {
  return Expr<Kind::Bool, OrFn<L, R>>{OrFn<L, R>{l, r}};
}
// `|` как композиция условий (тот же OrFn, что `||`; порядок вычисления —
// слева направо внутри OrFn::operator()). Нужен в pipe-цепочках, где `||`
// визуально теряется рядом с конвейерным `|`. Внимание: по правилам C++ `|`
// связывает сильнее `&&`, чем `||`, — смешанное с `&&` пишите в скобках:
// `(alive && visible) | stunned`, иначе разберётся как `alive && (visible |
// stunned)`.
template <typename L, typename R>
  requires(BoolExpr<L> && BoolExpr<R>)
constexpr Expr<Kind::Bool, OrFn<L, R>> operator|(L l, R r) noexcept {
  return Expr<Kind::Bool, OrFn<L, R>>{OrFn<L, R>{l, r}};
}
template <typename L, typename R>
  requires(BoolExpr<L> && !AnyExpr<R> &&
           !std::is_arithmetic_v<std::remove_cvref_t<R>>)
constexpr Expr<Kind::Bool, OrFn<L, R>> operator|(L l, R r) noexcept {
  return Expr<Kind::Bool, OrFn<L, R>>{OrFn<L, R>{l, r}};
}
template <typename L, typename R>
  requires(!AnyExpr<L> && !std::is_arithmetic_v<std::remove_cvref_t<L>> &&
           BoolExpr<R>)
constexpr Expr<Kind::Bool, OrFn<L, R>> operator|(L l, R r) noexcept {
  return Expr<Kind::Bool, OrFn<L, R>>{OrFn<L, R>{l, r}};
}
template <typename E>
  requires BoolExpr<E>
constexpr Expr<Kind::Bool, NotFn<E>> operator!(E e) noexcept {
  return Expr<Kind::Bool, NotFn<E>>{NotFn<E>{e}};
}

// ---- Сравнения: только проекция с единицей ТОГО ЖЕ типа ---------------------
// hp_pct < 40_pct — да; hp_pct < 900_u / dist(me) < 40_pct / hp_pct < 40 — нет
// (не скомпилируется: нет подходящей перегрузки).
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <typename X, typename U>
constexpr auto EvalSide(const X &x, const U &u) noexcept {
  if constexpr (AnyExpr<X>) {
    return x(u);
  } else {
    return x;
  }
}

enum class CmpOp : uint8_t { Lt, Le, Gt, Ge, Eq, Ne };

template <typename L, typename R, CmpOp Op> struct Cmp {
  L l_{};
  R r_{};
  constexpr Cmp() noexcept = default;
  constexpr Cmp(L l, R r) noexcept : l_(l), r_(r) {}
  template <typename U> bool operator()(const U &u) const noexcept {
    const auto lv = EvalSide(l_, u);
    const auto rv = EvalSide(r_, u);
    if constexpr (Op == CmpOp::Lt) {
      return lv < rv;
    } else if constexpr (Op == CmpOp::Le) {
      return lv <= rv;
    } else if constexpr (Op == CmpOp::Gt) {
      return lv > rv;
    } else if constexpr (Op == CmpOp::Ge) {
      return lv >= rv;
    } else if constexpr (Op == CmpOp::Eq) {
      return lv == rv;
    } else {
      return lv != rv;
    }
  }
};

template <typename L, typename R> concept CmpPair =
    (AnyExpr<L> && AnyExpr<R> && L::kKind == R::kKind &&
     IsOrderedKind(L::kKind)) ||
    (AnyExpr<L> && StrongValue<R> && ValueKindOf<R>::k == L::kKind &&
     IsOrderedKind(L::kKind)) ||
    (AnyExpr<R> && StrongValue<L> && ValueKindOf<L>::k == R::kKind &&
     IsOrderedKind(R::kKind));

template <typename L, typename R>
  requires CmpPair<L, R>
constexpr Expr<Kind::Bool, Cmp<L, R, CmpOp::Lt>> operator<(L l, R r) noexcept {
  return Expr<Kind::Bool, Cmp<L, R, CmpOp::Lt>>{Cmp<L, R, CmpOp::Lt>{l, r}};
}
template <typename L, typename R>
  requires CmpPair<L, R>
constexpr Expr<Kind::Bool, Cmp<L, R, CmpOp::Le>> operator<=(L l, R r) noexcept {
  return Expr<Kind::Bool, Cmp<L, R, CmpOp::Le>>{Cmp<L, R, CmpOp::Le>{l, r}};
}
template <typename L, typename R>
  requires CmpPair<L, R>
constexpr Expr<Kind::Bool, Cmp<L, R, CmpOp::Gt>> operator>(L l, R r) noexcept {
  return Expr<Kind::Bool, Cmp<L, R, CmpOp::Gt>>{Cmp<L, R, CmpOp::Gt>{l, r}};
}
template <typename L, typename R>
  requires CmpPair<L, R>
constexpr Expr<Kind::Bool, Cmp<L, R, CmpOp::Ge>> operator>=(L l, R r) noexcept {
  return Expr<Kind::Bool, Cmp<L, R, CmpOp::Ge>>{Cmp<L, R, CmpOp::Ge>{l, r}};
}
template <typename L, typename R>
  requires CmpPair<L, R>
constexpr Expr<Kind::Bool, Cmp<L, R, CmpOp::Eq>> operator==(L l, R r) noexcept {
  return Expr<Kind::Bool, Cmp<L, R, CmpOp::Eq>>{Cmp<L, R, CmpOp::Eq>{l, r}};
}
template <typename L, typename R>
  requires CmpPair<L, R>
constexpr Expr<Kind::Bool, Cmp<L, R, CmpOp::Ne>> operator!=(L l, R r) noexcept {
  return Expr<Kind::Bool, Cmp<L, R, CmpOp::Ne>>{Cmp<L, R, CmpOp::Ne>{l, r}};
}

// ---- Скоринг: проекция -> float, затем арифметика ----------------------------
// Деление проекции на единицу того же типа — безразмерный скор
// (dist(me) / 900_u — доля; деление на ноль даёт 0, не NaN).
template <typename L, typename R> struct DivScore {
  L l_{};
  R r_{};
  constexpr DivScore() noexcept = default;
  constexpr DivScore(L l, R r) noexcept : l_(l), r_(r) {}
  template <typename U> float operator()(const U &u) const noexcept {
    const float d = ScoreOf(EvalSide(r_, u));
    return d != 0.0f ? ScoreOf(EvalSide(l_, u)) / d : 0.0f;
  }
};

template <typename L, typename R> concept DivPair =
    (AnyExpr<L> && AnyExpr<R> && L::kKind == R::kKind &&
     IsOrderedKind(L::kKind)) ||
    (AnyExpr<L> && StrongValue<R> && ValueKindOf<R>::k == L::kKind &&
     IsOrderedKind(L::kKind));

template <typename L, typename R>
  requires DivPair<L, R>
constexpr Expr<Kind::Num, DivScore<L, R>> operator/(L l, R r) noexcept {
  return Expr<Kind::Num, DivScore<L, R>>{DivScore<L, R>{l, r}};
}

// Арифметика скоров. Операнд — Numable: готовый скор, проекция с единицей
// (идёт через ScoreOf) или скаляр. Дедукция шаблонов не видит implicit
// конверсий, поэтому сырые проекции принимаются напрямую, а не через
// ступеньку ToScore: dist(me) / 1200_u + hp_pct компилируется как есть.
// Сравнений у Num нет; деление проекции на проекцию — только same-kind
// (DivPair выше), скор на скор — через NumBin. Деление на ноль даёт 0.
template <typename T>
concept Numable = NumExpr<T> || OrderedExpr<T> || std::is_arithmetic_v<T>;

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <typename X, typename U> constexpr float NumSide(const X &x,
                                                          const U &u) noexcept {
  if constexpr (AnyExpr<X>) {
    return ScoreOf(x(u));
  } else {
    return static_cast<float>(x);
  }
}

enum class NumOp : uint8_t { Add, Sub, Mul, Div };

template <typename L, typename R, NumOp Op> struct NumBin {
  L l_{};
  R r_{};
  constexpr NumBin() noexcept = default;
  constexpr NumBin(L l, R r) noexcept : l_(l), r_(r) {}
  template <typename U> float operator()(const U &u) const noexcept {
    const float lv = NumSide(l_, u);
    const float rv = NumSide(r_, u);
    if constexpr (Op == NumOp::Add) {
      return lv + rv;
    } else if constexpr (Op == NumOp::Sub) {
      return lv - rv;
    } else if constexpr (Op == NumOp::Mul) {
      return lv * rv;
    } else {
      return rv != 0.0f ? lv / rv : 0.0f;
    }
  }
};

template <typename E> struct NegNum {
  E e_{};
  constexpr NegNum() noexcept = default;
  constexpr explicit NegNum(E e) noexcept : e_(e) {}
  template <typename U> float operator()(const U &u) const noexcept {
    return -NumSide(e_, u);
  }
};

template <typename L, typename R>
  requires(Numable<L> && Numable<R>)
constexpr Expr<Kind::Num, NumBin<L, R, NumOp::Add>> operator+(L l,
                                                             R r) noexcept {
  return Expr<Kind::Num, NumBin<L, R, NumOp::Add>>{NumBin<L, R, NumOp::Add>{l, r}};
}
template <typename L, typename R>
  requires(Numable<L> && Numable<R>)
constexpr Expr<Kind::Num, NumBin<L, R, NumOp::Sub>> operator-(L l,
                                                             R r) noexcept {
  return Expr<Kind::Num, NumBin<L, R, NumOp::Sub>>{NumBin<L, R, NumOp::Sub>{l, r}};
}
template <typename L, typename R>
  requires(NumExpr<L> && NumExpr<R>)
constexpr Expr<Kind::Num, NumBin<L, R, NumOp::Div>> operator/(L l,
                                                             R r) noexcept {
  return Expr<Kind::Num, NumBin<L, R, NumOp::Div>>{NumBin<L, R, NumOp::Div>{l, r}};
}
template <typename L, typename S>
  requires(Numable<L> && std::is_arithmetic_v<S>)
constexpr Expr<Kind::Num, NumBin<L, S, NumOp::Mul>> operator*(L l,
                                                             S s) noexcept {
  return Expr<Kind::Num, NumBin<L, S, NumOp::Mul>>{NumBin<L, S, NumOp::Mul>{l, s}};
}
template <typename S, typename R>
  requires(std::is_arithmetic_v<S> && Numable<R>)
constexpr Expr<Kind::Num, NumBin<S, R, NumOp::Mul>> operator*(S s,
                                                             R r) noexcept {
  return Expr<Kind::Num, NumBin<S, R, NumOp::Mul>>{NumBin<S, R, NumOp::Mul>{s, r}};
}
template <typename L, typename S>
  requires(Numable<L> && std::is_arithmetic_v<S>)
constexpr Expr<Kind::Num, NumBin<L, S, NumOp::Div>> operator/(L l,
                                                             S s) noexcept {
  return Expr<Kind::Num, NumBin<L, S, NumOp::Div>>{NumBin<L, S, NumOp::Div>{l, s}};
}
template <typename E>
  requires Numable<E>
constexpr Expr<Kind::Num, NegNum<E>> operator-(E e) noexcept {
  return Expr<Kind::Num, NegNum<E>>{NegNum<E>{e}};
}

// Ступенька «проекция -> скор» (объявлена в Expr, определена здесь, когда
// ToScore полон). Неявная: BestBy(hp_pct) компилируется.
template <Kind K, typename F>
template <Kind K2>
  requires(K2 == Kind::Pct || K2 == Kind::Dist || K2 == Kind::Hp ||
           K2 == Kind::Mp)
constexpr Expr<K, F>::operator Expr<Kind::Num,
                                    ToScore<Expr<K, F>>>() const noexcept {
  return Expr<Kind::Num, ToScore<Expr<K, F>>>{ToScore<Expr<K, F>>{*this}};
}

} // namespace dota::pred
