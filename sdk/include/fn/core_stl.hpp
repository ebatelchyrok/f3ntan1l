#pragma once

// fn:: compatibility umbrella (legacy entry point, SAM-61).
//
// New code includes granular headers directly — one concept per header
// (fn/option.hpp, fn/result.hpp, fn/span.hpp, ...); this umbrella exists
// only for the dota/ consumers that have not migrated yet and is NOT
// extended with new re-exports. No C++ exceptions, no RTTI, no CRT beyond
// the fn::CrtApi table — COFF-safe by construction.
//
// Tier rule (SAM-61, enforced by `just fn-budget-check`): a granular header
// includes only its own tier or a lower one (T0 core < T1 containers+algo <
// T2 exec+math; fn/crt.hpp + fn/mem.hpp are foundation, always allowed).
// Umbrellas that pull more than one tier are banned; this file is the only
// grandfathered one (see docs/fn_runtime.md); dota/omni.hpp is granular
// since SAM-61 round 1 (rest stays for non-migrated dota/ headers).
//
// Known deviations from ch. 5.3 (tracked, not silent):
// - variant.hpp stays public: its only in-tree consumers today are the test
//   suite and the test plugin; exec does not use it yet. Moves into exec
//   internals once the sender model (ch. 6.2) consumes it.
// - str.hpp is not slimmed yet: Split/Join/JsonWriter are used only by
//   tests today; moving them to a host detail header needs a test->host
//   include edge that does not exist yet.
// - sleeper.hpp keeps its name (design lists time.hpp for the T0 slot);
//   fn/time.hpp now holds the Deadline payload, Sleeper stays as the
//   game-time cooldown gate next to it.

#include "fn/fn.hpp"
#include "fn/vec.hpp"
#include "fn/flat_map.hpp"
#include "fn/strbuf.hpp"
#include "fn/sleeper.hpp"
#include "fn/ring_buffer.hpp"
#include "fn/scratch_kv.hpp"
#include "fn/variant.hpp"

namespace nx = ::fn;
