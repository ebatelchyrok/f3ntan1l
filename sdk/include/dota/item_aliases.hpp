#pragma once

// Hand-written short item aliases (SAM-177, plan_v3 D-16): the task form
// lion.Item<items::Blink>() needs the short name next to the
// schema-faithful class (items::BlinkDagger). Only aliases the task
// names live here; the generator owns the classes.

#include "dota/generated/items.gen.hpp"

namespace dota::items {

using Blink = BlinkDagger;

} // namespace dota::items
