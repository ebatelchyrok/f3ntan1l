#pragma once

#include "dota/arena_soa.hpp"
#include "dota/async.hpp"
#include "dota/automation.hpp"
#include "dota/awareness.hpp"
#include "dota/build.hpp"
#include "dota/channel_state.hpp"
#include "dota/clash.hpp"
#include "dota/combat.hpp"
#include "dota/combo.hpp"
#include "dota/context.hpp"
#include "dota/core_entities.hpp"
#include "dota/core_objects.hpp"
#include "dota/damage.hpp"
#include "dota/detail/runtime_bind.hpp"
#include "dota/dx.hpp"
#include "dota/engine_io.hpp"
#include "dota/entity_map.hpp"
#include "dota/events.hpp"
#include "dota/live.hpp"
#include "dota/low.hpp"
#include "dota/value_kinds.hpp"
#include "dota/farm.hpp"
#include "dota/generated/abilities.gen.hpp"
#include "dota/generated/buffs.gen.hpp"
#include "dota/generated/engine_interfaces.gen.hpp"
#include "dota/generated/heroes/all_heroes.gen.hpp"
#include "dota/generated/items.gen.hpp"
#include "dota/item_aliases.hpp"
#include "dota/enum_strings.hpp"
#include "dota/generated/game_event_fire.gen.hpp"
// SAM-136: omni is the pay-for-everything entry point, so the host-canonical
// tables stay directly visible here (thin headers read them via host verbs).
#include "dota/generated/game_database.gen.hpp"
#include "dota/generated/globals.gen.hpp"
// SAM-136: full schema umbrella lives here (omni = full API, unchanged).
// Thin headers take only the shards they instantiate (see entities.hpp).
#include "dota/generated/schema_fields.gen.hpp"
// SAM-136 drift guard: dota/entities.hpp mirrors this BLOB hash as a literal
// so bridge TUs skip the blob registry; a regen that renames the field must
// fail here (and in tests/gen_self/thin_blob_hash.cpp, which covers the thin
// path without omni.hpp), not silently read the wrong overlay in CurrentOrder().
static_assert(dota::schema::blob::m_CurrentQueuedOrder == 0xD6EBD48Du,
              "SAM-136: blob hash drifted, update the CurrentOrder() literal in dota/entities.hpp");
#include "dota/hero_pack.hpp"
#include "dota/map_data.hpp"
#include "dota/map_index.hpp"
#include "dota/par_query.hpp"
#include "dota/phase.hpp"
#include "dota/plugin.hpp"
#if __has_include("dota/generated/loc_tokens.gen.hpp")
#include "dota/generated/loc_tokens.gen.hpp"
#endif
#include "dota/generated/protobuf_fields.gen.hpp"
#include "dota/generated/units_buildings.gen.hpp"
#include "dota/hud_ui.hpp"
#include "dota/human.hpp"
#include "dota/map_aware.hpp"
#include "dota/match_objects.hpp"
#include "dota/menu_and_callbacks.hpp"
#include "dota/scoped_subs.hpp"
#include "dota/on.hpp"
#include "dota/orders.hpp"
#include "dota/play.hpp"
#include "dota/player_economy.hpp"
#include "dota/pred.hpp"
#include "dota/pipe.hpp"
#include "dota/prediction.hpp"
#include "dota/registries.hpp"
#include "dota/reliability.hpp"
#include "dota/rx.hpp"
#include "dota/save_select.hpp"
#include "dota/sdk.hpp"
#include "dota/sim.hpp"
#include "dota/sim_search.hpp"
#include "dota/simd_soa.hpp"
#include "dota/snapshot.hpp"
#include "dota/shapes.hpp"
#include "dota/spaces.hpp"
#include "dota/tactical_intelligence.hpp"
#include "dota/targeting.hpp"
#include "dota/tags.hpp"
#include "dota/threat.hpp"
#include "dota/ui_canvas.hpp"
#include "dota/ui_overlay.hpp"
#include "dota/units.hpp"
#include "dota/vscript_global.hpp"
#include "dota/world_objects.hpp"
#include "fn/span.hpp"
#include "fn/exec.hpp"
#include "fn/algo.hpp"
#include "fn/bitset.hpp"
#include "fn/fixed.hpp"
#include "fn/rand.hpp"
#include "fn/scratch.hpp"
#include "fn/str.hpp"
#include "fn/parallel.hpp"
#include "fn/speculate.hpp"
#include "fn/stop_token.hpp"
#include "fn/task.hpp"
// Granular fn/ surface (SAM-61): the exact former core_stl.hpp umbrella
// content, listed explicitly — no umbrella edge (umbrellas removed in
// round 1 and deleted in the SAM-61 follow-up: fn/core_stl.hpp,
// nx/core_stl.hpp and fn/ext.hpp no longer exist).
// dota/omni.hpp stays a dota-level convenience aggregate, enforced by
// fn-budget-check (umbrella-include ban plus tier closure).
// fn/temporal.hpp merged from origin/dev (SAM-75); no nx/core_stl.hpp edge —
// its content is already covered by the granular list above.
#include "fn/fn.hpp"
#include "fn/vec.hpp"
#include "fn/flat_map.hpp"
#include "fn/strbuf.hpp"
#include "fn/slot_map.hpp"
#include "fn/small_string.hpp"
#include "fn/format.hpp"
#include "fn/lru_cache.hpp"
#include "fn/sleeper.hpp"
#include "fn/ring_buffer.hpp"
#include "fn/scratch_kv.hpp"
#include "fn/signal.hpp"
#include "fn/variant.hpp"
#include "fn/match.hpp"
#include "fn/math.hpp"
#include "fn/persist.hpp"
#include "fn/reflect.hpp"
#include "fn/time.hpp"
#include "fn/temporal.hpp"
#include "fn/views.hpp"
#include "sdk/foundation.hpp"

// NOTE: the backward-compat alias `namespace nx = ::fn` (AGENTS.md) lives in
// dota/entities.hpp — the common root of all nx:: users — so it precedes
// every use even for direct includes bypassing this aggregate.
