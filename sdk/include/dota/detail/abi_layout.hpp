#pragma once

#include "dota/types.hpp"
#include <cstddef>
#include <span>
#include <string_view>
#include <type_traits>

// Раскладка inline-типов, пересекающих мост хост <-> плагин.
//
// kApiPin (abi_autogen.hpp) ловит изменение сигнатур DOTA_SDK_API_TABLE, но не
// раскладку самих типов: хост и плагин собирают каждый свою копию заголовков, и
// смена стандарта, компилятора или поля в структуре молча сдвинет данные.
// Здесь размеры и выравнивания зафиксированы. Изменение типа из этого списка —
// это изменение ABI: обновить значение вместе с инкрементом kCurrentApiVersion.
//
// Проверки не используют макросы и STL-контейнеры; только язык и <type_traits>.

namespace dota::detail::abi_layout {

template <class T, size_t Size, size_t Align>
inline constexpr bool kLayoutOk =
    sizeof(T) == Size && alignof(T) == Align && std::is_trivially_copyable_v<T>;

// Скаляры и enum'ы в сигнатурах таблицы.
static_assert(kLayoutOk<Hash32, 4, 4>, "ABI: dota::Hash32");
static_assert(kLayoutOk<Handle, 8, 8>, "ABI: dota::Handle");
static_assert(kLayoutOk<Vec3, 12, 4>, "ABI: dota::Vec3");
static_assert(kLayoutOk<Enum::TeamNum, 1, 1>, "ABI: Enum::TeamNum");
static_assert(kLayoutOk<Enum::TeamType, 1, 1>, "ABI: Enum::TeamType");
static_assert(kLayoutOk<Enum::UnitRole, 4, 4>, "ABI: Enum::UnitRole");
static_assert(kLayoutOk<EntityKind, 1, 1>, "ABI: dota::EntityKind");

// Структуры, которые хост отдаёт плагину по указателю.
static_assert(kLayoutOk<HeroInfo, 120, 8>, "ABI: dota::HeroInfo");
static_assert(kLayoutOk<AbilityVData, 72, 8>, "ABI: dota::AbilityVData");
static_assert(kLayoutOk<DamageEventAbi, 40, 8>, "ABI: dota::DamageEventAbi");
static_assert(kLayoutOk<PingEventAbi, 32, 8>, "ABI: dota::PingEventAbi");
static_assert(kLayoutOk<SoundEventAbi, 40, 8>, "ABI: dota::SoundEventAbi");

// Двухсловные view, передаваемые по значению.
static_assert(kLayoutOk<std::string_view, 16, 8>, "ABI: std::string_view");
static_assert(kLayoutOk<std::span<const Handle>, 16, 8>, "ABI: std::span<const Handle>");
static_assert(kLayoutOk<std::span<const Hash32>, 16, 8>, "ABI: std::span<const Hash32>");

} // namespace dota::detail::abi_layout
