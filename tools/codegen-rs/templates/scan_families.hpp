{{ banner }}
// Source: routing IR (CUE export of tools/codegen-cue + overlays); names verified vs dump census + fresh dump.
// The host scan matches live entities by ancestor-name hash; these constants
// are the only place family class names turn into hashes. No RVA, offset,
// vtable slot or address is stored here.
#pragma once

#include <cstdint>

namespace dota::scan {
{% for e in entries %}
inline constexpr std::uint32_t kScan{{ e.var }} = 0x{{ e.hash_hex }}u;  // {{ e.class }}
{% endfor %}
inline constexpr std::uint32_t kScanFamilyCount = {{ count }}u;
{% for p in pins %}
inline constexpr std::uint32_t kPin{{ p.var }} = 0x{{ p.hash_hex }}u;  // {{ p.class }} ({{ p.name }})
{% endfor %}
inline constexpr std::uint32_t kPinCount = {{ pin_count }}u;

}  // namespace dota::scan
