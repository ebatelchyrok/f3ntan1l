#pragma once

// SAM-196 [plan_v3 K-10, Y-22, Z-07 p.3]: transactional plugin reload.
//
// The host runs every reload as a six-step transaction (prepare -> compat
// check -> freeze on a tick boundary -> state/branch transfer -> switch ->
// rollback on any failure) and journals each step as CoreEvent::Reload.
// This header is the plugin side of that contract:
//
// - ReloadStep names the six steps (host and plugin share the values);
// - fn::Migrator (fn/migrate.hpp) versions state across schema changes;
// - StashStateVersioned/RestoreMigrated move reflectable state through the
//   existing Reload_StashState/TakeState verbs with a stored "@version"
//   record. Same version restores field-wise; a supported older version
//   runs its Migrator hop; anything else puts the blob back untouched so
//   the host can roll back to the old generation without loss.
// - DecideBranchFate carries the Z-07 owner decision: a branch whose payload
//   version the new code accepts is carried (re-anchored from the same base
//   epoch, which travels inside the stashed state); an incompatible branch
//   is recomputed from that base, never resumed blindly, and the reason is
//   journaled instead of failing silently.
//
// Unfinished tasks are NOT carried: step 3 cancels owner jobs cooperatively
// (they run to their nearest exit point) and subscriptions are re-registered
// by the new generation on load; actor mailboxes persist only when the
// plugin stashes them with StashStateVersioned.
//
// Invariants (AGENTS.md §2/§3/§5): no macros, no exceptions, no RTTI, no
// CRT/STL containers; fn::reflect only; COFF .obj-safe.

#include "dota/config.hpp"
#include "fn/migrate.hpp"

#include <cstdint>
#include <string_view>
#include <type_traits>

namespace dota::reload {

// The six K-10 transaction steps, in order. Values are journaled as the
// CoreEvent::Reload code, so they are append-only: never reorder.
enum class ReloadStep : uint8_t {
  Prepare = 0, // map the new image next to the old one, check imports
  Compat = 1,  // object audit + ABI/manifest compatibility, old untouched
  Freeze = 2,  // old plugin suspended on a tick boundary, jobs draining
  Transfer = 3, // state/branches move to the new generation (or recompute)
  Switch = 4,  // next tick runs the new image, old image unloaded
  Rollback = 5, // any step failed: old generation keeps working
};

// What: names one K-10 transaction step for logs and the overlay.
// Low-level: table lookup, no verbs.
// Cost: none at runtime (constexpr string_view data).
// Thread: any thread.
constexpr std::string_view ReloadStepName(ReloadStep s) noexcept {
  switch (s) {
  case ReloadStep::Prepare:
    return "prepare";
  case ReloadStep::Compat:
    return "compat";
  case ReloadStep::Freeze:
    return "freeze";
  case ReloadStep::Transfer:
    return "transfer";
  case ReloadStep::Switch:
    return "switch";
  case ReloadStep::Rollback:
    return "rollback";
  }
  return "?";
}

// Owner decision for one world branch at reload (plan_v3 Z-07 p.3).
enum class BranchFate : uint8_t {
  Carried,   // new version accepts the payload: re-anchor from the base epoch
  Recomputed // incompatible payload: recompute from the same base, not resume
};

// What: picks the Z-07 owner decision for a branch payload version.
// Low-level: integer compare, no verbs.
// Cost: none at runtime.
// Thread: any thread.
constexpr BranchFate DecideBranchFate(uint32_t saved_version,
                                       uint32_t current_version) noexcept {
  return saved_version == current_version ? BranchFate::Carried
                                          : BranchFate::Recomputed;
}

// Outcome of a versioned state restore. On every failure the stash blob is
// put back untouched, so the old generation can still take it on rollback.
struct StateRestore {
  enum Status : uint8_t {
    kRestored,     // same version, every field matched
    kMigrated,      // older version, Migrator hop applied
    kForeign,       // blob belongs to another plugin (put back)
    kNoRoute,       // stored version has no declared hop (put back)
    kFieldMismatch, // same version but a field changed type (put back, field set)
    kEmpty,        // stash empty
    kUnavailable,  // no host verbs or no host memory
    kCorrupt,      // blob fails to parse
  };
  Status status = kCorrupt;
  uint32_t from_version = 0;
  uint32_t to_version = 0;
  char field[128] = {}; // kFieldMismatch: dotted field path, else empty
};

namespace detail {
// "@version" record: stored schema version of the stashed state.
inline constexpr std::string_view kVersionRecordName = "@version";

// Strict field check: every stashed record the current layout can read must
// still match name+type+size; a missing record is a new defaulted field
// (compatible), a present record with a changed type is a mismatch whose
// dotted path lands in bad (K-10: rollback names the field, no zero-start).
template <typename T>
bool FieldsMatch(const T& obj, const config::Record* recs, size_t n,
                 char* path, size_t prefix, char* bad) noexcept {
  static_assert(::fn::Reflectable<T>);
  bool ok = true;
  ::fn::reflect::ForEachField(obj, [&](auto fname, const auto& field) {
    if (!ok)
      return;
    using F = std::remove_cvref_t<decltype(field)>;
    if (fname.size() > 6 &&
        fname.substr(fname.size() - 6) == std::string_view("_label"))
      return;
    size_t len = prefix;
    if (len > 0 && len + 1 < 128)
      path[len++] = '.';
    for (size_t i = 0; i < fname.size() && len + 1 < 128; ++i)
      path[len++] = fname[i];
    path[len] = '\0';
    const std::string_view full(path, len);
    if constexpr (::fn::Reflectable<F> && !config::IsConfigField<F> &&
                  !config::IsEntityHandle<F> && !std::is_arithmetic_v<F> &&
                  !std::is_enum_v<F> && !std::is_pointer_v<F> &&
                  !std::is_same_v<F, ::fn::StopToken>) {
      if (!FieldsMatch(field, recs, n, path, len, bad))
        ok = false;
    } else {
      const config::Record* r = config::FindRecord(recs, n, full);
      bool match = false;
      if constexpr (config::IsConfigField<F>) {
        using S = config::SnapshotT<F>;
        match = !r || (r->tag == ::fn::TypeTag<S>() && r->size == sizeof(S));
      } else if constexpr (config::IsEntityHandle<F>) {
        match = !r ||
                (r->tag == ::fn::TypeTag<Handle>() && r->size == sizeof(Handle));
      } else if constexpr (std::is_arithmetic_v<F> || std::is_enum_v<F>) {
        match = !r || (r->tag == ::fn::TypeTag<F>() && r->size == sizeof(F));
      } else {
        match = (r == nullptr); // pointers/stop-tokens never stash: present = changed
      }
      if (!match) {
        ok = false;
        if (bad) {
          size_t k = 0;
          for (; k < len && k + 1 < 128; ++k)
            bad[k] = path[k];
          bad[k] = '\0';
        }
      }
    }
  });
  return ok;
}

inline uint32_t LoadLe32(const uint8_t* p) noexcept {
  return static_cast<uint32_t>(p[0]) | (static_cast<uint32_t>(p[1]) << 8) |
         (static_cast<uint32_t>(p[2]) << 16) |
         (static_cast<uint32_t>(p[3]) << 24);
}
} // namespace detail

// What: stashes reflectable plugin state with its schema version.
// Low-level: config blob codec + Reload_StashState verb + Mem_Alloc/Free.
// Cost: two passes over the fields (dry count, then fill), one host alloc.
// Thread: game thread on the freeze step (before unload hands the blob over).
template <typename T>
bool StashStateVersioned(const T& obj, std::string_view plugin,
                         uint32_t version) noexcept {
  static_assert(::fn::Reflectable<T>);
  if (!::dota::detail::g_Api || !::dota::detail::g_Api->Reload_StashState ||
      !::dota::detail::g_Api->Mem_Alloc || !::dota::detail::g_Api->Mem_Free)
    return false;
  char path[128]{};
  config::Writer dry{};
  dry.PutHeader(0);
  dry.PutRecord(config::kPluginRecordName, dota::Hash(plugin), nullptr, 0);
  // Dry and fill passes must agree byte-for-byte: stage a dummy version.
  const uint32_t dry_version = 0;
  dry.PutRecord(detail::kVersionRecordName, ::fn::TypeTag<uint32_t>(),
                &dry_version, sizeof(dry_version));
  config::StashFields(obj, dry, path, 0, nullptr);
  config::Writer w{};
  w.out = static_cast<uint8_t*>(::dota::detail::g_Api->Mem_Alloc(dry.n, 1));
  if (!w.out)
    return false;
  w.PutHeader(dry.records);
  w.PutRecord(config::kPluginRecordName, dota::Hash(plugin), nullptr, 0);
  w.PutRecord(detail::kVersionRecordName, ::fn::TypeTag<uint32_t>(), &version,
              sizeof(version));
  config::StashFields(obj, w, path, 0, "stash");
  ::dota::detail::g_Api->Reload_StashState(w.out, w.n);
  ::dota::detail::g_Api->Mem_Free(w.out);
  return true;
}

namespace detail {
// One declared hop: the blob holds FromV bytes, the live state is kCurV.
template <typename T, uint32_t kCurV, uint32_t kFromV>
StateRestore Hop(T& to, const config::Record* recs, size_t n,
                 StateRestore rep) noexcept {
  using M = ::fn::Migrator<T, kFromV, kCurV>;
  using From = typename M::From;
  static_assert(::fn::Reflectable<From>,
                "[SAM196] Migrator::From must be a reflectable aggregate: "
                "declare `using From = <stored layout>;` in the specialization.");
  From stored{};
  char path[128]{};
  config::RestoreFields(stored, recs, n, path, 0, "reload-migrate");
  config::LogDropped(stored, recs, n, "reload-migrate");
  M::Apply(stored, to);
  rep.status = StateRestore::kMigrated;
  return rep;
}
} // namespace detail

// What: restores versioned plugin state, migrating or refusing with a reason.
// Low-level: Reload_TakeState (+StashState to put back) + reflect codec.
// Cost: one blob parse + one field pass; one host alloc, freed before return.
// Thread: game thread on the transfer step (new generation, before first tick).
template <typename T, uint32_t kCurV, uint32_t... kFromVs>
StateRestore RestoreMigrated(T& to, std::string_view plugin) noexcept {
  static_assert(::fn::Reflectable<T>);
  StateRestore rep{};
  rep.to_version = kCurV;
  if (!::dota::detail::g_Api || !::dota::detail::g_Api->Reload_TakeState ||
      !::dota::detail::g_Api->Reload_StashState || !::dota::detail::g_Api->Mem_Alloc ||
      !::dota::detail::g_Api->Mem_Free) {
    rep.status = StateRestore::kUnavailable;
    return rep;
  }
  const size_t need = ::dota::detail::g_Api->Reload_TakeState(nullptr, 0);
  if (!need || need > config::kStashCap) {
    rep.status = StateRestore::kEmpty;
    return rep;
  }
  uint8_t* buf = static_cast<uint8_t*>(::dota::detail::g_Api->Mem_Alloc(need, 1));
  if (!buf) {
    rep.status = StateRestore::kUnavailable;
    return rep;
  }
  const size_t got = ::dota::detail::g_Api->Reload_TakeState(buf, need);
  config::Record recs[config::kMaxRecords]{};
  size_t n = config::ParseBlob(buf, got, recs, config::kMaxRecords);
  if (!n) {
    ::dota::detail::g_Api->Mem_Free(buf);
    rep.status = StateRestore::kCorrupt;
    return rep;
  }
  const bool own = recs[0].name == config::kPluginRecordName &&
                   recs[0].tag == dota::Hash(plugin) && recs[0].size == 0;
  if (!own) {
    ::dota::detail::g_Api->Reload_StashState(buf, got);
    ::dota::detail::g_Api->Mem_Free(buf);
    rep.status = StateRestore::kForeign;
    return rep;
  }
  // Read the stored version first: the compaction below discards the
  // "@version" record from the field set (it is metadata, and LogDropped
  // must not report it as a removed field).
  uint32_t from = 0;
  if (const config::Record* vr =
          config::FindRecord(recs + 1, n - 1, detail::kVersionRecordName);
      vr && vr->tag == ::fn::TypeTag<uint32_t>() && vr->size == 4)
    from = detail::LoadLe32(vr->data);
  rep.from_version = from;
  size_t m = n - 1;
  for (size_t i = 0; i < m; ++i) {
    if (recs[i + 1].name == detail::kVersionRecordName) {
      recs[i + 1] = recs[m];
      --m;
      break;
    }
  }
  const config::Record* fields = recs + 1;
  if (from == kCurV) {
    char path[128]{};
    char bad[128]{};
    if (!detail::FieldsMatch(to, fields, m, path, 0, bad)) {
      ::dota::detail::g_Api->Reload_StashState(buf, got);
      ::dota::detail::g_Api->Mem_Free(buf);
      rep.status = StateRestore::kFieldMismatch;
      for (size_t k = 0; k < sizeof(rep.field); ++k) {
        rep.field[k] = bad[k];
        if (!bad[k])
          break;
      }
      return rep;
    }
    char path2[128]{};
    config::RestoreFields(to, fields, m, path2, 0, "reload");
    config::LogDropped(to, fields, m, "reload");
    ::dota::detail::g_Api->Mem_Free(buf);
    rep.status = StateRestore::kRestored;
    return rep;
  }
  bool done = false;
  StateRestore out = rep;
  out.status = StateRestore::kNoRoute;
  if constexpr (sizeof...(kFromVs) > 0) {
    ((from == kFromVs &&
      (out = detail::Hop<T, kCurV, kFromVs>(to, fields, m, rep),
       done = true)) ||
     ...);
  }
  if (!done)
    ::dota::detail::g_Api->Reload_StashState(buf, got);
  ::dota::detail::g_Api->Mem_Free(buf);
  return out;
}

} // namespace dota::reload
