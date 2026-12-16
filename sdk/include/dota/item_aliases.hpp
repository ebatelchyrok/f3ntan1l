#pragma once

// Hand-written short item names (SAM-177, plan_v3 D-16): the task form
// lion.Item<items::Blink>() uses the generated short name. The generator
// owns items::Blink (extras class for item_blink); the schema-faithful
// items::BlinkDagger keeps the curated helpers (MaxBlinkRange/ClampRange,
// BlinkTowards). No `using Blink = ...` alias here: it redeclares the
// generated class (MSVC C2371).

#include "dota/generated/items.gen.hpp"

namespace dota::items {

// Both spellings name the same script item; the generated short class is
// the one Item<>() resolves to.
static_assert(Blink::kId == ItemId::Blink);
static_assert(BlinkDagger::kId == ItemId::Blink);
static_assert(Blink::kId == BlinkDagger::kId);

} // namespace dota::items
