#pragma once

{{ banner }}

#include "dota/entities.hpp"
#include "dota/generated/orders.gen.hpp"
#include "dota/orders.hpp"
#include "dota/types.hpp"

namespace dota::orders {

// Forward declaration: defined in dota/orders.hpp (canonical home since
// SAM-63, sec. 4.3; umbrella_parity.hpp is only a compat shim). Declared
// here so the generated helpers below do not depend on include order.
inline bool SubmitTagged(const TaggedOrderAbi &ord) noexcept;
{%- for o in orders %}

// {{ o.ident }} ({{ o.schema }}): {{ o.doc }}
inline bool {{ o.ident }}({{ o.opt_params }}) noexcept {
  {% for l in o.opt_body %}{{ l }}{% if !loop.last %}
  {% endif %}{% endfor %}
}

// {{ o.ident }} with the IR default priority ({{ o.prio }}).
inline bool {{ o.ident }}({{ o.params }}) noexcept {
  return {{ o.ident }}({{ o.fwd }}, OrderOpts{.prio = Enum::OrderPriority::{{ o.prio }}});
}

// {{ o.ident }} ({{ o.schema }}): {{ o.doc }} (retired positional tail).
[[deprecated("используйте OrderOpts")]]
inline bool {{ o.ident }}({{ o.params }}, Hash32 tag_hash, Enum::OrderPriority prio = Enum::OrderPriority::{{ o.prio }}, float dedup_window_sec = 0.05f, bool queue = false) noexcept {
  return {{ o.ident }}({{ o.fwd }}, OrderOpts{.queue = queue, .prio = prio, .tag_hash = tag_hash, .dedup = Duration{dedup_window_sec}});
}
{%- if let Some(l) = o.legacy %}

// Retired handwritten spelling of {{ o.ident }} (identical defaults).
[[deprecated("используйте orders::{{ o.ident }} с OrderOpts")]]
inline bool {{ l.name }}({{ l.params }}) noexcept {
  return {{ o.ident }}({{ o.fwd }}, OrderOpts{.prio = Enum::OrderPriority::{{ o.prio }}, .tag_hash = tag_hash, .dedup = Duration{dedup_window_sec}});
}
{%- endif %}
{%- endfor %}

} // namespace dota::orders

// Unit methods (SAM-134): thin CNPC wrappers over the helpers above
// (SubmitTagged transport), declared on CNPC in dota/entities.hpp.
// Ability orders (CastOn/CastAt) stay free functions only (K6).
namespace dota {
{%- for u in units %}
{%- if u.bare %}

inline void CNPC::{{ u.mname }}() const noexcept {
  orders::{{ u.ident }}(*this);
}
{%- endif %}

inline void CNPC::{{ u.mname }}({{ u.sig }}) const noexcept {
  orders::{{ u.ident }}({{ u.margs }}, opts);
}
{%- endfor %}

} // namespace dota

