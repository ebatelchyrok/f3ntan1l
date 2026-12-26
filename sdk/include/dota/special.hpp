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

#include "dota/ability_values.hpp"
#include "dota/detail/runtime_bind.hpp"
#include "dota/generated/special_kinds.gen.hpp"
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
constexpr T SpecialFromFloat(float raw) noexcept {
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
    // What: сырой указатель на строку таблицы спешлов этого умения.
    // Low-level: чтение поля, без вербов и разыменования.
    // Cost: без аллокаций; чтение поля.
    // Thread: any.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: Cheap — без аллокаций; чтение поля.
    // Source: —
    // Since: —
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

    // What: base table value at level `n` (`0` clamps to 1).
    // Low-level: выборка constexpr-таблицы через sample(); без вербов.
    // Cost: без аллокаций; чтение таблицы.
    // Thread: any.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: Costly — без аллокаций; чтение таблицы.
    // Source: —
    // Since: —
    T AtLevel(uint32_t n) const noexcept { return sample(data_ ? data_->base : SpecialSpan{}, n); }

    // What: base table value at the current ability level, no upgrades.
    // Low-level: верб Ability_GetLevel через level() + выборка таблицы.
    // Cost: один верб, без аллокаций.
    // Thread: game thread.
    // Unit: —
    // Thread level: Game
    // Phase: —
    // Price: Cheap — один верб, без аллокаций.
    // Source: —
    // Since: —
    T Base() const noexcept { return sample(data_ ? data_->base : SpecialSpan{}, level()); }

    // What: base + scepter delta at the current level; empty when the data has
    // no scepter upgrade for this special.
    // Low-level: верб Ability_GetLevel через level() + add() по двум таблицам.
    // Cost: один верб, без аллокаций.
    // Thread: game thread.
    // Unit: —
    // Thread level: Game
    // Phase: —
    // Price: Cheap — один верб, без аллокаций.
    // Source: —
    // Since: —
    fn::Option<T> Scepter() const noexcept {
        if (!data_ || data_->scepter.count == 0 || data_->scepter.values == nullptr)
            return fn::Option<T>{};
        return fn::Option<T>{add(data_->base, data_->scepter, level())};
    }

    // What: base + shard delta at the current level; empty when the data has no
    // shard upgrade for this special.
    // Low-level: верб Ability_GetLevel через level() + add() по двум таблицам.
    // Cost: один верб, без аллокаций.
    // Thread: game thread.
    // Unit: —
    // Thread level: Game
    // Phase: —
    // Price: Cheap — один верб, без аллокаций.
    // Source: —
    // Since: —
    fn::Option<T> Shard() const noexcept {
        if (!data_ || data_->shard.count == 0 || data_->shard.values == nullptr)
            return fn::Option<T>{};
        return fn::Option<T>{add(data_->base, data_->shard, level())};
    }

    // What: base + linked-talent delta ("as if learned"); plain `Base()` when no
    // talent is linked in the data.
    // Low-level: верб Ability_GetLevel через level() + add() по двум таблицам.
    // Cost: один верб, без аллокаций.
    // Thread: game thread.
    // Unit: —
    // Thread level: Game
    // Phase: —
    // Price: Cheap — один верб, без аллокаций.
    // Source: —
    // Since: —
    T WithTalent() const noexcept {
        if (!data_ || data_->talent.count == 0 || data_->talent.values == nullptr)
            return Base();
        return add(data_->base, data_->talent, level());
    }

// What: выборка значения из спана таблицы с клампом индекса.
// Low-level: чистая арифметика индексов; без вербов.
// Cost: без аллокаций; чтение таблицы.
// Thread: any.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Costly — без аллокаций; чтение таблицы.
// Source: —
// Since: —
private:
    static T sample(SpecialSpan s, uint32_t n) noexcept {
        if (s.values == nullptr || s.count == 0)
            return T{};
        const uint32_t i = n == 0 ? 0u : n - 1u;
        return detail::SpecialFromFloat<T>(s.values[i < s.count ? i : s.count - 1u]);
    }

    // What: сумма base + delta спанов на уровне `lvl` с клампом индекса.
    // Low-level: чистая арифметика; без вербов.
    // Cost: без аллокаций; чтение таблиц.
    // Thread: any.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: Costly — без аллокаций; чтение таблиц.
    // Source: —
    // Since: —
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

    // What: текущий уровень способности (1 при невалидной ручке или без верба).
    // Low-level: один верб Ability_GetLevel; 1u без API, верба или ручки.
    // Cost: один верб, без аллокаций.
    // Thread: game thread.
    // Unit: —
    // Thread level: Game
    // Phase: —
    // Price: Cheap — один верб, без аллокаций.
    // Source: —
    // Since: —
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

// Table-driven upgrade presence (SAM-181, plan_v3 D-17): true when the
// generated specials table carries a scepter/shard delta for any special of
// `id`. Same rows Special<T>::Scepter()/Shard() sample, so the fluent view
// below and the typed accessors can never disagree.
// What: true when the generated specials table carries a scepter delta for `id`.
// Low-level: linear scan of ability_specials::kAbilitySpecialRows; no verbs.
// Cost: O(row count), no allocation, no locks.
// Thread: any thread.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — O(row count), no allocation, no locks.
// Source: —
// Since: —
constexpr bool HasScepterData(AbilityId id) noexcept {
    const uint32_t want = static_cast<uint32_t>(id);
    for (size_t i = 0; i < ability_specials::kAbilitySpecialRowCount; ++i) {
        const ability_specials::AbilitySpecialRow& row =
            ability_specials::kAbilitySpecialRows[i];
        if (row.ability_hash == want && row.scepter.count != 0) return true;
    }
    return false;
}

// Same as above for the Aghanim's Shard delta.
// What: true when the generated specials table carries a shard delta for `id`.
// Low-level: linear scan of ability_specials::kAbilitySpecialRows; no verbs.
// Cost: O(row count), no allocation, no locks.
// Thread: any thread.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — O(row count), no allocation, no locks.
// Source: —
// Since: —
constexpr bool HasShardData(AbilityId id) noexcept {
    const uint32_t want = static_cast<uint32_t>(id);
    for (size_t i = 0; i < ability_specials::kAbilitySpecialRowCount; ++i) {
        const ability_specials::AbilitySpecialRow& row =
            ability_specials::kAbilitySpecialRows[i];
        if (row.ability_hash == want && row.shard.count != 0) return true;
    }
    return false;
}

// Fluent instance-level upgrade view (SAM-181, plan_v3 D-17): the same
// table math as values::AtGains, chained off the ability handle:
//
//   lion.FingerOfDeath().WithScepter().Special(SpecialKey::Damage, 3)
//   lion.ManaDrain().WithShard().Cooldown(4)
//
// 16-byte value (handle + id + two flags), trivially copyable, no vtable,
// no verbs: reads sample the generated specials table at the given level.
// Upgraded() is the only live read: the owner currently carries the
// matching upgrade (no handle or no table delta reads as false).
class UpgradedAbility {
public:
    constexpr UpgradedAbility() noexcept = default;
    constexpr UpgradedAbility(Handle h, AbilityId id, bool scepter,
                              bool shard) noexcept
        : h_(h), id_(id), scepter_(scepter), shard_(shard) {}

    // What: handle, ability id and gain flags carried by this view.
    // Low-level: field reads; no verbs.
    // Cost: no allocation; constant data.
    // Thread: any thread.
    constexpr Handle Ability() const noexcept { return h_; }
    // What: ability id carried by this upgrade view.
    // Low-level: field read; no verbs.
    // Cost: no allocation; constant data.
    // Thread: any thread.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: Cheap — no allocation; constant data.
    // Source: —
    // Since: —
    constexpr AbilityId Id() const noexcept { return id_; }
    // What: whether this view applies the scepter gain.
    // Low-level: field read; no verbs.
    // Cost: no allocation; constant data.
    // Thread: any thread.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: Cheap — no allocation; constant data.
    // Source: —
    // Since: —
    constexpr bool UsesScepter() const noexcept { return scepter_; }
    // What: whether this view applies the shard gain.
    // Low-level: field read; no verbs.
    // Cost: no allocation; constant data.
    // Thread: any thread.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: Cheap — no allocation; constant data.
    // Source: —
    // Since: —
    constexpr bool UsesShard() const noexcept { return shard_; }

    // Table value of one special at 1-based `level` with the view's gains.
    // What: table value of one special at 1-based `level` with the view's gains.
    // Low-level: values::AtGains over the generated specials table; no verbs.
    // Cost: O(row scan), no allocation.
    // Thread: any thread.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: Cheap — O(row scan), no allocation.
    // Source: —
    // Since: —
    constexpr float SpecialRaw(SpecialKey key, uint32_t level) const noexcept {
        return values::AtGains(id_, key, level,
                               {.scepter = scepter_, .shard = shard_});
    }
    // Typed table value (same conversion as Special<T>/ReadSpecial<T>).
    // What: typed table value of one special at 1-based `level` with the view's gains.
    // Low-level: SpecialRaw plus SpecialFromFloat conversion; no verbs.
    // Cost: O(row scan), no allocation.
    // Thread: any thread.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: Cheap — O(row scan), no allocation.
    // Source: —
    // Since: —
    template <SpecialKey Key>
    constexpr SpecialType<Key> Special(uint32_t level) const noexcept {
        return detail::SpecialFromFloat<SpecialType<Key>>(SpecialRaw(Key, level));
    }
    // Runtime-key table value with the view's gains (float: the C++ unit
    // type is only known from the compile-time key, cf. CAbility::Special).
    // What: table value of one special at 1-based `level` with the view's gains.
    // Low-level: SpecialRaw over the generated specials table; no verbs.
    // Cost: O(row scan), no allocation.
    // Thread: any thread.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: Cheap — O(row scan), no allocation.
    // Source: —
    // Since: —
    constexpr float Special(SpecialKey key, uint32_t level) const noexcept {
        return SpecialRaw(key, level);
    }
    // Table cooldown at 1-based `level` (AbilityCooldown special; 0 when
    // the KV keeps this ability's cooldown outside the specials table).
    // What: table cooldown at 1-based `level` with the view's gains.
    // Low-level: SpecialRaw on the AbilityCooldown special; no verbs.
    // Cost: O(row scan), no allocation.
    // Thread: any thread.
    // Unit: Duration
    // Thread level: Any
    // Phase: —
    // Price: Cheap — O(row scan), no allocation.
    // Source: kv SpecialKey::AbilityCooldown (scripts/npc/npc_abilities.txt + npc_items.txt)
    // Since: —
    constexpr Duration Cooldown(uint32_t level) const noexcept {
        return Duration{SpecialRaw(SpecialKey::AbilityCooldown, level)};
    }
    // Live: the owner carries the matching upgrade now. Needs only the
    // owner/scepter/shard verbs, so it works without naming CNPC here.
    // What: whether the owner currently carries the matching scepter/shard upgrade.
    // Low-level: Ability_GetOwnerNPC plus NPC_HasScepter/NPC_HasShard verbs.
    // Cost: up to three verbs, no allocation.
    // Thread: any tick phase that may read entities.
    // Unit: —
    // Thread level: Any
    // Phase: any tick phase that may read entities.
    // Price: Costly — up to three verbs, no allocation.
    // Source: —
    // Since: —
    bool Upgraded() const noexcept {
        if (!h_.IsValid() || !detail::g_Api) return false;
        const bool want_scepter = scepter_ && HasScepterData(id_);
        const bool want_shard = shard_ && HasShardData(id_);
        if (!want_scepter && !want_shard) return false;
        if (!detail::g_Api->Ability_GetOwnerNPC ||
            !detail::g_Api->NPC_HasScepter || !detail::g_Api->NPC_HasShard)
            return false;
        const Handle owner = detail::g_Api->Ability_GetOwnerNPC(h_);
        if (!owner.IsValid()) return false;
        return (want_scepter && detail::g_Api->NPC_HasScepter(owner)) ||
               (want_shard && detail::g_Api->NPC_HasShard(owner));
    }

private:
    Handle h_{};
    AbilityId id_{};
    bool scepter_ = false;
    bool shard_ = false;
};

static_assert(sizeof(UpgradedAbility) <= 16,
              "UpgradedAbility must stay a 16-byte value type (handle + id + flags)");
static_assert(std::is_trivially_copyable_v<UpgradedAbility>,
              "UpgradedAbility must stay trivially copyable");

} // namespace dota
