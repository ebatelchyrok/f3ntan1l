#pragma once

// fn:: micro-STL — granular headers behind one facade.
//
// Tiers (SAM-39 / SDK-DESIGN-RU.md ch. 5.2–5.3; a module earns its own
// header when it is used by 2+ subsystems or would otherwise bloat a
// >500-line cluster; single-use helpers stay in their owner's detail::):
//   core:        crt, mem, option, result, span (ArrayView), fn (T0
//                re-export + Fn), defer, enum_flags (+ hash, bits,
//                stop_token — pre-existing standalone headers; mem/crt
//                are the unlisted foundation)
//   containers:  vec, flat_map, strbuf, ring_buffer, scratch_kv
//                (vec needs option; strbuf/scratch_kv need vec)
//   exec + math: fn/exec.hpp, fn/parallel.hpp, fn/task.hpp, fn/fixed.hpp,
//                fn/rand.hpp, ... (separate headers, depend on this
//                facade, never the other way round)
//
// Include this facade (as before) or any granular header directly: every
// granular header is self-contained (includes what it uses) and carries no
// new dependencies versus the split it came from. No C++
// exceptions, no RTTI, no CRT beyond the fn::CrtApi table — COFF-safe by
// construction, same as before the split.
//
// Known deviations from ch. 5.3 (tracked, not silent):
// - variant.hpp stays public: its only in-tree consumer today is the test
//   suite; exec does not use it yet. Moves into exec internals once the
//   sender model (ch. 6.2) consumes it.
// - str.hpp is not slimmed yet: Trim/Split/Join/JsonWriter are used only by
//   tests today; moving them to a host detail header needs a test->host
//   include edge that does not exist yet.
// - core_stl.hpp itself remains a full re-export until dota/ consumers
//   migrate to granular includes (gated by fn-budget-check below).
// - sleeper.hpp keeps its name (design lists time.hpp without specifying
//   contents); rename when time.hpp gets a defined payload.

#include "fn/fn.hpp"
#include "fn/vec.hpp"
#include "fn/flat_map.hpp"
#include "fn/strbuf.hpp"
#include "fn/sleeper.hpp"
#include "fn/ring_buffer.hpp"
#include "fn/scratch_kv.hpp"
#include "fn/variant.hpp"

namespace nx = ::fn;
