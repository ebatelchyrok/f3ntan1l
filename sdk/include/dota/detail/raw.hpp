#pragma once

// dota::detail::raw — низкоуровневый сырой доступ, вынесен из CObject (SAM-63 §4.1).
//
// Сюда переехало всё сырое, что лежало методами публичного CObject/CEntity:
// чтение/запись полей по Hash32-цепочкам (бывшие Get/SetClient),
// opaque FIELD_BLOB оверлеи (бывшие ReadBlob/UtlVector) и host-only
// engine-указатели (бывшие Raw/RawSchema/VCall/CallVFunc, только
// DOTA_BACKEND_DIRECT; сам ResolveRaw — в dota/detail/direct_resolve.hpp,
// этот файл его реэкспортирует include'ом).
//
// Правила слоя (поправка владельца 2026-12-06): никакого сокрытия —
// low-level первоклассный и открытый, COFF-контракт и песочница хоста при
// этом сохраняются. Но сырое живёт в ОТДЕЛЬНЫХ именах этого заголовка,
// а не методами доменного CObject: пишите целиком на low (этот файл +
// dota/low.hpp), целиком на core (CObject/CNPC/... + dota/fields::),
// или смесью в той же строке. Этот заголовок НЕ включается транзитивно
// из публичных: включайте его явно там, где нужен именно сырой доступ.
//
// Low-level эквивалент каждой core-операции — та же verb-точка:
//   raw::Get<T>(h, mod, path)  ==  Schema_ReadField 1:1 (+ Handle/WorldPos
//                                  wire-конверсия, как у detail::ReadSchemaFieldByChain)
//   raw::Set<T>(h, mod, hash, v) == Schema_WriteClientField 1:1
//   raw::ReadBlob<Name>(h, mod) == Schema_ReadField сырых байт оверлея
//   raw::ResolveRaw<T>(h)       == Schema_ResolveRawPtr (host-only,
//                                  живёт в dota/detail/direct_resolve.hpp —
//                                  единственная точка и для inline fast-path'ов
//                                  доменных заголовков)

#include "dota/field_traits.hpp"
#include "dota/generated/schema_blobs.gen.hpp"
#include "dota/schema_proxy.hpp"
#include "fn/option.hpp"

#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>
#include <utility>

#if defined(DOTA_BACKEND_DIRECT)
#include "dota/detail/direct_resolve.hpp"
#endif

namespace dota::detail::raw {

// ---- чтение полей по Hash32-цепочкам (бывший CObject::Get) ----

template <typename T, size_t N>
std::optional<T> Get(Handle h, Hash32 mod, const Hash32 (&path)[N]) noexcept {
  // Wire-size conversion (4-byte CHandle -> 8-byte Handle, Vec3 ->
  // WorldPos) is owned by detail::ReadSchemaFieldByChain; copying sizeof(T)
  // bytes straight into the result truncated Handle fields before.
  bool ok = false;
  const T value = detail::ReadSchemaFieldByChain<T>(
      h, mod, std::span<const Hash32>(path, N), T{}, &ok);
  if (ok)
    return value;
  return std::nullopt;
}

template <typename T>
std::optional<T> Get(Handle h, Hash32 mod, Hash32 single_field) noexcept {
  const Hash32 path[1] = {single_field};
  return Get<T>(h, mod, path);
}

// ---- запись полей по Hash32 (бывшие CObject::SetClient/WriteClientField) ----

template <typename T>
bool Set(Handle h, Hash32 mod, Hash32 single_field, const T &val) noexcept {
  const Hash32 path[1] = {single_field};
  // Handle fields are 4-byte CHandles on the wire; write through the same
  // conversion the readers use.
  return detail::WriteSchemaFieldByChain<T>(
      h, mod, std::span<const Hash32>(path, 1), val);
}

// ---- opaque FIELD_BLOB оверлеи (бывшие CObject::ReadBlob/UtlVector) ----

// SAM-63 §4.4/П10: нет данных — пусто, а не 0. Нулевой BlobBytes как
// «успешное чтение» запрещён: без API/верба, при невалидном хэндле или
// неуспешном чтении возвращается пустой Option, а не заполненные нули.
template <uint32_t Name>
fn::Option<schema::BlobBytes<Name>> ReadBlob(Handle h, Hash32 mod) noexcept {
  fn::Option<schema::BlobBytes<Name>> empty{};
  if (!h.IsValid() || !detail::g_Api || !detail::g_Api->Schema_ReadField)
    return empty;
  schema::BlobBytes<Name> out{};
  const Hash32 path[1] = {Name};
  if (!detail::g_Api->Schema_ReadField(h, mod,
                                       std::span<const Hash32>(path, 1),
                                       out.data, sizeof(out.data)))
    return empty;
  return fn::Option<schema::BlobBytes<Name>>{out};
}

// Decode the CUtlVector header (data pointer + counts) of a vector blob.
// Element bytes still live in engine memory; only the header is copied.
template <uint32_t Name>
fn::Option<schema::UtlVectorHeader> UtlVector(Handle h,
                                              Hash32 mod) noexcept {
  static_assert(schema::BlobTrait<Name>::kKnown, "unknown BLOB name");
  static_assert(schema::BlobTrait<Name>::kKind == schema::BlobKind::UtlVector,
                "BLOB is not a CUtlVector overlay");
  auto bytes = ReadBlob<Name>(h, mod);
  if (!bytes.HasValue())
    return fn::Option<schema::UtlVectorHeader>{};
  static_assert(sizeof(bytes.Value().data) >=
                sizeof(schema::UtlVectorHeader));
  schema::UtlVectorHeader hdr{};
  const uint8_t *src = bytes.Value().data;
  uint8_t *dst = reinterpret_cast<uint8_t *>(&hdr);
  for (size_t i = 0; i < sizeof(hdr); ++i)
    dst[i] = src[i];
  return fn::Option<schema::UtlVectorHeader>{hdr};
}

#if defined(DOTA_BACKEND_DIRECT)
// ---- host-only engine-указатели (бывшие CObject::Raw/VCall/CallVFunc) ----

// Обратное направление: engine-указатель -> Handle (бывший конструктор
// CObject(const void*), удалён из доменного типа по §4.1: сырой void*
// живёт только здесь). Нет API/верба или нулевой указатель — пустой Handle.
inline Handle HandleFromRawPtr(const void *raw_ptr) noexcept {
  if (!raw_ptr || !detail::g_Api || !detail::g_Api->Schema_HandleFromRawPtr)
    return Handle{};
  return detail::g_Api->Schema_HandleFromRawPtr(raw_ptr);
}

template <typename Ret, typename... Args>
Ret VCall(Handle h, uint32_t vmt_idx, Args &&...args) noexcept {
  void *inst = ResolveRaw<void>(h);
  if (!inst)
    return Ret{};
  auto vtable = *static_cast<void ***>(inst);
  using Fn = Ret(__fastcall *)(void *, Args...);
  return reinterpret_cast<Fn>(vtable[vmt_idx])(inst,
                                               std::forward<Args>(args)...);
}

template <typename Ret, typename... Args>
Ret CallVFunc(Handle h, size_t vtable_index, Args... args) noexcept {
  return VCall<Ret>(h, static_cast<uint32_t>(vtable_index),
                    std::forward<Args>(args)...);
}
#endif

} // namespace dota::detail::raw
