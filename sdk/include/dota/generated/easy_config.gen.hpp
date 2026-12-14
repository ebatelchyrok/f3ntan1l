// Сгенерировано: just gen (IR bbada907626de4b7, Dota build 11300839). Не править.
// Source: script manifest (CUE export of tools/codegen-cue + overlays); validated by cue vet.
// One struct per script: drop-in replacement for hand-written dx::Toggle /
// dx::Slider members. Member order is alphabetical (same rule as every
// generated registry in this repo), not manifest order.
#pragma once

#include <cstdint>

#include <dota/dx.hpp>
#include <dota/menu_and_callbacks.hpp>

namespace dota::script::config {

struct EasyConfig {

  dx::Toggle enabled_{"easy/enabled", true};

  dx::Slider harass_hp_pct_{"easy/harass_hp_pct", 0.6f, 0.1f, 1.0f};

  dx::Slider radius_{"easy/radius", 900.0f, 100.0f, 1500.0f};

};

}  // namespace dota::script::config
