// SAM-90: compile-time probes for the strict type system (ST-01..12).
//
// Positive half: static_assert on same-type ops, literals and explicit
// projections. Negative half: static_assert(!requires {...}) — adding any
// implicit cross-unit operator or ID conversion breaks the matching line.
// Same !requires idiom as fentanyl_sdk_tests.cpp. Wired into CI through the
// `static_typing` target in tests/BUCK (no main, never linked alone).
//
// ST-01..07 unit scalars, ST-08 no cross-unit mixing, ST-09 strong IDs,
// ST-10 SpecialKey, ST-11 8-byte wrappers, ST-12 trivially copyable + vtable.

#include <dota/ability_base.hpp>
#include <dota/core_entities.hpp>
#include <dota/core_objects.hpp>
#include <dota/pipe.hpp>
#include <dota/plugin.hpp>
#include <dota/pred.hpp>
#include <dota/units.hpp>
#include <fn/match.hpp>
#include <fn/sync.hpp>
#include <fn/sync_send.hpp>
#include <fn/variant.hpp>
#include <fn/vec.hpp>

#include <compare>
#include <cstdint>
#include <span>
#include <string_view>
#include <type_traits>
#include <utility>

// SAM-92: пользовательские макросы запрещены (AGENTS.md п.5) — в сахаре их
// нет; этот guard ловит случайное введение FN_TRY/FN_LET/FN_DEFER.
#ifdef FN_TRY
#error "SAM-92: user macro FN_TRY is banned, use fn::Match instead"
#endif
#ifdef FN_LET
#error "SAM-92: user macro FN_LET is banned, use fn::Match instead"
#endif
#ifdef FN_DEFER
#error "SAM-92: user macro FN_DEFER is banned, use fn::Defer instead"
#endif

namespace {

using namespace dota;
using namespace dota::literals;

// Dependent alias: makes requires-expressions below templated, so an
// invalid requirement yields false instead of an ill-formed program.
template <class T, class> using DepT = T;

// ST-01 Distance: same-type arithmetic/comparison only, explicit from float.
static_assert([]<class Z>() { return requires(DepT<Distance, Z> a, DepT<Distance, Z> b) {
  a + b;
  a - b;
  a * 2.0f;
  a == b;
  a == 900.0f;
  a <=> b;
  a < 900_u;
}; }.template operator()<void>());
static_assert(std::is_constructible_v<Distance, float>);
static_assert(!std::is_convertible_v<float, Distance>);

// ST-02 Duration: same, plus the only clock projections stay explicit.
static_assert([]<class Z>() { return requires(DepT<Duration, Z> a, DepT<Duration, Z> b) {
  a + b;
  a - b;
  a * 2.0f;
  a == b;
  a == 1.9f;
  a <=> b;
  a < 1.9_s;
}; }.template operator()<void>());
static_assert(std::is_constructible_v<Duration, Seconds>);
static_assert(!std::is_convertible_v<Seconds, Duration>);
static_assert([]<class Z>() { return requires(DepT<Duration, Z> a) { a.ToSeconds(); }; }.template operator()<void>());

// ST-03 Damage.
static_assert([]<class Z>() { return requires(DepT<Damage, Z> a, DepT<Damage, Z> b) {
  a + b;
  a - b;
  a * 2.0f;
  a == b;
  a == 180.0f;
  a <=> b;
  a < 180_dmg;
}; }.template operator()<void>());

// ST-04 Mana: comparisons against float are fine, arithmetic is not.
static_assert([]<class Z>() { return requires(DepT<Mana, Z> a, DepT<Mana, Z> b) {
  a + b;
  a - b;
  a * 2.0f;
  a == b;
  a == 75.0f;
  a < 75_mp;
}; }.template operator()<void>());
static_assert(![]<class Z>() { return requires(DepT<Mana, Z> a) { a + 1.0f; }; }.template operator()<void>());
static_assert(![]<class Z>() { return requires(DepT<Mana, Z> a) { 1.0f + a; }; }.template operator()<void>());

// ST-05 Health is integral: no float arithmetic at all.
static_assert([]<class Z>() { return requires(DepT<Health, Z> a, DepT<Health, Z> b) {
  a + b;
  a - b;
  a == b;
  a == 150;
  a < 150_hp;
}; }.template operator()<void>());
static_assert(![]<class Z>() { return requires(DepT<Health, Z> a) { a + 1.0f; }; }.template operator()<void>());

// ST-06 AngleDeg, explicit Radians projection only.
static_assert([]<class Z>() { return requires(DepT<AngleDeg, Z> a, DepT<AngleDeg, Z> b) {
  a + b;
  a - b;
  -a;
  a * 2.0f;
  a == b;
  a == 90.0f;
  a < 90_deg;
}; }.template operator()<void>());
static_assert(std::is_constructible_v<AngleDeg, Radians>);
static_assert(!std::is_convertible_v<Radians, AngleDeg>);
static_assert([]<class Z>() { return requires(DepT<AngleDeg, Z> a) { a.AsRadians(); }; }.template operator()<void>());

// ST-07 Gold is integral, like Health.
static_assert([]<class Z>() { return requires(DepT<Gold, Z> a, DepT<Gold, Z> b) {
  a + b;
  a - b;
  a == b;
  a == 750;
  a < 750_gold;
}; }.template operator()<void>());
static_assert(![]<class Z>() { return requires(DepT<Gold, Z> a) { a + 1.0f; }; }.template operator()<void>());

// ST-08 no cross-unit mixing in either direction.
static_assert(![]<class Z>() { return requires(DepT<Distance, Z> a, DepT<Duration, Z> b) { a + b; }; }.template operator()<void>());
static_assert(![]<class Z>() { return requires(DepT<Duration, Z> a, DepT<Distance, Z> b) { a + b; }; }.template operator()<void>());
static_assert(![]<class Z>() { return requires(DepT<Damage, Z> a, DepT<Mana, Z> b) { a + b; }; }.template operator()<void>());
static_assert(![]<class Z>() { return requires(DepT<Health, Z> a, DepT<Gold, Z> b) { a + b; }; }.template operator()<void>());
static_assert(![]<class Z>() { return requires(DepT<AngleDeg, Z> a, DepT<Distance, Z> b) { a + b; }; }.template operator()<void>());
static_assert(![]<class Z>() { return requires(DepT<Distance, Z> a, DepT<float, Z> b) { a + b; }; }.template operator()<void>());
static_assert(![]<class Z>() { return requires(DepT<float, Z> a, DepT<Distance, Z> b) { a + b; }; }.template operator()<void>());
static_assert(![]<class Z>() { return requires(DepT<Distance, Z> a, DepT<Duration, Z> b) { a == b; }; }.template operator()<void>());
static_assert(![]<class Z>() { return requires(DepT<Health, Z> a, DepT<Gold, Z> b) { a == b; }; }.template operator()<void>());
static_assert(![]<class Z>() { return requires(DepT<EngineTime, Z> a, DepT<GameTime, Z> b) { a == b; }; }.template operator()<void>());

// SAM-91: typed native API surface — SpecialKey result type comes from the
// IR kind table, BuffId/AbilityId/ItemId resolve without static_cast,
// modifier stacks are a strict type.
static_assert(std::is_same_v<SpecialType<SpecialKey::Damage>, Damage>);
static_assert(std::is_same_v<SpecialType<SpecialKey::Radius>, Distance>);
static_assert(std::is_same_v<SpecialType<SpecialKey::Duration>, Duration>);
static_assert([]<class Z>() { return requires(DepT<CAbility, Z> a) {
  requires std::is_same_v<decltype(a.Special<SpecialKey::Damage>()),
                                      Damage>;
  requires std::is_same_v<decltype(a.Special<SpecialKey::Radius>()),
                                      Distance>;
  requires std::is_same_v<decltype(a.Special<SpecialKey::Duration>()),
                                      Duration>;
}; }.template operator()<void>());
static_assert([]<class Z>() { return requires(DepT<CNPC, Z> u, DepT<AbilityId, Z> ab, DepT<ItemId, Z> it, DepT<BuffId, Z> b) {
  requires std::is_same_v<decltype(u.Ability(ab)), CAbility>;
  requires std::is_same_v<decltype(u.Item(it)), CItem>;
  requires std::is_same_v<decltype(u.HasBuff(b)), bool>;
  requires std::is_same_v<decltype(u.GetBuff(b)), CModifier>;
  requires std::is_same_v<decltype(u.BuffRemaining(b)), Duration>;
  requires std::is_same_v<decltype(u.BuffStacks(b)), Stacks>;
}; }.template operator()<void>());
static_assert(sizeof(Stacks) == sizeof(int32_t));
static_assert(std::is_trivially_copyable_v<Stacks>);
static_assert(!std::is_convertible_v<int32_t, Stacks>);
static_assert(!std::is_convertible_v<Stacks, int32_t>);
static_assert([]<class Z>() { return requires(DepT<Stacks, Z> a, DepT<Stacks, Z> b) {
  a + b;
  a == b;
  a == 3;
  a <=> b;
}; }.template operator()<void>());
static_assert(![]<class Z>() { return requires(DepT<Stacks, Z> a, DepT<Health, Z> b) { a == b; }; }.template operator()<void>());
static_assert([]<class Z>() { return requires(DepT<CModifier, Z> m) {
  requires std::is_same_v<decltype(m.GetStacks()), Stacks>;
  requires std::is_same_v<decltype(m.Remaining()), Duration>;
}; }.template operator()<void>());

// ST-09 strong IDs: no implicit conversion either way, none across IDs.
static_assert(!std::is_convertible_v<uint32_t, ItemId>);
static_assert(!std::is_convertible_v<ItemId, uint32_t>);
static_assert(!std::is_convertible_v<uint32_t, AbilityId>);
static_assert(!std::is_convertible_v<AbilityId, uint32_t>);
static_assert(!std::is_convertible_v<uint32_t, BuffId>);
static_assert(!std::is_convertible_v<BuffId, uint32_t>);
static_assert(!std::is_convertible_v<uint32_t, HeroId>);
static_assert(!std::is_convertible_v<HeroId, uint32_t>);
static_assert(!std::is_convertible_v<uint32_t, UnitClassId>);
static_assert(!std::is_convertible_v<UnitClassId, uint32_t>);
static_assert(!std::is_convertible_v<ItemId, AbilityId>);
static_assert(![]<class Z>() { return requires(DepT<ItemId, Z> a, DepT<AbilityId, Z> b) { a == b; }; }.template operator()<void>());
static_assert(requires { static_cast<ItemId>(1u); });

// ST-10 SpecialKey: same strictness, explicit cast from the hash only.
static_assert(std::is_same_v<std::underlying_type_t<SpecialKey>, uint32_t>);
static_assert(!std::is_convertible_v<uint32_t, SpecialKey>);
static_assert(!std::is_convertible_v<SpecialKey, uint32_t>);
static_assert(requires { static_cast<SpecialKey>(1u); });

// ST-11/12 entity wrappers: 8-byte Handle-only value types, trivially
// copyable, no vtable (full per-class enforcement lives in
// core_entities.hpp next to the classes; this restates the contract).
static_assert(sizeof(CAbilityBase) == sizeof(Handle));
static_assert(sizeof(CNoTargetAbility) == sizeof(Handle));
static_assert(sizeof(CTargetedUnitAbility) == sizeof(Handle));
static_assert(sizeof(CTargetedPointAbility) == sizeof(Handle));
static_assert(sizeof(CTargetedPointOrUnitAbility) == sizeof(Handle));
static_assert(sizeof(CToggleAbility) == sizeof(Handle));
static_assert(sizeof(CVectorTargetAbility) == sizeof(Handle));
static_assert(sizeof(CAutoCastAbility) == sizeof(Handle));
static_assert(sizeof(CNoTargetItem) == sizeof(Handle));
static_assert(sizeof(CTargetedUnitItem) == sizeof(Handle));
static_assert(sizeof(CTargetedPointItem) == sizeof(Handle));
static_assert(sizeof(CTargetedPointOrUnitItem) == sizeof(Handle));
static_assert(sizeof(CToggleItem) == sizeof(Handle));
static_assert(sizeof(CVectorTargetItem) == sizeof(Handle));
static_assert(sizeof(CPassiveItem) == sizeof(Handle));
static_assert(sizeof(CInventory) == sizeof(Handle));
static_assert(std::is_trivially_copyable_v<CAbilityBase>);
static_assert(std::is_trivially_copyable_v<CNoTargetAbility>);
static_assert(std::is_trivially_copyable_v<CTargetedUnitAbility>);
static_assert(std::is_trivially_copyable_v<CTargetedPointAbility>);
static_assert(std::is_trivially_copyable_v<CTargetedPointOrUnitAbility>);
static_assert(std::is_trivially_copyable_v<CToggleAbility>);
static_assert(std::is_trivially_copyable_v<CVectorTargetAbility>);
static_assert(std::is_trivially_copyable_v<CAutoCastAbility>);
static_assert(std::is_trivially_copyable_v<CNoTargetItem>);
static_assert(std::is_trivially_copyable_v<CTargetedUnitItem>);
static_assert(std::is_trivially_copyable_v<CTargetedPointItem>);
static_assert(std::is_trivially_copyable_v<CTargetedPointOrUnitItem>);
static_assert(std::is_trivially_copyable_v<CToggleItem>);
static_assert(std::is_trivially_copyable_v<CVectorTargetItem>);
static_assert(std::is_trivially_copyable_v<CPassiveItem>);
static_assert(!std::is_polymorphic_v<CAbilityBase>);
static_assert(!std::is_polymorphic_v<CNoTargetAbility>);
static_assert(!std::is_polymorphic_v<CTargetedUnitAbility>);
static_assert(!std::is_polymorphic_v<CTargetedPointAbility>);
static_assert(!std::is_polymorphic_v<CTargetedPointOrUnitAbility>);
static_assert(!std::is_polymorphic_v<CToggleAbility>);
static_assert(!std::is_polymorphic_v<CVectorTargetAbility>);
static_assert(!std::is_polymorphic_v<CAutoCastAbility>);
static_assert(!std::is_polymorphic_v<CNoTargetItem>);
static_assert(!std::is_polymorphic_v<CTargetedUnitItem>);
static_assert(!std::is_polymorphic_v<CTargetedPointItem>);
static_assert(!std::is_polymorphic_v<CTargetedPointOrUnitItem>);
static_assert(!std::is_polymorphic_v<CToggleItem>);
static_assert(!std::is_polymorphic_v<CVectorTargetItem>);
static_assert(!std::is_polymorphic_v<CPassiveItem>);

// ST-13 sugar without macros (SAM-92): literals, `|` conditions, pipes,
// fn::Match, designated-init configs, structured bindings. Всё — чистый
// C++20, поведение — через static_assert, форма — через requires.

// Литералы единиц: 500_units (longhand к _u) и 1.5_s.
static_assert((500_units).units == 500.0f);
static_assert(500_units == 500_u);
static_assert(std::is_same_v<decltype(500_units), Distance>);
static_assert((1.5_s).seconds == 1.5f);
static_assert(std::is_same_v<decltype(1.5_s), Duration>);

// `|` как композиция условий: тот же носитель, что `||`.
static_assert(requires { pred::alive | pred::magic_immune; });
static_assert(requires { pred::alive && pred::visible | pred::magic_immune; });
static_assert(std::is_same_v<decltype(pred::alive | pred::magic_immune),
                             decltype(pred::alive || pred::magic_immune)>);
static_assert(![]<class Z>() { return requires(DepT<int, Z> n) { pred::alive | n; }; }.template operator()<void>());

// Pipe-цепочки: форма и типы терминалов.
static_assert([]<class Z>() { return requires(DepT<UnitStream<CNPC>, Z> s) {
  s | pipes::where([](const CNPC &u) noexcept { return u.IsAlive(); });
}; }.template operator()<void>());
static_assert([]<class Z>() { return requires(DepT<UnitStream<CNPC>, Z> s, DepT<Vector, Z> p) {
  (s | pipes::where([](const CNPC &u) noexcept { return u.IsAlive(); }) |
   pipes::nearest(p));
}; }.template operator()<void>());
static_assert([]<class Z>() { return requires(DepT<UnitStream<CNPC>, Z> s) {
  (s | pipes::where([](const CNPC &u) noexcept { return u.IsAlive(); }) |
   pipes::first());
}; }.template operator()<void>());
static_assert(std::is_same_v<
              decltype(std::declval<const UnitStream<CNPC> &>() |
                       pipes::nearest(Vector{})),
              fn::Option<CNPC>>);
// nearest возвращает одиночку: first() после него не применяется.
static_assert(![]<class Z>() { return requires(DepT<UnitStream<CNPC>, Z> s, DepT<Vector, Z> p) {
  ((s | pipes::nearest(p)) | pipes::first());
}; }.template operator()<void>());
static_assert([]<class Z>() { return requires(DepT<fn::Vec<int>, Z> v) {
  v | pipes::where([](int x) { return x > 0; });
  v | pipes::first();
}; }.template operator()<void>());
// nearest без Pos() у элемента не компилируется.
static_assert(![]<class Z>() { return requires(DepT<fn::Vec<int>, Z> v, DepT<Vector, Z> p) {
  v | pipes::nearest(p);
}; }.template operator()<void>());
static_assert([]<class Z>() { return requires(DepT<std::span<const CNPC>, Z> sp) {
  sp | pipes::where([](const CNPC &u) noexcept { return u.IsAlive(); });
  sp | pipes::first();
}; }.template operator()<void>());

// fn::Match по всем трём алгебраическим типам: форма и тип результата.
static_assert([]<class Z>() { return requires(DepT<const fn::Option<int>, Z> &o) {
  fn::Match(o, [](int v) { return v + 1; }, [] { return 0; });
}; }.template operator()<void>());
static_assert(std::is_same_v<
              decltype(fn::Match(std::declval<const fn::Option<int> &>(),
                                 [](int v) { return v; }, [] { return 0; })),
              int>);
// Void-ветви тоже допустимы (обе void).
static_assert([]<class Z>() { return requires(DepT<const fn::Option<int>, Z> &o) {
  fn::Match(o, [](int) {}, [] {});
}; }.template operator()<void>());
static_assert([]<class Z>() { return requires(DepT<const fn::Result<int>, Z> &r) {
  fn::Match(r, [](int v) { return v; },
            [](const std::string_view &) { return -1; });
}; }.template operator()<void>());
static_assert([]<class Z>() { return requires(DepT<const fn::Result<void, std::string_view>, Z> &r) {
  fn::Match(r, [] { return 0; }, [](const std::string_view &) { return -1; });
}; }.template operator()<void>());
static_assert([]<class Z>() { return requires(DepT<const fn::Variant<int, float>, Z> &v) {
  fn::Match(v, [](int x) { return x; },
            [](float x) { return static_cast<int>(x); });
}; }.template operator()<void>());

// Designated-initializer конфиг: static constexpr агрегат на сильных типах.
struct SugarTuning {
  Distance radius{};
  Duration memory{};
  bool enabled = true;
};
static constexpr SugarTuning kSugarTuning{.radius = 500_units,
                                          .memory = 1.5_s};
static_assert(kSugarTuning.radius == Distance{500.0f});
static_assert(kSugarTuning.memory == Duration{1.5f});
static_assert(kSugarTuning.enabled);

// Структурные привязки над тем же конфигом, поведение — compile-time.
constexpr float SugarCombined(const SugarTuning &c) noexcept {
  const auto &[r, m, e] = c;
  return r.units + m.seconds + (e ? 0.0f : 1.0f);
}
static_assert(SugarCombined(kSugarTuning) == 501.5f);

// SAM-126: Tick<TickPhase> — возможности по фазе, проверка компилятором.
// Orders() существует только у фазы Orders; Spawn — везде, кроме Draw.
static_assert(Tick<TickPhase::Orders>::kIsOrders);
static_assert(!Tick<TickPhase::Think>::kIsOrders);
static_assert(!Tick<TickPhase::Draw>::kIsOrders);
static_assert([]<class Z>() { return requires(DepT<Tick<TickPhase::Orders>, Z> t) { t.Orders(); }; }.template operator()<void>());
static_assert(![]<class Z>() { return requires(DepT<Tick<TickPhase::Think>, Z> t) { t.Orders(); }; }.template operator()<void>());
static_assert(![]<class Z>() { return requires(DepT<Tick<TickPhase::Draw>, Z> t) { t.Orders(); }; }.template operator()<void>());
static_assert([]<class Z>() { return requires(DepT<Tick<TickPhase::Think>, Z> t) {
  t.Spawn([]() noexcept {});
}; }.template operator()<void>());
static_assert(![]<class Z>() { return requires(DepT<Tick<TickPhase::Draw>, Z> t) {
  t.Spawn([]() noexcept {});
}; }.template operator()<void>());
// Spawn(task): корутина §3.1 — t.Spawn(Combo(me, target)) идёт перегрузкой
// под Task<void> (шаблонный Spawn(Fn&&) её не забирает); у Draw её нет.
static_assert([]<class Z>() { return requires(DepT<Tick<TickPhase::Think>, Z> t, DepT<Task<void>, Z> c) {
  t.Spawn(std::move(c));
}; }.template operator()<void>());
static_assert([]<class Z>() { return requires(DepT<Tick<TickPhase::Orders>, Z> t, DepT<Task<void>, Z> c) {
  t.Spawn(std::move(c));
}; }.template operator()<void>());
static_assert(![]<class Z>() { return requires(DepT<Tick<TickPhase::Draw>, Z> t, DepT<Task<void>, Z> c) {
  t.Spawn(std::move(c));
}; }.template operator()<void>());

// Обнаружение колбэков: верные сигнатуры находятся, опечатки — нет
// (опечатка с узнаваемым именем падает в RegisterPlugin на static_assert
// с ожидаемой сигнатурой, а не игнорируется молча).
struct ProbeGood {
  void Think(Tick<TickPhase::Think>, WorldView &) {}
  void Orders(Tick<TickPhase::Orders>) {}
  void Draw(Tick<TickPhase::Draw>, WorldView &) {}
  void OnEvent(const EntityHurtEvent &) {}
  bool OnLoad() { return true; }
  void OnUnload() {}
};
static_assert(HasThink<ProbeGood> && ThinkWithWorld<ProbeGood>);
static_assert(HasOrders<ProbeGood> && OrdersBare<ProbeGood>);
static_assert(HasDraw<ProbeGood> && DrawWithWorld<ProbeGood>);
static_assert(HasOnEvent<ProbeGood, EntityHurtEvent>);
static_assert(!HasOnEvent<ProbeGood, EntityKilledEvent>);
struct ProbeTypo {
  void Think(float) {}
  void Draw(Tick<TickPhase::Think>, WorldView &) {}
};
static_assert(kHasThinkName<ProbeTypo>);
static_assert(!HasThink<ProbeTypo>);
static_assert(kHasDrawName<ProbeTypo>);
static_assert(!HasDraw<ProbeTypo>);
static_assert(!kHasOrdersName<ProbeTypo>);
// SAM-126: те же условия, что стоят в static_assert'ах RegisterPlugin, —
// опечатка с узнаваемым именем отклоняется с подсказкой ожидаемой
// сигнатуры, а не игнорируется молча (§3.3, практика SAM-76: срабатывание
// гарда доказывается static_assert, сам RegisterPlugin с опечаткой не
// инстанцируется — он бы не собрался по дизайну).
static_assert(kHasThinkName<ProbeTypo> && !HasThink<ProbeTypo>);
static_assert(kHasDrawName<ProbeTypo> && !HasDraw<ProbeTypo>);
static_assert(!kHasOrdersName<ProbeTypo> && !HasOrders<ProbeTypo>);
// SAM-143/K6: новая форма способностей — AbilityOf<>, концепты вместо
// заглушек. Проверки герметичны: тестовые способности поверх AbilityOf<>
// вручную, без зависимости от перегенерированных заголовков (регенерация
// с VPK — [owner-check]).
struct ProbeStunSpell : AbilityOf<ProbeStunSpell, Target::PointOrUnit> {
  static constexpr AbilityTraits kTraits = AbilityTrait::Nuke | AbilityTrait::Disable;
  static constexpr DisableSet kDisables = Disable::Stun;
  static constexpr fn::Span<const BuffId> kApplies{};
  Duration StunDuration() const noexcept { return Duration{1.0f}; }
};
struct ProbeDrainSpell : AbilityOf<ProbeDrainSpell, Target::Unit> {
  static constexpr AbilityTraits kTraits = AbilityTraits{};
  static constexpr DisableSet kDisables = DisableSet{};
  static constexpr fn::Span<const BuffId> kApplies{};
};
struct ProbeNoTargetSpell : AbilityOf<ProbeNoTargetSpell, Target::NoTarget> {
  static constexpr AbilityTraits kTraits = AbilityTraits{};
  static constexpr DisableSet kDisables = DisableSet{};
  static constexpr fn::Span<const BuffId> kApplies{};
};
template <abilities::Stuns A>
constexpr bool TakesStunner(const A &) noexcept { return true; }
static_assert(TakesStunner(ProbeStunSpell{}));
static_assert(abilities::HasAbilityData<ProbeStunSpell>);
static_assert(!abilities::Stuns<ProbeDrainSpell>);
// DepT-обёртка: голый requires с несуществующим членом — hard error C2039
// на MSVC вместо false (та же причина, что у LocksWithoutTag ниже).
static_assert(![]<class Z>() {
  return requires(DepT<ProbeDrainSpell, Z> a) { a.StunDuration(); };
}.template operator()<void>());
static_assert(![]<class Z>() {
  return requires(DepT<ProbeNoTargetSpell, Z> a, DepT<CNPC, Z> u) { a.CastOn(u); };
}.template operator()<void>());
static_assert([]<class Z>() {
  return requires(DepT<ProbeDrainSpell, Z> a, DepT<CNPC, Z> u) { a.CastOn(u); };
}.template operator()<void>());

// OnEvent с типом вне каталога — та же диагностика (список поддержанных E
// в сообщении static_assert RegisterPlugin).
struct ProbeBadEvent {
  void OnEvent(const CEntity &) {}
};
static_assert(kHasOnEventName<ProbeBadEvent>);
static_assert(!HasAnyOnEvent<ProbeBadEvent>);
// Позитивная ветка того же условия: E из каталога wire'ится, игнора нет.
struct ProbeOverhead {
  void OnEvent(const OverheadEvent &) {}
};
static_assert(kHasOnEventName<ProbeOverhead>);
static_assert(HasAnyOnEvent<ProbeOverhead>);
static_assert(HasOnEvent<ProbeOverhead, OverheadEvent>);
static_assert(!HasOnEvent<ProbeOverhead, EntityHurtEvent>);

// SAM-122: блокирующий Lock только с тегом воркера; Lock() без тега не
// компилируется (deleted-сигнатура с подсказкой), на игровом потоке — TryLock.
// Sender'ы приёма — GameTick-affine (Task их await'ит), пул — только AsyncSlot.
static_assert(requires(fn::Mutex& m, fn::WorkerTag t) { m.Lock(t); });
// Via a concept: MSVC hard-errors (C2280) on a deleted call in a
// non-template requires-expression instead of yielding false.
template <typename M>
concept LocksWithoutTag = requires(M& m) { m.Lock(); };
static_assert(!LocksWithoutTag<fn::Mutex>);
static_assert(requires(fn::Mutex& m) { m.TryLock(); });
static_assert(requires(fn::Mutex& m) { m.Unlock(); });
static_assert(requires(fn::Once& o) { o.TryCallOnce([]() noexcept {}); });
static_assert(requires(fn::Once& o) { o.IsDone(); });
static_assert(requires(fn::Channel<uint32_t, 8>& ch) { ch.TrySend(1u); });
static_assert(requires(fn::Channel<uint32_t, 8>& ch) { ch.Recv(); });
static_assert(requires(fn::Channel<uint32_t, 8>& ch) { ch.RecvSender(); });
static_assert(requires(fn::Channel<uint32_t, 8>& ch) { ch.Close(); });
static_assert(requires(fn::Event& e) { e.Fire(); });
static_assert(requires(fn::Event& e) { e.Wait(); });
static_assert(requires(fn::CountdownLatch& l) { l.CountDown(); });
static_assert(requires(fn::CountdownLatch& l) { l.Wait(); });
static_assert(requires(fn::AtomicCell<uint64_t>& c) {
  c.Store(uint64_t{1});
  c.Load();
});
static_assert(requires(fn::AtomicCell<uint64_t>& c, uint64_t& e) {
  c.CompareExchange(e, uint64_t{2});
});

} // namespace
