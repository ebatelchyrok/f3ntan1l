{{ banner }}
// Source: script manifest (CUE export of tools/codegen-cue + overlays); validated by cue vet.
// One struct per script: drop-in replacement for hand-written dx::Toggle /
// dx::Slider members. Member order is alphabetical (same rule as every
// generated registry in this repo), not manifest order.
#pragma once

#include <cstdint>

#include <dota/dx.hpp>
#include <dota/menu_and_callbacks.hpp>

namespace dota::script::config {

struct {{ script_struct }} {
{% for v in vars %}
  {{ v.cxx_ty }} {{ v.member }}_{{ v.init }};
{% endfor %}
};

}  // namespace dota::script::config
