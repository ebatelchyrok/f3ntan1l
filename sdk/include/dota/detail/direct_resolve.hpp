#pragma once

// dota::detail::raw::ResolveRaw — host-only engine-pointer resolve, single
// point (SAM-63 §4.1).
//
// Выделено из dota/detail/raw.hpp, чтобы публичные доменные заголовки
// (dota/entities.hpp и его inline Direct fast-path'ы) не тянули весь raw-слой
// (Get/Set/ReadBlob/VCall) транзитивно: здесь только указательный резолв.
// Полный сырой слой — dota/detail/raw.hpp (включает этот файл).
// COFF-сборка плагина этот заголовок не видит (только DOTA_BACKEND_DIRECT).

#if defined(DOTA_BACKEND_DIRECT)
#include "internal-sdk/client/structs/CDOTA_Buff.hpp"
#include "internal-sdk/client/structs/CGameSceneNode.hpp"
#include "internal-sdk/client/structs/C_BaseEntity.hpp"
#include "internal-sdk/client/structs/C_DOTABaseAbility.hpp"
#include "internal-sdk/client/structs/C_DOTA_BaseNPC.hpp"
#include "internal-sdk/client/structs/C_DOTA_BaseNPC_Hero.hpp"
#include "internal-sdk/client/structs/C_DOTA_Item.hpp"

#include "dota/schema_proxy.hpp"

namespace dota::detail::raw {

// Host-only: engine-указатель по хэндлу (бывший CObject::Raw, §4.1).
// Нет API/верба или невалидный хэндл — nullptr.
template <typename RawSchemaClass = ::sdk::C_BaseEntity>
RawSchemaClass *ResolveRaw(Handle h) noexcept {
  if (!detail::g_Api || !detail::g_Api->Schema_ResolveRawPtr || !h.IsValid())
    return nullptr;
  return static_cast<RawSchemaClass *>(detail::g_Api->Schema_ResolveRawPtr(h));
}

} // namespace dota::detail::raw
#endif
