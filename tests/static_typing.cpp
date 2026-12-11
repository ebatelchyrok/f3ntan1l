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
#include <dota/generated/abilities/invoker.gen.hpp>
#include <dota/generated/abilities/lion.gen.hpp>
#include <dota/generated/abilities/zuus.gen.hpp>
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

// ST-01 Distance: same-type arithmetic/comparison only, explicit from float.
static_assert(requires(Distance a, Distance b) {
  a + b;
  a - b;
  a * 2.0f;
  a == b;
  a == 900.0f;
  a <=> b;
  a < 900_u;
});
static_assert(std::is_constructible_v<Distance, float>);
static_assert(!std::is_convertible_v<float, Distance>);

// ST-02 Duration: same, plus the only clock projections stay explicit.
static_assert(requires(Duration a, Duration b) {
  a + b;
  a - b;
  a * 2.0f;
  a == b;
  a == 1.9f;
  a <=> b;
  a < 1.9_s;
});
static_assert(std::is_constructible_v<Duration, Seconds>);
static_assert(!std::is_convertible_v<Seconds, Duration>);
static_assert(requires(Duration a) { a.ToSeconds(); });

// ST-03 Damage.
static_assert(requires(Damage a, Damage b) {
  a + b;
  a - b;
  a * 2.0f;
  a == b;
  a == 180.0f;
  a <=> b;
  a < 180_dmg;
});

// ST-04 Mana: comparisons against float are fine, arithmetic is not.
static_assert(requires(Mana a, Mana b) {
  a + b;
  a - b;
  a * 2.0f;
  a == b;
  a == 75.0f;
  a < 75_mp;
});
static_assert(!requires(Mana a) { a + 1.0f; });
static_assert(!requires(Mana a) { 1.0f + a; });

// ST-05 Health is integral: no float arithmetic at all.
static_assert(requires(Health a, Health b) {
  a + b;
  a - b;
  a == b;
  a == 150;
  a < 150_hp;
});
static_assert(!requires(Health a) { a + 1.0f; });

// ST-06 AngleDeg, explicit Radians projection only.
static_assert(requires(AngleDeg a, AngleDeg b) {
  a + b;
  a - b;
  -a;
  a * 2.0f;
  a == b;
  a == 90.0f;
  a < 90_deg;
});
static_assert(std::is_constructible_v<AngleDeg, Radians>);
static_assert(!std::is_convertible_v<Radians, AngleDeg>);
static_assert(requires(AngleDeg a) { a.AsRadians(); });

// ST-07 Gold is integral, like Health.
static_assert(requires(Gold a, Gold b) {
  a + b;
  a - b;
  a == b;
  a == 750;
  a < 750_gold;
});
static_assert(!requires(Gold a) { a + 1.0f; });

// ST-08 no cross-unit mixing in either direction.
static_assert(!requires(Distance a, Duration b) { a + b; });
static_assert(!requires(Duration a, Distance b) { a + b; });
static_assert(!requires(Damage a, Mana b) { a + b; });
static_assert(!requires(Health a, Gold b) { a + b; });
static_assert(!requires(AngleDeg a, Distance b) { a + b; });
static_assert(!requires(Distance a, float b) { a + b; });
static_assert(!requires(float a, Distance b) { a + b; });
static_assert(!requires(Distance a, Duration b) { a == b; });
static_assert(!requires(Health a, Gold b) { a == b; });
static_assert(!requires(EngineTime a, GameTime b) { a == b; });

// SAM-91: typed native API surface — SpecialKey result type comes from the
// IR kind table, BuffId/AbilityId/ItemId resolve without static_cast,
// modifier stacks are a strict type.
static_assert(std::is_same_v<SpecialType<SpecialKey::Damage>, Damage>);
static_assert(std::is_same_v<SpecialType<SpecialKey::Radius>, Distance>);
static_assert(std::is_same_v<SpecialType<SpecialKey::Duration>, Duration>);
static_assert(requires(CAbility a) {
  requires std::is_same_v<decltype(a.Special<SpecialKey::Damage>()),
                                      Damage>;
  requires std::is_same_v<decltype(a.Special<SpecialKey::Radius>()),
                                      Distance>;
  requires std::is_same_v<decltype(a.Special<SpecialKey::Duration>()),
                                      Duration>;
});
static_assert(requires(CNPC u, AbilityId ab, ItemId it, BuffId b) {
  requires std::is_same_v<decltype(u.Ability(ab)), CAbility>;
  requires std::is_same_v<decltype(u.Item(it)), CItem>;
  requires std::is_same_v<decltype(u.HasBuff(b)), bool>;
  requires std::is_same_v<decltype(u.GetBuff(b)), CModifier>;
  requires std::is_same_v<decltype(u.BuffRemaining(b)), Duration>;
  requires std::is_same_v<decltype(u.BuffStacks(b)), Stacks>;
});
static_assert(sizeof(Stacks) == sizeof(int32_t));
static_assert(std::is_trivially_copyable_v<Stacks>);
static_assert(!std::is_convertible_v<int32_t, Stacks>);
static_assert(!std::is_convertible_v<Stacks, int32_t>);
static_assert(requires(Stacks a, Stacks b) {
  a + b;
  a == b;
  a == 3;
  a <=> b;
});
static_assert(!requires(Stacks a, Health b) { a == b; });
static_assert(requires(CModifier m) {
  requires std::is_same_v<decltype(m.GetStacks()), Stacks>;
  requires std::is_same_v<decltype(m.Remaining()), Duration>;
});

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
static_assert(!requires(ItemId a, AbilityId b) { a == b; });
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
static_assert(!requires { pred::alive | 40; });

// Pipe-цепочки: форма и типы терминалов.
static_assert(requires(UnitStream<CNPC> s) {
  s | pipes::where([](const CNPC &u) noexcept { return u.IsAlive(); });
});
static_assert(requires(UnitStream<CNPC> s, Vector p) {
  (s | pipes::where([](const CNPC &u) noexcept { return u.IsAlive(); }) |
   pipes::nearest(p));
});
static_assert(requires(UnitStream<CNPC> s) {
  (s | pipes::where([](const CNPC &u) noexcept { return u.IsAlive(); }) |
   pipes::first());
});
static_assert(std::is_same_v<
              decltype(std::declval<const UnitStream<CNPC> &>() |
                       pipes::nearest(Vector{})),
              fn::Option<CNPC>>);
// nearest возвращает одиночку: first() после него не применяется.
static_assert(!requires(UnitStream<CNPC> s, Vector p) {
  ((s | pipes::nearest(p)) | pipes::first());
});
static_assert(requires(fn::Vec<int> v) {
  v | pipes::where([](int x) { return x > 0; });
  v | pipes::first();
});
// nearest без Pos() у элемента не компилируется.
static_assert(!requires(fn::Vec<int> v, Vector p) {
  v | pipes::nearest(p);
});
static_assert(requires(std::span<const CNPC> sp) {
  sp | pipes::where([](const CNPC &u) noexcept { return u.IsAlive(); });
  sp | pipes::first();
});

// fn::Match по всем трём алгебраическим типам: форма и тип результата.
static_assert(requires(const fn::Option<int> &o) {
  fn::Match(o, [](int v) { return v + 1; }, [] { return 0; });
});
static_assert(std::is_same_v<
              decltype(fn::Match(std::declval<const fn::Option<int> &>(),
                                 [](int v) { return v; }, [] { return 0; })),
              int>);
// Void-ветви тоже допустимы (обе void).
static_assert(requires(const fn::Option<int> &o, bool &saw) {
  fn::Match(o, [&](int) { saw = true; }, [&] { saw = false; });
});
static_assert(requires(const fn::Result<int> &r) {
  fn::Match(r, [](int v) { return v; },
            [](const std::string_view &) { return -1; });
});
static_assert(requires(const fn::Result<void, std::string_view> &r) {
  fn::Match(r, [] { return 0; }, [](const std::string_view &) { return -1; });
});
static_assert(requires(const fn::Variant<int, float> &v) {
  fn::Match(v, [](int x) { return x; },
            [](float x) { return static_cast<int>(x); });
});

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
static_assert(requires(Tick<TickPhase::Orders> t) { t.Orders(); });
static_assert(!requires(Tick<TickPhase::Think> t) { t.Orders(); });
static_assert(!requires(Tick<TickPhase::Draw> t) { t.Orders(); });
static_assert(requires(Tick<TickPhase::Think> t) {
  t.Spawn([]() noexcept {});
});
static_assert(!requires(Tick<TickPhase::Draw> t) {
  t.Spawn([]() noexcept {});
});
// Spawn(task): корутина §3.1 — t.Spawn(Combo(me, target)) идёт перегрузкой
// под Task<void> (шаблонный Spawn(Fn&&) её не забирает); у Draw её нет.
static_assert(requires(Tick<TickPhase::Think> t, Task<void> c) {
  t.Spawn(std::move(c));
});
static_assert(requires(Tick<TickPhase::Orders> t, Task<void> c) {
  t.Spawn(std::move(c));
});
static_assert(!requires(Tick<TickPhase::Draw> t, Task<void> c) {
  t.Spawn(std::move(c));
});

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
// заглушек: позитив на Stuns для LionImpale, негативы на StunDuration у
// ManaDrain и CastOn у безцелевой. [owner-check]: зеленеет после
// перегенерации заголовков способностей новым шаблоном.
template <abilities::Stuns A>
constexpr bool TakesStunner(const A &) noexcept { return true; }
static_assert(TakesStunner(abilities::LionImpale{}));
static_assert(abilities::HasAbilityData<abilities::LionImpale>);
static_assert(!abilities::Stuns<abilities::LionManaDrain>);
static_assert(!requires(abilities::LionManaDrain a) { a.StunDuration(); });
static_assert(!requires(abilities::ZuusThundergodsWrath a, const CNPC &u) {
  a.CastOn(u);
});
static_assert(requires(abilities::LionFingerOfDeath a, const CNPC &u) {
  a.CastOn(u);
});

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
static_assert(!requires(fn::Mutex& m) { m.Lock(); });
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
static_assert(requires(fn::Latch& l) { l.CountDown(); });
static_assert(requires(fn::Latch& l) { l.Wait(); });
static_assert(requires(fn::AtomicCell<uint64_t>& c) {
  c.Store(uint64_t{1});
  c.Load();
});
static_assert(requires(fn::AtomicCell<uint64_t>& c, uint64_t& e) {
  c.CompareExchange(e, uint64_t{2});
});

} // namespace
