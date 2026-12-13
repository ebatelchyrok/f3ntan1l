#pragma once

// SAM-114: именованные концепты человеческих ошибок компиляции.
//
// Листовой заголовок: только dota/generated, dota/units, fn/mem, fn/span.
// Без dota/config и fn/exec, поэтому его можно включать из config.hpp
// (концепты DomainId/SliderUnit в static_assert на входе шаблонов конфига)
// без цикла включений. Алиасы на канонические концепты config/fn и гарды
// Require* с русскими подсказками живут в dota/human_errors.hpp.

#include "dota/generated/domain_ids.gen.hpp"
#include "dota/units.hpp"
#include "fn/mem.hpp"
#include "fn/span.hpp"

#include <concepts>
#include <cstddef>
#include <cstdint>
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

// Идентификатор домена: типизированный enum из dota::generated (инвариант
// Zero-Hardcode: SpecialKey — тоже доменный Id, ключ спецзначений).
// Текст и числа идентификаторами не являются.
template <typename T>
concept DomainId =
    std::is_same_v<std::remove_cvref_t<T>, AbilityId> ||
    std::is_same_v<std::remove_cvref_t<T>, ItemId> ||
    std::is_same_v<std::remove_cvref_t<T>, BuffId> ||
    std::is_same_v<std::remove_cvref_t<T>, HeroId> ||
    std::is_same_v<std::remove_cvref_t<T>, UnitClassId> ||
    std::is_same_v<std::remove_cvref_t<T>, SpecialKey>;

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
// §2.7): класс по значению. Проверка — по самому типу: поля-виды внутри
// struct этим концептом не увидеть (см. E16), каждое поле-вид проверяйте
// отдельно через RequireOwnedStorage.
template <typename T>
concept PluginState =
    std::is_class_v<std::remove_cvref_t<T>> &&
    std::is_default_constructible_v<std::remove_cvref_t<T>> &&
    !ShortView<T>;

// Состояние, переживающее hot reload: тривиально копируемое, без указателей,
// ссылок и видов (иначе перенос через stash невозможен). Проверка — по самому
// типу: поле-указатель внутри struct этим концептом не увидеть (см. E17).
template <typename T>
concept ReloadableState =
    std::is_trivially_copyable_v<std::remove_cvref_t<T>> &&
    !std::is_pointer_v<std::remove_cvref_t<T>> &&
    !std::is_reference_v<T> && !ShortView<T>;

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
static_assert(DomainId<UnitClassId>);
static_assert(DomainId<SpecialKey>);
static_assert(!DomainId<std::string_view>);
static_assert(!DomainId<const char *>);
static_assert(!DomainId<float>);
static_assert(ShortView<::fn::Span<int>>);
static_assert(ShortView<::fn::ArrayView<int>>);
static_assert(!ShortView<Distance>);
static_assert(!ShortView<Handle>);
static_assert(!PluginState<::fn::Span<int>>);

} // namespace dota
