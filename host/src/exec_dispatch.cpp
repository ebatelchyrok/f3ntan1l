// SAM-195 (plan_v3 R-21/F-24/B2-9): host-owned executor dispatch.
//
// New-host hot path per executor is one verb call here (Game/Pool/Idle);
// InlineExec/ReplayExec never leave the plugin. No fallback chains remain
// on the plugin side: old hosts reject manifest-carrying plugins at load
// (DotaPluginAbiRequires), and the plugin version gates degrade the
// manifest-less corner to inline; sender combinators stay header-side for
// SAM-58/59 compat. Split byte-verbatim out of
// schema_bridge_abi_services.cpp: zero behavior change. Declarations live
// in schema_bridge_internal.hpp; the table binds them in the generated
// CoreApiTable path like every other Jobs verb.
#include "schema_bridge_internal.hpp"

namespace host_impl {

void Exec_EnqueueGame(void (*fn)(void *ctx), void *ctx, uint64_t owner_token) {
  if (!fn) return;
  if (owner_token != 0) {
    if (auto *env = host::ResolveCallerCoffEnv())
      env->owner_token.store(owner_token, std::memory_order_relaxed);
  }
  host::g_JobSystem.EnqueueMainTick(fn, ctx, owner_token);
}

void Exec_EnqueuePool(void (*fn)(void *ctx), void *ctx, uint64_t owner_token) {
  if (!fn) return;
  if (owner_token != 0) {
    if (auto *env = host::ResolveCallerCoffEnv())
      env->owner_token.store(owner_token, std::memory_order_relaxed);
  }
  // SAM-163 default (R-02): inherit the creator lane/subscription first; a
  // rejected admission falls back to EnqueueAsync — dispatch never drops.
  dota::JobsTaskDesc desc{};
  desc.fn = fn;
  desc.ctx = ctx;
  desc.owner_token = owner_token;
  desc.lane = ::dota::kInheritLane;
  if (host::g_JobSystem.Spawn(&desc) != 0) return;
  host::g_JobSystem.EnqueueAsync(fn, ctx, owner_token);
}

void Exec_EnqueueIdle(void (*fn)(void *ctx), void *ctx, uint64_t owner_token) {
  if (!fn) return;
  if (owner_token != 0) {
    if (auto *env = host::ResolveCallerCoffEnv())
      env->owner_token.store(owner_token, std::memory_order_relaxed);
  }
  // SAM-195 round 2: IdleExec (Background lane, E-cores) dispatches here so
  // the plugin image keeps one verb call instead of a LaneSubmit chain; a
  // rejected lane admission falls back to EnqueueAsync — never drops.
  dota::JobsTaskDesc desc{};
  desc.fn = fn;
  desc.ctx = ctx;
  desc.owner_token = owner_token;
  desc.lane = static_cast<uint8_t>(::dota::Lane::Background);
  if (host::g_JobSystem.LaneSubmit(
          static_cast<uint8_t>(::dota::Lane::Background), &desc) != 0)
    return;
  host::g_JobSystem.EnqueueAsync(fn, ctx, owner_token);
}

} // namespace host_impl
