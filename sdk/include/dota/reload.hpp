#pragma once

// SAM-196 [plan_v3 K-10, Y-22, Z-07 p.3]: transactional plugin reload.
//
// The host runs every reload as a six-step transaction and journals each
// step as CoreEvent::Reload: prepare (read the new bytes) -> compat (parse,
// audit, plus a staging map/entry/manifest probe of the new image next to
// the still-live old generation — no entry call, no stash, no publish) ->
// freeze on a tick boundary (old suspended, owner jobs drained) -> transfer
// (old teardown stashed, new boot consumed the stash) -> switch (commit,
// journaled when the new generation promotes to Running; its first tick
// runs order-muted) -> trial (the muted tick completed) -> rollback (any
// failure: pre-unload the old generation is untouched; post-unload it
// reboots in place from its kept image with the snapshotted blob; the slot
// is never erased). Entry-call/ABI-version/OnLoad boot faults surface after
// the staging probe and roll back the same way. This header is the plugin
// side of that contract:
//
// - ReloadStep names the steps (host and plugin share the values, append-only);
// - fn::Migrator (fn/migrate.hpp) versions state across schema changes;
// - StashStateVersioned/RestoreMigrated move reflectable state through the
//   existing Reload_StashState/TakeState verbs with a stored "@version"
//   record. Same version restores field-wise (renames ride RenamedFrom
//   markers, K-14); a supported older version runs its declared Migrator
//   hop, or a chain of consecutive Migrator<T, k, k+1> links; anything else
//   puts the blob back untouched so the host can roll back to the old
//   generation without loss.
// - A class opts into the versioned path by declaring
//   `static constexpr uint32_t kStateVersion` (plus an optional
//   `static constexpr uint32_t kStateFrom[]` listing every supported older
//   version). Without it the legacy best-effort restore runs, exactly as
//   before. A chain link validates its From against the previous link's
//   output (feed-forward), so every intermediate From must stay
//   name/tag-compatible with what the previous Apply produces — in practice
//   renames (via RenamedFrom markers) and added fields; anything else fails
//   safe (blob put back for the host rollback), never half-migrated.
// - DecideBranchFate/CheckBranchCarry/CarryBranch carry the Z-07 owner
//   decision: a branch whose payload version the new code accepts is carried
//   (re-anchored from the same base epoch, which travels inside the stashed
//   state as a BranchAnchor); an incompatible branch is refused with a reason
//   and recomputed from that base, never resumed blindly, and the reason is
//   journaled through the host log. kBranchFormatVersion names the payload
//   schema (BranchAnchor) the current code accepts; it is compared against
//   BranchAnchor::version, NOT against the state schema version kStateVersion.
//   CarryStashedBranches walks every BranchAnchor stored in the state and
//   carries it against kBranchFormatVersion; WireReloadedState and
//   WireScriptReload call it on the load path (the accepted count lands in
//   ReloadInfo::branches_carried), so CarryBranch is production code, not a
//   journaling helper without callers.
// - OnReload is the K-10 hook: after the state is wired the framework calls
//   `T::OnReload(InitCtx&, const ReloadInfo&)` when the plugin declares it,
//   with the stored version and the restore outcome, so the plugin — not the
//   framework — resumes checkpoints, re-anchors branches and recomputes what
//   the new version cannot accept.
// - WireReloadedState IS the Plugin<T> load path: detail::RegisterPluginImpl
//   calls it from the entry wire (versioned-or-legacy restore,
//   persisted-config fallback, menu, branch carry, OnReload hook).
//   WireScriptReload is the DOTA_SCRIPT counterpart (restore, branch carry
//   and hook, no menu: scripts never had one). StashReloadedState is the
//   matching unload path: the framework OnUnload stashes versioned when the
//   class declares kStateVersion, legacy otherwise, so the blob the new
//   generation restores always carries the schema it claims.
//
// Coroutine FRAMES are not carried: a frame holds resume addresses into the
// old image, so resuming it after the swap would jump into freed memory.
// What crosses the reload is the CHECKPOINT — await step, branch anchor,
// search cursor — stashed above and resumed by the new generation in
// OnReload, which starts a NEW coroutine from the carried checkpoint (the
// old frame is never resumed). Per K-10 step 2 the freeze cancels owner
// tasks cooperatively (they run to their nearest exit point). Coroutine
// checkpoints, actor mailboxes and search progress persist only when the
// plugin stashes them.
//
// Invariants (AGENTS.md §2/§3/§5): no macros, no exceptions, no RTTI, no
// CRT/STL containers; fn::reflect only; COFF .obj-safe.

#include "dota/config.hpp"
#include "fn/migrate.hpp"

#include <cstdint>
#include <string_view>
#include <type_traits>

// Single-line forward declaration (the api_docs.py shape from
// dota/value_kinds.hpp): the hook names InitCtx by reference only, so the
// definition (dota/context.hpp) is needed solely where the hook fires.
namespace dota { namespace ctx { struct InitCtx; } }

namespace dota::reload {

// The K-10 transaction steps, in order. Values are journaled as the
// CoreEvent::Reload code, so they are append-only: never reorder, only add.
enum class ReloadStep : uint8_t {
  Prepare = 0, // read the new image bytes; old generation untouched
  Compat = 1, // parse + audit + staging map/entry/ABI probe of the new image
              // next to the still-live old generation (no OnLoad, no publish)
  Freeze = 2, // old plugin suspended on a tick boundary, jobs draining
  Transfer = 3, // old teardown stashed, new boot consumed the stash
                // (incompatible branches recompute from the carried base)
  Switch = 4, // commit: old image freed, new generation published and
               // promoted; its first tick runs with order verbs muted
  Rollback = 5, // pre-commit failure: old generation rebooted in place from
                // its kept image, stash blob restored, keeps working
  Trial = 6, // the order-muted first tick completed (K-10 §4)
};

// What: names one K-10 transaction step for logs and the overlay.
// Low-level: table lookup, no verbs.
// Cost: none at runtime (constexpr string_view data).
// Thread: any thread.
// Unit: —
// Thread level: Any
// Phase: —
// Price: none at runtime (constexpr string_view data).
// Source: —
// Since: —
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
  case ReloadStep::Trial:
    return "trial";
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
// Unit: —
// Thread level: Any
// Phase: —
// Price: none at runtime.
// Source: —
// Since: —
constexpr BranchFate DecideBranchFate(uint32_t saved_version,
                                       uint32_t current_version) noexcept {
  return saved_version == current_version ? BranchFate::Carried
                                          : BranchFate::Recomputed;
}

// What: версия формата полезной нагрузки ветви (W-16, SAM-234): схема
// BranchAnchor, которую принимает текущий код. Несовпадение — отказ
// в переносе с понятной причиной (см. CheckBranchCarry): ветвь не теряется
// молча, а пересчитывается с той же основы.
// Low-level: константа, ни во что не lowers.
// Cost: ноль; без аллокаций и локов.
// Thread: any.
inline constexpr uint32_t kBranchFormatVersion = 1u;

// What: итог проверки переноса ветви: решение владельца и понятная причина
// (статический литерал; версии saved/current CarryBranch дописывает в лог).
// Low-level: plain data, ни во что не lowers.
// Cost: ноль; без аллокаций и локов.
// Thread: any.
struct BranchCarryReport {
  BranchFate fate;
  const char* why;
};

// What: проверяет перенос ветви и называет причину (W-16): совпала версия —
// перенос с привязкой к основе; нет — отказ с причиной и пересчёт с той же
// основы, никогда не вслепую. Чистые данные без лога — тестируемое ядро,
// журнал ведёт CarryBranch.
// Low-level: сравнение версий, вербов нет.
// Cost: ноль; без аллокаций и локов.
// Thread: any.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — ноль; без аллокаций и локов.
// Source: —
// Since: —
constexpr BranchCarryReport CheckBranchCarry(uint32_t saved_version,
                                             uint32_t current_version) noexcept {
  if (saved_version == current_version)
    return BranchCarryReport{BranchFate::Carried,
                             "branch carried, re-anchor from base epoch"};
  return BranchCarryReport{
      BranchFate::Recomputed,
      "branch refused: payload version mismatch, recompute from base epoch, "
      "never resume blindly"};
}

// What: the reload-crossing half of a world branch or unfinished search.
// Low-level: plain value type, no verbs; stash it inside the plugin state.
// Cost: none beyond the stash of two scalars.
// Thread: any thread.
// The base epoch pins the shared read-only base the payload was derived
// from (plan_v3 §W-16: one base per tick, branches never copy the world);
// version is the payload schema the new code accepts or recomputes.
struct BranchAnchor {
  uint64_t base_epoch = 0;
  uint32_t version = 0;
};

// What: carries one branch/search anchor across the reload and journals why.
// Low-level: CheckBranchCarry plus one host log line, no other verbs.
// Cost: one log write on the reload path.
// Thread: game thread on the transfer step (new generation, before first tick).
// A carried anchor must be re-anchored from its base epoch, never resumed
// blindly; a recomputed one restarts from the same base (Z-07 p.3).
// Unit: —
// Thread level: Game
// Phase: game thread on the transfer step (new generation, before first tick). A carried anchor must be re-anchored from its base epoch, never resumed blindly; a recomputed one restarts from the same base (Z-07 p.3).
// Price: one log write on the reload path.
// Source: —
// Since: —
inline BranchFate CarryBranch(const BranchAnchor& saved,
                              uint32_t current_version,
                              std::string_view label) noexcept {
  const BranchCarryReport rep = CheckBranchCarry(saved.version, current_version);
  char suffixed[160]{};
  suffixed[0] = ':';
  suffixed[1] = ' ';
  size_t n = 2u;
  auto append = [&](const char* s) {
    for (; *s != '\0' && n + 1u < sizeof(suffixed); ++s)
      suffixed[n++] = *s;
  };
  auto append_u32 = [&](uint32_t v) {
    char digits[10]{};
    size_t dn = 0u;
    do {
      digits[dn++] = static_cast<char>('0' + (v % 10u));
      v /= 10u;
    } while (v != 0u);
    while (dn > 0u && n + 1u < sizeof(suffixed))
      suffixed[n++] = digits[--dn];
  };
  append(rep.why);
  append(" (saved=");
  append_u32(saved.version);
  append(", current=");
  append_u32(current_version);
  append(")");
  suffixed[n] = '\0';
  config::EmitLog(rep.fate == BranchFate::Carried ? 0 : 1, "reload", label, suffixed);
  return rep.fate;
}

namespace detail {
// Recursive anchor walk: mirrors the FieldsMatch classification, but a
// BranchAnchor is a leaf (carried), never a struct to recurse into.
template <typename T>
uint32_t CarryAnchorsImpl(const T& obj, uint32_t current,
                          const char* plugin, size_t plugin_len, char* path,
                          size_t prefix) noexcept {
  static_assert(::fn::Reflectable<T>);
  uint32_t carried = 0;
  ::fn::reflect::ForEachField(obj, [&](auto fname, const auto& field) {
    using F = std::remove_cvref_t<decltype(field)>;
    if (fname.size() > 6 &&
        fname.substr(fname.size() - 6) == std::string_view("_label"))
      return;
    if constexpr (::fn::settings::IsRenameMarker<F>::value)
      return;
    if constexpr (std::is_same_v<F, BranchAnchor>) {
      size_t len = prefix;
      if (len > 0 && len + 1 < 192)
        path[len++] = '.';
      for (size_t i = 0; i < fname.size() && len + 1 < 192; ++i)
        path[len++] = fname[i];
      path[len] = '\0';
      char label[192]{};
      size_t L = 0;
      for (; L < plugin_len && L + 1 < sizeof(label); ++L)
        label[L] = plugin[L];
      if (L > 0 && L + 1 < sizeof(label))
        label[L++] = ':';
      for (size_t i = 0; i < len && L + 1 < sizeof(label); ++i)
        label[L++] = path[i];
      label[L] = '\0';
      if (CarryBranch(field, current, std::string_view(label, L)) ==
          BranchFate::Carried)
        ++carried;
    } else if constexpr (::fn::Reflectable<F> && !config::IsConfigField<F> &&
                         !config::IsEntityHandle<F> &&
                         !std::is_arithmetic_v<F> && !std::is_enum_v<F> &&
                         !std::is_pointer_v<F> &&
                         !std::is_same_v<F, ::fn::StopToken>) {
      size_t len = prefix;
      if (len > 0 && len + 1 < 192)
        path[len++] = '.';
      for (size_t i = 0; i < fname.size() && len + 1 < 192; ++i)
        path[len++] = fname[i];
      path[len] = '\0';
      carried += CarryAnchorsImpl(field, current, plugin, plugin_len, path, len);
    }
  });
  return carried;
}
} // namespace detail

// What: carries every BranchAnchor stored in the restored state, journaling
// why (production caller of CarryBranch on the load path).
// Low-level: one reflect walk, one host log line per anchor, no other verbs.
// Cost: O(fields); no allocations.
// Thread: load path only (new generation, before the first tick).
// Limit: the walk constant-evaluates a T instance for field names, so T
// must not hold fn::Vec/fn::InplaceVec members (MSVC C3615) — keep queues
// out of the carried state or stash them by hand.
// current_version is the payload format the new code accepts — pass
// kBranchFormatVersion, not the restored state schema version: schema
// migration and branch payload format are independent axes. Anchors whose
// BranchAnchor::version matches are carried (re-anchor from the base epoch,
// never resume); others recompute from the same base (Z-07 p.3). Returns the
// carried count (recomputed anchors return Recomputed, not carried).
// Unit: —
// Thread level: Any
// Phase: load path only (new generation, before the first tick).
// Price: Cheap — O(fields); no allocations.
// Source: —
// Since: —
template <typename T>
uint32_t CarryStashedBranches(const T& state, uint32_t current_version,
                              std::string_view plugin) noexcept {
  static_assert(::fn::Reflectable<T>);
  if (plugin.size() > 96)
    plugin = plugin.substr(0, 96);
  char path[192]{};
  return detail::CarryAnchorsImpl(state, current_version, plugin.data(),
                                  plugin.size(), path, 0);
}

// Outcome of a versioned state restore. On every failure the stash blob is
// put back untouched, so the old generation can still take it on rollback.
// `to` is valid only on kRestored/kMigrated; otherwise it is untouched
// (same-version and direct paths) or must be discarded (broken chain).
struct StateRestore {
  enum Status : uint8_t {
    kRestored,     // same version, every field matched
    kMigrated,     // older version, Migrator hop or chain applied
    kForeign,      // blob belongs to another plugin (put back)
    kNoRoute,      // stored version has no declared hop (put back)
    kFieldMismatch, // a field changed type or is missing for a hop (put back, field set)
    kEmpty,        // stash empty
    kUnavailable,  // no host verbs or no host memory
    kCorrupt,      // blob fails to parse (put back)
  };
  Status status = kCorrupt;
  uint32_t from_version = 0;
  uint32_t to_version = 0;
  char field[128] = {}; // kFieldMismatch: dotted field path, else empty
};

// What: the K-10 OnReload hook payload: stored state version, outcome and
// the number of BranchAnchor fields carried against kBranchFormatVersion.
// Low-level: plain value type, no verbs.
// Cost: none.
// Thread: load path only (the hook fires once per load).
// from_version 0 means an unversioned legacy blob (or an empty stash);
// to_version 0 means the class declares no kStateVersion.
struct ReloadInfo {
  uint32_t from_version = 0;
  uint32_t to_version = 0;
  StateRestore::Status status = StateRestore::kEmpty;
  char field[128] = {}; // kFieldMismatch: dotted field path, else empty
  uint32_t branches_carried = 0; // anchors accepted by CarryStashedBranches
};

// What: the class opts into versioned reload with this schema version.
// Low-level: pure concept, no verbs.
// Cost: compile time only.
// Thread: any.
template <typename T>
concept HasStateVersion = requires {
  { T::kStateVersion } -> std::convertible_to<uint32_t>;
};

// What: the class lists every supported older schema version (in any order).
// Low-level: pure concept, no verbs.
// Cost: compile time only.
// Thread: any.
template <typename T>
concept HasStateFrom = requires { T::kStateFrom; };

// What: the class wants the K-10 hook after state wiring.
// Low-level: pure concept, no verbs.
// Cost: compile time only.
// Thread: any.
template <typename T>
concept HasOnReload = requires(T* t, ::dota::ctx::InitCtx& i,
                               const ReloadInfo& r) {
  t->OnReload(i, r);
};

namespace detail {
// "@version" record: stored schema version of the stashed state.
inline constexpr std::string_view kVersionRecordName = "@version";

// What: one declared hop is usable (stored layout differs, or same layout
// explicitly marked with kDeclared).
// Low-level: pure type trait, no verbs.
// Cost: compile time only.
// Thread: any.
template <typename T, uint32_t kFromV, uint32_t kToV>
constexpr bool HopDeclared() noexcept {
  using M = ::fn::Migrator<T, kFromV, kToV>;
  if constexpr (!std::is_same_v<typename M::From, T>)
    return true;
  else
    return M::kDeclared;
}

// Strict field check: every stashable record the current layout can read must
// still match name+type+size; a missing record is a new defaulted field
// (compatible), a present record with a changed type is a mismatch whose
// dotted path lands in bad (K-10: rollback names the field, no zero-start).
// RenamedFrom markers (K-14) fall back to the old name before reporting.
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
    if constexpr (::fn::settings::IsRenameMarker<F>::value)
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
      const config::Record* r =
          config::FindRecordAliased(obj, recs, n, full, fname, prefix);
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

// Strict-subset check for a Migrator hop: every stashable field of the hop's
// From layout must be present in the blob with a matching tag+size. Unlike
// FieldsMatch above, a missing field is a mismatch, not a new default:
// the hop author must see every input byte, otherwise Apply would silently
// propagate zeroes (K-10: rollback names the field). Extra blob records
// (fields the new layout dropped) are ignored here and logged by the caller.
// Renames ride RenamedFrom markers (K-14) like above.
template <typename T>
bool FieldsMatchStrict(const T& obj, const config::Record* recs, size_t n,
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
    if constexpr (::fn::settings::IsRenameMarker<F>::value)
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
      if (!FieldsMatchStrict(field, recs, n, path, len, bad))
        ok = false;
    } else if constexpr (std::is_pointer_v<F> ||
                         std::is_same_v<F, ::fn::StopToken>) {
      return; // never stashed: nothing to require
    } else {
      const config::Record* r =
          config::FindRecordAliased(obj, recs, n, full, fname, prefix);
      bool match = false;
      if constexpr (config::IsConfigField<F>) {
        using S = config::SnapshotT<F>;
        match = r && r->tag == ::fn::TypeTag<S>() && r->size == sizeof(S);
      } else if constexpr (config::IsEntityHandle<F>) {
        match = r && r->tag == ::fn::TypeTag<Handle>() &&
                r->size == sizeof(Handle);
      } else if constexpr (std::is_arithmetic_v<F> || std::is_enum_v<F>) {
        match = r && r->tag == ::fn::TypeTag<F>() && r->size == sizeof(F);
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
// Unit: —
// Thread level: Game
// Phase: —
// Price: Heavy — two passes over the fields (dry count, then fill), one host alloc.
// Source: —
// Since: —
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
// One declared hop: the input records hold FromV bytes, the live state is
// the target. Call only when HopDeclared<T, kFromV, kCurV>() holds (checked
// by the caller): the hop strict-restores its From from the CURRENT input
// records first, so Apply never sees defaulted inputs; any gap returns
// kFieldMismatch and the caller puts the original blob back for the old
// generation. kLogDropped is true for a direct hop (the blob is final
// input); chain links pass false (the accumulator legitimately holds newer
// fields the link's From dropped, so per-link "removed field" noise would
// lie — only the committed restore logs drops).
template <typename T, uint32_t kCurV, uint32_t kFromV, bool kLogDropped>
StateRestore HopImpl(T& to, const config::Record* recs, size_t n,
                     StateRestore rep) noexcept {
  using M = ::fn::Migrator<T, kFromV, kCurV>;
  using From = typename M::From;
  static_assert(::fn::Reflectable<From>,
                "[SAM196] Migrator::From must be a reflectable aggregate: "
                "declare `using From = <stored layout>;` in the specialization.");
  From stored{};
  char path[128]{};
  char bad[128]{};
  if (!FieldsMatchStrict(stored, recs, n, path, 0, bad)) {
    rep.status = StateRestore::kFieldMismatch;
    for (size_t k = 0; k < sizeof(rep.field); ++k) {
      rep.field[k] = bad[k];
      if (!bad[k])
        break;
    }
    return rep;
  }
  config::RestoreFields(stored, recs, n, path, 0, "reload-migrate");
  if constexpr (kLogDropped)
    config::LogDropped(stored, recs, n, "reload-migrate");
  M::Apply(stored, to);
  rep.status = StateRestore::kMigrated;
  return rep;
}

template <typename T, uint32_t kCurV, uint32_t kFromV>
StateRestore Hop(T& to, const config::Record* recs, size_t n,
                 StateRestore rep) noexcept {
  return HopImpl<T, kCurV, kFromV, true>(to, recs, n, rep);
}

template <typename T, uint32_t kCurV, uint32_t kFromV>
StateRestore HopQuiet(T& to, const config::Record* recs, size_t n,
                      StateRestore rep) noexcept {
  return HopImpl<T, kCurV, kFromV, false>(to, recs, n, rep);
}

// Re-stages the chain accumulator into a scratch record set: serializes
// `staged` (fields only, same shape the stash codec produces) and parses it
// back into `recs`. The previous scratch buffer is freed, the new one is
// returned through `stage_buf` (null on OOM: the caller aborts the chain and
// puts the ORIGINAL blob back). The original stash buffer is untouched.
template <typename T>
bool RestageAccumulator(const T& staged, uint8_t*& stage_buf,
                        config::Record* recs, size_t cap, size_t& n) noexcept {
  static_assert(::fn::Reflectable<T>);
  char path[128]{};
  config::Writer dry{};
  dry.PutHeader(0);
  config::StashFields(staged, dry, path, 0, nullptr);
  uint8_t* nb = static_cast<uint8_t*>(
      ::dota::detail::g_Api->Mem_Alloc(dry.n == 0 ? 1 : dry.n, 1));
  if (!nb)
    return false;
  config::Writer w{};
  w.out = nb;
  w.PutHeader(dry.records);
  config::StashFields(staged, w, path, 0, nullptr);
  n = config::ParseBlob(nb, dry.n, recs, cap);
  if (!n) {
    ::dota::detail::g_Api->Mem_Free(nb);
    return false;
  }
  if (stage_buf)
    ::dota::detail::g_Api->Mem_Free(stage_buf);
  stage_buf = nb;
  return true;
}
} // namespace detail

// What: restores versioned plugin state, migrating or refusing with a reason.
// Low-level: Reload_TakeState (+StashState to put back) + reflect codec.
// Cost: one blob parse + one field pass; one host alloc, freed before return.
// Thread: game thread on the transfer step (new generation, before first tick).
// Unit: —
// Thread level: Game
// Phase: game thread on the transfer step (new generation, before first tick).
// Price: Heavy — one blob parse + one field pass; one host alloc, freed before return.
// Source: —
// Since: —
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
    ::dota::detail::g_Api->Reload_StashState(buf, got);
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
  if (from == 0) {
    // Unversioned legacy blob (pre-K-10 StashInstance): name+type restore,
    // renames via markers; never a migration. A present record with a
    // changed type is NOT silently defaulted: the blob goes back and the
    // rollback names the field (same rule as the versioned path — a legacy
    // blob is still somebody's state, not zeroes).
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
    char path0[128]{};
    config::RestoreFields(to, fields, m, path0, 0, "reload");
    config::LogDropped(to, fields, m, "reload");
    ::dota::detail::g_Api->Mem_Free(buf);
    rep.status = StateRestore::kRestored;
    return rep;
  }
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
  StateRestore out = rep;
  out.status = StateRestore::kNoRoute;
  bool direct = false;
  if constexpr (sizeof...(kFromVs) > 0) {
    ((from == kFromVs && detail::HopDeclared<T, kFromVs, kCurV>() &&
      (out = detail::Hop<T, kCurV, kFromVs>(to, fields, m, rep),
       direct = true)) ||
     ...);
  }
  if (!direct && (sizeof...(kFromVs) > 0)) {
    // Chain: consecutive links Migrator<T, k, k+1> compose 1 -> 2 -> 3 by
    // FEED-FORWARD. Link 1 strict-restores its From from the original blob;
    // every later link strict-restores its From from the previous link's
    // output, re-staged into the scratch record set (never into the live
    // `to`, never into the stash — the original blob is untouched, so any
    // gap puts it back for the old generation). Only a complete chain
    // commits into `to`. A canonical rename/add-field chain works: each
    // link validates the accumulator its predecessor produced (renames ride
    // RenamedFrom markers on the From layouts), instead of demanding every
    // intermediate layout from the original bytes.
    T staged{};
    // Scratch set for the feed-forward accumulator: the ORIGINAL record set
    // (fields/m, used by the commit-time LogDropped and untouched by the
    // put-back, which replays the raw bytes) is never overwritten.
    config::Record stage_recs[config::kMaxRecords]{};
    size_t stage_n = 0;
    const config::Record* cur_recs = fields;
    size_t cur_n = m;
    uint8_t* stage_buf = nullptr;
    uint32_t cur = from;
    for (size_t round = 0; round <= sizeof...(kFromVs) && cur != kCurV;
         ++round) {
      bool tried = false;
      bool ok = false;
      StateRestore lr = rep;
      ((cur == kFromVs && detail::HopDeclared<T, kFromVs, kFromVs + 1>() &&
        (tried = true,
         lr = detail::HopQuiet<T, kFromVs + 1, kFromVs>(staged, cur_recs,
                                                       cur_n, rep),
         lr.status == StateRestore::kMigrated &&
           (cur = kFromVs + 1, ok = true))) ||
       ...);
      if (!tried)
        break; // no declared link for cur -> cur+1: kNoRoute below
      if (!ok) {
        out = lr; // gap names the field: put back, old generation retries
        break;
      }
      out = lr;
      if (cur == kCurV)
        break;
      // Feed the accumulator to the next link. The ORIGINAL blob stays the
      // put-back unit; only scratch records are replaced.
      if (!detail::RestageAccumulator(staged, stage_buf, stage_recs,
                                      config::kMaxRecords, stage_n)) {
        if (out.status == StateRestore::kMigrated)
          out.status = StateRestore::kNoRoute;
        cur_n = 0;
        break;
      }
      cur_recs = stage_recs;
      cur_n = stage_n;
    }
    if (stage_buf)
      ::dota::detail::g_Api->Mem_Free(stage_buf);
    if (cur == kCurV) {
      to = staged;
      config::LogDropped(to, fields, m, "reload-migrate");
    } else if (out.status == StateRestore::kMigrated) {
      // Partial chain: links applied into the discarded stage, target never
      // reached — not a migration, roll back without loss.
      out.status = StateRestore::kNoRoute;
    }
  }
  if (out.status != StateRestore::kMigrated)
    ::dota::detail::g_Api->Reload_StashState(buf, got);
  ::dota::detail::g_Api->Mem_Free(buf);
  return out;
}

namespace detail {
// Expands T::kStateFrom into the RestoreMigrated pack.
template <typename T, size_t... I>
StateRestore RestoreWithFromsImpl(T& t, std::string_view plugin,
                                  std::index_sequence<I...>) noexcept {
  return RestoreMigrated<T, T::kStateVersion, T::kStateFrom[I]...>(t, plugin);
}
} // namespace detail

// What: restores through the declared Migrator set, or legacy when unversioned.
// Low-level: RestoreMigrated (versioned) or config::RestoreInstance (legacy).
// Cost: one stash take; freed or put back before return.
// Thread: game thread on the transfer step (new generation, before first tick).
// Unit: —
// Thread level: Game
// Phase: game thread on the transfer step (new generation, before first tick).
// Price: one stash take; freed or put back before return.
// Source: —
// Since: —
template <typename T>
StateRestore RestoreWithFroms(T& t, std::string_view plugin) noexcept {
  if constexpr (HasStateFrom<T>) {
    static_assert(std::is_same_v<std::remove_cvref_t<decltype(T::kStateFrom)>,
                                 uint32_t[std::extent_v<decltype(T::kStateFrom)>]>,
                  "[SAM196] kStateFrom must be `static constexpr uint32_t kStateFrom[]`.");
    constexpr size_t kN = std::extent_v<decltype(T::kStateFrom)>;
    return detail::RestoreWithFromsImpl(t, plugin,
                                        std::make_index_sequence<kN>{});
  } else {
    return RestoreMigrated<T, T::kStateVersion>(t, plugin);
  }
}

// What: restores reload state and reports it as ReloadInfo (K-10 hook payload).
// Low-level: versioned path when kStateVersion is declared, legacy otherwise.
// Cost: one stash take; freed or put back before return.
// Thread: game thread on load (new generation, before the first tick).
// Unit: —
// Thread level: Game
// Phase: game thread on load (new generation, before the first tick).
// Price: one stash take; freed or put back before return.
// Source: —
// Since: —
template <typename T>
StateRestore RestoreReloadedState(T& inst, std::string_view plugin,
                                  ReloadInfo& info) noexcept {
  static_assert(::fn::Reflectable<T>);
  info = ReloadInfo{};
  if constexpr (HasStateVersion<T>) {
    StateRestore rep = RestoreWithFroms(inst, plugin);
    info.from_version = rep.from_version;
    info.to_version = rep.to_version;
    info.status = rep.status;
    for (size_t k = 0; k < sizeof(info.field); ++k) {
      info.field[k] = rep.field[k];
      if (!rep.field[k])
        break;
    }
    return rep;
  } else {
    const bool ok = config::RestoreInstance(inst, plugin);
    info.status = ok ? StateRestore::kRestored : StateRestore::kEmpty;
    StateRestore rep{};
    rep.status = info.status;
    return rep;
  }
}

// What: the entry may proceed after a restore (fail-closed only on data loss).
// Low-level: two status compares, no verbs.
// Cost: none at runtime.
// Thread: load path only (entry, new generation).
// kNoRoute/kFieldMismatch refuse the entry: the blob is valid but this build
// cannot take it, so starting from defaults would silently drop state — the
// instance is discarded and the host rolls back to the old generation (the
// blob was put back). Every other outcome proceeds (a foreign/corrupt/empty
// stash is not this plugin's state to protect).
// Unit: —
// Thread level: Any
// Phase: —
// Price: none at runtime.
// Source: —
// Since: —
constexpr bool ReloadEntryMayProceed(StateRestore::Status s) noexcept {
  return s != StateRestore::kNoRoute && s != StateRestore::kFieldMismatch;
}

// What: versioned-or-legacy stash on the framework unload path.
// Low-level: StashStateVersioned when kStateVersion is declared, legacy
// config::StashInstance otherwise; one host alloc, freed before return.
// Cost: two field passes; no allocations beyond the stash blob.
// Thread: unload path only (old generation, inside its OnUnload).
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — two field passes; no allocations beyond the stash blob.
// Source: —
// Since: —
template <typename T>
bool StashReloadedState(const T& obj, std::string_view plugin) noexcept {
  static_assert(::fn::Reflectable<T>);
  if constexpr (HasStateVersion<T>)
    return StashStateVersioned(obj, plugin, T::kStateVersion);
  else
    return config::StashInstance(obj, plugin);
}

// What: Plugin<T> load path — versioned-or-legacy restore, persisted-config
// fallback, menu build, branch carry, then the K-10 OnReload hook.
// Low-level: RestoreReloadedState + config::LoadPersisted/BuildMenu +
// CarryStashedBranches + hook.
// Cost: one stash take plus menu verbs on first build.
// Thread: load path only (entry, new generation).
// Returns the restore outcome: the entry must fail when it is kNoRoute or
// kFieldMismatch (ReloadEntryMayProceed), so the host rolls back to the old
// generation instead of starting this one from defaults. The K-10 hook fires
// on every proceeding load (fresh loads report kEmpty), for Plugin<T> and
// scripts alike.
// Called by detail::RegisterPluginImpl from the entry wire: this is the load
// path standard plugins migrate through (finding: previously the entry went
// straight to WirePluginConfig, so versioned state never migrated).
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — one stash take plus menu verbs on first build.
// Source: —
// Since: —
template <typename T>
StateRestore WireReloadedState(T& inst, std::string_view plugin) {
  StateRestore rep{};
  rep.status = StateRestore::kEmpty;
  ReloadInfo info{};
  bool restored = false;
  if constexpr (config::HasCfg<T>) {
    if constexpr (::fn::Reflectable<T>) {
      rep = RestoreReloadedState(inst, plugin, info);
      restored = rep.status == StateRestore::kRestored ||
                 rep.status == StateRestore::kMigrated;
    }
    // A refused restore fails the entry (no persisted fallback, no menu):
    // defaults here would drop the put-back blob on the next unload.
    if (!ReloadEntryMayProceed(rep.status)) {
      config::EmitLog(1, "reload", plugin,
                      ": restore refused, entry fails (rollback keeps state)");
      if (rep.field[0])
        config::EmitLog(1, "reload", std::string_view(rep.field),
                        ": field blocks reload");
      return rep;
    }
    if (!restored)
      config::LoadPersisted(inst.cfg, plugin);
    config::BuildMenu(inst.cfg, plugin);
  } else if constexpr (HasStateVersion<T>) {
    static_assert(::fn::Reflectable<T>,
                  "[SAM196] kStateVersion needs a reflectable aggregate state.");
    rep = RestoreReloadedState(inst, plugin, info);
    restored = rep.status == StateRestore::kRestored ||
               rep.status == StateRestore::kMigrated;
    if (!ReloadEntryMayProceed(rep.status)) {
      config::EmitLog(1, "reload", plugin,
                      ": restore refused, entry fails (rollback keeps state)");
      if (rep.field[0])
        config::EmitLog(1, "reload", std::string_view(rep.field),
                        ": field blocks reload");
      return rep;
    }
  }
  // MSVC C3615: CarryStashedBranches<T> instantiates a reflect walk whose
  // field-name derivation constant-evaluates a T instance, so the call below
  // only compiles for literal-constructible states (no fn::Vec members —
  // see the Limit on CarryStashedBranches). The if-constexpr skips the
  // instantiation for plain states (no cfg, no kStateVersion); a runtime
  // `if (restored)` alone could never do that.
  if constexpr (config::HasCfg<T> || HasStateVersion<T>) {
    if (restored)
      info.branches_carried =
          CarryStashedBranches(inst, kBranchFormatVersion, plugin);
  }
  if constexpr (HasOnReload<T>) {
    ::dota::ctx::InitCtx init;
    inst.OnReload(init, info);
  }
  return rep;
}

// What: DOTA_SCRIPT load path — versioned restore, branch carry, hook.
// Low-level: RestoreReloadedState + CarryStashedBranches + hook.
// Cost: one stash take when versioned, none otherwise.
// Thread: load path only (entry, new generation).
// Returns the restore outcome like WireReloadedState (the entry must fail
// on kNoRoute/kFieldMismatch); the hook fires on every proceeding load,
// with or without kStateVersion, exactly like the Plugin<T> path.
// Unit: —
// Thread level: Any
// Phase: —
// Price: one stash take when versioned, none otherwise.
// Source: —
// Since: —
template <typename T>
StateRestore WireScriptReload(T& inst, std::string_view plugin) {
  StateRestore rep{};
  rep.status = StateRestore::kEmpty;
  ReloadInfo info{};
  if constexpr (HasStateVersion<T>) {
    static_assert(::fn::Reflectable<T>,
                  "[SAM196] kStateVersion needs a reflectable aggregate state.");
    rep = RestoreReloadedState(inst, plugin, info);
    if (!ReloadEntryMayProceed(rep.status)) {
      config::EmitLog(1, "reload", plugin,
                      ": restore refused, entry fails (rollback keeps state)");
      if (rep.field[0])
        config::EmitLog(1, "reload", std::string_view(rep.field),
                        ": field blocks reload");
      return rep;
    }
    if (rep.status == StateRestore::kRestored ||
        rep.status == StateRestore::kMigrated)
      info.branches_carried =
          CarryStashedBranches(inst, kBranchFormatVersion, plugin);
  }
  if constexpr (HasOnReload<T>) {
    ::dota::ctx::InitCtx init;
    inst.OnReload(init, info);
  }
  return rep;
}

} // namespace dota::reload