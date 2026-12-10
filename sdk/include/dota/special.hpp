#pragma once

// Special<T>: typed view of one ability/item special with its upgrade data
// (SAM-140/K5). A `Special<T>` is a 16-byte value (ability handle + pointer
// to the generated per-ability `kData` row); the runs it points at live in
// the ability header, so a plugin pays only for the heroes it includes.
//
// Value semantics:
// - implicit conversion to `T` is the live final value from the host verb
//   (current level, learned talents, Aghanim's Scepter/Shard applied);
// - `AtLevel(n)` / `Base()` sample the constexpr table (no host state);
// - `Scepter()` / `Shard()` add the recorded delta at the current level,
//   empty when the data has no such upgrade;
// - `WithTalent()` adds the linked-talent delta ("as if learned"), plain
//   `Base()` when no talent is linked.
// New API takes explicit levels; the `-1` "current level" magic stays in
// the low-level `ReadSpecial<T>(key, lvl)` path only.

#include "dota/detail/runtime_bind.hpp"
#include "dota/jobs.hpp"
#include "dota/types.hpp"
#include "dota/units.hpp"
#include "fn/option.hpp"

#include <cstddef>
#include <cstdint>
#include <type_traits>

namespace dota {

// One level-indexed float run inside a `SpecialData` row.
struct SpecialSpan {
    const float* values = nullptr;
    uint8_t count = 0;
};

// Per-special constexpr table rendered into ability headers as
// `k<Name>Data` (see `render_kdata_tables`). Additive delta runs, exactly
// like the shared `ability_specials.gen.hpp` rows: `talent_hash` is 0 when
// no talent is linked.
struct SpecialData {
    uint32_t key_hash = 0;
    uint32_t talent_hash = 0;
    SpecialSpan base;
    SpecialSpan talent;
    SpecialSpan scepter;
    SpecialSpan shard;
};

namespace detail {

// Float-to-unit conversion shared with `CAbilityBase::ReadSpecial`
// (same mapping, one definition).
template <typename T>
T SpecialFromFloat(float raw) noexcept {
    if constexpr (std::is_same_v<T, Distance>)
        return Distance{raw};
    else if constexpr (std::is_same_v<T, Speed>)
        return Speed{raw};
    else if constexpr (std::is_same_v<T, Duration>)
        return Duration{raw};
    else if constexpr (std::is_same_v<T, Damage>)
        return Damage{raw};
    else if constexpr (std::is_same_v<T, Mana>)
        return Mana{raw};
    else if constexpr (std::is_same_v<T, Health>)
        return Health{static_cast<int32_t>(raw)};
    else if constexpr (std::is_same_v<T, Percent>)
        return Percent{raw};
    else if constexpr (std::is_same_v<T, bool>)
        return raw != 0.0f;
    else if constexpr (std::is_same_v<T, int32_t>)
        return static_cast<int32_t>(raw);
    else
        return static_cast<T>(raw);
}

} // namespace detail

template <typename T>
class Special {
public:
    constexpr Special() noexcept = default;
    constexpr Special(Handle h, const SpecialData* data) noexcept : h_(h), data_(data) {}

    constexpr Handle Ability() const noexcept { return h_; }
    constexpr const SpecialData* Data() const noexcept { return data_; }

    // Live final value (host verb: current level + talents + scepter/shard).
    operator T() const noexcept {
        if (!data_ || !h_.IsValid() || !detail::g_Api ||
            !detail::g_Api->Data_EvalAbilitySpecial)
            return T{};
        // SAM-84: спешлы сущностей — только из игрового потока.
        ::dota::jobs::ll::assert_main_thread("entity special read off the game thread");
        return detail::SpecialFromFloat<T>(
            detail::g_Api->Data_EvalAbilitySpecial(h_, data_->key_hash, -1));
    }

    // Base table value at level `n` (`0` clamps to 1).
    T AtLevel(uint32_t n) const noexcept { return sample(data_ ? data_->base : SpecialSpan{}, n); }

    // Base table value at the current ability level, no upgrades.
    T Base() const noexcept { return sample(data_ ? data_->base : SpecialSpan{}, level()); }

    // Base + scepter delta at the current level; empty when the data has
    // no scepter upgrade for this special.
    fn::Option<T> Scepter() const noexcept {
        if (!data_ || data_->scepter.count == 0 || data_->scepter.values == nullptr)
            return fn::Option<T>{};
        return fn::Option<T>{add(data_->base, data_->scepter, level())};
    }

    // Base + shard delta at the current level; empty when the data has no
    // shard upgrade for this special.
    fn::Option<T> Shard() const noexcept {
        if (!data_ || data_->shard.count == 0 || data_->shard.values == nullptr)
            return fn::Option<T>{};
        return fn::Option<T>{add(data_->base, data_->shard, level())};
    }

    // Base + linked-talent delta ("as if learned"); plain `Base()` when no
    // talent is linked in the data.
    T WithTalent() const noexcept {
        if (!data_ || data_->talent.count == 0 || data_->talent.values == nullptr)
            return Base();
        return add(data_->base, data_->talent, level());
    }

private:
    static T sample(SpecialSpan s, uint32_t n) noexcept {
        if (s.values == nullptr || s.count == 0)
            return T{};
        const uint32_t i = n == 0 ? 0u : n - 1u;
        return detail::SpecialFromFloat<T>(s.values[i < s.count ? i : s.count - 1u]);
    }

    static T add(SpecialSpan base, SpecialSpan delta, uint32_t lvl) noexcept {
        const uint32_t i = lvl == 0 ? 0u : lvl - 1u;
        float b = 0.0f;
        if (base.values != nullptr && base.count != 0)
            b = base.values[i < base.count ? i : base.count - 1u];
        float d = 0.0f;
        if (delta.values != nullptr && delta.count != 0)
            d = delta.values[i < delta.count ? i : delta.count - 1u];
        return detail::SpecialFromFloat<T>(b + d);
    }

    uint32_t level() const noexcept {
        if (!h_.IsValid() || !detail::g_Api || !detail::g_Api->Ability_GetLevel)
            return 1u;
        const int32_t l = detail::g_Api->Ability_GetLevel(h_);
        return l < 1 ? 1u : static_cast<uint32_t>(l);
    }

    Handle h_{};
    const SpecialData* data_ = nullptr;
};

static_assert(sizeof(Special<float>) <= 16,
              "Special<T> must stay a 16-byte value type (handle + row pointer)");
static_assert(std::is_trivially_copyable_v<Special<float>>,
              "Special<T> must stay trivially copyable");

} // namespace dota
