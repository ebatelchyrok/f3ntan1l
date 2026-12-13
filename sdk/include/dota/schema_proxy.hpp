#pragma once

#include "dota/detail/abi_autogen.hpp"
#include "dota/jobs.hpp"

namespace dota::detail {

/**
 * Reads a typed schema field through a field-name chain, converting the wire
 * representation to the SDK type:
 *   - Handle  : wire is a 4-byte CHandle (index:15|serial:17) -> 8-byte Handle
 *   - WorldPos: wire is a 12-byte Vec3 (layout-identical)
 * Everything else is copied as sizeof(T). A raw sizeof(T) copy of a Handle
 * field only ever sees the first 4 wire bytes and silently drops the serial,
 * so every Handle read must come through here.
 *
 * `ok` (optional) reports whether the engine read succeeded, so callers that
 * must distinguish "failed" from "fallback value" (std::optional / fn::Option
 * paths) do not have to invent a sentinel.
 */
template <typename T>
inline T ReadSchemaFieldByChain(Handle h, Hash32 mod_hash,
                                std::span<const Hash32> path,
                                T fallback = T{}, bool *ok = nullptr) noexcept {
    if (ok) *ok = false;
    if (!h.IsValid() || !g_Api || !g_Api->Schema_ReadField || path.empty()) return fallback;
    // SAM-84: сущности — только из игрового потока; с воркера читать колонки
    // SnapshotView (там свой AssertSnapshotReadable). Без верба — no-op.
    // Проверка после IsValid: невалидный handle сущностью не владеет.
    ::dota::jobs::ll::assert_main_thread("entity schema read off the game thread");
    if constexpr (std::is_same_v<T, Handle>) {
        CHandle ch{};
        if (g_Api->Schema_ReadField(h, mod_hash, path, &ch, sizeof(ch))) {
            if (ok) *ok = true;
            return ch.to_handle();
        }
        return fallback;
    } else if constexpr (std::is_same_v<T, WorldPos>) {
        Vec3 v{};
        if (g_Api->Schema_ReadField(h, mod_hash, path, &v, sizeof(v))) {
            if (ok) *ok = true;
            return WorldPos{v.x, v.y, v.z};
        }
        return fallback;
    } else {
        T out = fallback;
        if (g_Api->Schema_ReadField(h, mod_hash, path, &out, sizeof(T))) {
            if (ok) *ok = true;
            return out;
        }
        return fallback;
    }
}

/** Reads a typed schema field by pre-hashed field name, converting Handle/WorldPos wire sizes. */
template <typename T>
inline T ReadSchemaFieldByHash(Handle h, Hash32 mod_hash, Hash32 field_hash, T fallback = T{}) noexcept {
    const Hash32 path[1] = {field_hash};
    return ReadSchemaFieldByChain<T>(h, mod_hash, std::span<const Hash32>(path, 1), fallback);
}

/**
 * Mirrors ReadSchemaFieldByChain for client-side writes. Handle fields are
 * converted to the 4-byte wire CHandle instead of writing sizeof(Handle)
 * bytes into a 4-byte slot.
 */
template <typename T>
inline bool WriteSchemaFieldByChain(Handle h, Hash32 mod_hash,
                                    std::span<const Hash32> path,
                                    const T &val) noexcept {
    if (!h.IsValid() || !g_Api || !g_Api->Schema_WriteClientField || path.empty()) return false;
    // SAM-84: запись полей сущностей — только из игрового потока.
    // Проверка после IsValid: невалидный handle сущностью не владеет.
    ::dota::jobs::ll::assert_main_thread("entity schema write off the game thread");
    if constexpr (std::is_same_v<T, Handle>) {
        const CHandle wire = CHandle::FromHandle(val);
        return g_Api->Schema_WriteClientField(h, mod_hash, path, &wire, sizeof(wire));
    } else {
        return g_Api->Schema_WriteClientField(h, mod_hash, path, &val, sizeof(T));
    }
}

} // namespace dota::detail
