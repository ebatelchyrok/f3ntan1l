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

float SampleAbilitySpecialSpan(AbilitySpecialSpan span, int32_t level) {
  if (span.count == 0)
    return 0.0f;
  uint32_t idx = level > 0 ? static_cast<uint32_t>(level - 1) : 0u;
  if (idx >= span.count)
    idx = static_cast<uint32_t>(span.count - 1);
  return dota::ability_specials::kAbilitySpecialValuePool[span.offset + idx];
}

} // namespace host
