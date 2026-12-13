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
// Код устойчив к перекодировке вывода компилятора, русский текст — для людей.
//
// Соответствие аудиту (файл:строка → концепт) — в отчёте к PR; имена ниже
// повторяют те, что требует задача: UnitQuantity, DomainId, OrderTarget,
// PluginState. Канонические аналоги не дублируются, а упоминаются:
// OrderTarget повторяет форму config::IsEntityHandle, GameThreadScheduler —
// fn::CanEmitOrders, VecMemPolicy — политики fn::Vec (QuotaPolicy/ScratchPolicy),
// ShortView покрывает fn::Span/ArrayView/FrameSpan по форме.

#include "dota/generated/domain_ids.gen.hpp"
#include "dota/units.hpp"
#include "fn/mem.hpp"
#include "fn/span.hpp"

#include <concepts>
#include <cstddef>
#include <cstdint>
#include <string_view>
#include <type_traits>

namespace dota {

// Часовые длительности ClockDuration<Tag> (GameDur и др., см.
// dota/detail/spaces_types.hpp): любая из них — единица количества.
template <typename T> struct ClockDurationProbe : std::false_type {};
template <typename Tag>
struct ClockDurationProbe<ClockDuration<Tag>> : std::true_type {};

// Строгая единица количества: Distance, Duration, Speed, часы, углы, мана,
// здоровье, урон, проценты, золото, стаки. Голое число единицей не является.
template <typename T>
concept UnitQuantity =
    std::is_same_v<std::remove_cvref_t<T>, Distance> ||
    std::is_same_v<std::remove_cvref_t<T>, Duration> ||
    std::is_same_v<std::remove_cvref_t<T>, Speed> ||
    std::is_same_v<std::remove_cvref_t<T>, Seconds> ||
    std::is_same_v<std::remove_cvref_t<T>, Radians> ||
    std::is_same_v<std::remove_cvref_t<T>, AngleDeg> ||
    std::is_same_v<std::remove_cvref_t<T>, Mana> ||
    std::is_same_v<std::remove_cvref_t<T>, Health> ||
    std::is_same_v<std::remove_cvref_t<T>, Damage> ||
    std::is_same_v<std::remove_cvref_t<T>, Percent> ||
    std::is_same_v<std::remove_cvref_t<T>, Gold> ||
    std::is_same_v<std::remove_cvref_t<T>, Stacks> ||
    ClockDurationProbe<std::remove_cvref_t<T>>::value;

// Идентификатор домена: типизированный enum из dota::generated.
// Текст и числа идентификаторами не являются (инвариант Zero-Hardcode).
template <typename T>
concept DomainId =
    std::is_same_v<std::remove_cvref_t<T>, AbilityId> ||
    std::is_same_v<std::remove_cvref_t<T>, ItemId> ||
    std::is_same_v<std::remove_cvref_t<T>, BuffId> ||
    std::is_same_v<std::remove_cvref_t<T>, HeroId> ||
    std::is_same_v<std::remove_cvref_t<T>, UnitClassId>;

// Цель приказа: сущность с методом Id() (CEntity, CNPC, CHero, CAbility, ...)
// либо значение, приводимое к Handle. Форма повторяет config::IsEntityHandle.
template <typename T>
concept OrderTarget =
    std::convertible_to<const std::remove_cvref_t<T> &, Handle> ||
    requires(const std::remove_cvref_t<T> &t) {
      { t.Id() } -> std::convertible_to<Handle>;
    };

// Элемент UnitStream: только сущность (см. dota/query.hpp UnitStream).
// Для произвольных данных — ObjectStream или fn::Vec.
template <typename T>
concept UnitStreamElement = OrderTarget<T>;

// Невладеющий вид на чужое хранение: data() + size(), тривиально копируемый.
// Подходят fn::Span, ArrayView, FrameSpan, std::span и виды строк.
template <typename T>
concept ShortView =
    std::is_trivially_copyable_v<std::remove_cvref_t<T>> &&
    !std::is_arithmetic_v<std::remove_cvref_t<T>> &&
    requires(const std::remove_cvref_t<T> &v) {
      { v.data() } -> std::convertible_to<const void *>;
      { v.size() } -> std::convertible_to<size_t>;
    };

// Состояние плагина живёт между тиками (см. docs/sdk_v4_runtime_and_dx.md
// §2.7): класс по значению, без видов на чужое хранение в полях.
template <typename T>
concept PluginState =
    std::is_class_v<std::remove_cvref_t<T>> &&
    std::is_default_constructible_v<std::remove_cvref_t<T>> &&
    !ShortView<T>;

// Состояние, переживающее hot reload: тривиально копируемое, без указателей,
// ссылок и видов (иначе перенос через stash невозможен).
template <typename T>
concept ReloadableState =
    std::is_trivially_copyable_v<std::remove_cvref_t<T>> &&
    !std::is_pointer_v<std::remove_cvref_t<T>> &&
    !std::is_reference_v<T> && !ShortView<T>;

// Планировщик игрового потока: может издавать приказы (форма повторяет
// fn::CanEmitOrders: флаг kCanEmitOrders). Воркеры пула ему не удовлетворяют.
template <typename Sched>
concept GameThreadScheduler = requires {
  { Sched::kCanEmitOrders } -> std::convertible_to<bool>;
  requires Sched::kCanEmitOrders;
};

// Политика аллокации для fn::Vec (форма повторяет fn::QuotaPolicy).
template <typename P>
concept VecMemPolicy = requires {
  { P::Alloc(size_t{}, size_t{}) } -> std::convertible_to<void *>;
  { P::Free(static_cast<void *>(nullptr), size_t{}, size_t{}) } ->
      std::same_as<void>;
};

// Поле конфига плагина (форма повторяет config::IsConfigField): виджетные
// типы со Snapshot/Restore (Toggle, Slider, Key, Choice, PriorityList).
template <typename T>
concept ConfigField = requires(const std::remove_cvref_t<T> &f) {
  f.Snapshot();
};

// Единица для Slider: Distance (.units), Duration (.seconds), float, int32_t.
template <typename U>
concept SliderUnit = std::is_same_v<std::remove_cvref_t<U>, float> ||
    std::is_same_v<std::remove_cvref_t<U>, int32_t> ||
    requires(const std::remove_cvref_t<U> &u) { u.units; } ||
    requires(const std::remove_cvref_t<U> &u) { u.seconds; };

// Самопроверка концептов на валидных типах: срабатывает в любой единице
// трансляции, доказывает отсутствие ложных отказов для корректного кода.
static_assert(UnitQuantity<Distance>);
static_assert(UnitQuantity<Duration>);
static_assert(UnitQuantity<Speed>);
static_assert(UnitQuantity<GameDur>);
static_assert(UnitQuantity<Seconds>);
static_assert(UnitQuantity<Percent>);
static_assert(UnitQuantity<Gold>);
static_assert(UnitQuantity<Stacks>);
static_assert(!UnitQuantity<float>);
static_assert(!UnitQuantity<int32_t>);
static_assert(DomainId<AbilityId>);
static_assert(DomainId<ItemId>);
static_assert(DomainId<BuffId>);
static_assert(DomainId<HeroId>);
static_assert(!DomainId<std::string_view>);
static_assert(!DomainId<const char *>);
static_assert(!DomainId<float>);
static_assert(VecMemPolicy<::fn::QuotaPolicy>);
static_assert(VecMemPolicy<::fn::ScratchPolicy>);
static_assert(!VecMemPolicy<int>);
static_assert(ShortView<::fn::Span<int>>);
static_assert(ShortView<::fn::ArrayView<int>>);
static_assert(!ShortView<Distance>);
static_assert(!ShortView<Handle>);
static_assert(!PluginState<::fn::Span<int>>);
static_assert(!OrderTarget<int>);
static_assert(!OrderTarget<float>);

// --- Guard-шаблоны: одна типовая ошибка — одно сообщение. ---

template <typename T> constexpr void RequireDistance(const T &) noexcept {
  static_assert(std::is_same_v<std::remove_cvref_t<T>, Distance>,
                "[SAM114-E01] Здесь нужна дистанция dota::Distance, а не "
                "голое число. Используйте литерал 900_u (using namespace "
                "dota::literals) или явный Distance{значение}.");
}

template <typename T> constexpr void RequireDuration(const T &) noexcept {
  static_assert(std::is_same_v<std::remove_cvref_t<T>, Duration>,
                "[SAM114-E02] Здесь нужна длительность dota::Duration, а не "
                "голое число. Используйте литерал 2_s или 500_ms (using "
                "namespace dota::literals) или явный Duration{секунды}.");
}

template <typename A, typename B>
constexpr void RequireSameUnits(const A &, const B &) noexcept {
  static_assert(UnitQuantity<A> && UnitQuantity<B> &&
                    std::is_same_v<std::remove_cvref_t<A>,
                                   std::remove_cvref_t<B>>,
                "[SAM114-E03] Нельзя смешивать разные единицы (например "
                "Distance с Duration): у результата нет смысла. Приведите оба "
                "значения к одной единице.");
}

template <typename T> constexpr void RequirePercent(const T &) noexcept {
  static_assert(std::is_same_v<std::remove_cvref_t<T>, Percent>,
                "[SAM114-E04] Здесь нужен процент dota::Percent, а не доля. "
                "Используйте литерал 25_pct (using namespace dota::literals) "
                "или Percent{значение}: 100 означает 100%.");
}

template <typename T> constexpr void RequireGold(const T &) noexcept {
  static_assert(std::is_same_v<std::remove_cvref_t<T>, Gold>,
                "[SAM114-E05] Золото dota::Gold — целое. Используйте литерал "
                "500_gold (using namespace dota::literals) или Gold{целое}: "
                "дробную часть округлите сами.");
}

template <typename T> constexpr void RequireAbilityId(const T &) noexcept {
  static_assert(std::is_same_v<std::remove_cvref_t<T>, AbilityId>,
                "[SAM114-E06] Здесь нужен AbilityId (например "
                "AbilityId::LionImpale), а не текст. Текстовые имена "
                "запрещены: используйте типизированный enum из dota.");
}

template <typename T> constexpr void RequireItemId(const T &) noexcept {
  static_assert(std::is_same_v<std::remove_cvref_t<T>, ItemId>,
                "[SAM114-E07] Здесь нужен ItemId (например ItemId::Blink), а "
                "не текст. Текстовые имена запрещены: используйте "
                "типизированный enum из dota.");
}

template <typename T> constexpr void RequireBuffId(const T &) noexcept {
  static_assert(std::is_same_v<std::remove_cvref_t<T>, BuffId>,
                "[SAM114-E08] Здесь нужен BuffId (например "
                "BuffId::Modifier_Stunned), а не текст. Текстовые имена "
                "запрещены: используйте типизированный enum из dota.");
}

template <typename T> constexpr void RequireDomainId() noexcept {
  static_assert(DomainId<T>,
                "[SAM114-E09] Здесь нужен идентификатор домена: AbilityId, "
                "ItemId, BuffId, HeroId или UnitClassId. Проверьте, из какого "
                "каталога идентификатор.");
}

template <typename A, typename B>
constexpr void RequireSameDomainId(const A &, const B &) noexcept {
  static_assert(DomainId<A> && DomainId<B> &&
                    std::is_same_v<std::remove_cvref_t<A>,
                                   std::remove_cvref_t<B>>,
                "[SAM114-E10] Нельзя смешивать идентификаторы разных каталогов "
                "(например AbilityId с ItemId). Проверьте сигнатуру: какой "
                "именно Id там ждут.");
}

template <typename T> constexpr void RequireOrderTarget(const T &) noexcept {
  static_assert(OrderTarget<T>,
                "[SAM114-E11] Цель приказа — сущность с методом Id() "
                "(CEntity, CNPC, CHero, CAbility): передайте объект сущности, "
                "а не сырой handle или число.");
}

template <typename Sched> constexpr void RequireGameThread() noexcept {
  static_assert(GameThreadScheduler<Sched>,
                "[SAM114-E12] Этот verb работает только на игровом потоке "
                "(планировщик с kCanEmitOrders). С воркера пула верните "
                "результат через канал и издайте приказ на тике.");
}

template <typename T> constexpr void RequireUnitStreamElement() noexcept {
  static_assert(UnitStreamElement<T>,
                "[SAM114-E13] Элемент UnitStream — только сущность (CNPC, "
                "CHero, CEntity): для произвольных данных используйте "
                "ObjectStream или fn::Vec.");
}

template <typename P> constexpr void RequireVecPolicy() noexcept {
  static_assert(VecMemPolicy<P>,
                "[SAM114-E14] Укажите политику аллокации fn::Vec<T, N, "
                "Policy>: QuotaPolicy для владения плагина или ScratchPolicy "
                "для временного буфера тика.");
}

template <typename T> constexpr void RequireOwnedStorage() noexcept {
  static_assert(!ShortView<T>,
                "[SAM114-E15] Временный вид (fn::Span, ArrayView, FrameSpan) "
                "нельзя хранить в долгоживущем состоянии: скопируйте данные в "
                "fn::Vec или держите вид в локальной переменной тика.");
}

template <typename T> constexpr void RequirePluginState() noexcept {
  static_assert(PluginState<T>,
                "[SAM114-E16] Состояние плагина живёт между тиками: класс по "
                "значению, без видов на чужое хранение (fn::Span, FrameSpan) "
                "в полях. См. docs/sdk_v4_runtime_and_dx.md, раздел 2.7.");
}

template <typename T> constexpr void RequireReloadableState() noexcept {
  static_assert(ReloadableState<T>,
                "[SAM114-E17] Состояние для переноса при hot reload должно "
                "быть тривиально копируемым, без указателей и ссылок: "
                "уберите их из полей.");
}

template <typename T> constexpr void RequireConfigField() noexcept {
  static_assert(ConfigField<T>,
                "[SAM114-E18] Поле cfg — Toggle, Slider<Unit>, Key, "
                "Choice<Enum>, PriorityList<Id> или вложенный агрегат из них "
                "(см. dota/config.hpp). Произвольные типы меню не строит.");
}

template <typename I> constexpr void RequirePriorityId() noexcept {
  static_assert(DomainId<I>,
                "[SAM114-E19] PriorityList хранит идентификаторы домена "
                "(AbilityId, ItemId, HeroId). Текст и числа не подойдут: "
                "возьмите enum из dota.");
}

template <typename U> constexpr void RequireSliderUnit() noexcept {
  static_assert(SliderUnit<U>,
                "[SAM114-E20] Slider — Distance, Duration, float или int32_t: "
                "у единицы должны быть поля .units (Distance) или .seconds "
                "(Duration).");
}

template <typename T> constexpr void RequireDamage(const T &) noexcept {
  static_assert(std::is_same_v<std::remove_cvref_t<T>, Damage>,
                "[SAM114-E21] Урон — dota::Damage (литерал 100_dmg), запас "
                "здоровья — dota::Health (100_hp): не смешивайте их, единицы "
                "разные.");
}

template <typename T> constexpr void RequireSpeed(const T &) noexcept {
  static_assert(std::is_same_v<std::remove_cvref_t<T>, Speed>,
                "[SAM114-E22] Скорость — dota::Speed (литерал 300_ups): "
                "дистанцию на время делит готовый оператор Distance / Speed, "
                "вручную не пересчитывайте.");
}

} // namespace dota
