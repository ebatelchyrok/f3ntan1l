#include "ability_specials_lookup.hpp"

#include "dota/generated/ability_specials.gen.hpp"

namespace host {

bool FindAbilitySpecialRow(uint32_t ability_hash, uint32_t key_hash,
                           AbilitySpecialRowView *out) {
  if (!out)
    return false;
  const dota::ability_specials::AbilitySpecialRow *row =
      dota::ability_specials::FindAbilitySpecial(ability_hash, key_hash);
  if (!row)
    return false;
  out->talent_hash = row->talent_hash;
  out->base = {row->base.offset, row->base.count};
  out->talent = {row->talent.offset, row->talent.count};
  out->scepter = {row->scepter.offset, row->scepter.count};
  out->shard = {row->shard.offset, row->shard.count};
  return true;
}

namespace {
// First row with ability_hash >= target (rows sorted by ability_hash).
size_t LowerBoundAbility(uint32_t target) {
  const auto *rows = dota::ability_specials::kAbilitySpecialRows;
  size_t lo = 0, hi = dota::ability_specials::kAbilitySpecialRowCount;
  while (lo < hi) {
    const size_t mid = lo + ((hi - lo) >> 1);
    if (rows[mid].ability_hash < target)
      lo = mid + 1;
    else
      hi = mid;
  }
  return lo;
}
// First row with ability_hash > target.
size_t UpperBoundAbility(uint32_t target) {
  const auto *rows = dota::ability_specials::kAbilitySpecialRows;
  size_t lo = 0, hi = dota::ability_specials::kAbilitySpecialRowCount;
  while (lo < hi) {
    const size_t mid = lo + ((hi - lo) >> 1);
    if (rows[mid].ability_hash <= target)
      lo = mid + 1;
    else
      hi = mid;
  }
  return lo;
}
} // namespace

size_t CountAbilitySpecialKeys(uint32_t ability_hash) {
  if (ability_hash == 0)
    return 0;
  return UpperBoundAbility(ability_hash) - LowerBoundAbility(ability_hash);
}

bool AbilitySpecialKeyAt(uint32_t ability_hash, size_t index,
                         uint32_t *key_hash_out) {
  if (!key_hash_out || ability_hash == 0)
    return false;
  const size_t first = LowerBoundAbility(ability_hash);
  const size_t last = UpperBoundAbility(ability_hash);
  if (index >= last - first)
    return false;
  *key_hash_out =
      dota::ability_specials::kAbilitySpecialRows[first + index].key_hash;
  return true;
}

float SampleAbilitySpecialSpan(AbilitySpecialSpan span, int32_t level) {
  if (span.count == 0)
    return 0.0f;
  uint32_t idx = level > 0 ? static_cast<uint32_t>(level - 1) : 0u;
  if (idx >= span.count)
    idx = static_cast<uint32_t>(span.count - 1);
  return dota::ability_specials::kAbilitySpecialValuePool[span.offset + idx];
}

} // namespace host
