#pragma once

// Strong hash types (plan wave 4): two unrelated 32-bit hashes must not mix.
//   DomainHash: our own FNV-1a ids (ItemId/AbilityId/... come from these).
//   SchemaHash: the engine's schema-name hash (Murmur2 variant, seed 0xBAADFEED,
//               docs/ida_contracts/schema_abi.md C3). Not computed here: the
//               exact variant is still unverified, so values come from the
//               host/dumper via FromRaw only.
// No implicit conversion in either direction: passing a DomainHash where a
// SchemaHash is expected is a compile error.

#include <cstdint>
#include <string_view>

#include "fn/hash.hpp"

namespace fn {

struct DomainHash {
    uint32_t value = 0;

    // What: construct from an already computed FNV-1a value.
    // Low-level: pure header code, no host verbs.
    // Cost: no allocations, no locks, constexpr.
    // Thread: any thread, any tick phase.
    constexpr DomainHash() noexcept = default;
    constexpr explicit DomainHash(uint32_t v) noexcept : value(v) {}

    // What: FNV-1a hash of a name (compile time or run time).
    // Low-level: pure header code, no host verbs.
    // Cost: no allocations, no locks, constexpr.
    // Thread: any thread, any tick phase.
    static constexpr DomainHash Of(std::string_view s) noexcept { return DomainHash{Fnv1a32(s)}; }

    constexpr bool operator==(const DomainHash&) const noexcept = default;
    constexpr auto operator<=>(const DomainHash&) const noexcept = default;
};

struct SchemaHash {
    uint32_t value = 0;

    // What: default (zero) schema hash, meaning "unset".
    // Low-level: pure header code, no host verbs.
    // Cost: no allocations, no locks, constexpr.
    // Thread: any thread, any tick phase.
    constexpr SchemaHash() noexcept = default;

    // What: wrap an engine schema hash obtained from the host or the dumper IR.
    // Low-level: pure header code, no host verbs.
    // Cost: no allocations, no locks, constexpr.
    // Thread: any thread, any tick phase.
    // Unit: —
    // Thread level: Any
    // Phase: any thread, any tick phase.
    // Price: Cheap — no allocations, no locks, constexpr.
    // Source: —
    // Since: —
    static constexpr SchemaHash FromRaw(uint32_t v) noexcept {
        SchemaHash h;
        h.value = v;
        return h;
    }

    constexpr bool operator==(const SchemaHash&) const noexcept = default;
    constexpr auto operator<=>(const SchemaHash&) const noexcept = default;
};

} // namespace fn
