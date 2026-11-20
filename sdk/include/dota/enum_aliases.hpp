#pragma once

// Hand-written whitelist for schema-enum aliases.
//
// Codegen emits every domain-useful engine enum under
// dota::schema_enum::<module>::<Enum> (see
// tools/schema_enum_aliases.suggested.txt for the full FQN list with
// binding reasons) but deliberately creates NO automatic `using`
// declarations inside dota::Enum: short aliases are a manual, review-gated
// decision. Add one line per approved alias, e.g.
//
//   namespace dota::Enum {
//   using DamageOptions = schema_enum::server::DamageOptions_t_Server;
//   }
//
// Already covered elsewhere (do NOT re-alias here):
//   DOTADamageFlag_t -> dota::DamageFlags (domain_ids.gen.hpp, explicit
//   values straight from the dump).

namespace dota {

// Intentionally empty: every alias below this line is hand-approved.
namespace Enum {}

} // namespace dota
