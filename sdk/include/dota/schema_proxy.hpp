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

namespace dota {

template <typename T>
class SchemaFieldRef {
    Handle                         owner_{};
    Hash32                         mod_ = Hash("client");
    std::array<Hash32, 8>          chain_{};
    size_t                         len_ = 0;

public:
    constexpr SchemaFieldRef(Handle h, Hash32 mod, std::span<const Hash32> chain) noexcept
        : owner_(h), mod_(mod), len_(chain.size() <= 8 ? chain.size() : 8) {
        for (size_t i = 0; i < len_; ++i) chain_[i] = chain[i];
    }

    T Get() const noexcept {
        // Handle/WorldPos wire conversion (4-byte CHandle) lives in detail::
        // ReadSchemaFieldByChain; a raw sizeof(T) memcpy would truncate.
        return detail::ReadSchemaFieldByChain<T>(
            owner_, mod_, std::span<const Hash32>(chain_.data(), len_));
    }

    bool Set(const T& val) const noexcept {
        return detail::WriteSchemaFieldByChain<T>(
            owner_, mod_, std::span<const Hash32>(chain_.data(), len_), val);
    }

    operator T() const noexcept { return Get(); }
    const SchemaFieldRef& operator=(const T& val) const noexcept {
        Set(val);
        return *this;
    }
};

class FieldProxy {
    Handle                root_{};
    Hash32                mod_ = Hash("client");
    std::array<Hash32, 8> chain_{};
    size_t                len_ = 0;

public:
    constexpr FieldProxy(Handle root, Hash32 mod, Hash32 first_field) noexcept
        : root_(root), mod_(mod), len_(1) {
        chain_[0] = first_field;
    }

    constexpr FieldProxy(Handle root, Hash32 mod, std::array<Hash32, 8> chain, size_t len) noexcept
        : root_(root), mod_(mod), chain_(chain), len_(len) {}

    FieldProxy operator[](std::string_view subfield) const noexcept {
        auto next_chain = chain_;
        size_t next_len = len_;
        if (next_len < 8) {
            next_chain[next_len++] = Hash(subfield);
        }
        return FieldProxy(root_, mod_, next_chain, next_len);
    }

    template <typename T>
    operator T() const noexcept {
        // Same wire-size rule as SchemaFieldRef: Handle fields are 4-byte
        // CHandles on the wire, so a raw sizeof(T) copy would drop the serial.
        return detail::ReadSchemaFieldByChain<T>(
            root_, mod_, std::span<const Hash32>(chain_.data(), len_));
    }

    template <typename T>
    const FieldProxy& operator=(const T& val) const noexcept {
        detail::WriteSchemaFieldByChain<T>(
            root_, mod_, std::span<const Hash32>(chain_.data(), len_), val);
        return *this;
    }
};

} // namespace dota
