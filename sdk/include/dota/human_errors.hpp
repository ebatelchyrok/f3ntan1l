#pragma once

// SAM-114: человеческие ошибки компиляции.
//
// Каскад MSVC из сотен строк на типовой ошибке автора плагина заменяется
// одним сообщением с действием. Правила:
//   * только именованные концепты и static_assert, без макросов (AGENTS.md §5);
//   * текст подсказок на русском, с конкретным действием («Используйте …»);
//   * заголовок только добавляется: существующие шаблоны не меняются,
//     валидный код компилируется без правок.
//
// Каждое сообщение начинается с кода [SAM114-Exx]: его ищет негативный
// харнесс tests/compile_fail (tools/compile_fail.py, рецепт just compile-fail).
// Каждый гард несёт и код единого индекса [E12xx] (SAM-193,
// docs/errors/registry.json): страницу ищет `f3n explain E12xx`.
// E1211 идёт за SAM114-E11, E1212 — за E12, дальше E1213–E1221 идут
// последовательно за SAM114-E14–E22 (у SAM-114 нет E13).
// Оба кода устойчивы к перекодировке вывода компилятора, русский текст — для людей.
//
// Переиспользование вместо дублирования (канонические концепты — источник
// правды, здешние имена — короткие алиасы для подсказок):
//   * OrderTarget — config::IsEntityHandle (dota/config.hpp);
//   * GameThreadScheduler — fn::exec::detail::CanEmitOrders
//     (fn/exec_core.hpp);
//   * VecMemPolicy — политики fn::Vec: fn::QuotaPolicy / fn::ScratchPolicy;
//   * ConfigField — config::IsConfigField (dota/config.hpp).
// Остальные концепты (UnitQuantity, DomainId, ShortView, PluginState,
// ReloadableState, SliderUnit) — в dota/human_concepts.hpp: листовой заголовок
// без config/exec, его же включают static_assert на входе шаблонов конфига.
// Таблица аудита «публичный шаблон → концепт» — в
// docs/sam114_human_errors_audit.md.

#include "dota/human_concepts.hpp"
#include "dota/config.hpp"
#include "fn/exec_core.hpp"

#include <concepts>
#include <cstddef>
#include <cstdint>
#include <string_view>
#include <type_traits>

namespace dota {

// Цель приказа: сущность (CEntity, CNPC, CHero, CAbility, ...).
// Алиас config::IsEntityHandle: ручка, обёртка с приведением либо сущность
// с Id() и конструктором из Handle. Указатели не подходят.
template <typename T>
concept OrderTarget = ::dota::config::IsEntityHandle<T>;

// Планировщик игрового потока. Алиас fn::exec::detail::CanEmitOrders:
// планировщик (Enqueue) с флагом kCanEmitOrders. Воркеры пула ему
// не удовлетворяют.
template <typename Sched>
concept GameThreadScheduler = ::fn::exec::detail::CanEmitOrders<Sched>;

// Политика аллокации для fn::Vec: QuotaPolicy (владение плагина, значение
// по умолчанию) или ScratchPolicy (временный буфер тика).
template <typename P>
concept VecMemPolicy =
    std::is_same_v<std::remove_cvref_t<P>, ::fn::QuotaPolicy> ||
    std::is_same_v<std::remove_cvref_t<P>, ::fn::ScratchPolicy>;

// Поле конфига плагина. Алиас config::IsConfigField: Toggle, Key либо тип
// со Snapshot (Slider<Unit>, Choice<Enum>, PriorityList<Id>).
template <typename T>
concept ConfigField = ::dota::config::IsConfigField<T>;

// Самопроверка алиасов на канонических типах.
static_assert(VecMemPolicy<::fn::QuotaPolicy>);
static_assert(VecMemPolicy<::fn::ScratchPolicy>);
static_assert(!VecMemPolicy<int>);
static_assert(!OrderTarget<int>);
static_assert(!OrderTarget<float>);

// --- Guard-шаблоны: одна типовая ошибка — одно сообщение. ---

// What: guard: fails compilation unless T is dota::Distance.
// Low-level: static_assert over std::is_same_v<T, Distance>.
// Cost: compile time only, no runtime code.
// Thread: any; constant-evaluated.
// Unit: —
// Thread level: Any
// Phase: —
// Price: compile time only, no runtime code.
// Source: —
// Since: —
template <typename T>
constexpr void RequireDistance(const T &) noexcept {
  static_assert(std::is_same_v<std::remove_cvref_t<T>, Distance>,
                "[E1201] [SAM114-E01] Здесь нужна дистанция dota::Distance, а не "
                "голое число. Используйте литерал 900_u (using namespace "
                "dota::literals) или явный Distance{значение}.");
}

// What: guard: fails compilation unless T is dota::Duration.
// Low-level: static_assert over std::is_same_v<T, Duration>.
// Cost: compile time only, no runtime code.
// Thread: any; constant-evaluated.
// Unit: —
// Thread level: Any
// Phase: —
// Price: compile time only, no runtime code.
// Source: —
// Since: —
template <typename T>
constexpr void RequireDuration(const T &) noexcept {
  static_assert(std::is_same_v<std::remove_cvref_t<T>, Duration>,
                "[E1202] [SAM114-E02] Здесь нужна длительность dota::Duration, а не "
                "голое число. Используйте литерал 2_s или 500_ms (using "
                "namespace dota::literals) или явный Duration{секунды}.");
}

// What: guard: fails compilation when A and B use different units.
// Low-level: static_assert over UnitQuantity<A/B> and same decayed type.
// Cost: compile time only, no runtime code.
// Thread: any; constant-evaluated.
// Unit: —
// Thread level: Any
// Phase: —
// Price: compile time only, no runtime code.
// Source: —
// Since: —
template <typename A, typename B>
constexpr void RequireSameUnits(const A &, const B &) noexcept {
  static_assert(UnitQuantity<A> && UnitQuantity<B> &&
                    std::is_same_v<std::remove_cvref_t<A>,
                                   std::remove_cvref_t<B>>,
                "[E1203] [SAM114-E03] Нельзя смешивать разные единицы (например "
                "Distance с Duration): у результата нет смысла. Приведите оба "
                "значения к одной единице.");
}

// What: guard: fails compilation unless T is dota::Percent.
// Low-level: static_assert over std::is_same_v<T, Percent>.
// Cost: compile time only, no runtime code.
// Thread: any; constant-evaluated.
// Unit: —
// Thread level: Any
// Phase: —
// Price: compile time only, no runtime code.
// Source: —
// Since: —
template <typename T>
constexpr void RequirePercent(const T &) noexcept {
  static_assert(std::is_same_v<std::remove_cvref_t<T>, Percent>,
                "[E1204] [SAM114-E04] Здесь нужен процент dota::Percent, а не доля. "
                "Используйте литерал 25_pct (using namespace dota::literals) "
                "или Percent{значение}: 100 означает 100%.");
}

// What: guard: fails compilation unless T is dota::Gold.
// Low-level: static_assert over std::is_same_v<T, Gold>.
// Cost: compile time only, no runtime code.
// Thread: any; constant-evaluated.
// Unit: —
// Thread level: Any
// Phase: —
// Price: compile time only, no runtime code.
// Source: —
// Since: —
template <typename T>
constexpr void RequireGold(const T &) noexcept {
  static_assert(std::is_same_v<std::remove_cvref_t<T>, Gold>,
                "[E1205] [SAM114-E05] Золото dota::Gold — целое. Используйте литерал "
                "500_gold (using namespace dota::literals) или Gold{целое}: "
                "дробную часть округлите сами.");
}

// What: guard: fails compilation unless T is a typed AbilityId.
// Low-level: static_assert over std::is_same_v<T, AbilityId>.
// Cost: compile time only, no runtime code.
// Thread: any; constant-evaluated.
// Unit: —
// Thread level: Any
// Phase: —
// Price: compile time only, no runtime code.
// Source: —
// Since: —
template <typename T>
constexpr void RequireAbilityId(const T &) noexcept {
  static_assert(std::is_same_v<std::remove_cvref_t<T>, AbilityId>,
                "[E1206] [SAM114-E06] Здесь нужен AbilityId (например "
                "AbilityId::LionImpale), а не текст. Текстовые имена "
                "запрещены: используйте типизированный enum из dota.");
}

// What: guard: fails compilation unless T is a typed ItemId.
// Low-level: static_assert over std::is_same_v<T, ItemId>.
// Cost: compile time only, no runtime code.
// Thread: any; constant-evaluated.
// Unit: —
// Thread level: Any
// Phase: —
// Price: compile time only, no runtime code.
// Source: —
// Since: —
template <typename T>
constexpr void RequireItemId(const T &) noexcept {
  static_assert(std::is_same_v<std::remove_cvref_t<T>, ItemId>,
                "[E1207] [SAM114-E07] Здесь нужен ItemId (например ItemId::Blink), а "
                "не текст. Текстовые имена запрещены: используйте "
                "типизированный enum из dota.");
}

// What: guard: fails compilation unless T is a typed BuffId.
// Low-level: static_assert over std::is_same_v<T, BuffId>.
// Cost: compile time only, no runtime code.
// Thread: any; constant-evaluated.
// Unit: —
// Thread level: Any
// Phase: —
// Price: compile time only, no runtime code.
// Source: —
// Since: —
template <typename T>
constexpr void RequireBuffId(const T &) noexcept {
  static_assert(std::is_same_v<std::remove_cvref_t<T>, BuffId>,
                "[E1208] [SAM114-E08] Здесь нужен BuffId (например "
                "BuffId::Modifier_Stunned), а не текст. Текстовые имена "
                "запрещены: используйте типизированный enum из dota.");
}

// What: guard: fails compilation unless T is a domain identifier.
// Low-level: static_assert over the DomainId<T> concept.
// Cost: compile time only, no runtime code.
// Thread: any; constant-evaluated.
// Unit: —
// Thread level: Any
// Phase: —
// Price: compile time only, no runtime code.
// Source: —
// Since: —
template <typename T>
constexpr void RequireDomainId() noexcept {
  static_assert(DomainId<T>,
                "[E1209] [SAM114-E09] Здесь нужен идентификатор домена: AbilityId, "
                "ItemId, BuffId, HeroId, UnitClassId или SpecialKey. Проверьте, "
                "из какого каталога идентификатор.");
}

// What: guard: fails compilation when A and B are ids of different catalogs.
// Low-level: static_assert over DomainId<A/B> and same decayed type.
// Cost: compile time only, no runtime code.
// Thread: any; constant-evaluated.
// Unit: —
// Thread level: Any
// Phase: —
// Price: compile time only, no runtime code.
// Source: —
// Since: —
template <typename A, typename B>
constexpr void RequireSameDomainId(const A &, const B &) noexcept {
  static_assert(DomainId<A> && DomainId<B> &&
                    std::is_same_v<std::remove_cvref_t<A>,
                                   std::remove_cvref_t<B>>,
                "[E1210] [SAM114-E10] Нельзя смешивать идентификаторы разных каталогов "
                "(например AbilityId с ItemId). Проверьте сигнатуру: какой "
                "именно Id там ждут.");
}

// What: guard: fails compilation unless T is an order target entity.
// Low-level: static_assert over the OrderTarget<T> concept.
// Cost: compile time only, no runtime code.
// Thread: any; constant-evaluated.
// Unit: —
// Thread level: Any
// Phase: —
// Price: compile time only, no runtime code.
// Source: —
// Since: —
template <typename T>
constexpr void RequireOrderTarget(const T &) noexcept {
  static_assert(OrderTarget<T>,
                "[E1211] [SAM114-E11] Цель приказа — сущность с методом Id() "
                "(CEntity, CNPC, CHero, CAbility): передайте объект сущности, "
                "а не сырой handle или число.");
}

// What: guard: fails compilation unless Sched can emit orders (game thread).
// Low-level: static_assert over the GameThreadScheduler<Sched> concept.
// Cost: compile time only, no runtime code.
// Thread: any for the guard itself (constant-evaluated); the guarded verb needs a game-thread scheduler with kCanEmitOrders.
// Unit: —
// Thread level: Game
// Phase: —
// Price: compile time only, no runtime code.
// Source: —
// Since: —
template <typename Sched>
constexpr void RequireGameThread() noexcept {
  static_assert(GameThreadScheduler<Sched>,
                "[E1212] [SAM114-E12] Этот verb работает только на игровом потоке "
                "(планировщик с kCanEmitOrders). С воркера пула верните "
                "результат через канал и издайте приказ на тике.");
}

// What: guard: fails compilation unless P is an fn::Vec memory policy.
// Low-level: static_assert over the VecMemPolicy<P> concept.
// Cost: compile time only, no runtime code.
// Thread: any; constant-evaluated.
// Unit: —
// Thread level: Any
// Phase: —
// Price: compile time only, no runtime code.
// Source: —
// Since: —
template <typename P>
constexpr void RequireVecPolicy() noexcept {
  static_assert(VecMemPolicy<P>,
                "[E1213] [SAM114-E14] У fn::Vec<T, N, Policy> политика по умолчанию — "
                "QuotaPolicy (память плагина). Укажите политику явно, когда "
                "владение важно: QuotaPolicy для долгоживущего хранения, "
                "ScratchPolicy для временного буфера тика.");
}

// What: guard: fails compilation when T is a short-lived view.
// Low-level: static_assert over !ShortView<T>.
// Cost: compile time only, no runtime code.
// Thread: any; constant-evaluated.
// Unit: —
// Thread level: Any
// Phase: —
// Price: compile time only, no runtime code.
// Source: —
// Since: —
template <typename T>
constexpr void RequireOwnedStorage() noexcept {
  static_assert(!ShortView<T>,
                "[E1214] [SAM114-E15] Временный вид (fn::Span, ArrayView, FrameSpan) "
                "нельзя хранить в долгоживущем состоянии: скопируйте данные в "
                "fn::Vec или держите вид в локальной переменной тика.");
}

// What: guard: fails compilation unless T is valid plugin state.
// Low-level: static_assert over the PluginState<T> concept.
// Cost: compile time only, no runtime code.
// Thread: any; constant-evaluated.
// Unit: —
// Thread level: Any
// Phase: —
// Price: compile time only, no runtime code.
// Source: —
// Since: —
template <typename T>
constexpr void RequirePluginState() noexcept {
  static_assert(PluginState<T>,
                "[E1215] [SAM114-E16] Состояние плагина живёт между тиками: класс по "
                "значению, без видов на чужое хранение (fn::Span, FrameSpan). "
                "Проверка — по самому типу: поля-виды внутри struct отдельно "
                "проверьте через RequireOwnedStorage. См. "
                "docs/sdk_v4_runtime_and_dx.md, раздел 2.7.");
}

// What: guard: fails compilation unless T survives hot reload.
// Low-level: static_assert over the ReloadableState<T> concept.
// Cost: compile time only, no runtime code.
// Thread: any; constant-evaluated.
// Unit: —
// Thread level: Any
// Phase: —
// Price: compile time only, no runtime code.
// Source: —
// Since: —
template <typename T>
constexpr void RequireReloadableState() noexcept {
  static_assert(ReloadableState<T>,
                "[E1216] [SAM114-E17] Состояние для переноса при hot reload должно "
                "быть тривиально копируемым, без указателей и ссылок. "
                "Проверка — по самому типу: поле-указатель внутри struct "
                "этим гардом не увидеть, каждое поле проверяйте отдельно.");
}

// What: guard: fails compilation unless T is a plugin config field.
// Low-level: static_assert over the ConfigField<T> concept.
// Cost: compile time only, no runtime code.
// Thread: any; constant-evaluated.
// Unit: —
// Thread level: Any
// Phase: —
// Price: compile time only, no runtime code.
// Source: —
// Since: —
template <typename T>
constexpr void RequireConfigField() noexcept {
  static_assert(ConfigField<T>,
                "[E1217] [SAM114-E18] Поле cfg — Toggle, Slider<Unit>, Key, "
                "Choice<Enum>, PriorityList<Id> или вложенный агрегат из них "
                "(см. dota/config.hpp). Произвольные типы меню не строит.");
}

// What: guard: fails compilation unless I is a domain identifier.
// Low-level: static_assert over DomainId<I>.
// Cost: compile time only, no runtime code.
// Thread: any; constant-evaluated.
// Unit: —
// Thread level: Any
// Phase: —
// Price: compile time only, no runtime code.
// Source: —
// Since: —
template <typename I>
constexpr void RequirePriorityId() noexcept {
  static_assert(DomainId<I>,
                "[E1218] [SAM114-E19] PriorityList хранит идентификаторы домена "
                "(AbilityId, ItemId, HeroId). Текст и числа не подойдут: "
                "возьмите enum из dota.");
}

// What: guard: fails compilation unless U is a slider unit.
// Low-level: static_assert over the SliderUnit<U> concept.
// Cost: compile time only, no runtime code.
// Thread: any; constant-evaluated.
// Unit: —
// Thread level: Any
// Phase: —
// Price: compile time only, no runtime code.
// Source: —
// Since: —
template <typename U>
constexpr void RequireSliderUnit() noexcept {
  static_assert(SliderUnit<U>,
                "[E1219] [SAM114-E20] Slider — Distance, Duration, float или int32_t: "
                "у единицы должны быть поля .units (Distance) или .seconds "
                "(Duration).");
}

// What: guard: fails compilation unless T is dota::Damage.
// Low-level: static_assert over std::is_same_v<T, Damage>.
// Cost: compile time only, no runtime code.
// Thread: any; constant-evaluated.
// Unit: —
// Thread level: Any
// Phase: —
// Price: compile time only, no runtime code.
// Source: —
// Since: —
template <typename T>
constexpr void RequireDamage(const T &) noexcept {
  static_assert(std::is_same_v<std::remove_cvref_t<T>, Damage>,
                "[E1220] [SAM114-E21] Урон — dota::Damage (литерал 100_dmg), запас "
                "здоровья — dota::Health (100_hp): не смешивайте их, единицы "
                "разные.");
}

// What: guard: fails compilation unless T is dota::Speed.
// Low-level: static_assert over std::is_same_v<T, Speed>.
// Cost: compile time only, no runtime code.
// Thread: any; constant-evaluated.
// Unit: —
// Thread level: Any
// Phase: —
// Price: compile time only, no runtime code.
// Source: —
// Since: —
template <typename T>
constexpr void RequireSpeed(const T &) noexcept {
  static_assert(std::is_same_v<std::remove_cvref_t<T>, Speed>,
                "[E1221] [SAM114-E22] Скорость — dota::Speed (литерал 300_ups): "
                "дистанцию на время делит готовый оператор Distance / Speed, "
                "вручную не пересчитывайте.");
}

} // namespace dota
