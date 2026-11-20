#pragma once

#include "dota/detail/abi_autogen.hpp"

namespace dota::detail {

/** Reads a typed schema field by pre-hashed field name, converting Handle/WorldPos wire sizes. */
template <typename T>
inline T ReadSchemaFieldByHash(Handle h, Hash32 mod_hash, Hash32 field_hash, T fallback = T{}) noexcept {
    if (!h.IsValid() || !g_Api || !g_Api->Schema_ReadField) return fallback;
    const Hash32 path[1] = {field_hash};
    if constexpr (std::is_same_v<T, Handle>) {
        CHandle ch{};
        if (g_Api->Schema_ReadField(h, mod_hash, path, &ch, sizeof(ch))) {
            return ch.to_handle();
        }
        return fallback;
    } else if constexpr (std::is_same_v<T, WorldPos>) {
        Vec3 v{};
        if (g_Api->Schema_ReadField(h, mod_hash, path, &v, sizeof(v))) {
            return WorldPos{v.x, v.y, v.z};
        }
        return fallback;
    } else {
        T out = fallback;
        if (g_Api->Schema_ReadField(h, mod_hash, path, &out, sizeof(T))) {
            return out;
        }
        return fallback;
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
        T out{};
        if (detail::g_Api && detail::g_Api->Schema_ReadField && len_ > 0) {
            detail::g_Api->Schema_ReadField(owner_, mod_, std::span<const Hash32>(chain_.data(), len_), &out, sizeof(T));
        }
        return out;
    }

    bool Set(const T& val) const noexcept {
        if (detail::g_Api && detail::g_Api->Schema_WriteClientField && len_ > 0) {
            return detail::g_Api->Schema_WriteClientField(owner_, mod_, std::span<const Hash32>(chain_.data(), len_), &val, sizeof(T));
        }
        return false;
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
        T out{};
        if (detail::g_Api && detail::g_Api->Schema_ReadField && len_ > 0) {
            detail::g_Api->Schema_ReadField(root_, mod_, std::span<const Hash32>(chain_.data(), len_), &out, sizeof(T));
        }
        return out;
    }

    template <typename T>
    const FieldProxy& operator=(const T& val) const noexcept {
        if (detail::g_Api && detail::g_Api->Schema_WriteClientField && len_ > 0) {
            detail::g_Api->Schema_WriteClientField(root_, mod_, std::span<const Hash32>(chain_.data(), len_), &val, sizeof(T));
        }
        return *this;
    }
};

} // namespace dota
