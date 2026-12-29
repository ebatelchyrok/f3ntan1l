#include "schema_bridge_internal.hpp"

#include "coff_env.hpp"
#include "dota/detail/bridge_def.hpp"
#include "unsafe_ops.hpp"

// SAM-206: вербы dota::raw (capability kCapRaw). Здесь только владелец
// (module_id плагина через ResolveCallerCoffEnv) и учёт хуков; сама работа —
// в host/unsafe/unsafe_ops.cpp (C++23: safetyhook, PolyHook, libhat). Доступ уже
// отфильтрован BuildModuleApiCopy: без kCapRaw (и без объявления в манифесте
// DotaPluginCaps) указатели на эти вербы в таблице модуля равны nullptr.

namespace host_impl {
namespace {

uint64_t OwnerId() noexcept {
  const auto *env = host::ResolveCallerCoffEnv();
  return env ? env->module_id : 0;
}

} // namespace

bool Mem_ReadGuarded(uint64_t addr, void *out, size_t n,
                     std::string_view reason, dota::UnsafeFault *fault) {
  NoteWorkerThreadMutation("Mem_ReadGuarded", dota::abi::ApiVerbLevel::Raw);
  return host::unsafe_ops::ReadGuarded(OwnerId(), addr, out, n, reason, fault);
}

bool Mem_WriteGuarded(uint64_t addr, const void *in, size_t n,
                      std::string_view reason, dota::UnsafeFault *fault) {
  NoteWorkerThreadMutation("Mem_WriteGuarded", dota::abi::ApiVerbLevel::Raw);
  return host::unsafe_ops::WriteGuarded(OwnerId(), addr, in, n, reason, fault);
}

bool Unsafe_Guard(void (*thunk)(void *ctx), void *ctx, uint64_t addr_hint,
                  std::string_view reason, dota::UnsafeFault *fault) {
  NoteWorkerThreadMutation("Unsafe_Guard", dota::abi::ApiVerbLevel::Raw);
  return host::unsafe_ops::Guard(OwnerId(), thunk, ctx, addr_hint, reason,
                                 fault);
}

bool Pattern_Resolve(dota::Hash32 module_hash, std::string_view signature,
                     uint32_t flags, std::string_view reason,
                     dota::UnsafePatternResult *out,
                     dota::UnsafeFault *fault) {
  NoteWorkerThreadMutation("Pattern_Resolve", dota::abi::ApiVerbLevel::Raw);
  return host::unsafe_ops::ResolvePattern(OwnerId(), module_hash, signature,
                                          flags, reason, out, fault);
}

bool Module_Info(dota::Hash32 module_hash, std::string_view reason,
                 dota::UnsafeModuleInfo *out) {
  NoteWorkerThreadMutation("Module_Info", dota::abi::ApiVerbLevel::Raw);
  return host::unsafe_ops::ModuleInfo(OwnerId(), module_hash, reason, out);
}

uint64_t Detour_Install(uint64_t target, void *destination,
                        void **out_original, std::string_view reason,
                        dota::UnsafeFault *fault) {
  NoteWorkerThreadMutation("Detour_Install", dota::abi::ApiVerbLevel::Raw);
  const uint64_t id = host::unsafe_ops::InstallDetour(
      OwnerId(), target, destination, out_original, reason, fault);
  if (id != 0) {
    if (auto *env = host::ResolveCallerCoffEnv())
      host::TrackUnsafeHook(env, id);
  }
  return id;
}

bool Detour_Remove(uint64_t id) {
  // Teardown runs on the unloading thread (not necessarily game), so it must
  // not trip the worker-thread anomaly; the import cap gate still applies.
  NoteWorkerThreadMutation("Detour_Remove", dota::abi::ApiVerbLevel::Any);
  return host::unsafe_ops::RemoveHook(id);
}

uint64_t VmtHook_Install(uint64_t object, uint32_t slot, void *destination,
                         void **out_original, std::string_view reason,
                         dota::UnsafeFault *fault) {
  NoteWorkerThreadMutation("VmtHook_Install", dota::abi::ApiVerbLevel::Raw);
  const uint64_t id = host::unsafe_ops::InstallVmtHook(
      OwnerId(), object, slot, destination, out_original, reason, fault);
  if (id != 0) {
    if (auto *env = host::ResolveCallerCoffEnv())
      host::TrackUnsafeHook(env, id);
  }
  return id;
}

bool VmtHook_Remove(uint64_t id) {
  // Teardown runs on the unloading thread (not necessarily game), so it must
  // not trip the worker-thread anomaly; the import cap gate still applies.
  NoteWorkerThreadMutation("VmtHook_Remove", dota::abi::ApiVerbLevel::Any);
  return host::unsafe_ops::RemoveHook(id);
}

size_t Unsafe_LedgerCount() {
  // SAM-164 round-1: read-only observer, callable from any thread (cap gate
  // at import still applies); must not trip the worker-thread anomaly.
  NoteWorkerThreadMutation("Unsafe_LedgerCount", dota::abi::ApiVerbLevel::Any);
  return host::unsafe_ops::LedgerCount();
}

bool Unsafe_LedgerAt(size_t index, dota::UnsafeLedgerEntry *out) {
  // SAM-164 round-1: read-only observer, callable from any thread (cap gate
  // at import still applies); must not trip the worker-thread anomaly.
  NoteWorkerThreadMutation("Unsafe_LedgerAt", dota::abi::ApiVerbLevel::Any);
  return host::unsafe_ops::LedgerAt(index, out);
}

} // namespace host_impl
