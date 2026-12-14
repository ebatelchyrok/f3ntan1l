#pragma once

{{ banner }}
// Typed schema views over SchemaSystem_001: every view resolves its
// field offsets once via Schema_ResolveOffsetByHash (Hash32 -> offset,
// host-side SchemaSystem_001 cache) and caches them per view object.
// No hardcoded offsets: hashes are recomputed from names (dota::Hash,
// FNV-1a), never stored. Roster:
// tools/codegen-cue/canonical_schema_views.cue (view + class + module
// + fields); C++ types: classTables.schemaTypes (GameIR kv tables).
// Reads go through Schema_ResolveRawPtr + cached offset; a dead handle,
// an unknown field, or an absent backend yields the fallback.

#include <cstdint>
#include <cstring>

#include "dota/detail/abi_autogen.hpp"
#include "dota/types.hpp"

namespace dota::views {

// -2 = offset not resolved yet; -1 = host does not know (module, class, field).
inline constexpr int32_t kOffsetUnresolved = -2;
inline constexpr int32_t kOffsetUnknown = -1;

namespace detail {
// Reads `n` bytes at (raw + off) into `out`. False on a dead handle, an
// unknown offset, or an absent backend — the caller keeps its fallback.
inline bool ReadRawAt(Handle h, int32_t off, void *out, size_t n) noexcept {
    if (!h.IsValid() || off < 0 || out == nullptr || n == 0) return false;
    const auto *api = dota::detail::g_Api;
    if (api == nullptr || api->Schema_ResolveRawPtr == nullptr) return false;
    const void *raw = api->Schema_ResolveRawPtr(h);
    if (raw == nullptr) return false;
    std::memcpy(out, static_cast<const uint8_t *>(raw) + off, n);
    return true;
}
} // namespace detail
{%- for v in views %}

struct {{ v.view }} {
    static constexpr Hash32 kModHash = Hash("{{ v.module }}");
    static constexpr Hash32 kClassHash = Hash("{{ v.cls }}");

    explicit {{ v.view }}(Handle h) noexcept : h_(h) {}

    Handle h_{};
{%- for f in v.fields %}
    mutable int32_t off_{{ f.field }}_ = kOffsetUnresolved;
{%- endfor %}
{%- for f in v.fields %}

    {{ f.cxx }} {{ f.accessor }}({{ f.cxx }} fallback = {{ f.cxx }}{}) const noexcept { // {{ v.cls }}::{{ f.field }}
        int32_t off = off_{{ f.field }}_;
        if (off == kOffsetUnresolved) {
            const auto *api = dota::detail::g_Api;
            off = off_{{ f.field }}_ = (api != nullptr && api->Schema_ResolveOffsetByHash != nullptr)
                ? api->Schema_ResolveOffsetByHash(kModHash, kClassHash, Hash("{{ f.field }}"))
                : kOffsetUnknown;
        }
{%- if f.is_handle %}
        CHandle wire{};
        if (!detail::ReadRawAt(h_, off, &wire, sizeof(wire))) return fallback;
        const Handle got = wire.to_handle();
        return got.IsValid() ? got : fallback;
    }
{%- else %}
        {{ f.cxx }} out = fallback;
        detail::ReadRawAt(h_, off, &out, sizeof(out));
        return out;
    }
{%- endif %}
{%- endfor %}
};
{%- endfor %}

} // namespace dota::views

