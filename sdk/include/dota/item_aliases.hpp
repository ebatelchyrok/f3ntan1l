#pragma once

// SAM-177 (plan_v3 D-16/D-18): short item aliases matching the task spellings
// (lion.Item<items::Blink>()). The generated shards keep their full class
// names (BlinkDagger, ...); this hand-written header only adds aliases.

#include "dota/generated/items.gen.hpp"

namespace dota::items {

using Blink = BlinkDagger;

} // namespace dota::items
