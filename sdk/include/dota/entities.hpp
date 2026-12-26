#pragma once

#include "dota/cast_types.hpp"
#include "dota/buff_types.hpp"
#include "dota/data_host.hpp"
#include "dota/field_traits.hpp"
#include "dota/generated/domain_ids.gen.hpp"
// SAM-136: hero-domain tables only (FindHero/TalentsFor/FacetsFor/FindFacet
// for the per-hero constexpr API); item/ability/threat tables live in the
// host image and are read through dota/data_host.hpp verbs.
#include "dota/generated/game_database_heroes.gen.hpp"
#include "dota/generated/schema_arrays.gen.hpp"
// SAM-136: only the schema modules this header instantiates (shared: most
// Field<fields::> readers; client: ProjectileSpeed/AttackPoint/LastCast;
// server: CanSellItems/AggroTarget/ActiveAbility and the other BaseNPC
// VScript getters below). The full umbrella lives in dota/omni.hpp; thin
// TUs pay only for these three shards plus the FieldId domain. BlobTrait
// overlays stay Direct-only (detail/raw.hpp brings schema_blobs itself);
// the one blob hash below is mirrored as a literal so bridge TUs skip the
// blob registry too.
#include "dota/generated/schema_field_ids.gen.hpp"
#include "dota/generated/schema_field_traits.gen.hpp"
#include "dota/generated/schema_strings.gen.hpp"
#include "dota/generated/script_surface.gen.hpp"
#include "dota/generated/special_kinds.gen.hpp"
#include "dota/low.hpp"
#include "dota/schema_proxy.hpp"
#include "dota/units.hpp"
#include "fn/estimate.hpp"
#include "fn/option.hpp"
#include "fn/result.hpp"
#include "fn/vec.hpp"

#include <type_traits>

// Backward-compat alias (AGENTS.md): nx:: is fn:: under another name.
// Defined here — the common root of all dota/ headers using nx:: — so the
// alias is visible before every use, including direct includes that bypass
// dota/omni.hpp (arena_soa.hpp, query.hpp, generated heroes).
namespace nx = ::fn;

#if __has_include("dota/generated/loc_tokens.gen.hpp")
#include "dota/generated/loc_tokens.gen.hpp"
#define FENTANYL_HAS_LOC_TOKENS 1
#else
#define FENTANYL_HAS_LOC_TOKENS 0
#endif

#if defined(DOTA_BACKEND_DIRECT)
// Только указательный резолв (detail::raw::ResolveRaw) для inline
// host-only fast-path'ов ниже. Весь raw-слой (dota/detail/raw.hpp: Get/Set,
// ReadBlob, VCall) сюда НЕ входит транзитивно (§4.1): COFF-сборка плагина
// этот include не видит.
#include "dota/detail/direct_resolve.hpp"
#endif

namespace dota {

// Defined in dota/query.hpp; forward-declared here so CNPC/CEntity/
// CPlayer can declare caller-owned Stream() value variants without a
// dota <-> query include cycle.
template <typename TUnit, size_t MaxCap> class UnitStream;

namespace detail {

inline constexpr uint32_t kDefaultOrderTtlMs = 250u;

// Modifier-state indices used by the BaseNPC VScript predicates. The public
// Enum::ModifierState intentionally exposes only the common subset; these
// named values keep the remaining engine bits typed and macro-free.
inline constexpr Enum::ModifierState kNpcStateBlind{32};
inline constexpr Enum::ModifierState kNpcStateBlockDisabled{12};
inline constexpr Enum::ModifierState kNpcStateCommandRestricted{20};
inline constexpr Enum::ModifierState kNpcStateDominated{31};
inline constexpr Enum::ModifierState kNpcStateEvadeDisabled{13};
inline constexpr Enum::ModifierState kNpcStateFrozen{19};
inline constexpr Enum::ModifierState kNpcStateLowAttackPriority{22};
inline constexpr Enum::ModifierState kNpcStateNightmared{11};
inline constexpr Enum::ModifierState kNpcStateOutOfGame{33};
inline constexpr Enum::ModifierState kNpcStateSpeciallyDeniable{18};
inline constexpr Enum::ModifierState kNpcStateUnableToMiss{17};
inline constexpr Enum::ModifierState kNpcStateUnselectable{14};
inline constexpr Enum::ModifierState kNpcStateUntargetable{37};
inline constexpr Enum::ModifierState kNpcStateUntargetableAllied{38};
inline constexpr Enum::ModifierState kNpcStateUntargetableEnemy{39};
inline constexpr Enum::ModifierState kNpcStateUntargetableSelf{40};
inline constexpr Enum::ModifierState kNpcStatePassivesDisabled{30};

template <typename WrapT, size_t Cap = 64, typename FnT>
// COFF-safe core: writes into caller-provided storage, returns count.
// No shared static buffer: safe under fn::par and re-entrant calls.
inline size_t FetchNpcHandlesInto(Handle h, FnT fn,
                                  std::span<WrapT> out) noexcept {
  if (!h.IsValid() || !fn || out.empty())
    return 0;
  Handle raw[Cap]{};
  size_t n = fn(h, raw, Cap);
  if (n > Cap)
    n = Cap;
  if (n > out.size())
    n = out.size();
  for (size_t i = 0; i < n; ++i)
    out[i] = WrapT(raw[i]);
  return n;
}

// SAM-63 §4.1: host-only engine-pointer resolve живёт только в
// dota::detail::raw::ResolveRaw (detail/direct_resolve.hpp, канонический дом;
// полный raw-слой — detail/raw.hpp). Ниже используется ResolveRaw напрямую,
// direct_resolve.hpp включается только под DOTA_BACKEND_DIRECT — в
// COFF-сборке плагина его здесь нет, raw.hpp — тем более.

template <typename WrapT, size_t Cap = 64, typename FnT>
[[deprecated("Use detail::FetchNpcHandlesInto(h, fn, out) or "
             "detail::FetchNpcHandlesStream(h, fn): shared static buffer is "
             "racy under fn::par")]]
inline std::span<const WrapT> FetchNpcHandles(Handle h, FnT fn) noexcept {
  // legacy: shared static buffer, kept for source compatibility only.
  DOTA_SCRATCH_TLS std::array<WrapT, Cap> s_buf{};
  size_t n = FetchNpcHandlesInto<WrapT, Cap>(
      h, fn, std::span<WrapT>(s_buf.data(), s_buf.size()));
  return {s_buf.data(), n};
}

// Каноническая митигация живёт в dota/low.hpp (detail:: + low:: имена);
// здесь только использования (см. CNPC::EstimatedAttackDamageTo ниже).

} // namespace detail

class CNPC;
class CHero;
namespace orders {
struct OrderOpts;
} // namespace orders
class CAbility;
class CItem;
class CModifier;
struct StateWhy;
class CBottle;
class CPowerTreads;
class CVambrace;
class CTierToken;
class CDrunkenBrawler;
class CTower;
class CInventory;
struct CastSender;

class CObject {
protected:
  Handle h_{};
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  Hash32 mod_ = Hash("client");

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
public:
  constexpr CObject(Handle h = {},
                    Hash32 module_scope = Hash("client")) noexcept
      : h_(h), mod_(module_scope) {}

  // Сырой void* в доменном типе запрещён (§4.1, раунд ревью-1):
  // engine-указатель -> Handle — только detail::raw::HandleFromRawPtr
  // (dota/detail/raw.hpp, host-only). Бывший конструктор
  // CObject(const void*) удалён; без изменений поведения для
  // Handle-конструирования выше.

  constexpr Handle Id() const noexcept { return h_; }
  // Hash32 — валюта low-слоя (первоклассный по поправке владельца
  // 2026-12-06); scope нужен low::GetField/SetField 1:1, доменной логики тут нет.
    // What: returns the module scope of this object (client/server split for schema field access).
  // Low-level: returns mod_ set at construction; scope for low::GetField/SetField.
  // Cost: O(1), no allocation.
  // Thread: any; reads immutable handle state.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(1), no allocation.
  // Source: —
  // Since: —
  constexpr Hash32 ModuleScope() const noexcept { return mod_; }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr uint64_t HandleRaw() const noexcept { return h_.raw; }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr bool IsValid() const noexcept { return h_.IsValid(); }
  constexpr explicit operator bool() const noexcept { return h_.IsValid(); }
  constexpr bool operator==(const CObject &o) const noexcept {
    return h_ == o.h_;
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool IsA(Hash32 class_hash) const noexcept {
    if (!detail::g_Api || !detail::g_Api->Schema_IsA)
      return false;
    return detail::g_Api->Schema_IsA(h_, mod_, class_hash);
  }

  // Typed shorthand over the schema_class::k* constants (dota/types.hpp):
  // `e.IsA<schema_class::kBaseNPC>()`. No strings in the public API.
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  template <Hash32 H> bool IsA() const noexcept { return IsA(H); }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  std::string_view ClassName() const noexcept {
    if (!detail::g_Api || !detail::g_Api->Schema_GetClassName)
      return {};
    return detail::g_Api->Schema_GetClassName(h_);
  }

  // Raw surface lives outside the domain type (SAM-63 §4.1): engine
  // pointers and vtable calls are host-only `dota::detail::raw`
  // (dota/detail/raw.hpp, DOTA_BACKEND_DIRECT); untyped field access is
  // `dota::low::GetField` (dota/low.hpp, typeless Hash32 currency of the
  // low layer) or `dota::detail::raw::Get`. Author code uses the typed
  // schema::FieldId wrappers below. The Hash-chain Get()/SetClient() and the
  // host-only Raw()/Schema()/RawSchema() are gone (раунд ревью-1): single
  // point — detail::raw. The string-chained operator[]/Prop()/Field() are
  // gone with FieldProxy/SchemaFieldRef (removed from schema_proxy.hpp
  // by §4.1).
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  template <schema::FieldId Id,
            typename T = typename schema::FieldTrait<Id>::ValueType>
  std::optional<T> TryRead() const noexcept {
    bool ok = false;
    const Hash32 path[1] = {static_cast<Hash32>(Id)};
    const T v = detail::ReadSchemaFieldByChain<T>(
        h_, mod_, std::span<const Hash32>(path, 1), T{}, &ok);
    if (ok)
      return v;
    return std::nullopt;
  }

  template <schema::FieldId Id,
            typename T = typename schema::FieldTrait<Id>::ValueType>
  T Read(T fallback = T{}) const noexcept {
    return detail::ReadSchemaFieldByHash<T>(h_, mod_, static_cast<Hash32>(Id),
                                            fallback);
  }

  // Каноническое типизированное чтение (§4.1): принимает только
  // schema::FieldId, сырой Hash32/строка сюда не проходят. Untyped-путь —
  // low::GetField / detail::raw::Get.
  template <typename T>
  T ReadField(schema::FieldId id, T fallback = T{}) const noexcept {
    return detail::ReadSchemaFieldByHash<T>(h_, mod_, static_cast<Hash32>(id),
                                            fallback);
  }

  // Enum-typed schema field read. Only enum-bound ids compile
  // (FieldTrait<Id>::kIsEnum, see dota/field_traits.hpp); reads exactly
  // sizeof(ValueType) wire bytes and wraps the engine enum value, so 8/16-bit
  // engine enums keep their wire width.
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  template <schema::FieldId Id>
  fn::Option<typename schema::FieldTrait<Id>::Raw> ReadEnum() const noexcept {
    using Raw = typename schema::FieldTrait<Id>::Raw;
    static_assert(schema::FieldTrait<Id>::kIsEnum,
                  "ReadEnum requires an enum-bound FieldId");
    using Val = typename schema::FieldTrait<Id>::ValueType;
    bool ok = false;
    const Hash32 path[1] = {static_cast<Hash32>(Id)};
    const Val v = detail::ReadSchemaFieldByChain<Val>(
        h_, mod_, std::span<const Hash32>(path, 1), Val{}, &ok);
    if (!ok)
      return fn::Option<Raw>{};
    return fn::Option<Raw>{static_cast<Raw>(v)};
  }

  // ---- Fixed inline FIELD_ARRAY accessors -------------------------------
  // Arrays live inside the owning schema object. All reads go through the
  // existing Schema_ReadField path with the generated element stride/count;
  // no new ABI, no heap, no shared scratch.

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  template <schema::FieldArrayId Id>
  size_t
  ReadArrayInto(std::span<typename schema::FieldArrayTrait<Id>::Element> out)
      const noexcept {
    using Tr = schema::FieldArrayTrait<Id>;
    using Elem = typename Tr::Element;
    static_assert(Tr::kKnown, "unknown FieldArrayId");
    if (out.empty() || !detail::g_Api || !detail::g_Api->Schema_ReadField)
      return 0;
    const uint32_t n = out.size() < Tr::kCount
                           ? static_cast<uint32_t>(out.size())
                           : Tr::kCount;
    const Hash32 path[1] = {Tr::kHash};
    if constexpr (Tr::kHandleWire) {
      // Wire elements are 4-byte CHandles while Elem is the 8-byte Handle:
      // stage the raw wire bytes, then widen every element. kBytes/kStride are
      // dump-pinned by generated static_asserts.
      static_assert(Tr::kStride == sizeof(CHandle),
                    "handle array wire stride must be sizeof(CHandle)");
      static_assert(Tr::kBytes <= schema::kFieldArrayProbeBytes,
                    "handle array exceeds the generated probe budget");
      uint8_t raw[schema::kFieldArrayProbeBytes];
      if (!detail::g_Api->Schema_ReadField(
              h_, mod_, std::span<const Hash32>(path, 1), raw,
              size_t(n) * Tr::kStride))
        return 0;
      for (uint32_t i = 0; i < n; ++i) {
        CHandle ch{};
        const uint8_t *src = raw + size_t(i) * Tr::kStride;
        uint8_t *dst = reinterpret_cast<uint8_t *>(&ch);
        for (size_t b = 0; b < sizeof(CHandle); ++b)
          dst[b] = src[b];
        out[i] = ch.to_handle();
      }
      return n;
    } else {
      static_assert(sizeof(Elem) == Tr::kStride,
                    "array element size and dump stride diverged");
      if (!detail::g_Api->Schema_ReadField(
              h_, mod_, std::span<const Hash32>(path, 1), out.data(),
              size_t(n) * Tr::kStride))
        return 0;
      return n;
    }
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  template <schema::FieldArrayId Id>
  fn::Option<typename schema::FieldArrayTrait<Id>::Element>
  ArrayAt(uint32_t index) const noexcept {
    using Tr = schema::FieldArrayTrait<Id>;
    using Elem = typename Tr::Element;
    static_assert(Tr::kKnown, "unknown FieldArrayId");
    if (!detail::g_Api || !detail::g_Api->Schema_ReadField)
      return {};
    if (index >= Tr::kCount)
      return {};
    const size_t need = (size_t(index) + 1) * Tr::kStride;
    if (need > schema::kFieldArrayProbeBytes)
      return {};
    const Hash32 path[1] = {Tr::kHash};
    if constexpr (Tr::kHandleWire) {
      // Read the prefix up to this element, then widen its 4 wire bytes.
      uint8_t probe[schema::kFieldArrayProbeBytes];
      if (!detail::g_Api->Schema_ReadField(
              h_, mod_, std::span<const Hash32>(path, 1), probe, need))
        return {};
      CHandle ch{};
      const uint8_t *src = probe + size_t(index) * Tr::kStride;
      uint8_t *dst = reinterpret_cast<uint8_t *>(&ch);
      for (size_t b = 0; b < sizeof(CHandle); ++b)
        dst[b] = src[b];
      return fn::Option<Elem>{ch.to_handle()};
    } else {
      uint8_t probe[schema::kFieldArrayProbeBytes];
      if (!detail::g_Api->Schema_ReadField(
              h_, mod_, std::span<const Hash32>(path, 1), probe, need))
        return {};
      Elem out{};
      uint8_t *dst = reinterpret_cast<uint8_t *>(&out);
      for (size_t i = 0; i < Tr::kStride; ++i)
        dst[i] = probe[size_t(index) * Tr::kStride + i];
      return fn::Option<Elem>{out};
    }
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  template <schema::FieldArrayId Id>
  fn::SmallVec<typename schema::FieldArrayTrait<Id>::Element,
               schema::FieldArrayTrait<Id>::kCount>
  ReadArray() const noexcept {
    using Tr = schema::FieldArrayTrait<Id>;
    using Elem = typename Tr::Element;
    static_assert(Tr::kKnown, "unknown FieldArrayId");
    fn::SmallVec<Elem, Tr::kCount> out;
    Elem tmp[Tr::kCount ? Tr::kCount : 1];
    const size_t n = ReadArrayInto<Id>(std::span<Elem>(tmp, Tr::kCount));
    for (size_t i = 0; i < n; ++i)
      out.Push(tmp[i]);
    return out;
  }

  // Opaque FIELD_BLOB overlays moved to dota::detail::raw (SAM-63 §4.1):
  // raw::ReadBlob<Name>(Id(), ModuleScope()),
  // raw::UtlVector<Name>(Id(), ModuleScope()).

  // ---- String-typed fields ----------------------------------------------
  // Inline char[N] arrays copy out NUL-terminated text (no CRT, no heap).
  // Pointer-backed engine strings must use StringPointer<Id>() instead.
  // For inline fields kCapacity is the authored char[N] byte size (the stack
  // scratch below); for pointer-backed carriers it is only a dump-reported
  // blob size and is never used as storage here.

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  template <auto Id>
  size_t ReadStringInto(char *out, size_t cap) const noexcept {
    using Tr = schema::StringFieldTrait<static_cast<uint32_t>(Id)>;
    static_assert(Tr::kKnown, "not a classified string field");
    static_assert(Tr::kInline,
                  "pointer-backed string: use StringPointer<Id>()");
    if (out == nullptr || cap == 0)
      return 0;
    if (!detail::g_Api || !detail::g_Api->Schema_ReadField)
      return 0;
    // kInline implies the dump authored char[N]; kCapacity is that exact N.
    char raw[Tr::kCapacity ? Tr::kCapacity : 1];
    const Hash32 path[1] = {Tr::kHash};
    if (!detail::g_Api->Schema_ReadField(
            h_, mod_, std::span<const Hash32>(path, 1), raw, sizeof(raw)))
      return 0;
    size_t len = 0;
    while (len < sizeof(raw) && raw[len] != '\0')
      ++len;
    const size_t n = len < cap - 1 ? len : cap - 1;
    for (size_t i = 0; i < n; ++i)
      out[i] = raw[i];
    out[n] = '\0';
    return n;
  }

  // Raw pointer fallback for engine-interned strings (CUtlSymbolLarge,
  // CUtlString, KeyValues, ...). For 16-byte carriers this is the first
  // pointer word; CUtlStringToken returns its 32-bit hash in the low bytes.
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  template <auto Id> uintptr_t StringPointer() const noexcept {
    using Tr = schema::StringFieldTrait<static_cast<uint32_t>(Id)>;
    static_assert(Tr::kKnown, "not a classified string field");
    static_assert(!Tr::kInline, "inline char array: use ReadStringInto()");
    uintptr_t ptr = 0;
    if (!detail::g_Api || !detail::g_Api->Schema_ReadField)
      return 0;
    const Hash32 path[1] = {Tr::kHash};
    detail::g_Api->Schema_ReadField(h_, mod_,
                                     std::span<const Hash32>(path, 1), &ptr,
                                     sizeof(ptr));
    return ptr;
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  template <typename TraitT> std::optional<TraitT> AsTrait() const noexcept {
    if (TraitT::IsSupported(*this))
      return TraitT(h_, mod_);
    return std::nullopt;
  }
};

using Object = CObject;

class CEntity : public CObject {
public:
  using CObject::CObject;

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  int32_t Index() const noexcept {
    return detail::g_Api ? detail::g_Api->Entity_GetIndex(h_) : -1;
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  EntityKind Kind() const noexcept {
    return (detail::g_Api && detail::g_Api->Entity_GetKind)
               ? detail::g_Api->Entity_GetKind(h_)
               : EntityKind::Unknown;
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool IsHero() const noexcept { return Kind() == EntityKind::Hero; }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool IsCreep() const noexcept { return Kind() == EntityKind::Creep; }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool IsTower() const noexcept { return Kind() == EntityKind::Tower; }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool IsBuilding() const noexcept { return Kind() == EntityKind::Building; }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool IsWard() const noexcept { return Kind() == EntityKind::Ward; }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool IsCourier() const noexcept { return Kind() == EntityKind::Courier; }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool IsRune() const noexcept { return Kind() == EntityKind::Rune; }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool IsTree() const noexcept { return Kind() == EntityKind::Tree; }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool IsOther() const noexcept { return Kind() == EntityKind::Unknown; }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  std::string_view Name() const noexcept {
    return detail::g_Api ? detail::g_Api->Entity_GetUnitName(h_)
                         : std::string_view{};
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  Hash32 NameHash() const noexcept {
    return (h_.IsValid() && detail::g_Api &&
            detail::g_Api->Data_GetRuntimeNameHash)
               ? detail::g_Api->Data_GetRuntimeNameHash(h_)
               : 0u;
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  const HeroInfo *Snapshot() const noexcept {
    if (!h_.IsValid() || !detail::g_Api || !detail::g_Api->Entity_GetSnapshot)
      return nullptr;
    return detail::g_Api->Entity_GetSnapshot(h_);
  }

  // Serial-checked liveness: the host keyed every cache on the full handle
  // (index + serial), so a despawned entity resolves to null instead of
  // aliasing a recycled index. Use-after-despawn is a null snapshot here
  // (and an empty Option at every As<T>() site), never UB.
  // SAM-63 §4.4/1:1: when the host does not implement the snapshot verb
  // there is no serial to check — liveness falls back to the same plain
  // Entity_IsAlive verb that low::UnitAlive reads, instead of reporting
  // every live entity as empty. No API, no datum: "no data" stays an empty
  // Option downstream, never 0.
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool IsLive() const noexcept {
    if (!h_.IsValid())
      return false;
    if (!detail::g_Api)
      return false;
    if (!detail::g_Api->Entity_GetSnapshot) {
      return detail::g_Api->Entity_IsAlive ? detail::g_Api->Entity_IsAlive(h_)
                                           : true;
    }
    return Snapshot() != nullptr;
  }

  // Канон §4.2: единственное имя — Team(); GetTeamNum удалён.
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  Enum::TeamNum Team() const noexcept {
#if defined(DOTA_BACKEND_DIRECT)
    if (auto *p = detail::raw::ResolveRaw<::sdk::C_BaseEntity>(h_)) {
      return static_cast<Enum::TeamNum>(p->m_iTeamNum());
    }
#endif
    return detail::g_Api ? detail::g_Api->Entity_GetTeamNum(h_)
                         : Enum::TeamNum::None;
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool IsSameTeam(CEntity other) const noexcept {
    return Team() == other.Team();
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool IsEnemy(CEntity other) const noexcept {
    Enum::TeamNum my_team = Team();
    Enum::TeamNum other_team = other.Team();
    return my_team != Enum::TeamNum::None &&
           other_team != Enum::TeamNum::None && my_team != other_team;
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool IsAlly(CEntity other) const noexcept {
    Enum::TeamNum my_team = Team();
    Enum::TeamNum other_team = other.Team();
    return my_team != Enum::TeamNum::None && my_team == other_team;
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool IsAlive() const noexcept {
#if defined(DOTA_BACKEND_DIRECT)
    if (auto *p = detail::raw::ResolveRaw<::sdk::C_BaseEntity>(h_)) {
      return p->m_lifeState() == 0 && p->m_iHealth() > 0;
    }
#endif
    return detail::g_Api ? detail::g_Api->Entity_IsAlive(h_) : false;
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool IsDormant() const noexcept {
#if defined(DOTA_BACKEND_DIRECT)
    if (auto *p = detail::raw::ResolveRaw<::sdk::C_BaseEntity>(h_)) {
      if (auto *sn =
              static_cast<::sdk::CGameSceneNode *>(p->m_pGameSceneNode())) {
        return sn->m_bDormant();
      }
    }
#endif
    return detail::g_Api ? detail::g_Api->Entity_IsDormant(h_) : true;
  }

  // What: канон чтения хитпоинтов — существительное (SAM-63 §4.2, V3-24:
  // Health() удалён, единственное имя — Hp()).
  // Low-level: 1:1 over the same Entity_GetHealth verb that low::UnitHealth
  // reads; invalid handle, missing API, or missing verb is "no data" (empty).
  // Cost: no allocation, no extra verbs, no locks.
  // Thread: game thread, tick phase that may read entities.
  // §4.4: полуинициализированная сущность (фаза Spawning) — пусто, а не 0.
  // Unit: —
  // Thread level: Game
  // Phase: game thread, tick phase that may read entities. §4.4: полуинициализированная сущность (фаза Spawning) — пусто, а не 0.
  // Price: Costly — no allocation, no extra verbs, no locks.
  // Source: —
  // Since: —
  fn::Option<int32_t> Hp() const noexcept {
#if defined(DOTA_BACKEND_DIRECT)
    if (auto *p = detail::raw::ResolveRaw<::sdk::C_BaseEntity>(h_))
      return fn::Option<int32_t>{p->m_iHealth()};
#endif
    // 1:1 over the same Entity_GetHealth verb that low::UnitHealth reads:
    // invalid handle, missing API, or missing verb is "no data" (empty),
    // never 0 inside the Option.
    if (!h_.IsValid() || !detail::g_Api || !detail::g_Api->Entity_GetHealth)
      return {};
    if (!IsLive())
      return {};
    return fn::Option<int32_t>{detail::g_Api->Entity_GetHealth(h_)};
  }

  // What: канон чтения максимального запаса хитпоинтов (V3-24:
  // MaxHealth() удалён, единственное имя — MaxHp()).
  // Low-level: 1:1 over the Entity_GetMaxHealth verb paired with Entity_GetHealth;
  // invalid handle, missing API, or missing verb is "no data" (empty).
  // Cost: no allocation, no extra verbs, no locks.
  // Thread: game thread, tick phase that may read entities.
  // Unit: —
  // Thread level: Game
  // Phase: game thread, tick phase that may read entities.
  // Price: Costly — no allocation, no extra verbs, no locks.
  // Source: —
  // Since: —
  fn::Option<int32_t> MaxHp() const noexcept {
#if defined(DOTA_BACKEND_DIRECT)
    if (auto *p = detail::raw::ResolveRaw<::sdk::C_BaseEntity>(h_))
      return fn::Option<int32_t>{p->m_iMaxHealth()};
#endif
    // Same 1:1 contract as Hp() above.
    if (!h_.IsValid() || !detail::g_Api || !detail::g_Api->Entity_GetMaxHealth)
      return {};
    if (!IsLive())
      return {};
    return fn::Option<int32_t>{detail::g_Api->Entity_GetMaxHealth(h_)};
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  float HealthPct() const noexcept {
    int32_t max_hp = MaxHp().ValueOr(0);
    if (max_hp <= 0)
      return 0.0f;
    float pct = static_cast<float>(Hp().ValueOr(0)) /
                static_cast<float>(max_hp);
    return pct < 0.0f ? 0.0f : (pct > 1.0f ? 1.0f : pct);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  int32_t MissingHealth() const noexcept {
    int32_t diff = MaxHp().ValueOr(0) - Hp().ValueOr(0);
    return diff > 0 ? diff : 0;
  }
  // Unit: Health (тип возврата)
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  ::dota::Health CurrentHealth() const noexcept {
    return ::dota::Health{Hp().ValueOr(0)};
  }
  // Unit: Health (тип возврата)
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  ::dota::Health MissingHealthTyped() const noexcept {
    return ::dota::Health{MissingHealth()};
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  fn::Option<Vector> Pos() const noexcept {
#if defined(DOTA_BACKEND_DIRECT)
    if (auto *p = detail::raw::ResolveRaw<::sdk::C_BaseEntity>(h_)) {
      if (auto *sn =
              static_cast<::sdk::CGameSceneNode *>(p->m_pGameSceneNode())) {
        return fn::Option<Vector>{sn->m_vecAbsOrigin()};
      }
    }
#endif
    // 1:1 over the same Entity_GetAbsOrigin verb that low::UnitPos reads.
    if (!h_.IsValid() || !detail::g_Api || !detail::g_Api->Entity_GetAbsOrigin)
      return {};
    if (!IsLive())
      return {};
    return fn::Option<Vector>{detail::g_Api->Entity_GetAbsOrigin(h_)};
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  float Dist2D(CEntity other) const noexcept {
    return Pos().ValueOr(Vector{}).Dist2D(other.Pos().ValueOr(Vector{}));
  }
  // Unit: Distance (тип возврата)
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  Distance DistanceTo(CEntity other) const noexcept {
    return Distance{Dist2D(other)};
  }
  // Unit: Distance (тип возврата)
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  Distance DistanceTo(Vector pos) const noexcept {
    return Distance{Pos().ValueOr(Vector{}).Dist2D(pos)};
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool IsInRange(Vector pos, float r) const noexcept {
    if (!h_.IsValid() || r < 0.0f)
      return false;
    const fn::Option<Vector> p = Pos();
    return p.HasValue() && p->IsInRange2D(pos, r);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool IsInRange(Vector pos, Distance r) const noexcept {
    return IsInRange(pos, r.units);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool IsInRange(CEntity other, float r) const noexcept {
    if (!other.h_.IsValid())
      return false;
    const fn::Option<Vector> p = other.Pos();
    return p.HasValue() && IsInRange(*p, r);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool IsInRange(CEntity other, Distance r) const noexcept {
    return IsInRange(other, r.units);
  }

  // What: владелец сущности (A-25: одно имя — Owner; V3-24: GetOwner удалён).
  // Low-level: 1:1 over the Entity_GetOwner verb; invalid handle, missing
  // API, or missing verb yields an invalid entity.
  // Cost: no allocation, no extra verbs, no locks.
  // Thread: game thread, tick phase that may read entities.
  // Unit: —
  // Thread level: Game
  // Phase: game thread, tick phase that may read entities.
  // Price: Costly — no allocation, no extra verbs, no locks.
  // Source: —
  // Since: —
  CEntity Owner() const noexcept {
    return detail::g_Api ? CEntity(detail::g_Api->Entity_GetOwner(h_))
                         : CEntity{};
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void SetModel(std::string_view vmdl_path) const noexcept {
    if (detail::g_Api && detail::g_Api->Scene_SetEntityModel) {
      detail::g_Api->Scene_SetEntityModel(h_, vmdl_path);
    }
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void SetMeshGroupMask(uint64_t mask) const noexcept {
    if (detail::g_Api && detail::g_Api->Scene_SetMeshGroupMask) {
      detail::g_Api->Scene_SetMeshGroupMask(h_, mask);
    }
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void SetArcanaColorGem(Color gem_color) const noexcept {
    if (detail::g_Api && detail::g_Api->Scene_SetArcanaColorGem) {
      detail::g_Api->Scene_SetArcanaColorGem(h_, gem_color);
    }
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void SetGlow(bool enable,
               Color glow_color = Color(255, 60, 80)) const noexcept {
    if (detail::g_Api && detail::g_Api->Scene_SetEntityGlow) {
      detail::g_Api->Scene_SetEntityGlow(h_, enable, glow_color);
    }
  }

  // COFF-safe core: writes into caller-provided storage, returns count.
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  size_t GetHeroesInRadiusInto(std::span<CHero> out, float radius,
                               Enum::TeamType type = Enum::TeamType::Enemy,
                               bool omit_illusions = true,
                               bool omit_dormant = true) const noexcept;
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  size_t GetHeroesInRadiusInto(std::span<CHero> out, Distance radius,
                               Enum::TeamType type = Enum::TeamType::Enemy,
                               bool omit_illusions = true,
                               bool omit_dormant = true) const noexcept;
  // Value variants (defined in dota/query.hpp): fully caller-owned.
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  UnitStream<CHero, 64> GetHeroesInRadiusStream(
      float radius, Enum::TeamType type = Enum::TeamType::Enemy,
      bool omit_illusions = true, bool omit_dormant = true) const noexcept;
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  UnitStream<CHero, 64> GetHeroesInRadiusStream(
      Distance radius, Enum::TeamType type = Enum::TeamType::Enemy,
      bool omit_illusions = true, bool omit_dormant = true) const noexcept;
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  [[deprecated("Use GetHeroesInRadiusInto(out, ...) or "
               "GetHeroesInRadiusStream(...): shared static buffer is racy "
               "under fn::par")]]
  inline std::span<const CHero>
  GetHeroesInRadius(float radius, Enum::TeamType type = Enum::TeamType::Enemy,
                    bool omit_illusions = true,
                    bool omit_dormant = true) const noexcept;
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  [[deprecated("Use GetHeroesInRadiusInto(out, ...) or "
               "GetHeroesInRadiusStream(...): shared static buffer is racy "
               "under fn::par")]]
  inline std::span<const CHero> GetHeroesInRadius(
      Distance radius, Enum::TeamType type = Enum::TeamType::Enemy,
      bool omit_illusions = true, bool omit_dormant = true) const noexcept;

  // Типизированное чтение поля (§4.1): только schema::FieldId.
  // Untyped-путь — low::GetField / detail::raw::Get, не метод этого класса.
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  template <schema::FieldId Id>
  typename schema::FieldTrait<Id>::ValueType Field() const noexcept {
    return Read<Id>();
  }
};

// What: human-readable entity print for Format (A-25): Lion#3 (Radiant).
// Uses the internal name tail (after the last separator), capitalized.
// Low-level: Entity_GetUnitName + Entity_GetIndex + Team() verbs.
// Cost: no allocation, no locks; bounded stack sink writes.
// Thread: game thread, tick phase that may read entities.
// Unit: —
// Thread level: Game
// Phase: game thread, tick phase that may read entities.
// Price: Cheap — no allocation, no locks; bounded stack sink writes.
// Source: —
// Since: —
template <typename S>
requires ::fn::FmtSink<S>
void FnFormat(S &sb, int, const CEntity &e) {
  std::string_view tail = e.Name();
  if (const size_t p = tail.rfind('_');
      p != std::string_view::npos && p + 1 < tail.size())
    tail = tail.substr(p + 1);
  if (!tail.empty()) {
    const char c = tail[0];
    const char up = (c >= 'a' && c <= 'z') ? static_cast<char>(c - 32) : c;
    char first[2] = {up, '\0'};
    sb.Append(std::string_view(first, 1));
    sb.Append(tail.substr(1));
  } else {
    sb.Append("Unknown");
  }
  sb.Append("#");
  sb.AppendInt(static_cast<int64_t>(e.Index()));
  sb.Append(" (");
  switch (e.Team()) {
  case Enum::TeamNum::Radiant: sb.Append("Radiant"); break;
  case Enum::TeamNum::Dire: sb.Append("Dire"); break;
  case Enum::TeamNum::Neutral: sb.Append("Neutral"); break;
  default: sb.Append("None"); break;
  }
  sb.Append(")");
}

class CModifier {
protected:
  Handle h_{};

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
public:
  constexpr CModifier(Handle h = {}) noexcept : h_(h) {}
  constexpr Handle Id() const noexcept { return h_; }
  constexpr explicit operator bool() const noexcept { return h_.IsValid(); }
  constexpr bool operator==(const CModifier &) const noexcept = default;

  // Типизированное чтение поля (§4.1): только schema::FieldId; hash-каст
  // — один, внутри detail::. Untyped-путь — low::GetField /
  // detail::raw::Get, не метод этого класса.
  template <typename T>
  T ReadField(schema::FieldId id, T fallback = T{}) const noexcept {
    return detail::ReadSchemaFieldByHash<T>(h_, Hash("client"),
                                            static_cast<Hash32>(id), fallback);
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  template <schema::FieldId Id>
  typename schema::FieldTrait<Id>::ValueType Field() const noexcept {
    using T = typename schema::FieldTrait<Id>::ValueType;
    static_assert(schema::FieldTrait<Id>::kKnown);
    return ReadField<T>(Id, T{});
  }

  // What: имя модификатора (A-25: одно имя — Name; V3-24: GetName удалён).
  // Low-level: same Modifier_GetName verb; no extra cost.
  // Cost: no allocation, no extra verbs, no locks.
  // Thread: game thread, tick phase that may read entities.
  // Unit: —
  // Thread level: Game
  // Phase: game thread, tick phase that may read entities.
  // Price: Costly — no allocation, no extra verbs, no locks.
  // Source: —
  // Since: —
  std::string_view Name() const noexcept {
    return detail::g_Api ? detail::g_Api->Modifier_GetName(h_)
                         : std::string_view{};
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  Hash32 NameHash() const noexcept {
    return (h_.IsValid() && detail::g_Api &&
            detail::g_Api->Data_GetRuntimeNameHash)
               ? detail::g_Api->Data_GetRuntimeNameHash(h_)
               : 0u;
  }
  // Buff caches are keyed on the full handle (index + serial): an expired
  // modifier unregisters, so a stale handle hashes to 0 here.
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool IsLive() const noexcept { return NameHash() != 0u; }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool Is(BuffId id) const noexcept {
    return h_.IsValid() && NameHash() == static_cast<Hash32>(id);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  template <typename BuffT> fn::Option<BuffT> As() const noexcept {
    if (Is(BuffT::kId))
      return BuffT(h_);
    return {};
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  float GetDuration() const noexcept {
    return detail::g_Api ? detail::g_Api->Modifier_GetDuration(h_) : 0.0f;
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  float GetDieTime() const noexcept {
    return detail::g_Api ? detail::g_Api->Modifier_GetDieTime(h_) : 0.0f;
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  float GetRemainingTime() const noexcept {
    return detail::g_Api ? detail::g_Api->Modifier_GetRemainingTime(h_) : 0.0f;
  }
  // Unit: Duration (тип возврата)
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  Duration Remaining() const noexcept { return Duration{GetRemainingTime()}; }
  // Unit: Duration (тип возврата)
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  Duration FullDuration() const noexcept { return Duration{GetDuration()}; }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  int32_t GetStackCount() const noexcept {
    return detail::g_Api ? detail::g_Api->Modifier_GetStackCount(h_) : 0;
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  Stacks GetStacks() const noexcept { return Stacks{GetStackCount()}; }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool IsDebuff() const noexcept {
    return detail::g_Api ? detail::g_Api->Modifier_IsDebuff(h_) : false;
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  inline CNPC AuraOwner() const noexcept;
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: fields::CreationTime
  // Since: —
  float CreationTime() const noexcept { return Field<fields::CreationTime>(); }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: offline fields::AuraApplyToCaster (server); offline fields::AuraApplyToParent (server)
  // Since: —
  bool IsAura() const noexcept {
    return Field<fields::AuraApplyToCaster>() ||
           Field<fields::AuraApplyToParent>();
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: db::ThreatSpec
  // Since: —
  const db::ThreatSpec *Threat() const noexcept {
    return host_data::FindThreat(static_cast<BuffId>(NameHash()));
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool IsThreat() const noexcept { return Threat() != nullptr; }
  // What: способность-источник модификатора (A-25: одно имя — Ability).
  // Low-level: same Entity_GetAbility verb; no extra cost.
  // Cost: no allocation, no extra verbs, no locks.
  // Thread: game thread, tick phase that may read entities.
  // Unit: —
  // Thread level: Game
  // Phase: game thread, tick phase that may read entities.
  // Price: Costly — no allocation, no extra verbs, no locks.
  // Source: —
  // Since: —
  inline CAbility Ability() const noexcept;
  // What: кастер модификатора (A-25: одно имя — Caster).
  // Low-level: same Entity_GetCaster verb; no extra cost.
  // Cost: no allocation, no extra verbs, no locks.
  // Thread: game thread, tick phase that may read entities.
  // Unit: —
  // Thread level: Game
  // Phase: game thread, tick phase that may read entities.
  // Price: Costly — no allocation, no extra verbs, no locks.
  // Source: —
  // Since: —
  inline CNPC Caster() const noexcept;
  // What: родитель модификатора (A-25: одно имя — Parent).
  // Low-level: same Entity_GetParent verb; no extra cost.
  // Cost: no allocation, no extra verbs, no locks.
  // Thread: game thread, tick phase that may read entities.
  // Unit: —
  // Thread level: Game
  // Phase: game thread, tick phase that may read entities.
  // Price: Costly — no allocation, no extra verbs, no locks.
  // Source: —
  // Since: —
  inline CNPC Parent() const noexcept;
};

// SAM-141: shared base for every generated buff (codegen_v4.md §3.2).
// Replaces the repeated `using CModifier::CModifier` in buffs.gen.hpp.
// SAM-181: exposes the type-level facts (kStates/kDispel) as members; buffs
// stay 8-byte trivially copyable value types (no data added).
template <typename Derived> struct BuffOf : CModifier {
  using CModifier::CModifier;
  // Category mask from the generated kStates fact (empty when the codegen
  // facts carry no states for this buff: no fact, no method data).
  // What: category mask from the generated kStates fact for this buff.
  // Low-level: reads Derived::kStates; no verbs.
  // Cost: O(1), no allocation.
  // Thread: any thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(1), no allocation.
  // Source: —
  // Since: —
  StateSet States() const noexcept {
    if constexpr (requires { Derived::kStates; }) {
      return Derived::kStates;
    } else {
      return StateSet{};
    }
  }
  // Dispel level from the generated kDispel fact (None when absent).
  // Named DispelLevel (not Dispel): a member named Dispel would hide the
  // dota::Dispel type inside every generated buff carrying kDispel and
  // break its `static constexpr Dispel kDispel` declaration (MSVC C3646).
  // What: dispel level from the generated kDispel fact for this buff.
  // Low-level: reads Derived::kDispel; no verbs.
  // Cost: O(1), no allocation.
  // Thread: any thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(1), no allocation.
  // Source: —
  // Since: —
  ::dota::Dispel DispelLevel() const noexcept {
    if constexpr (requires { Derived::kDispel; }) {
      return Derived::kDispel;
    } else {
      return ::dota::Dispel::None;
    }
  }
};

namespace buff_of_detail {
struct Probe : BuffOf<Probe> {};
} // namespace buff_of_detail
static_assert(sizeof(buff_of_detail::Probe) == 8);
static_assert(std::is_trivially_copyable_v<buff_of_detail::Probe>);

namespace detail {
// Runtime fallback for tooltip descriptions when the generated loc token
// table has no entry (e.g. newer VPK than codegen): resolves
// "<prefix><internal>_Description" through Localizer_FindToken, filtering
// the host "#token_0x..." missing-entry placeholder. CRT-free, no allocs
// beyond a bounded stack buffer.
inline fn::Option<std::string_view>
TryDescriptionToken(std::string_view internal, std::string_view prefix_a,
                    std::string_view prefix_b) noexcept {
  if (internal.empty() || internal.size() > 96 || !g_Api ||
      !g_Api->Localizer_FindToken)
    return {};
  char buf[160]{};
  size_t len = 0;
  auto append = [&](std::string_view s) noexcept {
    if (s.size() > sizeof(buf) - len)
      return false;
    for (size_t i = 0; i < s.size(); ++i)
      buf[len++] = s[i];
    return true;
  };
  for (int pass = 0; pass < 2; ++pass) {
    len = 0;
    if (!append(pass == 0 ? prefix_a : prefix_b))
      continue;
    if (!append(internal))
      continue;
    if (!append("_Description"))
      continue;
    buf[len] = '\0';
    std::string_view loc =
        g_Api->Localizer_FindToken(Hash(std::string_view(buf, len)));
    if (loc.empty())
      continue;
    constexpr std::string_view kMissing = "#token_0x";
    if (loc.size() >= kMissing.size() &&
        loc.substr(0, kMissing.size()) == kMissing)
      continue;
    return loc;
  }
  return {};
}
} // namespace detail

#if FENTANYL_HAS_LOC_TOKENS
namespace loc {
// Table-driven token lookup: (Kind, internal_hash) -> host loc string.
// Returns None when the table has no entry, the API is unavailable, or the
// host only has its "#token_0x..." missing-entry placeholder. The internal
// fallback (e.g. GetName()/GetUnitName()) stays with the caller, which owns
// the entity string.
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline fn::Option<std::string_view> Name(Kind kind,
                                         Hash32 internal_hash) noexcept {
  if (internal_hash == 0u)
    return {};
  const TokenId tok = FindByKind(kind, internal_hash);
  if (tok == 0u || !detail::g_Api || !detail::g_Api->Localizer_FindToken)
    return {};
  const std::string_view s = detail::g_Api->Localizer_FindToken(tok);
  if (s.empty())
    return {};
  constexpr std::string_view kMissing = "#token_0x";
  if (s.size() >= kMissing.size() && s.substr(0, kMissing.size()) == kMissing)
    return {};
  return s;
}
} // namespace loc
#endif

class CAbility : public CEntity {
  static constexpr uint32_t kDefaultOrderTtlMs = 250u;

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void SubmitAbilityOrder(OrderType ord, Handle target_unit, Vector target_pos,
                          bool queue, bool show_effects, bool execute_fast,
                          int32_t prio) const noexcept {
    if (!detail::g_Api || !detail::g_Api->Order_Submit)
      return;
    OrderEvent ev{};
    ev.order = ord;
    ev.issuer = detail::g_Api->Ability_GetOwnerNPC
                    ? detail::g_Api->Ability_GetOwnerNPC(h_)
                    : Handle{};
    ev.ability = h_;
    ev.target_unit = target_unit;
    ev.target_pos = target_pos;
    ev.queue = queue;
    ev.show_effects = show_effects;
    ev.execute_fast = execute_fast;
    detail::g_Api->Order_Submit(ev, prio, kDefaultOrderTtlMs);
  }

public:
  using CEntity::CEntity;

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  const ActionInfo *Snapshot() const noexcept {
    return (h_.IsValid() && detail::g_Api && detail::g_Api->Ability_GetSnapshot)
               ? detail::g_Api->Ability_GetSnapshot(h_)
               : nullptr;
  }
  // Same serial contract as CEntity::IsLive, over the action cache: a spent
  // or removed ability resolves to null, reads fall back to 0 downstream.
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool IsLive() const noexcept { return Snapshot() != nullptr; }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  Hash32 NameHash() const noexcept {
    if (const auto *snap = Snapshot(); snap && snap->name_hash != 0)
      return snap->name_hash;
    return (h_.IsValid() && detail::g_Api &&
            detail::g_Api->Data_GetRuntimeNameHash)
               ? detail::g_Api->Data_GetRuntimeNameHash(h_)
               : 0u;
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool Is(AbilityId id) const noexcept {
    return h_.IsValid() && NameHash() == static_cast<Hash32>(id);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool IsItem(ItemId id) const noexcept {
    return h_.IsValid() && NameHash() == static_cast<Hash32>(id);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  template <typename T> fn::Option<T> As() const noexcept {
    if (!h_.IsValid())
      return {};
    if constexpr (requires { T::kId; }) {
      using IdT = std::remove_cv_t<decltype(T::kId)>;
      if constexpr (std::is_same_v<IdT, AbilityId>) {
        if (Is(T::kId))
          return T(h_);
      } else if constexpr (std::is_same_v<IdT, ItemId>) {
        if (IsItem(T::kId))
          return T(h_);
      }
    }
    return {};
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  std::string_view GetName() const noexcept {
    return detail::g_Api ? detail::g_Api->Ability_GetName(h_)
                         : std::string_view{};
  }
  // Localized display name via the generated loc token table
  // (dota::loc::FindByKind), falling back to Localizer_FindAbilityName and
  // finally the internal name (e.g. "lina_laguna_blade"). None when the
  // handle is invalid or no source has a name.
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  fn::Option<std::string_view> Name() const noexcept {
    if (!h_.IsValid())
      return {};
#if FENTANYL_HAS_LOC_TOKENS
    if (auto s = loc::Name(loc::Kind::Name, NameHash()); s.HasValue())
      return s;
#endif
    if (detail::g_Api && detail::g_Api->Localizer_FindAbilityName) {
      std::string_view s = detail::g_Api->Localizer_FindAbilityName(NameHash());
      if (!s.empty())
        return s;
    }
    std::string_view internal = GetName();
    if (!internal.empty())
      return internal;
    return {};
  }
  // Localized tooltip description via the generated loc token table
  // ("..._Description" token; falls back to runtime token construction for
  // VPKs newer than codegen). None when neither resolves.
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  fn::Option<std::string_view> Description() const noexcept {
    if (!h_.IsValid())
      return {};
#if FENTANYL_HAS_LOC_TOKENS
    if (auto s = loc::Name(loc::Kind::Description, NameHash()); s.HasValue())
      return s;
#endif
    return detail::TryDescriptionToken(GetName(), "DOTA_Tooltip_ability_",
                                       "DOTA_Tooltip_Ability_");
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  Enum::AbilityBehavior Behavior() const noexcept {
    if (!h_.IsValid() || !detail::g_Api)
      return Enum::AbilityBehavior::None;
    if (detail::g_Api->Ability_GetBehavior) {
      return static_cast<Enum::AbilityBehavior>(
          detail::g_Api->Ability_GetBehavior(h_));
    }
    if (const auto *snap = Snapshot())
      return snap->behavior;
    return Enum::AbilityBehavior::None;
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool HasBehavior(Enum::AbilityBehavior flag) const noexcept {
    return HasFlag(Behavior(), flag);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool IsUnitTarget() const noexcept {
    return HasBehavior(Enum::AbilityBehavior::UnitTarget);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool IsPointTarget() const noexcept {
    return HasBehavior(Enum::AbilityBehavior::Point);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool IsNoTarget() const noexcept {
    return HasBehavior(Enum::AbilityBehavior::NoTarget);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool IsToggle() const noexcept {
    return HasBehavior(Enum::AbilityBehavior::Toggle);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool IsPassive() const noexcept {
    return HasBehavior(Enum::AbilityBehavior::Passive);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool IsItemAbility() const noexcept {
    return HasBehavior(Enum::AbilityBehavior::Item);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  int32_t Level() const noexcept {
#if defined(DOTA_BACKEND_DIRECT)
    if (auto *p = detail::raw::ResolveRaw<::sdk::C_DOTABaseAbility>(h_))
      return p->m_iLevel();
#endif
    return detail::g_Api ? detail::g_Api->Ability_GetLevel(h_) : 0;
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool IsLearned() const noexcept { return Level() > 0; }

  // What: канон готовности способности (A-25: одно имя — Ready; V3-24:
  // IsReady удалён). State() == Ready по построению и никогда не расходится
  // с State() (сырой хостовый флаг Ability_IsReady может стоять, пока цель
  // замолчана, без зарядов или без маны, поэтому Ready() его не читает).
  // Для сырого флага готовности без вердикта каста — IsCastable().
  // Low-level: same verbs as State() (compare to AbilityState::Ready, no raw-flag read).
  // Cost: same verbs as State(), no allocation, no locks.
  // Thread: game thread, tick phase that may read entities.
  // Unit: —
  // Thread level: Game
  // Phase: game thread, tick phase that may read entities.
  // Price: Costly — same verbs as State(), no allocation, no locks.
  // Source: —
  // Since: —
  bool Ready() const noexcept { return State() == AbilityState::Ready; }
  // What: one-call cast verdict for this ability (plan_v3 A-06).
  // Low-level: owner + self reads only (no host order verbs); same fields
  // as Judge, minus the target-dependent fails.
  // Cost: a few verbs, no allocation, no locks.
  // Thread: game thread, tick phase that may read entities.
  // Unit: —
  // Thread level: Game
  // Phase: game thread, tick phase that may read entities.
  // Price: Costly — a few verbs, no allocation, no locks.
  // Source: —
  // Since: —
  AbilityState State() const noexcept;
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool IsCastable(float owner_mana = -1.0f) const noexcept {
    return detail::g_Api ? detail::g_Api->Ability_IsCastable(h_, owner_mana)
                         : false;
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool IsChannelling() const noexcept {
    return detail::g_Api ? detail::g_Api->Ability_IsChannelling(h_) : false;
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool IsInAbilityPhase() const noexcept {
#if defined(DOTA_BACKEND_DIRECT)
    if (auto *p = detail::raw::ResolveRaw<::sdk::C_DOTABaseAbility>(h_))
      return p->m_bInAbilityPhase();
#endif
    return detail::g_Api ? detail::g_Api->Ability_IsInAbilityPhase(h_) : false;
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool IsHidden() const noexcept {
#if defined(DOTA_BACKEND_DIRECT)
    if (auto *p = detail::raw::ResolveRaw<::sdk::C_DOTABaseAbility>(h_))
      return p->m_bHidden();
#endif
    return detail::g_Api ? detail::g_Api->Ability_IsHidden(h_) : false;
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  float Cooldown() const noexcept {
    return detail::g_Api ? detail::g_Api->Ability_GetCooldown(h_) : 0.0f;
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  float CooldownTotal() const noexcept {
    return detail::g_Api ? detail::g_Api->Ability_GetCooldownTotal(h_) : 0.0f;
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  int32_t Charges() const noexcept {
    return detail::g_Api ? detail::g_Api->Ability_GetCurrentCharges(h_) : 0;
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  int32_t MaxCharges() const noexcept {
    return detail::g_Api ? detail::g_Api->Ability_GetMaxCharges(h_) : 0;
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool HasCharge() const noexcept {
    const int32_t max_c = MaxCharges();
    return max_c <= 0 || Charges() > 0;
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  float ManaCost() const noexcept {
#if defined(DOTA_BACKEND_DIRECT)
    if (auto *p = detail::raw::ResolveRaw<::sdk::C_DOTABaseAbility>(h_))
      return static_cast<float>(p->m_iManaCost());
#endif
    return detail::g_Api ? detail::g_Api->Ability_GetManaCost(h_) : 0.0f;
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  float CastRange() const noexcept {
    return detail::g_Api ? detail::g_Api->Ability_GetCastRange(h_) : 0.0f;
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  float CastPoint() const noexcept {
    return detail::g_Api ? detail::g_Api->Ability_GetCastPoint(h_) : 0.0f;
  }
  // Full delivery delay of this cast from now: cast point + caster turn +
  // half ping. One core computation instead of per-script math (defined
  // after CNPC, whose TurnTime it uses).
  // Unit: Duration (тип возврата)
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  Duration DeliveryDelay(const CNPC &caster, WorldPos target) const noexcept;
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: fields::ToggleState
  // Since: —
  bool ToggleState() const noexcept { return Field<fields::ToggleState>(); }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: fields::AutoCastState
  // Since: —
  bool AutoCastState() const noexcept { return Field<fields::AutoCastState>(); }
  // Unit: Duration
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: offline fields::ChargeRestoreRemaining (server)
  // Since: —
  Duration ChargeRestoreRemaining() const noexcept {
    return Duration{Field<fields::ChargeRestoreRemaining>()};
  }
  // Unit: Duration
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: offline fields::LastCastClickTime (server)
  // Since: —
  Duration SecondsSinceLastUse() const noexcept {
    float last = Field<fields::LastCastClickTime>();
    if (last <= 0.0f || !detail::g_Api || !detail::g_Api->GameRules_GetGameTime)
      return Duration{0.0f};
    float dt = detail::g_Api->GameRules_GetGameTime() - last;
    return Duration{dt > 0.0f ? dt : 0.0f};
  }
  // Unit: Health
  // Thread level: Game
  // Phase: —
  // Price: —
  // Source: kv SpecialKey::HealthCost
  // Since: —
  float HealthCost() const noexcept { return Special(SpecialKey::HealthCost); }
  // Unit: Distance
  // Thread level: Game
  // Phase: —
  // Price: —
  // Source: kv SpecialKey::AoeRadius (scripts/npc/npc_abilities.txt + npc_items.txt); kv SpecialKey::Radius (scripts/npc/npc_abilities.txt + npc_items.txt)
  // Since: —
  float AoeRadius() const noexcept {
    float radius = Special(SpecialKey::Radius);
    if (radius <= 0.0f)
      radius = Special(SpecialKey::AoeRadius);
    if (radius <= 0.0f) {
      if (const auto *spec =
              host_data::FindAbility(static_cast<AbilityId>(NameHash())))
        radius = spec->radius;
    }
    return radius > 0.0f ? radius : 0.0f;
  }
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: —
  // Source: offline fields::DamageType (server)
  // Since: —
  Enum::DamageType DamageTypeOf() const noexcept {
    if (const auto *spec =
            host_data::FindAbility(static_cast<AbilityId>(NameHash()))) {
      if (spec->damage_type != static_cast<Enum::DamageType>(0))
        return spec->damage_type;
    }
    uint32_t raw = Field<fields::DamageType>();
    if (raw == static_cast<uint32_t>(Enum::DamageType::Physical) ||
        raw == static_cast<uint32_t>(Enum::DamageType::Magical) ||
        raw == static_cast<uint32_t>(Enum::DamageType::Pure))
      return static_cast<Enum::DamageType>(raw);
    return Enum::DamageType::Magical;
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  Enum::TargetTeam TargetTeamOf() const noexcept {
    if (const auto *spec =
            host_data::FindAbility(static_cast<AbilityId>(NameHash()))) {
      if (spec->is_heal || spec->is_shield || spec->is_mana_restore)
        return Enum::TargetTeam::Friendly;
    }
    if (IsUnitTarget() || IsPointTarget())
      return Enum::TargetTeam::Enemy;
    return Enum::TargetTeam::None;
  }
  // Unit: Damage
  // Thread level: Game
  // Phase: —
  // Price: —
  // Source: kv SpecialKey::Damage (scripts/npc/npc_abilities.txt + npc_items.txt)
  // Since: —
  Damage RawSpellDamage() const noexcept {
    float amount = Special(SpecialKey::Damage);
    if (amount <= 0.0f) {
      if (const auto *spec =
              host_data::FindAbility(static_cast<AbilityId>(NameHash())))
        amount = spec->damage;
    }
    return Damage{amount > 0.0f ? amount : 0.0f};
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  CastReport Judge(const CNPC &caster) const noexcept;
  CastReport JudgeOn(const CNPC &caster, const CNPC &target,
                     Distance buffer = Distance{250.0f}) const noexcept;
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  DamagePacket DealtTo(const CNPC &caster, const CNPC &target) const noexcept;
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool WillKill(const CNPC &caster, const CNPC &target) const noexcept;
  // ---- Human-friendly thin aliases over the above (no new ABI) ----
  // Unit: Mana (тип возврата)
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  Mana Cost() const noexcept { return Mana{ManaCost()}; }
  // Unit: Duration (тип возврата)
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  Duration CooldownRemaining() const noexcept {
    return Duration{Cooldown()};
  }
  // Unit: Distance (тип возврата)
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  Distance Range() const noexcept { return Distance{CastRange()}; }
  // Typed readiness verdict over Judge/JudgeOn (owner = caster overloads).
  // Defined out-of-line below (needs complete CNPC).
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  CastError CheckCast(const CNPC &caster, const CNPC &target) const noexcept;
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  CastError CheckCast(const CNPC &target) const noexcept;
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  fn::Result<bool, CastError> CanCast(const CNPC &caster,
                                      const CNPC &target) const noexcept;
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  fn::Result<bool, CastError> CanCast(const CNPC &target) const noexcept;
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  float Special(SpecialKey key, int32_t lvl = -1) const noexcept {
    if (!h_.IsValid() || !detail::g_Api ||
        !detail::g_Api->Data_EvalAbilitySpecial)
      return 0.0f;
    // SAM-84: спешлы сущностей — только из игрового потока.
    ::dota::jobs::ll::assert_main_thread("entity special read off the game thread");
    return detail::g_Api->Data_EvalAbilitySpecial(h_,
                                                  static_cast<Hash32>(key), lvl);
  }
  // Typed special read: the C++ type comes from the IR kind table
  // (SpecialType<Key>), so a stale special fails at compile time.
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  template <SpecialKey Key>
  SpecialType<Key> Special(int32_t lvl = -1) const noexcept {
    float raw = Special(Key, lvl);
    using T = SpecialType<Key>;
    if constexpr (std::is_same_v<T, Distance>)
      return ::dota::Distance{raw};
    else if constexpr (std::is_same_v<T, Duration>)
      return ::dota::Duration{raw};
    else if constexpr (std::is_same_v<T, Damage>)
      return ::dota::Damage{raw};
    else if constexpr (std::is_same_v<T, Mana>)
      return ::dota::Mana{raw};
    else if constexpr (std::is_same_v<T, ::dota::Health>)
      return ::dota::Health{static_cast<int32_t>(raw)};
    else if constexpr (std::is_same_v<T, Percent>)
      return ::dota::Percent{raw};
    else if constexpr (std::is_same_v<T, bool>)
      return raw != 0.0f;
    else
      return static_cast<T>(raw);
  }
  // No string-key lookup exists: the public API is SpecialKey-typed only
  // (SAM-62, SAM-89).
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  const AbilityVData *VData() const noexcept {
    return detail::g_Api ? detail::g_Api->Data_FindAbilityVData(GetName())
                         : nullptr;
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  inline CNPC GetOwnerNPC() const noexcept;

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void Cast(bool queue = false) const noexcept {
    CastNoTarget(queue, false, false);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void Cast(Enum::OrderPriority prio, bool queue = false) const noexcept {
    CastNoTarget(prio, queue, false, false);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void Cast(Vector pos, bool queue = false) const noexcept {
    CastPosition(pos, queue, false, false);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void Cast(Vector pos, Enum::OrderPriority prio,
            bool queue = false) const noexcept {
    CastPosition(pos, prio, queue, false, false);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  inline void Cast(const CNPC &target, bool queue = false) const noexcept;
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  inline void Cast(const CNPC &target, Enum::OrderPriority prio,
                   bool queue = false) const noexcept;

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void CastVector(Vector start, Vector direction,
                  bool queue = false) const noexcept {
    CastVector(start, direction, Enum::OrderPriority::StandardCast, queue);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void CastVector(Vector start, Vector direction, Enum::OrderPriority prio,
                  bool queue = false) const noexcept {
    SubmitAbilityOrder(OrderType::CastPosition, {}, start + direction, queue,
                       false, false, static_cast<int32_t>(prio));
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void CastVector(Vector start, Vector direction, bool queue,
                  Enum::OrderPriority prio) const noexcept {
    CastVector(start, direction, prio, queue);
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void CastNoTarget(bool queue = false, bool push = false,
                    bool execute_fast = false,
                    int32_t prio = static_cast<int32_t>(
                        Enum::OrderPriority::StandardCast)) const noexcept {
    SubmitAbilityOrder(OrderType::CastNoTarget, {}, {}, queue, !push,
                       execute_fast, prio);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void CastNoTarget(Enum::OrderPriority prio, bool queue = false,
                    bool push = false,
                    bool execute_fast = false) const noexcept {
    CastNoTarget(queue, push, execute_fast, static_cast<int32_t>(prio));
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void CastNoTarget(bool queue, bool push, bool execute_fast,
                    Enum::OrderPriority prio) const noexcept {
    CastNoTarget(queue, push, execute_fast, static_cast<int32_t>(prio));
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void CastPosition(Vector pos, bool queue = false, bool push = false,
                    bool execute_fast = false,
                    int32_t prio = static_cast<int32_t>(
                        Enum::OrderPriority::StandardCast)) const noexcept {
    SubmitAbilityOrder(OrderType::CastPosition, {}, pos, queue, !push,
                       execute_fast, prio);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void CastPosition(Vector pos, Enum::OrderPriority prio, bool queue = false,
                    bool push = false,
                    bool execute_fast = false) const noexcept {
    CastPosition(pos, queue, push, execute_fast, static_cast<int32_t>(prio));
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void CastPosition(Vector pos, bool queue, bool push, bool execute_fast,
                    Enum::OrderPriority prio) const noexcept {
    CastPosition(pos, queue, push, execute_fast, static_cast<int32_t>(prio));
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  inline void CastTarget(const CNPC &target, bool queue = false,
                         bool push = false, bool execute_fast = false,
                         int32_t prio = static_cast<int32_t>(
                             Enum::OrderPriority::StandardCast)) const noexcept;
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  inline void CastTarget(const CNPC &target, Enum::OrderPriority prio,
                         bool queue = false, bool push = false,
                         bool execute_fast = false) const noexcept;
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  inline void CastTarget(const CNPC &target, bool queue, bool push,
                         bool execute_fast,
                         Enum::OrderPriority prio) const noexcept;
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  inline bool CastSmart(const CNPC &target,
                        Enum::OrderPriority prio =
                            Enum::OrderPriority::StandardCast) const noexcept;

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void Toggle(bool queue = false) const noexcept {
    Toggle(Enum::OrderPriority::StandardCast, queue);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void Toggle(Enum::OrderPriority prio, bool queue = false) const noexcept {
    SubmitAbilityOrder(OrderType::CastToggle, {}, {}, queue, false, false,
                       static_cast<int32_t>(prio));
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void ToggleAutoCast(bool queue = false) const noexcept { Toggle(queue); }

  // Alt-toggle (order 40): second toggle state of dual-mode abilities.
  // Example: `blink_dagger.ToggleAlt();` Same payload shape as Toggle.
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void ToggleAlt(bool queue = false) const noexcept {
    ToggleAlt(Enum::OrderPriority::StandardCast, queue);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void ToggleAlt(Enum::OrderPriority prio,
                 bool queue = false) const noexcept {
    SubmitAbilityOrder(OrderType::CastToggleAlt, {}, {}, queue, false, false,
                       static_cast<int32_t>(prio));
  }

  // Rune cast (order 26): activate this rune-granted ability via its own
  // order id instead of a generic no-target cast.
  // Example: `rune_ability.CastRune();`
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void CastRune(bool queue = false) const noexcept {
    CastRune(Enum::OrderPriority::StandardCast, queue);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void CastRune(Enum::OrderPriority prio,
                bool queue = false) const noexcept {
    SubmitAbilityOrder(OrderType::CastRune, {}, {}, queue, false, false,
                       static_cast<int32_t>(prio));
  }

  inline CastSender CastVerified(Vector pos = {}) const noexcept;
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  inline CastSender CastVerified(const CNPC &target) const noexcept;
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  inline CDrunkenBrawler AsDrunkenBrawler() const noexcept;
};

class CItem : public CAbility {
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void SubmitItemOrder(OrderType ord, Handle target_unit, Vector target_pos,
                       bool queue, int32_t int_param,
                       Enum::OrderPriority prio =
                           Enum::OrderPriority::StandardCast) const noexcept {
    if (!h_.IsValid() || !detail::g_Api || !detail::g_Api->Order_Submit)
      return;
    OrderEvent ev{};
    ev.order = ord;
    Handle owner = detail::g_Api->Ability_GetOwnerNPC
                       ? detail::g_Api->Ability_GetOwnerNPC(h_)
                       : Handle{};
    if (!owner.IsValid() && detail::g_Api->Entity_GetOwner) {
      owner = detail::g_Api->Entity_GetOwner(h_);
    }
    ev.issuer = owner;
    ev.ability = h_;
    ev.target_unit = target_unit;
    ev.target_pos = target_pos;
    ev.queue = queue;
    ev.int_param = int_param;
    detail::g_Api->Order_Submit(ev, static_cast<int32_t>(prio),
                                detail::kDefaultOrderTtlMs);
  }

public:
  using CAbility::CAbility;

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  int32_t Charges() const noexcept {
#if defined(DOTA_BACKEND_DIRECT)
    if (auto *p = detail::raw::ResolveRaw<::sdk::C_DOTA_Item>(h_))
      return p->m_iCurrentCharges();
#endif
    return detail::g_Api ? detail::g_Api->Item_GetCurrentCharges(h_) : 0;
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  int32_t GetSecondaryCharges() const noexcept {
    return detail::g_Api ? detail::g_Api->Item_GetSecondaryCharges(h_) : 0;
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  int32_t GetCost() const noexcept {
    return detail::g_Api ? detail::g_Api->Item_GetCost(h_) : 0;
  }
  // Unit: Gold (тип возврата)
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  Gold ItemCost() const noexcept {
    if (!h_.IsValid() || !detail::g_Api)
      return Gold{0};
    int32_t cost =
        detail::g_Api->Item_GetCost ? detail::g_Api->Item_GetCost(h_) : 0;
    if (cost <= 0 && detail::g_Api->Shop_GetItemCostById) {
      Hash32 id_hash = NameHash();
      if (id_hash != 0u) {
        cost = detail::g_Api->Shop_GetItemCostById(id_hash);
      }
    }
    return Gold{cost > 0 ? cost : 0};
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  int32_t Slot() const noexcept {
    return detail::g_Api ? detail::g_Api->Item_GetSlot(h_) : -1;
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool InActiveSlot() const noexcept {
    int32_t s = Slot();
    return s >= static_cast<int32_t>(Enum::InventorySlot::Slot1) &&
           s <= static_cast<int32_t>(Enum::InventorySlot::Slot6);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool InBackpack() const noexcept {
    int32_t s = Slot();
    return s >= static_cast<int32_t>(Enum::InventorySlot::Backpack1) &&
           s <= static_cast<int32_t>(Enum::InventorySlot::Backpack3);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool InStash() const noexcept {
    int32_t s = Slot();
    return s >= static_cast<int32_t>(Enum::InventorySlot::Stash1) &&
           s <= static_cast<int32_t>(Enum::InventorySlot::Stash6);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool IsTPScrollSlot() const noexcept {
    return Slot() == static_cast<int32_t>(Enum::InventorySlot::TeleportScroll);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool IsNeutralSlot() const noexcept {
    return Slot() == static_cast<int32_t>(Enum::InventorySlot::NeutralItem);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool IsCombineLocked() const noexcept {
    return detail::g_Api ? detail::g_Api->Item_IsCombineLocked(h_) : false;
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool IsDisassemblable() const noexcept {
    return detail::g_Api ? detail::g_Api->Item_IsDisassemblable(h_) : false;
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: fields::Recipe
  // Since: —
  bool IsRecipe() const noexcept { return Field<fields::Recipe>(); }
  // Alternative ingredient sets that combine into this item.
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: db::RecipeSpec
  // Since: —
  std::span<const db::RecipeSpec> Recipes() const noexcept {
    return host_data::RecipesFor(static_cast<ItemId>(NameHash()));
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool HasRecipe() const noexcept { return !Recipes().empty(); }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool IsComponentOf(ItemId result) const noexcept {
    const ItemId self = static_cast<ItemId>(NameHash());
    for (const db::RecipeSpec &r : host_data::RecipesFor(result)) {
      for (uint8_t i = 0; i < r.component_count; ++i) {
        if (r.components[i] == self)
          return true;
      }
    }
    return false;
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: fields::Sellable
  // Since: —
  bool IsSellable() const noexcept { return Field<fields::Sellable>(); }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: offline fields::AssembledTime (server)
  // Since: —
  float AssembledTime() const noexcept {
    return Field<fields::AssembledTime>();
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool IsItemEnabled() const noexcept {
    return detail::g_Api ? detail::g_Api->Item_IsItemEnabled(h_) : false;
  }

  // ---- Human-friendly shop/localization aliases (no new ABI) ----
  // One-call alias of ItemCost() for symmetry with CAbility::Cost().
  // Unit: Gold (тип возврата)
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  Gold Cost() const noexcept { return ItemCost(); }
  // Localized display name via the generated loc token table, falling back
  // to Localizer_FindItemName and finally the internal name
  // (e.g. the Blink internal name). None when the handle is invalid or
  // neither source has a name.
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  fn::Option<std::string_view> Name() const noexcept {
    if (!h_.IsValid())
      return {};
#if FENTANYL_HAS_LOC_TOKENS
    if (auto s = loc::Name(loc::Kind::Name, NameHash()); s.HasValue())
      return s;
#endif
    if (detail::g_Api && detail::g_Api->Localizer_FindItemName) {
      std::string_view loc = detail::g_Api->Localizer_FindItemName(NameHash());
      if (!loc.empty())
        return loc;
    }
    std::string_view internal = GetName();
    if (!internal.empty())
      return internal;
    return {};
  }
  // Localized tooltip description via the generated loc token table
  // ("DOTA_Tooltip_ability_<internal>_Description", capitalized
  // "DOTA_Tooltip_Ability_..." tried as a second prefix in the fallback).
  // None when neither token resolves or the host only has a "#token_0x..."
  // missing-entry placeholder.
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  fn::Option<std::string_view> Description() const noexcept {
    if (!h_.IsValid())
      return {};
#if FENTANYL_HAS_LOC_TOKENS
    if (auto s = loc::Name(loc::Kind::Description, NameHash()); s.HasValue())
      return s;
#endif
    return detail::TryDescriptionToken(GetName(), "DOTA_Tooltip_ability_",
                                       "DOTA_Tooltip_Ability_");
  }
  // Icon identity: FNV-1a 32 of the normalized panorama/script icon path
  // (dota::loc::IconPathHash); the host resolves it to a path string via
  // host::loc::FindIcon. No texture manager involved. None when the
  // generated table has no icon for this item.
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  fn::Option<Hash32> IconId() const noexcept {
    if (!h_.IsValid())
      return {};
#if FENTANYL_HAS_LOC_TOKENS
    const uint32_t h = loc::IconPathHash(static_cast<ItemId>(NameHash()));
    if (h != 0u)
      return h;
#endif
    return {};
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void Sell() const noexcept {
    SubmitItemOrder(OrderType::SellItem, {}, {}, false, 0);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void Disassemble() const noexcept {
    SubmitItemOrder(OrderType::DisassembleItem, {}, {}, false, 0);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void SetCombineLock(bool locked) const noexcept {
    SubmitItemOrder(OrderType::SetItemCombineLock, {}, {}, false,
                    locked ? 1 : 0);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void MoveToSlot(Enum::InventorySlot slot) const noexcept {
    SubmitItemOrder(OrderType::MoveItem, {}, {}, false,
                    static_cast<int32_t>(slot));
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void DropAt(WorldPos pos, bool queue = false) const noexcept {
    SubmitItemOrder(OrderType::DropItem, {}, Vec3{pos.x, pos.y, pos.z}, queue,
                    0);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void DropAtFountain(bool queue = false) const noexcept {
    SubmitItemOrder(OrderType::DropItemAtFountain, {}, {}, queue, 0);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  inline void GiveTo(const CNPC &ally, bool queue = false) const noexcept;
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void EjectFromStash() const noexcept {
    SubmitItemOrder(OrderType::EjectItemFromStash, {}, {}, false, 0);
  }
  // Consume (order 41): drink/activate a charge item in place.
  // Example: `smoke.Consume();` Carries no target position.
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void Consume(bool queue = false) const noexcept {
    Consume(Enum::OrderPriority::StandardCast, queue);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void Consume(Enum::OrderPriority prio,
               bool queue = false) const noexcept {
    SubmitItemOrder(OrderType::ConsumeItem, {}, {}, queue, 0, prio);
  }
  // Neutral stash take (order 38): pull this neutral item from the team
  // stash onto the issuing hero. Example: `neutral_item.TakeFromStash();`
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void TakeFromStash(bool queue = false) const noexcept {
    TakeFromStash(Enum::OrderPriority::StandardCast, queue);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void TakeFromStash(Enum::OrderPriority prio,
                     bool queue = false) const noexcept {
    SubmitItemOrder(OrderType::TakeItemFromNeutralItemStash, {}, {}, queue, 0,
                      prio);
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  inline CBottle AsBottle() const noexcept;
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  inline CPowerTreads AsPowerTreads() const noexcept;
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  inline CVambrace AsVambrace() const noexcept;
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  inline CTierToken AsTierToken() const noexcept;
};

// Snapshot of C_DOTA_BaseNPC::m_CurrentQueuedOrder (FIELD_BLOB, 64 bytes).
// Field order mirrors server/CUnitOrders.hpp: opaque unit list, move
// destination, issuer/sequence, order type, target/ability indices, flags.
// Layout is verified by static_assert below and by the regen-time blob
// surface check (the frozen blob_surface generator, BLOB_SURFACE_FIELDS).
struct QueuedOrder {
  uint8_t units_blob[24]{};          // m_nUnits (opaque engine unit list)
  Vec3 target_pos{};                 // m_vPosition
  int32_t issuer_player = -1;        // m_nIssuerPlayerIndex
  int32_t sequence = 0;              // m_nOrderSequenceNumber
  OrderType order = OrderType::None; // m_nOrderType
  int32_t target_index = -1;  // m_nTargetIndex (entity index, not a Handle)
  int32_t ability_index = -1; // m_nAbilityIndex (entity index, not a Handle)
  uint32_t flags = 0;         // m_nFlags
  uint32_t reserved_ = 0;
};
static_assert(sizeof(QueuedOrder) == 64,
              "QueuedOrder must match the 64-byte m_CurrentQueuedOrder BLOB");

class CNPC : public CEntity {
public:
  using CEntity::CEntity;

  // §4.4: мана может отсутствовать до OnNpcSpawned — пусто, а не 0.
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  fn::Option<float> Mana() const noexcept {
#if defined(DOTA_BACKEND_DIRECT)
    if (auto *p = detail::raw::ResolveRaw<::sdk::C_DOTA_BaseNPC>(h_))
      return fn::Option<float>{p->m_flMana()};
#endif
    if (!h_.IsValid() || !detail::g_Api || !detail::g_Api->NPC_GetMana)
      return {};
    if (!IsLive())
      return {};
    return fn::Option<float>{detail::g_Api->NPC_GetMana(h_)};
  }
  // 1:1 over the same NPC_GetMaxMana verb that low::NpcMaxMana reads.
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  fn::Option<float> MaxMana() const noexcept {
#if defined(DOTA_BACKEND_DIRECT)
    if (auto *p = detail::raw::ResolveRaw<::sdk::C_DOTA_BaseNPC>(h_))
      return fn::Option<float>{p->m_flMaxMana()};
#endif
    if (!h_.IsValid() || !detail::g_Api || !detail::g_Api->NPC_GetMaxMana)
      return {};
    if (!IsLive())
      return {};
    return fn::Option<float>{detail::g_Api->NPC_GetMaxMana(h_)};
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  float ManaPct() const noexcept {
    float max_m = MaxMana().ValueOr(0.0f);
    if (max_m <= 0.0f)
      return 0.0f;
    float pct = Mana().ValueOr(0.0f) / max_m;
    return pct < 0.0f ? 0.0f : (pct > 1.0f ? 1.0f : pct);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  float MissingMana() const noexcept {
    float diff = MaxMana().ValueOr(0.0f) - Mana().ValueOr(0.0f);
    return diff > 0.0f ? diff : 0.0f;
  }
  // Unit: Mana (тип возврата)
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  ::dota::Mana CurrentMana() const noexcept {
    return ::dota::Mana{Mana().ValueOr(0.0f)};
  }
  // Unit: Mana (тип возврата)
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  ::dota::Mana MissingManaTyped() const noexcept {
    return ::dota::Mana{MissingMana()};
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  float GetManaRegen() const noexcept {
    return detail::g_Api ? detail::g_Api->NPC_GetManaRegen(h_) : 0.0f;
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  float GetHealthRegen() const noexcept {
    return detail::g_Api ? detail::g_Api->NPC_GetHealthRegen(h_) : 0.0f;
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  float GetPhysicalArmor() const noexcept {
    return detail::g_Api ? detail::g_Api->NPC_GetPhysicalArmor(h_) : 0.0f;
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  float GetMagicalResistance() const noexcept {
    return detail::g_Api ? detail::g_Api->NPC_GetMagicalResistance(h_) : 0.25f;
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  float GetStatusResistance() const noexcept {
    return detail::g_Api ? detail::g_Api->NPC_GetStatusResistance(h_) : 0.0f;
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  float GetBarrier(Enum::DamageType dmg_type) const noexcept {
    return detail::g_Api ? detail::g_Api->NPC_GetBarrier(h_, dmg_type) : 0.0f;
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  float GetModifierProperty(Enum::ModifierFunction fn) const noexcept {
    return detail::g_Api ? detail::g_Api->NPC_GetModifierProperty(h_, fn)
                         : 0.0f;
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  float GetModifierPropertyHighest(Enum::ModifierFunction fn) const noexcept {
    return detail::g_Api ? detail::g_Api->NPC_GetModifierPropertyHighest(h_, fn)
                         : 0.0f;
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  float EffectiveHP(
      Enum::DamageType dmg_type = Enum::DamageType::Physical) const noexcept {
    float hp = static_cast<float>(Hp().ValueOr(0));
    if (hp <= 0.0f)
      return 0.0f;
    float barrier = GetBarrier(dmg_type);
    if (dmg_type == Enum::DamageType::Physical) {
      // Каноническая формула — low::PhysicalDamageMultiplier (гейт G10math);
      // копий формулы здесь нет.
      return (hp + barrier) /
             low::PhysicalDamageMultiplier(GetPhysicalArmor());
    }
    if (dmg_type == Enum::DamageType::Magical) {
      return (hp + barrier) /
             low::MagicalDamageMultiplier(GetMagicalResistance());
    }
    return hp + barrier;
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  template <typename TraitT>
  size_t QueryCapabilitiesInto(std::span<TraitT> out,
                               bool only_castable = true) const noexcept;
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  template <typename TraitT>
  fn::Vec<TraitT, 32>
  QueryCapabilitiesVec(bool only_castable = true) const noexcept;
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  template <typename TraitT>
  [[deprecated("Use QueryCapabilitiesInto/QueryCapabilitiesVec")]]
  std::span<const TraitT>
  QueryCapabilities(bool only_castable = true) const noexcept;

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  float MoveSpeed() const noexcept {
#if defined(DOTA_BACKEND_DIRECT)
    if (auto *p = detail::raw::ResolveRaw<::sdk::C_DOTA_BaseNPC>(h_))
      return static_cast<float>(p->m_iMoveSpeed());
#endif
    return detail::g_Api ? detail::g_Api->NPC_GetMoveSpeed(h_) : 0.0f;
  }
  // Unit: Distance (тип возврата)
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  Distance AttackRange() const noexcept {
#if defined(DOTA_BACKEND_DIRECT)
    if (auto *p = detail::raw::ResolveRaw<::sdk::C_DOTA_BaseNPC>(h_))
      return Distance{static_cast<float>(p->m_iAttackRange())};
#endif
    return Distance{static_cast<float>(
        detail::g_Api ? detail::g_Api->NPC_GetAttackRange(h_) : 0)};
  }
  bool IsInAttackRange(CEntity target,
                       Distance extra_buffer = Distance{0.0f}) const noexcept {
    return IsInRange(target, AttackRange() + extra_buffer);
  }
  // Unit: AngleDeg (тип возврата)
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  AngleDeg Yaw() const noexcept {
#if defined(DOTA_BACKEND_DIRECT)
    if (auto *p = detail::raw::ResolveRaw<::sdk::C_BaseEntity>(h_)) {
      if (auto *sn =
              static_cast<::sdk::CGameSceneNode *>(p->m_pGameSceneNode())) {
        return AngleDeg{sn->m_angAbsRotation().yaw};
      }
    }
#endif
    if (const auto *snap = Snapshot())
      return AngleDeg{snap->yaw};
    return AngleDeg{0.0f};
  }
  // What: canonical short spelling of Yaw() (D-14: Facing, not Yaw/Rotation).
  // Low-level: same read as Yaw(); no extra cost.
  // Cost: no allocation, no extra verbs, no locks.
  // Thread: game thread, tick phase that may read entities.
  // Unit: AngleDeg (тип возврата)
  // Thread level: Game
  // Phase: game thread, tick phase that may read entities.
  // Price: Costly — no allocation, no extra verbs, no locks.
  // Source: —
  // Since: —
  AngleDeg Facing() const noexcept { return Yaw(); }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  Vector Forward2D() const noexcept {
    float rad = Yaw().AsRadians().value();
    return Vector{std::cos(rad), std::sin(rad), 0.0f};
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  Vector PosInFront(Distance dist) const noexcept {
    return Pos().ValueOr(Vector{}) + Forward2D() * dist.units;
  }
  bool IsFacing(CEntity target,
                AngleDeg max_half_angle = AngleDeg{45.0f}) const noexcept {
    if (!h_.IsValid() || !target.Id().IsValid())
      return false;
    Vector my_pos = Pos().ValueOr(Vector{});
    Vector tgt_pos = target.Pos().ValueOr(Vector{});
    if (my_pos.DistanceSqr2D(tgt_pos) <= 1e-6f)
      return true;
    AngleDeg to_target{my_pos.AngleTo2D(tgt_pos)};
    return std::fabs(Yaw().DeltaTo(to_target).degrees) <=
           max_half_angle.degrees;
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  int32_t GetHealthBarOffset(bool check_override = true) const noexcept {
    return detail::g_Api
               ? detail::g_Api->NPC_GetHealthBarOffset(h_, check_override)
               : 0;
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool HasState(Enum::ModifierState state) const noexcept {
    return detail::g_Api ? detail::g_Api->NPC_HasState(h_, state) : false;
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool IsRooted() const noexcept {
    return HasState(Enum::ModifierState::Rooted);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool IsDisarmed() const noexcept {
    return HasState(Enum::ModifierState::Disarmed);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool IsMuted() const noexcept { return HasState(Enum::ModifierState::Muted); }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool IsInvisible() const noexcept {
    return HasState(Enum::ModifierState::Invisible);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool IsMagicImmune() const noexcept {
    return HasState(Enum::ModifierState::MagicImmune);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool IsStunned() const noexcept {
    return HasState(Enum::ModifierState::Stunned);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool IsSilenced() const noexcept {
    return HasState(Enum::ModifierState::Silenced);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool IsHexed() const noexcept { return HasState(Enum::ModifierState::Hexed); }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool IsInvulnerable() const noexcept {
    return HasState(Enum::ModifierState::Invulnerable);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool IsAttackImmune() const noexcept {
    return HasState(Enum::ModifierState::AttackImmune);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool IsDebuffImmune() const noexcept {
    return HasState(Enum::ModifierState::DebuffImmune);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool CanAct() const noexcept {
    return IsAlive() && !IsStunned() && !IsHexed();
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool CanCastSpells() const noexcept { return CanAct() && !IsSilenced(); }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool CanUseItems() const noexcept { return CanAct() && !IsMuted(); }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool CanAttack() const noexcept { return CanAct() && !IsDisarmed(); }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool IsRunning() const noexcept {
    return detail::g_Api ? detail::g_Api->NPC_IsRunning(h_) : false;
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool IsChannellingAbility() const noexcept {
    return detail::g_Api ? detail::g_Api->NPC_IsChannelling(h_) : false;
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool IsChanneling() const noexcept { return IsChannellingAbility(); }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool IsDisabled() const noexcept {
    return IsStunned() || IsHexed() || IsSilenced();
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool IsVisibleToEnemies() const noexcept {
    return detail::g_Api ? detail::g_Api->NPC_IsVisibleToEnemies(h_) : false;
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool IsIllusion() const noexcept {
#if defined(DOTA_BACKEND_DIRECT)
    if (auto *p = detail::raw::ResolveRaw<::sdk::C_DOTA_BaseNPC>(h_))
      return p->m_bIsIllusion();
#endif
    return detail::g_Api ? detail::g_Api->NPC_IsIllusion(h_) : false;
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool IsClone() const noexcept {
    return detail::g_Api ? detail::g_Api->NPC_IsClone(h_) : false;
  }

  // Bone names have no typed-ID registry; the name stays a string, but a
  // missing bridge yields empty, not a guessed position.
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  fn::Option<Vector> BonePos(std::string_view bone_or_attachment) const noexcept {
    if (!detail::g_Api || !detail::g_Api->NPC_GetBonePos)
      return {};
    return fn::Option<Vector>{
        detail::g_Api->NPC_GetBonePos(h_, bone_or_attachment)};
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  [[deprecated("Use typed ItemId/AbilityId/BuffId/SpecialKey or generated "
               "dota:: classes instead of magic strings")]]
  CItem Item(std::string_view name,
             bool include_backpack = false) const noexcept {
    return (h_.IsValid() && detail::g_Api && detail::g_Api->NPC_GetItem)
               ? CItem(detail::g_Api->NPC_GetItem(h_, name, !include_backpack))
               : CItem{};
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  [[deprecated("Use typed ItemId/AbilityId/BuffId/SpecialKey or generated "
               "dota:: classes instead of magic strings")]]
  CItem GetItem(std::string_view name,
                bool only_active_slots = true) const noexcept {
    return (h_.IsValid() && detail::g_Api && detail::g_Api->NPC_GetItem)
               ? CItem(detail::g_Api->NPC_GetItem(h_, name, only_active_slots))
               : CItem{};
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  CItem GetItemById(Hash32 item_id_hash,
                    bool only_active_slots = true) const noexcept {
    return detail::g_Api ? CItem(detail::g_Api->NPC_GetItemById(
                               h_, item_id_hash, only_active_slots))
                         : CItem{};
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  CAbility GetAbilityById(Hash32 ability_id_hash) const noexcept {
    return detail::g_Api ? CAbility(detail::g_Api->NPC_GetAbilityById(
                               h_, ability_id_hash))
                         : CAbility{};
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool HasModifierById(Hash32 buff_id_hash) const noexcept {
    return detail::g_Api ? detail::g_Api->NPC_HasModifierById(h_, buff_id_hash)
                         : false;
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  CModifier GetModifierById(Hash32 buff_id_hash) const noexcept {
    return detail::g_Api
               ? CModifier(detail::g_Api->NPC_GetModifierById(h_, buff_id_hash))
               : CModifier{};
  }

  // Typed ID overloads (SAM-91): strong IDs need no static_cast at the
  // call site. Same verbs as the Hash32 versions above, no new ABI.
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  CAbility Ability(AbilityId id) const noexcept {
    return GetAbilityById(static_cast<Hash32>(id));
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  CItem Item(ItemId id, bool include_backpack = false) const noexcept {
    return GetItemById(static_cast<Hash32>(id), !include_backpack);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool HasBuff(BuffId id) const noexcept {
    return HasModifierById(static_cast<Hash32>(id));
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  CModifier GetBuff(BuffId id) const noexcept {
    return GetModifierById(static_cast<Hash32>(id));
  }
  // Unit: Duration (тип возврата)
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  Duration BuffRemaining(BuffId id) const noexcept {
    return GetBuff(id).Remaining();
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  ::dota::Stacks BuffStacks(BuffId id) const noexcept {
    return GetBuff(id).GetStacks();
  }

  // SAM-141 typed buff queries (codegen_v4.md §3.2). The Buff concept keeps
  // misuse a compile error naming dota::Buff (e.g. Remaining<int>).
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  template <Buff B> bool HasBuff() const noexcept {
    return HasModifierById(static_cast<Hash32>(B::kId));
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  template <Buff B> bool Has() const noexcept { return HasBuff<B>(); }
  // Has<A> for an ability/item A with kApplies (task K6): any of its effects
  // present on this unit. No new ABI: one HasModifierById per applied buff.
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  template <AbilityWithApplies A> bool Has() const noexcept {
    for (BuffId id : A::kApplies) {
      if (HasModifierById(static_cast<Hash32>(id)))
        return true;
    }
    return false;
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  template <Buff B> fn::Option<B> GetBuff() const noexcept {
    CModifier m = GetModifierById(static_cast<Hash32>(B::kId));
    if (!m)
      return {};
    return B(m.Id());
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  template <Buff B> fn::Option<B> Get() const noexcept { return GetBuff<B>(); }
  // Unit: Duration (тип возврата)
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  template <Buff B> Duration Remaining() const noexcept {
    return GetBuff(B::kId).Remaining();
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  template <Buff B> ::dota::Stacks Stacks() const noexcept {
    return GetBuff(B::kId).GetStacks();
  }
  // Typed single-state check over the same NPC_HasState verbs as States().
  // Sleep/Fear/Taunt/Break have no ModifierState counterpart and always
  // read false here; they still appear in generated BuffOf::kStates.
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool Has(State s) const noexcept {
    switch (s) {
    case State::Stunned: return HasState(Enum::ModifierState::Stunned);
    case State::Hexed: return HasState(Enum::ModifierState::Hexed);
    case State::Rooted: return HasState(Enum::ModifierState::Rooted);
    case State::Silenced: return HasState(Enum::ModifierState::Silenced);
    case State::Muted: return HasState(Enum::ModifierState::Muted);
    case State::Disarmed: return HasState(Enum::ModifierState::Disarmed);
    case State::Invisible: return HasState(Enum::ModifierState::Invisible);
    case State::Invulnerable:
      return HasState(Enum::ModifierState::Invulnerable);
    case State::MagicImmune:
      return HasState(Enum::ModifierState::MagicImmune);
    default: return false;
    }
  }
  // Disable mask over the six states with a ModifierState counterpart
  // (plan_v3 A-07: t.Disables()). Sleep/Fear/Taunt/Break are never set.
  // What: disable mask aggregated from the live state verbs.
  // Low-level: Has(State) over NPC_HasState verbs.
  // Cost: up to six verbs, no allocation.
  // Thread: any tick phase that may read entities.
  // Unit: —
  // Thread level: Any
  // Phase: any tick phase that may read entities.
  // Price: Costly — up to six verbs, no allocation.
  // Source: —
  // Since: —
  DisableSet Disables() const noexcept {
    DisableSet out{};
    if (Has(State::Stunned)) out |= Disable::Stun;
    if (Has(State::Hexed)) out |= Disable::Hex;
    if (Has(State::Rooted)) out |= Disable::Root;
    if (Has(State::Silenced)) out |= Disable::Silence;
    if (Has(State::Muted)) out |= Disable::Mute;
    if (Has(State::Disarmed)) out |= Disable::Disarm;
    return out;
  }
  // Unit states from the existing NPC_HasState verbs, not by enumerating
  // modifiers. Sleep/Fear/Taunt/Break have no ModifierState counterpart and
  // are never set here; AttackImmune/DebuffImmune are not K4 states.
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  StateSet States() const noexcept {
    StateSet out{};
    if (HasState(Enum::ModifierState::Stunned))
      out |= State::Stunned;
    if (HasState(Enum::ModifierState::Hexed))
      out |= State::Hexed;
    if (HasState(Enum::ModifierState::Rooted))
      out |= State::Rooted;
    if (HasState(Enum::ModifierState::Silenced))
      out |= State::Silenced;
    if (HasState(Enum::ModifierState::Muted))
      out |= State::Muted;
    if (HasState(Enum::ModifierState::Disarmed))
      out |= State::Disarmed;
    if (HasState(Enum::ModifierState::Invisible))
      out |= State::Invisible;
    if (HasState(Enum::ModifierState::Invulnerable))
      out |= State::Invulnerable;
    if (HasState(Enum::ModifierState::MagicImmune))
      out |= State::MagicImmune;
    return out;
  }
  // What: true when any state in the tag holds on this unit (plan_v3 A-07:
  // t.Has(Tag::Disabled) covers the whole disable class in one call).
  // Low-level: live NPC_HasState verbs first; on a miss, when the tag
  // intersects the codegen kCodedStates union, enumerates NPC_GetModifiers
  // and matches BuffId against the kCodedTags table (catches hex-class
  // states the verbs miss when the snapshot mask is not set).
  // Coverage note: only states present in the verbs or the kCodedTags rows
  // can report true; Sleep/Fear/Taunt resolve once codegen carries their
  // kStates facts. The snapshot holds 32 modifiers: past 32 live modifiers
  // the table path may miss a coded row (documented cap, no heap to grow).
  // Cost: up to nine verbs on the fast path; the table path adds one
  // NPC_GetModifiers verb plus one NameHash per active modifier; no allocation.
  // Thread: game thread, any tick phase that may read entities.
  // Unit: —
  // Thread level: Game
  // Phase: game thread, any tick phase that may read entities.
  // Price: Costly — up to nine verbs on the fast path; the table path adds one NPC_GetModifiers verb plus one NameHash per active modifier; no allocation.
  // Source: —
  // Since: —
  bool Has(Tag t) const noexcept {
    if ((States().mask & t.mask.mask) != 0u)
      return true;
    if ((t.mask.mask & tags_detail::kCodedStates.mask) == 0u)
      return false;
    Handle buf[32]{};
    const size_t n =
        detail::g_Api && detail::g_Api->NPC_GetModifiers
            ? detail::g_Api->NPC_GetModifiers(h_, buf, 32)
            : 0;
    for (size_t i = 0; i < n; ++i) {
      const BuffId id = static_cast<BuffId>(CModifier(buf[i]).NameHash());
      if (id == static_cast<BuffId>(0u))
        continue;
      for (const auto &row : tags_detail::kCodedTags) {
        if (row.id == id && (row.states.mask & t.mask.mask) != 0u)
          return true;
      }
    }
    return false;
  }
  // What: who applied buff B on this unit (plan_v3 A-07: t.Sources<X>).
  // Empty when the buff is absent or the caster is not visible.
  // Low-level: one NPC_GetModifierById verb plus one Modifier_GetCaster verb.
  // Cost: up to two verbs; no allocation, no locks.
  // Thread: game thread, any tick phase that may read entities.
  // Unit: —
  // Thread level: Game
  // Phase: game thread, any tick phase that may read entities.
  // Price: Costly — up to two verbs; no allocation, no locks.
  // Source: —
  // Since: —
  template <Buff B> fn::Option<CNPC> Sources() const noexcept {
    CModifier m = GetModifierById(static_cast<Hash32>(B::kId));
    if (!m)
      return {};
    CNPC caster = m.Caster();
    if (!caster)
      return {};
    return fn::Option<CNPC>{caster};
  }
  // What: why a unit state holds (plan_v3 B5-1): whether the live state
  // verb reports it, plus the strongest active source modifier carrying
  // the state (reference row in state_sources_detail), its caster,
  // remaining time, stacks and dispel level when known.
  // Empty when the state neither holds nor has a source modifier on
  // the unit, so a miss is distinct from "held by an unknown source".
  // Low-level: Has(State) plus one NPC_GetModifiers verb and one
  // NameHash per active modifier; remaining/caster/stacks from the
  // winning modifier's own verbs.
  // Cost: up to one modifier-list verb plus per-modifier verbs on the
  // small candidate set; no allocation, no locks (32-modifier cap, same
  // documented bound as Has(Tag)).
  // Thread: game thread, any tick phase that may read entities.
  // Unit: —
  // Thread level: Game
  // Phase: game thread, any tick phase that may read entities.
  // Price: Costly — up to one modifier-list verb plus per-modifier verbs on the small candidate set; no allocation, no locks (32-modifier cap, same documented bound as Has(Tag)).
  // Source: —
  // Since: —
  fn::Option<StateWhy> Why(State s) const noexcept;

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  template <typename ItemT>
  fn::Option<ItemT> Item(bool include_backpack = false) const noexcept {
    CItem it = GetItemById(static_cast<Hash32>(ItemT::kId), !include_backpack);
    if (!it)
      return {};
    return ItemT(it.Id());
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool HasItemById(Hash32 item_id_hash,
                   bool only_active_slots = true) const noexcept {
    return static_cast<bool>(GetItemById(item_id_hash, only_active_slots));
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  template <typename ItemT>
  bool HasItem(bool include_backpack = false) const noexcept {
    return HasItemById(static_cast<Hash32>(ItemT::kId), !include_backpack);
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  template <typename AbilityT> AbilityT GetAbility() const noexcept {
    return AbilityT(GetAbilityById(static_cast<Hash32>(AbilityT::kId)).Id());
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  template <typename TargetT> fn::Option<TargetT> As() const noexcept {
    if (!h_.IsValid() || !detail::g_Api ||
        !detail::g_Api->Data_GetRuntimeNameHash)
      return {};
    Hash32 target_hash = 0;
    if constexpr (requires { TargetT::kHeroId; }) {
      target_hash = static_cast<Hash32>(TargetT::kHeroId);
    } else if constexpr (requires { TargetT::kClassId; }) {
      target_hash = static_cast<Hash32>(TargetT::kClassId);
    } else {
      static_assert(
          requires { TargetT::kHeroId; } || requires { TargetT::kClassId; },
          "TargetT must define kHeroId or kClassId");
    }
    if (detail::g_Api->Data_GetRuntimeNameHash(h_) == target_hash) {
      return TargetT(h_);
    }
    return {};
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  CItem GetItemByIndex(int32_t slot) const noexcept {
    return detail::g_Api ? CItem(detail::g_Api->NPC_GetItemByIndex(h_, slot))
                         : CItem{};
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void SwapItems(Enum::InventorySlot from,
                 Enum::InventorySlot to) const noexcept {
    CItem it = GetItemInSlot(from);
    if (it)
      it.MoveToSlot(to);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  CItem GetItemInSlot(Enum::InventorySlot slot) const noexcept {
    if (!h_.IsValid() || !detail::g_Api)
      return {};
    const int32_t target_slot = static_cast<int32_t>(slot);
    if (detail::g_Api->NPC_GetItems) {
      Handle buf[64]{};
      size_t n = detail::g_Api->NPC_GetItems(h_, buf, 64);
      if (n > 64)
        n = 64;
      for (size_t i = 0; i < n; ++i) {
        CItem it(buf[i]);
        if (it && it.Slot() == target_slot)
          return it;
      }
      return {};
    }
    return GetItemByIndex(target_slot);
  }
  // COFF-safe core: writes into caller-provided storage, returns count.
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  size_t AbilitiesInto(std::span<CAbility> out) const noexcept {
    return detail::FetchNpcHandlesInto<CAbility, 64>(
        h_, detail::g_Api ? detail::g_Api->NPC_GetAbilities : nullptr, out);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  size_t ItemsInto(std::span<CItem> out) const noexcept {
    return detail::FetchNpcHandlesInto<CItem, 64>(
        h_, detail::g_Api ? detail::g_Api->NPC_GetItems : nullptr, out);
  }
  // Typed slot/charge/value facade (defined in dota/core_objects.hpp).
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  CInventory Inventory() const noexcept;
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  size_t ModifiersInto(std::span<CModifier> out) const noexcept {
    return detail::FetchNpcHandlesInto<CModifier, 64>(
        h_, detail::g_Api ? detail::g_Api->NPC_GetModifiers : nullptr, out);
  }
  // Value variants (defined in dota/query.hpp): fully caller-owned.
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  UnitStream<CAbility, 64> AbilitiesStream() const noexcept;
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  UnitStream<CItem, 64> ItemsStream() const noexcept;
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  UnitStream<CModifier, 64> ModifiersStream() const noexcept;
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  [[deprecated("Use AbilitiesInto(out) or AbilitiesStream(): shared static "
               "buffer is racy under fn::par")]]
  std::span<const CAbility> Abilities() const noexcept {
    // legacy: shared static buffer, kept for source compatibility only.
    DOTA_SCRATCH_TLS std::array<CAbility, 64> s_buf{};
    size_t n = AbilitiesInto(std::span<CAbility>(s_buf.data(), s_buf.size()));
    return {s_buf.data(), n};
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  [[deprecated("Use ItemsInto(out) or ItemsStream(): shared static buffer is "
               "racy under fn::par")]]
  std::span<const CItem> Items() const noexcept {
    // legacy: shared static buffer, kept for source compatibility only.
    DOTA_SCRATCH_TLS std::array<CItem, 64> s_buf{};
    size_t n = ItemsInto(std::span<CItem>(s_buf.data(), s_buf.size()));
    return {s_buf.data(), n};
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  [[deprecated("Use ModifiersInto(out) or ModifiersStream(): shared static "
               "buffer is racy under fn::par")]]
  std::span<const CModifier> Modifiers() const noexcept {
    // legacy: shared static buffer, kept for source compatibility only.
    DOTA_SCRATCH_TLS std::array<CModifier, 64> s_buf{};
    size_t n = ModifiersInto(std::span<CModifier>(s_buf.data(), s_buf.size()));
    return {s_buf.data(), n};
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  template <typename Pred>
  fn::Option<CAbility> FindAbility(Pred pred) const noexcept {
    CAbility buf[64]{};
    size_t n = AbilitiesInto(std::span<CAbility>(buf, 64));
    for (size_t i = 0; i < n; ++i) {
      if (buf[i] && pred(buf[i]))
        return buf[i];
    }
    return {};
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  template <typename Pred>
  fn::Option<CItem> FindItem(Pred pred) const noexcept {
    CItem buf[64]{};
    size_t n = ItemsInto(std::span<CItem>(buf, 64));
    for (size_t i = 0; i < n; ++i) {
      if (buf[i] && pred(buf[i]))
        return buf[i];
    }
    return {};
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  [[deprecated("Use typed ItemId/AbilityId/BuffId/SpecialKey or generated "
               "dota:: classes instead of magic strings")]]
  CAbility Ability(std::string_view name) const noexcept {
    return (h_.IsValid() && detail::g_Api && detail::g_Api->NPC_GetAbility)
               ? CAbility(detail::g_Api->NPC_GetAbility(h_, name))
               : CAbility{};
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  [[deprecated("Use typed ItemId/AbilityId/BuffId/SpecialKey or generated "
               "dota:: classes instead of magic strings")]]
  CAbility GetAbility(std::string_view name) const noexcept {
    return (h_.IsValid() && detail::g_Api && detail::g_Api->NPC_GetAbility)
               ? CAbility(detail::g_Api->NPC_GetAbility(h_, name))
               : CAbility{};
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  CAbility GetAbilityByIndex(int32_t index) const noexcept {
    return detail::g_Api
               ? CAbility(detail::g_Api->NPC_GetAbilityByIndex(h_, index))
               : CAbility{};
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  CAbility GetAbilityInSlot(Enum::AbilitySlot slot) const noexcept {
    return GetAbilityByIndex(static_cast<int32_t>(slot));
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  fn::Option<float> SpellAmplification() const noexcept {
    if (!detail::g_Api || !detail::g_Api->NPC_GetModifierProperty)
      return {};
    return fn::Option<float>{
        GetModifierProperty(Enum::ModifierFunction::SpellAmplifyPercentage) *
        0.01f};
  }
  // Unit: Distance (тип возврата)
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  fn::Option<Distance> HullRadius() const noexcept {
    if (!detail::g_Api || !detail::g_Api->NPC_GetHullRadius)
      return {};
    return fn::Option<Distance>{
        Distance{detail::g_Api->NPC_GetHullRadius(h_)}};
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  Vec3 PredictPos(Duration ahead, bool clamp_path = false) const noexcept {
    return PredictPos(ahead.seconds, clamp_path);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  Vec3 PredictPos(float time_ahead, bool clamp_path = false) const noexcept {
    return (detail::g_Api && detail::g_Api->NPC_PredictPos)
               ? detail::g_Api->NPC_PredictPos(h_, time_ahead, clamp_path)
               : Pos().ValueOr(Vector{});
  }
  // What: линейный прогноз позиции как значение с доверием (план v3 A-11).
  // Доверие: 0.9 — движется и виден, 0.6 — стоит, 0.3 — дормант/невидим,
  // 0 — цель невалидна. Модель — predict::kModelLinear.
  // Low-level: NPC_PredictPos + Velocity/IsDormant/Pos, без новых вербов.
  // Cost: до четырёх вербов; без аллокаций.
  // Thread: game thread, любая фаза чтения сущностей.
  // Unit: —
  // Thread level: Game
  // Phase: game thread, любая фаза чтения сущностей.
  // Price: Cheap — до четырёх вербов; без аллокаций.
  // Source: —
  // Since: —
  fn::Estimate<WorldPos> PosIn(Duration ahead) const noexcept {
    constexpr uint32_t kLinear = Hash("predict.linear");
    const Vec3 cur = Pos().ValueOr(Vector{});
    if (!h_.IsValid() || !IsAlive())
      return fn::Estimate<WorldPos>{WorldPos{cur.x, cur.y, cur.z}, 0.0f,
                                    kLinear};
    const Vec3 raw = PredictPos(ahead.seconds, true);
    const WorldPos p{raw.x, raw.y, raw.z};
    if (IsDormant())
      return fn::Estimate<WorldPos>{p, 0.3f, kLinear};
    const Vec3 vel = Velocity();
    const bool moving =
        (vel.x * vel.x + vel.y * vel.y) > 25.0f * 25.0f;
    return fn::Estimate<WorldPos>{p, moving ? 0.9f : 0.6f, kLinear};
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  std::span<const ActionInfo> AllActions() const noexcept {
    return (detail::g_Api && detail::g_Api->NPC_GetAllActions)
               ? detail::g_Api->NPC_GetAllActions(h_)
               : std::span<const ActionInfo>{};
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  [[deprecated("Use typed ItemId/AbilityId/BuffId/SpecialKey or generated "
               "dota:: classes instead of magic strings")]]
  CModifier Buff(std::string_view name) const noexcept {
    return (h_.IsValid() && detail::g_Api && detail::g_Api->NPC_GetModifier)
               ? CModifier(detail::g_Api->NPC_GetModifier(h_, name))
               : CModifier{};
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  [[deprecated("Use typed ItemId/AbilityId/BuffId/SpecialKey or generated "
               "dota:: classes instead of magic strings")]]
  CModifier GetModifier(std::string_view name) const noexcept {
    return (h_.IsValid() && detail::g_Api && detail::g_Api->NPC_GetModifier)
               ? CModifier(detail::g_Api->NPC_GetModifier(h_, name))
               : CModifier{};
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  [[deprecated("Use typed ItemId/AbilityId/BuffId/SpecialKey or generated "
               "dota:: classes instead of magic strings")]]
  bool HasModifier(std::string_view name) const noexcept {
    return h_.IsValid() && detail::g_Api && detail::g_Api->NPC_GetModifier &&
           detail::g_Api->NPC_GetModifier(h_, name).IsValid();
  }

  // ---- CDOTA_BaseNPC VScript getters backed by existing schema/ABI rows ----

  // Unit: Distance
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: offline FieldId::m_flBoundingRadius (server)
  // Since: —
  Distance BoundingRadius2D() const noexcept {
    return Distance{Field<schema::FieldId::m_flBoundingRadius>()};
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: offline FieldId::m_bCanSellItems (server)
  // Since: —
  bool CanSellItems() const noexcept {
    return Field<schema::FieldId::m_bCanSellItems>();
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: offline FieldId::m_flAdditionalBattleMusicWeight (server)
  // Since: —
  float GetAdditionalBattleMusicWeight() const noexcept {
    return Field<schema::FieldId::m_flAdditionalBattleMusicWeight>();
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: offline FieldId::m_hAggroTarget (server)
  // Since: —
  Handle GetAggroTarget() const noexcept {
    return Field<schema::FieldId::m_hAggroTarget>();
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: offline FieldId::m_hCursorTarget (server)
  // Since: —
  Handle GetCursorCastTarget() const noexcept {
    return Field<schema::FieldId::m_hCursorTarget>();
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: offline FieldId::m_hForceAttackTarget (server)
  // Since: —
  Handle GetForceAttackTarget() const noexcept {
    return Field<schema::FieldId::m_hForceAttackTarget>();
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: offline FieldId::m_hActiveAbility (server)
  // Since: —
  CAbility GetCurrentActiveAbility() const noexcept {
    return CAbility{Field<schema::FieldId::m_hActiveAbility>()};
  }

  // Unit: Distance
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: offline FieldId::m_iAttackRangeBuffer (server)
  // Since: —
  Distance GetAttackRangeBuffer() const noexcept {
    return Distance{
        static_cast<float>(Field<schema::FieldId::m_iAttackRangeBuffer>())};
  }
  // Unit: Distance
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: offline FieldId::m_flBaseAttackRange (server)
  // Since: —
  Distance GetBaseAttackRange() const noexcept {
    return Distance{Field<schema::FieldId::m_flBaseAttackRange>()};
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  float GetAttacksPerSecond() const noexcept {
    const float seconds = SecondsPerAttack().seconds;
    return seconds > 0.0f ? 1.0f / seconds : 0.0f;
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  float GetDisplayAttackSpeed() const noexcept {
    return static_cast<float>(BaseAttackSpeed()) * AttackSpeed();
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  float GetIncreasedAttackSpeed() const noexcept {
    return (AttackSpeed() - 1.0f) * 100.0f;
  }

  // Unit: Distance
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: offline FieldId::m_iDayTimeVisionRange (server)
  // Since: —
  Distance GetBaseDayTimeVisionRange() const noexcept {
    return Distance{
        static_cast<float>(Field<schema::FieldId::m_iDayTimeVisionRange>())};
  }
  // Unit: Distance
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: offline FieldId::m_iNightTimeVisionRange (server)
  // Since: —
  Distance GetBaseNightTimeVisionRange() const noexcept {
    return Distance{
        static_cast<float>(Field<schema::FieldId::m_iNightTimeVisionRange>())};
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: offline FieldId::m_flHealthRegen (server)
  // Since: —
  float GetBaseHealthRegen() const noexcept {
    return Field<schema::FieldId::m_flHealthRegen>();
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: offline FieldId::m_flMagicalResistanceValue (server)
  // Since: —
  float GetBaseMagicalResistanceValue() const noexcept {
    return Field<schema::FieldId::m_flMagicalResistanceValue>();
  }
  // Unit: Health
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: offline FieldId::m_flBaseMaxHealth (server)
  // Since: —
  dota::Health GetBaseMaxHealth() const noexcept {
    return dota::Health{
        static_cast<int32_t>(Field<schema::FieldId::m_flBaseMaxHealth>())};
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: offline FieldId::m_flManaRegenGain (server)
  // Since: —
  float GetBonusManaRegen() const noexcept {
    return Field<schema::FieldId::m_flManaRegenGain>();
  }
  // Unit: Distance
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: offline FieldId::m_flCollisionPadding (server)
  // Since: —
  Distance GetCollisionPadding() const noexcept {
    return Distance{Field<schema::FieldId::m_flCollisionPadding>()};
  }
  // Unit: Distance (тип возврата)
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  fn::Option<Distance> GetPaddedCollisionRadius() const noexcept {
    if (auto hull = HullRadius())
      return fn::Option<Distance>{*hull + GetCollisionPadding()};
    return {};
  }

  // Unit: Duration
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: offline FieldId::m_flCreationTime (server)
  // Since: —
  Duration GetCreationTime() const noexcept {
    return Duration{Field<schema::FieldId::m_flCreationTime>()};
  }
  // Unit: Duration
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: offline FieldId::m_flLastAttackTime (server)
  // Since: —
  Duration GetLastAttackTime() const noexcept {
    return Duration{Field<schema::FieldId::m_flLastAttackTime>()};
  }
  // Unit: Duration
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: offline FieldId::m_flLastDamageTime (server)
  // Since: —
  Duration GetLastDamageTime() const noexcept {
    return Duration{Field<schema::FieldId::m_flLastDamageTime>()};
  }
  // Unit: Duration
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: offline FieldId::m_flLastIdleChangeTime (server)
  // Since: —
  Duration GetLastIdleChangeTime() const noexcept {
    return Duration{Field<schema::FieldId::m_flLastIdleChangeTime>()};
  }
  // Unit: Duration (тип возврата)
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  Duration TimeUntilNextAttack() const noexcept {
    const float now = detail::g_Api && detail::g_Api->GameRules_GetGameTime
                          ? detail::g_Api->GameRules_GetGameTime()
                          : 0.0f;
    const float ready =
        GetLastAttackTime().seconds + SecondsPerAttack().seconds;
    return Duration{ready > now ? ready - now : 0.0f};
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool AttackReady() const noexcept {
    return CanAttack() && TimeUntilNextAttack().seconds <= 0.0f;
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  int32_t GetOpposingTeamNumber() const noexcept {
    const Enum::TeamNum team = Team();
    if (team == Enum::TeamNum::Radiant)
      return static_cast<int32_t>(Enum::TeamNum::Dire);
    if (team == Enum::TeamNum::Dire)
      return static_cast<int32_t>(Enum::TeamNum::Radiant);
    return static_cast<int32_t>(Enum::TeamNum::None);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool IsOpposingTeam(int32_t team_number) const noexcept {
    return IsOpposingTeam(static_cast<Enum::TeamNum>(team_number));
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool IsOpposingTeam(Enum::TeamNum team) const noexcept {
    return team != Enum::TeamNum::None && Team() != team &&
           Team() != Enum::TeamNum::None;
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: offline FieldId::m_hGoalEntity (server)
  // Since: —
  Handle GetInitialGoalEntity() const noexcept {
    return Field<schema::FieldId::m_hGoalEntity>();
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: offline FieldId::m_vInitialGoalPosition (server)
  // Since: —
  Vec3 GetInitialGoalPosition() const noexcept {
    return Vec3{Field<schema::FieldId::m_vInitialGoalPosition>()};
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: offline FieldId::m_nSoleControllingPlayer (server)
  // Since: —
  int32_t GetMainControllingPlayer() const noexcept {
    return Field<schema::FieldId::m_nSoleControllingPlayer>();
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: offline FieldId::m_nPlayerOwnerID (server)
  // Since: —
  int32_t GetPlayerOwnerID() const noexcept {
    return Field<schema::FieldId::m_nPlayerOwnerID>();
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: offline FieldId::m_bMustReachEachGoalEntity (server)
  // Since: —
  bool GetMustReachEachGoalEntity() const noexcept {
    return Field<schema::FieldId::m_bMustReachEachGoalEntity>();
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: offline FieldId::m_bNeverMoveToClearSpace (server)
  // Since: —
  bool GetNeverMoveToClearSpace() const noexcept {
    return Field<schema::FieldId::m_bNeverMoveToClearSpace>();
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: offline FieldId::m_bHasInventory (server)
  // Since: —
  bool HasInventory() const noexcept {
    return Field<schema::FieldId::m_bHasInventory>();
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool HasAttackCapability() const noexcept {
    return AttackCapability() != Enum::AttackCapability::None;
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: offline FieldId::m_eMovementCapability (server)
  // Since: —
  bool HasFlyMovementCapability() const noexcept {
    return (Field<schema::FieldId::m_eMovementCapability>() &
            static_cast<int32_t>(
                Enum::UnitMoveCapability::DOTA_UNIT_CAP_MOVE_FLY)) != 0;
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: offline FieldId::m_eMovementCapability (server)
  // Since: —
  bool HasGroundMovementCapability() const noexcept {
    return (Field<schema::FieldId::m_eMovementCapability>() &
            static_cast<int32_t>(
                Enum::UnitMoveCapability::DOTA_UNIT_CAP_MOVE_GROUND)) != 0;
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: offline FieldId::m_eMovementCapability (server)
  // Since: —
  bool HasMovementCapability() const noexcept {
    return Field<schema::FieldId::m_eMovementCapability>() != 0;
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool IsBlind() const noexcept { return HasState(detail::kNpcStateBlind); }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool IsBlockDisabled() const noexcept {
    return HasState(detail::kNpcStateBlockDisabled);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool IsCommandRestricted() const noexcept {
    return HasState(detail::kNpcStateCommandRestricted);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool IsDominated() const noexcept {
    return HasState(detail::kNpcStateDominated);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool IsEvadeDisabled() const noexcept {
    return HasState(detail::kNpcStateEvadeDisabled);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool IsFrozen() const noexcept { return HasState(detail::kNpcStateFrozen); }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool IsLowAttackPriority() const noexcept {
    return HasState(detail::kNpcStateLowAttackPriority);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool IsNightmared() const noexcept {
    return HasState(detail::kNpcStateNightmared);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool IsOutOfGame() const noexcept {
    return HasState(detail::kNpcStateOutOfGame);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool IsSpeciallyDeniable() const noexcept {
    return HasState(detail::kNpcStateSpeciallyDeniable);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool IsUnableToMiss() const noexcept {
    return HasState(detail::kNpcStateUnableToMiss);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool IsUnselectable() const noexcept {
    return HasState(detail::kNpcStateUnselectable);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool IsUntargetable() const noexcept {
    return HasState(detail::kNpcStateUntargetable) ||
           HasState(detail::kNpcStateUntargetableAllied) ||
           HasState(detail::kNpcStateUntargetableEnemy) ||
           HasState(detail::kNpcStateUntargetableSelf);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool PassivesDisabled() const noexcept {
    return HasState(detail::kNpcStatePassivesDisabled);
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: offline FieldId::m_bIsPhantom (server)
  // Since: —
  bool IsPhantom() const noexcept {
    return Field<schema::FieldId::m_bIsPhantom>();
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: offline FieldId::m_bIsRealHero (server)
  // Since: —
  bool IsRealHero() const noexcept {
    return Field<schema::FieldId::m_bIsRealHero>();
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: offline FieldId::m_bCanRespawn (server)
  // Since: —
  bool UnitCanRespawn() const noexcept {
    return Field<schema::FieldId::m_bCanRespawn>();
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: offline FieldId::m_bPrevProvidesVision (server)
  // Since: —
  bool ProvidesVision() const noexcept {
    return Field<schema::FieldId::m_bPrevProvidesVision>();
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool IsCreature() const noexcept {
    return NameHash() == static_cast<Hash32>(UnitClassId::Creature);
  }

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
private:
  CAbility ResolveTreeCutter() const noexcept {
    static constexpr std::array<ItemId, 4> kCutterItems = {
        ItemId::QuellingBlade,
        ItemId::Bfury,
        ItemId::Tango,
        ItemId::TangoSingle,
    };
    CAbility fallback{};
    for (ItemId id : kCutterItems) {
      CItem it = GetItemById(static_cast<Hash32>(id), true);
      if (!it)
        continue;
      if (it.IsCastable())
        return it;
      if (!fallback)
        fallback = it;
    }
    return fallback;
  }

  void SubmitUnitOrder(OrderType ord, Handle target_unit, Vector target_pos,
                       bool queue, bool execute_fast, Enum::OrderPriority prio,
                       Handle ability = {},
                       int32_t int_param = 0) const noexcept {
    if (!h_.IsValid() || !detail::g_Api || !detail::g_Api->Order_Submit)
      return;
    OrderEvent ev{};
    ev.order = ord;
    ev.issuer = h_;
    ev.target_unit = target_unit;
    ev.target_pos = target_pos;
    ev.ability = ability;
    ev.queue = queue;
    ev.execute_fast = execute_fast;
    ev.int_param = int_param;
    detail::g_Api->Order_Submit(ev, static_cast<int32_t>(prio),
                                detail::kDefaultOrderTtlMs);
  }

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
public:
  void MoveTo(Vector pos, bool queue = false,
              bool execute_fast = false) const noexcept {
    MoveTo(pos, Enum::OrderPriority::Move, queue, execute_fast);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void MoveTo(Vector pos, Enum::OrderPriority prio, bool queue = false,
              bool execute_fast = false) const noexcept {
    SubmitUnitOrder(OrderType::MoveToPosition, {}, pos, queue, execute_fast,
                    prio);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void AttackMoveTo(WorldPos pos, bool queue = false) const noexcept {
    SubmitUnitOrder(OrderType::AttackMove, {}, Vec3{pos.x, pos.y, pos.z}, queue,
                    false, Enum::OrderPriority::Move);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void PatrolTo(WorldPos pos, bool queue = false) const noexcept {
    SubmitUnitOrder(OrderType::Patrol, {}, Vec3{pos.x, pos.y, pos.z}, queue,
                    false, Enum::OrderPriority::Patrol);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void MoveToDirection(WorldPos pos, bool queue = false) const noexcept {
    SubmitUnitOrder(OrderType::MoveToDirection, {}, Vec3{pos.x, pos.y, pos.z},
                    queue, false, Enum::OrderPriority::Move);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void PickUpItem(CEntity physical_item, bool queue = false) const noexcept {
    if (!physical_item)
      return;
    SubmitUnitOrder(OrderType::PickupItem, physical_item.Id(),
                    physical_item.Pos().ValueOr(Vector{}), queue, false,
                    Enum::OrderPriority::Move);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void PickUpRune(CEntity rune, bool queue = false) const noexcept {
    if (!rune)
      return;
    SubmitUnitOrder(OrderType::PickupRune, rune.Id(),
                    rune.Pos().ValueOr(Vector{}), queue, false,
                    Enum::OrderPriority::Move);
  }
  void CutTree(uint32_t tree_id, CAbility cutter = {},
               bool queue = false) const noexcept {
    if (!cutter)
      cutter = ResolveTreeCutter();
    SubmitUnitOrder(OrderType::CastTargetTree, {}, {}, queue, false,
                    Enum::OrderPriority::StandardCast, cutter.Id(),
                    static_cast<int32_t>(tree_id));
  }
  void CutTree(CEntity temp_tree, CAbility cutter = {},
               bool queue = false) const noexcept {
    if (!temp_tree)
      return;
    if (!cutter)
      cutter = ResolveTreeCutter();
    int32_t idx = temp_tree.Index();
    SubmitUnitOrder(OrderType::CastTargetTree, temp_tree.Id(),
                    temp_tree.Pos().ValueOr(Vector{}), queue, false,
                    Enum::OrderPriority::StandardCast, cutter.Id(),
                    idx > 0 ? idx : 0);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void TrainAbility(CAbility ab, bool queue = false) const noexcept {
    if (!ab)
      return;
    SubmitUnitOrder(OrderType::TrainAbility, {}, {}, queue, false,
                    Enum::OrderPriority::StandardCast, ab.Id());
  }
  // Follow-move (order 2): trail a unit instead of a ground position.
  // Example: `hero.MoveToTarget(ally);`
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void MoveToTarget(const CNPC &target, bool queue = false) const noexcept {
    MoveToTarget(target, Enum::OrderPriority::Move, queue);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void MoveToTarget(const CNPC &target, Enum::OrderPriority prio,
                    bool queue = false) const noexcept {
    if (!target)
      return;
    SubmitUnitOrder(OrderType::MoveToTarget, target.Id(), {}, queue, false,
                    prio);
  }
  // Taunt (order 22): play the hero taunt, interrupts nothing.
  // Example: `hero.Taunt();`
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void Taunt(bool queue = false) const noexcept {
    Taunt(Enum::OrderPriority::StandardCast, queue);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void Taunt(Enum::OrderPriority prio, bool queue = false) const noexcept {
    SubmitUnitOrder(OrderType::Taunt, {}, {}, queue, false, prio);
  }
  // Ability ping (order 27): ally-visible ping of one ability icon.
  // Example: `hero.PingAbility(ultimate);`
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void PingAbility(CAbility ab, bool queue = false) const noexcept {
    if (!ab)
      return;
    SubmitUnitOrder(OrderType::PingAbility, {}, {}, queue, false,
                    Enum::OrderPriority::StandardCast, ab.Id());
  }
  // Resume (order 33): continue the previously interrupted order.
  // Example: `hero.Continue();`
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void Continue(bool queue = false) const noexcept {
    SubmitUnitOrder(OrderType::Continue, {}, {}, queue, false,
                    Enum::OrderPriority::Hold);
  }
  // Cancel vector targeting (order 34): drop an armed vector-target cast.
  // Example: `hero.CancelVectorTarget();`
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void CancelVectorTarget(bool queue = false) const noexcept {
    SubmitUnitOrder(OrderType::VectorTargetCanceled, {}, {}, queue, false,
                    Enum::OrderPriority::StandardCast);
  }
  // River paint (order 35): spray at a ground point.
  // Example: `hero.CastRiverPaint(cursor);`
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void CastRiverPaint(WorldPos pos, bool queue = false) const noexcept {
    SubmitUnitOrder(OrderType::CastRiverPaint, {},
                    Vec3{pos.x, pos.y, pos.z}, queue, false,
                    Enum::OrderPriority::StandardCast);
  }
  // Pregame item assignment (order 36): numeric assignment payload rides
  // int_param; the engine interprets it, the SDK carries it opaquely.
  // Example: `hero.PregameAdjustItemAssignment(slot);`
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void PregameAdjustItemAssignment(int32_t assignment,
                                   bool queue = false) const noexcept {
    SubmitUnitOrder(OrderType::PregameAdjustItemAssignment, {}, {}, queue,
                    false, Enum::OrderPriority::StandardCast, {},
                    assignment);
  }
  // Relative move (order 39): step by a local offset, not a world point.
  // Example: `hero.MoveRelative(Vector{100.0f, 0.0f, 0.0f});`
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void MoveRelative(Vector offset, bool queue = false) const noexcept {
    MoveRelative(offset, Enum::OrderPriority::Move, queue);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void MoveRelative(Vector offset, Enum::OrderPriority prio,
                    bool queue = false) const noexcept {
    SubmitUnitOrder(OrderType::MoveRelative, {}, offset, queue, false, prio);
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void Attack(const CNPC &target, bool queue = false) const noexcept {
    AttackTarget(target, Enum::OrderPriority::Patrol, queue, false);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void Attack(const CNPC &target, Enum::OrderPriority prio,
              bool queue = false) const noexcept {
    AttackTarget(target, prio, queue, false);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: offline FieldId::m_hAttackTarget (server)
  // Since: —
  void AttackTarget(const CNPC &target, bool queue = false,
                    bool execute_fast = false) const noexcept {
    AttackTarget(target, Enum::OrderPriority::Patrol, queue, execute_fast);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: offline FieldId::m_hAttackTarget (server)
  // Since: —
  void AttackTarget(const CNPC &target, Enum::OrderPriority prio,
                    bool queue = false,
                    bool execute_fast = false) const noexcept {
    SubmitUnitOrder(OrderType::AttackTarget, target.Id(), {}, queue,
                    execute_fast, prio);
  }

  // Current attack target (C_DOTA_BaseNPC::m_hAttackTarget, typed FieldId).
  // Server-only field: returns an empty Handle on client builds and whenever
  // the host cannot serve it — never a stale target.
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: offline FieldId::m_hAttackTarget (server)
  // Since: —
  Handle AttackTarget() const noexcept {
    return ReadField<Handle>(schema::FieldId::m_hAttackTarget, Handle{});
  }

  // Current queued order overlay (m_CurrentQueuedOrder, 64-byte BLOB read
  // into QueuedOrder). Server-only: zeroed overlay when unavailable.
  // BLOB-константа именованная (schema::blob), untyped Hash32/строк в API
  // нет; чтение — прямым detail::-вызовом, не методом доменного типа.
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  QueuedOrder CurrentOrder() const noexcept {
    // SAM-136: hash of schema::blob::m_CurrentQueuedOrder (see
    // dota/generated/schema_blob_hashes.gen.hpp) as a literal so bridge TUs
    // skip the blob registry; bound by the static_assert in
    // tests/gen_self/thin_blob_hash.cpp (thin path, fails the build if a
    // regen renames the field) and duplicated in dota/omni.hpp.
    // Server-only graceful zeroed overlay when absent.
    return detail::ReadSchemaFieldByHash<QueuedOrder>(
        h_, mod_, 0xD6EBD48Du, QueuedOrder{});
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void HoldPosition(bool queue = false) const noexcept {
    HoldPosition(Enum::OrderPriority::Hold, queue);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void HoldPosition(Enum::OrderPriority prio,
                    bool queue = false) const noexcept {
    SubmitUnitOrder(OrderType::HoldPosition, {}, {}, queue, false, prio);
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  template <typename TargetT> bool Is() const noexcept {
    return static_cast<bool>(As<TargetT>());
  }

// Строковая версия DOTA_NPC_SCHEMA_READ удалена (§4.1): сырых строковых
// входов в доменных типах больше нет. Единственная версия — _ID, только
// типизированный schema::FieldId (Fallback — значение при отсутствии данных).
#if defined(DOTA_BACKEND_DIRECT)
#define DOTA_NPC_SCHEMA_READ_ID(T, MemberCall, Id, Fallback)                   \
  if (auto *p = ::dota::detail::raw::ResolveRaw<::sdk::C_DOTA_BaseNPC>(h_))      \
    return static_cast<T>(p->MemberCall);                                      \
  return ReadField<T>(Id, Fallback);
#else
#define DOTA_NPC_SCHEMA_READ_ID(T, MemberCall, Id, Fallback)                   \
  return ReadField<T>(Id, Fallback);
#endif

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: offline FieldId::m_iAttackCapabilities (server)
  // Since: —
  Enum::AttackCapability AttackCapability() const noexcept {
    DOTA_NPC_SCHEMA_READ_ID(Enum::AttackCapability, m_iAttackCapabilities(),
                            schema::FieldId::m_iAttackCapabilities,
                            Enum::AttackCapability::Melee);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool IsRanged() const noexcept {
    return AttackCapability() == Enum::AttackCapability::Ranged ||
           AttackRange() > Distance{200.0f};
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool IsMelee() const noexcept { return !IsRanged(); }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: offline FieldId::m_bIsAncient (server)
  // Since: —
  bool IsAncient() const noexcept {
    DOTA_NPC_SCHEMA_READ_ID(bool, m_bIsAncient(), schema::FieldId::m_bIsAncient,
                            false);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: offline FieldId::m_bIsNeutralUnitType (server)
  // Since: —
  bool IsNeutralCreep() const noexcept {
    if (Team() == Enum::TeamNum::Neutral)
      return true;
    DOTA_NPC_SCHEMA_READ_ID(bool, m_bIsNeutralUnitType(),
                            schema::FieldId::m_bIsNeutralUnitType, false);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: offline FieldId::m_bIsSummoned (server)
  // Since: —
  bool IsSummoned() const noexcept {
    DOTA_NPC_SCHEMA_READ_ID(bool, m_bIsSummoned(),
                            schema::FieldId::m_bIsSummoned, false);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: offline FieldId::m_bIsBossCreature (server)
  // Since: —
  bool IsBoss() const noexcept {
    DOTA_NPC_SCHEMA_READ_ID(bool, m_bIsBossCreature(),
                            schema::FieldId::m_bIsBossCreature, false);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool IsLaneCreep() const noexcept {
    if (IsNeutralCreep())
      return false;
    Hash32 nh = NameHash();
    return nh == static_cast<Hash32>(UnitClassId::CreepLane) ||
           nh == static_cast<Hash32>(UnitClassId::CreepSiege) ||
           nh == static_cast<Hash32>(UnitClassId::Creep);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool IsCreep() const noexcept { return IsLaneCreep() || IsNeutralCreep(); }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool IsTower() const noexcept {
    return NameHash() == static_cast<Hash32>(UnitClassId::Tower);
  }

  // Unit: Damage
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: offline FieldId::m_iDamageMin (server)
  // Since: —
  Damage BaseAttackDamageMin() const noexcept {
#if defined(DOTA_BACKEND_DIRECT)
    if (auto *p = detail::raw::ResolveRaw<::sdk::C_DOTA_BaseNPC>(h_))
      return Damage{static_cast<float>(p->m_iDamageMin())};
#endif
    return Damage{static_cast<float>(
        ReadField<int32_t>(schema::FieldId::m_iDamageMin, 0))};
  }
  // Unit: Damage
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: offline FieldId::m_iDamageMax (server)
  // Since: —
  Damage BaseAttackDamageMax() const noexcept {
#if defined(DOTA_BACKEND_DIRECT)
    if (auto *p = detail::raw::ResolveRaw<::sdk::C_DOTA_BaseNPC>(h_))
      return Damage{static_cast<float>(p->m_iDamageMax())};
#endif
    return Damage{static_cast<float>(
        ReadField<int32_t>(schema::FieldId::m_iDamageMax, 0))};
  }
  // Unit: Damage
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: offline FieldId::m_iDamageBonus (server)
  // Since: —
  Damage BonusAttackDamage() const noexcept {
#if defined(DOTA_BACKEND_DIRECT)
    if (auto *p = detail::raw::ResolveRaw<::sdk::C_DOTA_BaseNPC>(h_))
      return Damage{static_cast<float>(p->m_iDamageBonus())};
#endif
    return Damage{static_cast<float>(
        ReadField<int32_t>(schema::FieldId::m_iDamageBonus, 0))};
  }
  // Unit: Damage (тип возврата)
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  Damage AttackDamageMin() const noexcept {
    return BaseAttackDamageMin() + BonusAttackDamage();
  }
  // Unit: Damage (тип возврата)
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  Damage AttackDamageMax() const noexcept {
    return BaseAttackDamageMax() + BonusAttackDamage();
  }
  // Unit: Damage (тип возврата)
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  Damage AttackDamageAvg() const noexcept {
    return (AttackDamageMin() + AttackDamageMax()) * 0.5f;
  }
  // Unit: Duration
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: offline FieldId::m_flBaseAttackTime (server)
  // Since: —
  Duration BaseAttackTime() const noexcept {
    static constexpr float kDefaultBat = 1.7f;
    float bat = 0.0f;
#if defined(DOTA_BACKEND_DIRECT)
    if (auto *p = detail::raw::ResolveRaw<::sdk::C_DOTA_BaseNPC>(h_))
      bat = p->m_flBaseAttackTime();
    else
#endif
      bat = ReadField<float>(schema::FieldId::m_flBaseAttackTime, kDefaultBat);
    return Duration{bat > 0.05f ? bat : kDefaultBat};
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: offline FieldId::m_iBaseAttackSpeed (server)
  // Since: —
  int32_t BaseAttackSpeed() const noexcept {
    static constexpr int32_t kDefaultBaseAttackSpeed = 100;
    int32_t bas = 0;
#if defined(DOTA_BACKEND_DIRECT)
    if (auto *p = detail::raw::ResolveRaw<::sdk::C_DOTA_BaseNPC>(h_))
      bas = p->m_iBaseAttackSpeed();
    else
#endif
      bas = ReadField<int32_t>(schema::FieldId::m_iBaseAttackSpeed,
                               kDefaultBaseAttackSpeed);
    return bas > 0 ? bas : kDefaultBaseAttackSpeed;
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  float AttackSpeed() const noexcept {
    float raw = (static_cast<float>(BaseAttackSpeed()) +
                 GetModifierProperty(
                     Enum::ModifierFunction::AttackSpeedBonusConstant)) *
                0.01f;
    if (raw < 0.2f)
      return 0.2f;
    if (raw > 7.0f)
      return 7.0f;
    return raw;
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: offline FieldId::m_flTurnRate (server)
  // Since: —
  float TurnRate() const noexcept {
    static constexpr float kDefaultTurnRate = 0.6f;
    float tr = ReadField<float>(schema::FieldId::m_flTurnRate, 0.0f);
    if (tr > 0.0f)
      return tr;
    if (const auto *hspec = host_data::FindHero(static_cast<HeroId>(NameHash()))) {
      if (hspec->turn_rate > 0.0f)
        return hspec->turn_rate;
    }
    return kDefaultTurnRate;
  }
  // Unit: Duration (тип возврата)
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  Duration TurnTime(WorldPos target) const noexcept {
    if (!h_.IsValid())
      return Duration{0.0f};
    Vector my_pos = Pos().ValueOr(Vector{});
    Vector tgt_pos{target.x, target.y, target.z};
    if (my_pos.DistanceSqr2D(tgt_pos) <= 1e-6f)
      return Duration{0.0f};
    AngleDeg to_target{my_pos.AngleTo2D(tgt_pos)};
    float delta_deg = std::fabs(Yaw().DeltaTo(to_target).degrees);
    float angle_rad = delta_deg * (3.14159265358979323846f / 180.0f);
    float tr = TurnRate();
    return Duration{angle_rad * 0.03f / (tr > 0.1f ? tr : 0.1f)};
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool HasLinkensProtected() const noexcept {
    if (!h_.IsValid())
      return false;
    if (HasModifierById(static_cast<Hash32>(BuffId::Modifier_ItemSphereTarget)))
      return true;
    CItem sphere = GetItemById(static_cast<Hash32>(ItemId::Sphere), true);
    // Passive sphere is never cast-Ready: protection is the raw host
    // usability flag (IsCastable), not the State() cast verdict.
    return sphere && sphere.InActiveSlot() && sphere.IsCastable();
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool HasSpellReflect() const noexcept {
    if (!h_.IsValid())
      return false;
    return HasModifierById(
               static_cast<Hash32>(BuffId::Modifier_ItemLotusOrbActive)) ||
           HasModifierById(
               static_cast<Hash32>(BuffId::Modifier_AntimageCounterspell));
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool HasBladeMail() const noexcept {
    return h_.IsValid() && HasModifierById(static_cast<Hash32>(
                               BuffId::Modifier_ItemBladeMailReflect));
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool IsUnkillable() const noexcept {
    if (!h_.IsValid())
      return false;
    static constexpr std::array<BuffId, 5> kUnkillableBuffs = {
        BuffId::Modifier_DazzleShallowGrave,
        BuffId::Modifier_OracleFalsePromiseTimer,
        BuffId::Modifier_AbaddonBorrowedTime,
        BuffId::Modifier_TrollWarlordBattleTrance,
        BuffId::Modifier_SkeletonKingReincarnationScepterActive,
    };
    for (BuffId bid : kUnkillableBuffs) {
      if (HasModifierById(static_cast<Hash32>(bid)))
        return true;
    }
    return false;
  }
  // Unit: Duration
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: offline fields::AttackPoint (server)
  // Since: —
  Duration AttackPoint() const noexcept {
    float point = Field<fields::AttackPoint>();
    if (point > 0.01f && point < 2.0f)
      return Duration{point};
    if (const auto *spec = host_data::FindHero(static_cast<HeroId>(NameHash()))) {
      if (spec->attack_point > 0.01f)
        return Duration{spec->attack_point};
    }
    return Duration{0.3f};
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: offline fields::ProjectileSpeed (server); offline fields::ProjectileSpeedInt (server)
  // Since: —
  float ProjectileSpeed() const noexcept {
    if (!IsRanged())
      return 0.0f;
    float speed = Field<fields::ProjectileSpeed>();
    if (speed > 1.0f)
      return speed;
    int32_t as_int = Field<fields::ProjectileSpeedInt>();
    if (as_int > 1)
      return static_cast<float>(as_int);
    if (const auto *spec = host_data::FindHero(static_cast<HeroId>(NameHash()))) {
      if (spec->projectile_speed > 1)
        return static_cast<float>(spec->projectile_speed);
    }
    return 900.0f;
  }
  // Unit: Duration (тип возврата)
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  Duration SecondsPerAttack() const noexcept {
    float factor = AttackSpeed();
    if (factor < 0.01f)
      factor = 0.01f;
    return Duration{BaseAttackTime().seconds / factor};
  }
  // Unit: Duration (тип возврата)
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  Duration TimeToFace(WorldPos target) const noexcept {
    return TurnTime(target);
  }
  bool IsTurning(WorldPos target,
                 Duration epsilon = Duration{0.03f}) const noexcept {
    return TurnTime(target).seconds > epsilon.seconds;
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: offline fields::WaitingToSpawn (server)
  // Since: —
  bool IsWaitingToSpawn() const noexcept {
    return Field<fields::WaitingToSpawn>();
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool IsLinkensProtected() const noexcept { return HasLinkensProtected(); }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  float ArmorDamageMultiplier() const noexcept {
    return detail::PhysicalDamageMultiplier(GetPhysicalArmor());
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  float MagicalDamageMultiplier() const noexcept {
    return detail::MagicalDamageMultiplier(GetMagicalResistance());
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  float AttackRangeBonus() const noexcept {
    return GetModifierProperty(
               Enum::ModifierFunction::MODIFIER_PROPERTY_ATTACK_RANGE_BONUS) +
           GetModifierProperty(Enum::ModifierFunction::
                                   MODIFIER_PROPERTY_ATTACK_RANGE_BONUS_UNIQUE);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  float CastRangeBonus() const noexcept {
    return GetModifierProperty(
               Enum::ModifierFunction::MODIFIER_PROPERTY_CAST_RANGE_BONUS) +
           GetModifierProperty(Enum::ModifierFunction::
                                   MODIFIER_PROPERTY_CAST_RANGE_BONUS_STACKING);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  float SpellAmp() const noexcept {
    return GetModifierProperty(Enum::ModifierFunction::SpellAmplifyPercentage) +
           GetModifierProperty(
               Enum::ModifierFunction::
                   MODIFIER_PROPERTY_SPELL_AMPLIFY_PERCENTAGE_UNIQUE) +
           GetModifierProperty(
               Enum::ModifierFunction::
                   MODIFIER_PROPERTY_SPELL_AMPLIFY_PERCENTAGE_UNIQUE_2);
  }
  // Canonical NPC velocity: m_vecAbsVelocity, the same field NPC_PredictPos reads.
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: offline FieldId::m_vecAbsVelocity (server)
  // Since: —
  Vec3 Velocity() const noexcept {
    return Field<schema::FieldId::m_vecAbsVelocity>();
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  SpellShield Shields() const noexcept {
    SpellShield shield{};
    shield.linken = HasLinkensProtected();
    shield.lotus = HasSpellReflect();
    shield.counterspell = HasModifierById(
        static_cast<Hash32>(BuffId::Modifier_AntimageCounterspell));
    shield.mirror =
        HasModifierById(static_cast<Hash32>(BuffId::Modifier_ItemMirrorShield));
    shield.blade_mail = HasBladeMail();
    return shield;
  }
  // Unit: Damage (тип возврата)
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  Damage TrueDamage(const CNPC &target, bool maximum = false) const noexcept;
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  AttackClock MeasureAttack(const CEntity &target) const noexcept;
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  DamagePacket ApplyDamage(const CNPC &target, Damage raw,
                           Enum::DamageType type) const noexcept;
  // Unit: Duration (тип возврата)
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  Duration AttackLandingTime(CEntity target) const noexcept {
    float spd = ProjectileSpeed();
    if (!IsRanged() || spd <= 1.0f || !target)
      return AttackPoint();
    return AttackPoint() + Duration{DistanceTo(target).units / spd};
  }
  // Unit: Damage (тип возврата)
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  Damage EstimatedAttackDamageTo(const CNPC &target,
                                 bool use_min_damage = true) const noexcept {
    static constexpr float kQuellingMeleeBonus = 12.0f;
    static constexpr float kQuellingRangedBonus = 8.0f;
    Damage raw = use_min_damage ? AttackDamageMin() : AttackDamageAvg();
    if (target.IsCreep() &&
        (HasItemById(static_cast<Hash32>(ItemId::QuellingBlade)) ||
         HasItemById(static_cast<Hash32>(ItemId::Bfury)))) {
      raw.value += IsRanged() ? kQuellingRangedBonus : kQuellingMeleeBonus;
    }
    float armor = target.GetPhysicalArmor();
    float mult = 1.0f - (0.06f * armor) / (1.0f + 0.06f * std::fabs(armor));
    if (mult < 0.05f)
      mult = 0.05f;
    float final_dmg = raw.value * mult;
    return Damage{final_dmg > 0.0f ? final_dmg : 0.0f};
  }
  bool CanOneShotByAttack(const CNPC &target,
                          Damage safety_margin = Damage{0.0f}) const noexcept {
    if (!target.IsAlive() || target.IsDormant() || target.IsInvulnerable() ||
        target.IsAttackImmune()) {
      return false;
    }
    float eff_dmg =
        (EstimatedAttackDamageTo(target, true) - safety_margin).value;
    return static_cast<float>(target.Hp().ValueOr(0)) <= eff_dmg;
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool IsDenyable() const noexcept { return IsAlive() && HealthPct() < 0.5f; }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: offline FieldId::m_iGoldBountyMin (server)
  // Since: —
  int32_t GoldBountyMin() const noexcept {
    DOTA_NPC_SCHEMA_READ_ID(int32_t, m_iGoldBountyMin(),
                            schema::FieldId::m_iGoldBountyMin, 0);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: offline FieldId::m_iGoldBountyMax (server)
  // Since: —
  int32_t GoldBountyMax() const noexcept {
    DOTA_NPC_SCHEMA_READ_ID(int32_t, m_iGoldBountyMax(),
                            schema::FieldId::m_iGoldBountyMax, 0);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  int32_t GoldBountyAvg() const noexcept {
    return (GoldBountyMin() + GoldBountyMax()) / 2;
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: offline FieldId::m_iXPBounty (server)
  // Since: —
  int32_t XPBounty() const noexcept {
    DOTA_NPC_SCHEMA_READ_ID(int32_t, m_iXPBounty(),
                            schema::FieldId::m_iXPBounty, 0);
  }
#undef DOTA_NPC_SCHEMA_READ
#undef DOTA_NPC_SCHEMA_READ_ID

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void Stop(bool queue = false) const noexcept {
    Stop(Enum::OrderPriority::Hold, queue);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void Stop(Enum::OrderPriority prio, bool queue = false) const noexcept {
    SubmitUnitOrder(OrderType::Stop, {}, {}, queue, false, prio);
  }

  // SAM-134: OrderOpts forms over orders::* (Orders_SubmitTagged transport;
  // definitions are generated in dota/generated/orders_issue.gen.hpp). No
  // defaults here: OrderOpts is only forward-declared above, and per-order
  // defaults live in the generated no-opts overloads. The (prio, queue)
  // overloads above stay on the L0 Order_Submit path.
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void MoveTo(Vector pos, orders::OrderOpts opts) const noexcept;
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void MoveToTarget(const CNPC &target, orders::OrderOpts opts) const noexcept;
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void AttackMoveTo(Vector pos, orders::OrderOpts opts) const noexcept;
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: offline FieldId::m_hAttackTarget (server)
  // Since: —
  void AttackTarget(const CNPC &target, orders::OrderOpts opts) const noexcept;
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void MoveToDirection(Vector pos, Vector dir,
                       orders::OrderOpts opts) const noexcept;
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void Patrol(Vector pos, orders::OrderOpts opts) const noexcept;
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void VectorTargetPosition(Vector pos, Vector dir,
                            orders::OrderOpts opts) const noexcept;
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void PickUpItem(CEntity item, orders::OrderOpts opts) const noexcept;
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void PickUpRune(CEntity rune, orders::OrderOpts opts) const noexcept;
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void InteractWithTarget(const CNPC &target,
                          orders::OrderOpts opts) const noexcept;
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void PurchaseItem(int32_t item_id, orders::OrderOpts opts) const noexcept;
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void TakeItemFromNeutralItemStash(int32_t slot,
                                    orders::OrderOpts opts) const noexcept;
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void Hold() const noexcept;
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void Hold(orders::OrderOpts opts) const noexcept;
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void Stop(orders::OrderOpts opts) const noexcept;
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void Taunt(orders::OrderOpts opts) const noexcept;
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void Buyback() const noexcept;
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void Buyback(orders::OrderOpts opts) const noexcept;
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void Glyph() const noexcept;
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void Glyph(orders::OrderOpts opts) const noexcept;
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void Radar() const noexcept;
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void Radar(orders::OrderOpts opts) const noexcept;
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void Continue(orders::OrderOpts opts) const noexcept;
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void CancelVectorTarget(orders::OrderOpts opts) const noexcept;

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  Enum::UnitTypeFlags UnitTypeFlags() const noexcept {
    return (h_.IsValid() && detail::g_Api &&
            detail::g_Api->NPC_GetUnitTypeFlags)
               ? detail::g_Api->NPC_GetUnitTypeFlags(h_)
               : Enum::UnitTypeFlags::None;
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool IsStructure() const noexcept {
    return Enum::HasFlag(UnitTypeFlags(), Enum::UnitTypeFlags::Structure);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool IsFort() const noexcept {
    return Enum::HasFlag(UnitTypeFlags(), Enum::UnitTypeFlags::Fort);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool IsBarracks() const noexcept {
    return Enum::HasFlag(UnitTypeFlags(), Enum::UnitTypeFlags::Barracks);
  }
  // Unit: Duration (тип возврата)
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  Duration StateDuration(Enum::ModifierState state) const noexcept {
    return Duration{
        (h_.IsValid() && detail::g_Api && detail::g_Api->NPC_GetStateDuration)
            ? detail::g_Api->NPC_GetStateDuration(h_, state)
            : 0.0f};
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  Vector AttachmentPos(Enum::AttachmentId attach) const noexcept {
    return (h_.IsValid() && detail::g_Api &&
            detail::g_Api->NPC_GetAttachmentPosById)
               ? detail::g_Api->NPC_GetAttachmentPosById(
                     h_, static_cast<Hash32>(attach))
               : Pos().ValueOr(Vector{});
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool HasScepter() const noexcept {
    return (h_.IsValid() && detail::g_Api && detail::g_Api->NPC_HasScepter)
               ? detail::g_Api->NPC_HasScepter(h_)
               : false;
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool HasShard() const noexcept {
    return (h_.IsValid() && detail::g_Api && detail::g_Api->NPC_HasShard)
               ? detail::g_Api->NPC_HasShard(h_)
               : false;
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool IsInRangeOfShop(Enum::ShopType shop = Enum::ShopType::None,
                       bool specific = false) const noexcept {
    return (h_.IsValid() && detail::g_Api && detail::g_Api->NPC_IsInRangeOfShop)
               ? detail::g_Api->NPC_IsInRangeOfShop(h_, shop, specific)
               : false;
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  inline CTower AsTower() const noexcept;
};

// Why() payload (plan_v3 B5-1): state explanation in one value. Trivially
// copyable, no vtable (AGENTS.md section 4).
struct StateWhy {
  bool held = false;
  CModifier modifier{};
  BuffId id{};
  CNPC caster{};
  Duration remaining{};
  int32_t stacks = 0;
  bool known_dispel = false;
  Dispel dispel = Dispel::None;
};
static_assert(std::is_trivially_copyable_v<StateWhy>);

// What: Why() body, see the CNPC::Why declaration above for the contract.
// Low-level: same verbs as the declaration documents.
// Cost: no allocation, no locks.
// Thread: game thread, any tick phase that may read entities.
// Unit: —
// Thread level: Game
// Phase: game thread, any tick phase that may read entities.
// Price: Cheap — no allocation, no locks.
// Source: —
// Since: —
inline fn::Option<StateWhy> CNPC::Why(State s) const noexcept {
  const bool held = Has(s);
  CModifier buf[32]{};
  const size_t n =
      ModifiersInto(std::span<CModifier>(buf, 32));
  const CModifier *best = nullptr;
  float best_remaining = -1.0f;
  for (size_t i = 0; i < n; ++i) {
    if (!buf[i])
      continue;
    const BuffId id = static_cast<BuffId>(buf[i].NameHash());
    if (id == static_cast<BuffId>(0u))
      continue;
    if (!state_sources_detail::SourceStates(id).Has(s))
      continue;
    const float rem = buf[i].GetRemainingTime();
    if (best == nullptr || rem > best_remaining) {
      best = &buf[i];
      best_remaining = rem;
    }
  }
  if (!held && best == nullptr)
    return {};
  StateWhy out{};
  out.held = held;
  if (best != nullptr) {
    out.modifier = *best;
    out.id = static_cast<BuffId>(best->NameHash());
    out.caster = best->Caster();
    out.remaining = Duration{best_remaining >= 0.0f ? best_remaining : 0.0f};
    out.stacks = best->GetStackCount();
    if (const state_sources_detail::StateSourceRow *row =
            state_sources_detail::FindStateSource(out.id);
        row != nullptr && row->known_dispel) {
      out.known_dispel = true;
      out.dispel = row->dispel;
    }
  }
  return fn::Option<StateWhy>{out};
}

class CHero : public CNPC {
public:
  using CNPC::CNPC;

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  int32_t GetCurrentLevel() const noexcept {
#if defined(DOTA_BACKEND_DIRECT)
    if (auto *p = detail::raw::ResolveRaw<::sdk::C_DOTA_BaseNPC_Hero>(h_))
      return p->m_iCurrentLevel();
#endif
    return detail::g_Api ? detail::g_Api->Hero_GetCurrentLevel(h_) : 0;
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  int32_t GetAbilityPoints() const noexcept {
    return detail::g_Api ? detail::g_Api->Hero_GetAbilityPoints(h_) : 0;
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  float GetStrengthTotal() const noexcept {
#if defined(DOTA_BACKEND_DIRECT)
    if (auto *p = detail::raw::ResolveRaw<::sdk::C_DOTA_BaseNPC_Hero>(h_))
      return p->m_flStrengthTotal();
#endif
    return detail::g_Api ? detail::g_Api->Hero_GetStrengthTotal(h_) : 0.0f;
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  float GetAgilityTotal() const noexcept {
#if defined(DOTA_BACKEND_DIRECT)
    if (auto *p = detail::raw::ResolveRaw<::sdk::C_DOTA_BaseNPC_Hero>(h_))
      return p->m_flAgilityTotal();
#endif
    return detail::g_Api ? detail::g_Api->Hero_GetAgilityTotal(h_) : 0.0f;
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  float GetIntellectTotal() const noexcept {
#if defined(DOTA_BACKEND_DIRECT)
    if (auto *p = detail::raw::ResolveRaw<::sdk::C_DOTA_BaseNPC_Hero>(h_))
      return p->m_flIntellectTotal();
#endif
    return detail::g_Api ? detail::g_Api->Hero_GetIntellectTotal(h_) : 0.0f;
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  int32_t GetRecentDamage() const noexcept {
    return detail::g_Api ? detail::g_Api->Hero_GetRecentDamage(h_) : 0;
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool IsClone() const noexcept {
    return detail::g_Api ? detail::g_Api->NPC_IsClone(h_) : false;
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  CHero OriginalHero() const noexcept { return GetReplicatingOtherHeroModel(); }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  CHero GetReplicatingOtherHeroModel() const noexcept {
    return detail::g_Api ? CHero(detail::g_Api->NPC_GetOriginalHero(h_))
                         : CHero{};
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  int32_t GetFacetID() const noexcept {
    return detail::g_Api ? detail::g_Api->Hero_GetFacetID(h_) : 0;
  }
  // Static level 10..25 talent choices for this hero (by HeroId).
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  std::span<const AbilityId> Talents() const noexcept {
    return host_data::TalentsFor(static_cast<HeroId>(NameHash()));
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool HasTalent(AbilityId talent) const noexcept {
    return host_data::HasTalent(static_cast<HeroId>(NameHash()), talent);
  }
  // Selectable facets declared for this hero (name only).
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: db::HeroFacetSpec
  // Since: —
  std::span<const db::HeroFacetSpec> Facets() const noexcept {
    return host_data::FacetsFor(static_cast<HeroId>(NameHash()));
  }
  // Localized display name via the generated loc token table
  // ("npc_dota_hero_<name>:n"), falling back to Localizer_FindNpcName and
  // finally the internal unit name (e.g. "npc_dota_hero_lina"). Hides
  // CEntity::Name (which returns the internal string_view); use
  // CEntity::Name() for the internal name.
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  fn::Option<std::string_view> Name() const noexcept {
    if (!Id().IsValid())
      return {};
#if FENTANYL_HAS_LOC_TOKENS
    if (auto s = loc::Name(loc::Kind::Name, NameHash()); s.HasValue())
      return s;
#endif
    if (detail::g_Api && detail::g_Api->Localizer_FindNpcName) {
      std::string_view s = detail::g_Api->Localizer_FindNpcName(NameHash());
      if (!s.empty())
        return s;
    }
    std::string_view internal = CEntity::Name();
    if (!internal.empty())
      return internal;
    return {};
  }
  // Localized hero bio ("<internal>_hype" token). None when the handle is
  // invalid or the table/API has no entry.
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  fn::Option<std::string_view> Description() const noexcept {
    if (!Id().IsValid())
      return {};
#if FENTANYL_HAS_LOC_TOKENS
    if (auto s = loc::Name(loc::Kind::Description, NameHash()); s.HasValue())
      return s;
#endif
    return {};
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  int32_t PlayerID() const noexcept {
    return detail::g_Api ? detail::g_Api->Hero_GetPlayerID(h_) : -1;
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: fields::CurrentXP
  // Since: —
  int32_t CurrentXP() const noexcept { return Field<fields::CurrentXP>(); }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: fields::Strength
  // Since: —
  float BaseStrength() const noexcept { return Field<fields::Strength>(); }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: fields::Agility
  // Since: —
  float BaseAgility() const noexcept { return Field<fields::Agility>(); }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: fields::Intellect
  // Since: —
  float BaseIntellect() const noexcept { return Field<fields::Intellect>(); }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: offline fields::PrimaryAttribute (server); db::HeroAttr
  // Since: —
  db::HeroAttr PrimaryAttribute() const noexcept {
    int32_t raw = Field<fields::PrimaryAttribute>();
    if (raw >= static_cast<int32_t>(db::HeroAttr::Strength) &&
        raw <= static_cast<int32_t>(db::HeroAttr::Universal))
      return static_cast<db::HeroAttr>(raw);
    if (const auto *spec = host_data::FindHero(static_cast<HeroId>(NameHash())))
      return spec->primary_attr;
    return db::HeroAttr::Unknown;
  }
  // Unit: Duration
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: offline fields::RespawnTime (server)
  // Since: —
  Duration RespawnRemaining() const noexcept {
    float at = Field<fields::RespawnTime>();
    if (at <= 0.0f || !detail::g_Api || !detail::g_Api->GameRules_GetGameTime)
      return Duration{0.0f};
    float now = detail::g_Api->GameRules_GetGameTime();
    if (at > now + 0.05f)
      return Duration{at - now};
    return Duration{0.0f};
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  HeroSheet Sheet() const noexcept {
    HeroSheet sheet{};
    sheet.level = GetCurrentLevel();
    sheet.xp = CurrentXP();
    sheet.ability_points = GetAbilityPoints();
    sheet.primary = PrimaryAttribute();
    sheet.strength_base = BaseStrength();
    sheet.agility_base = BaseAgility();
    sheet.intellect_base = BaseIntellect();
    sheet.strength_total = GetStrengthTotal();
    sheet.agility_total = GetAgilityTotal();
    sheet.intellect_total = GetIntellectTotal();
    sheet.respawn_remaining = RespawnRemaining();
    return sheet;
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  fn::Option<CItem> BestLinkensPopper(const CNPC &target) const noexcept {
    if (!CanUseItems() || !target || !target.IsAlive() ||
        target.IsInvulnerable())
      return {};
    const float mana = Mana().ValueOr(0.0f);
    for (ItemId id : host_data::LinkensPoppers()) {
      CItem it = GetItemById(static_cast<Hash32>(id), true);
      if (!it || !it.InActiveSlot() || !it.IsCastable())
        continue;
      if (it.ManaCost() > mana)
        continue;
      float cr = it.CastRange();
      if (cr <= 0.0f) {
        if (const auto *ispec = host_data::FindItem(id);
            ispec && ispec->cast_range > 0.0f) {
          cr = ispec->cast_range;
        } else {
          cr = 600.0f;
        }
      }
      // Unknown hull fails closed to cast range only, no fabricated padding.
      const Distance eff_range =
          Distance{cr} + target.HullRadius().ValueOr(Distance{});
      if (IsInRange(target, eff_range)) {
        return it;
      }
    }
    return {};
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool TalentIsLearned(int32_t talent_idx) const noexcept {
    return (h_.IsValid() && detail::g_Api &&
            detail::g_Api->Hero_TalentIsLearned)
               ? detail::g_Api->Hero_TalentIsLearned(h_, talent_idx)
               : false;
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool TalentIsLearned(AbilityId talent) const noexcept {
    if (!h_.IsValid() || talent == AbilityId{})
      return false;
    if (CAbility ab = GetAbilityById(static_cast<Hash32>(talent)); ab) {
      return ab.IsLearned();
    }
    std::span<const AbilityId> list = Talents();
    for (size_t i = 0; i < list.size(); ++i) {
      if (list[i] == talent)
        return TalentIsLearned(static_cast<int32_t>(i));
    }
    return false;
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void LearnTalent(AbilityId talent, bool queue = false) const noexcept {
    if (!h_.IsValid() || talent == AbilityId{})
      return;
    CAbility ab = GetAbilityById(static_cast<Hash32>(talent));
    if (!ab || ab.IsLearned())
      return;
    TrainAbility(ab, queue);
  }
  // ---- Human-friendly hero shortcuts (no new ABI) ----
  // Level 10..25 talent pair for one tier. Valid levels: 10/15/20/25.
  struct TalentBranch {
    AbilityId left{};
    AbilityId right{};
  };
  // Talents() (level 10..25 static choices) already exists; this picks one
  // tier. None for invalid levels or short DB rows.
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  fn::Option<TalentBranch> TalentAt(int32_t level) const noexcept {
    if (level < 10 || level > 25 || ((level - 10) % 5) != 0)
      return {};
    const size_t tier = static_cast<size_t>(level - 10) / 5;
    std::span<const AbilityId> list = Talents();
    if (list.size() < tier * 2 + 2)
      return {};
    return TalentBranch{list[tier * 2], list[tier * 2 + 1]};
  }
  // Ultimate ability: DB-marked is_ultimate first (preferring a learned one,
  // tie-broken by higher ability slot), falling back to the highest-slot
  // learned ability when no DB row is marked (documented heuristic for
  // custom modes). Invalid when the hero has no abilities at all.
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  CAbility Ultimate() const noexcept {
    if (!h_.IsValid())
      return {};
    CAbility buf[64]{};
    const size_t n = AbilitiesInto(std::span<CAbility>(buf, 64));
    auto slot_of = [](const CAbility &ab) noexcept -> int32_t {
      if (const auto *snap = ab.Snapshot())
        return static_cast<int32_t>(snap->slot);
      return -1;
    };
    CAbility best{};
    int32_t best_slot = -2;
    bool best_learned = false;
    for (size_t i = 0; i < n; ++i) {
      if (!buf[i])
        continue;
      const auto *spec =
          host_data::FindAbility(static_cast<AbilityId>(buf[i].NameHash()));
      if (spec == nullptr || !spec->is_ultimate)
        continue;
      const bool learned = buf[i].IsLearned();
      const int32_t slot = slot_of(buf[i]);
      if (!best || (learned && !best_learned) ||
          (learned == best_learned && slot > best_slot)) {
        best = buf[i];
        best_slot = slot;
        best_learned = learned;
      }
    }
    if (best)
      return best;
    for (size_t i = 0; i < n; ++i) {
      if (!buf[i] || !buf[i].IsLearned())
        continue;
      const int32_t slot = slot_of(buf[i]);
      if (!best || slot > best_slot) {
        best = buf[i];
        best_slot = slot;
      }
    }
    return best;
  }
};

// What: способность-источник модификатора (определение CModifier::Ability).
// Low-level: same Entity_GetAbility verb; no extra cost.
// Cost: no allocation, no extra verbs, no locks.
// Thread: game thread, tick phase that may read entities.
// Unit: —
// Thread level: Game
// Phase: game thread, tick phase that may read entities.
// Price: Costly — no allocation, no extra verbs, no locks.
// Source: —
// Since: —
inline CAbility CModifier::Ability() const noexcept {
  return detail::g_Api ? CAbility(detail::g_Api->Modifier_GetAbility(h_))
                       : CAbility{};
}
// What: кастер модификатора (определение CModifier::Caster).
// Low-level: same Entity_GetCaster verb; no extra cost.
// Cost: no allocation, no extra verbs, no locks.
// Thread: game thread, tick phase that may read entities.
// Unit: —
// Thread level: Game
// Phase: game thread, tick phase that may read entities.
// Price: Costly — no allocation, no extra verbs, no locks.
// Source: —
// Since: —
inline CNPC CModifier::Caster() const noexcept {
  return detail::g_Api ? CNPC(detail::g_Api->Modifier_GetCaster(h_)) : CNPC{};
}
// What: родитель модификатора (определение CModifier::Parent).
// Low-level: same Entity_GetParent verb; no extra cost.
// Cost: no allocation, no extra verbs, no locks.
// Thread: game thread, tick phase that may read entities.
// Unit: —
// Thread level: Game
// Phase: game thread, tick phase that may read entities.
// Price: Costly — no allocation, no extra verbs, no locks.
// Source: —
// Since: —
inline CNPC CModifier::Parent() const noexcept {
  return detail::g_Api ? CNPC(detail::g_Api->Modifier_GetParent(h_)) : CNPC{};
}
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline CNPC CModifier::AuraOwner() const noexcept {
  return (detail::g_Api && detail::g_Api->Modifier_GetAuraOwner)
             ? CNPC(detail::g_Api->Modifier_GetAuraOwner(h_))
             : CNPC{};
}
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline CNPC CAbility::GetOwnerNPC() const noexcept {
  return detail::g_Api ? CNPC(detail::g_Api->Ability_GetOwnerNPC(h_)) : CNPC{};
}
// What: one-call cast verdict for this ability (plan_v3 A-06). Mirrors Judge
// minus target checks (NeedTarget, range, Linken, immunity need a target and
// stay in JudgeOn/CheckCast): same order (cooldown, mana, health, channeling)
// and same verdicts, so State() and Judge() never disagree target-free.
// Low-level: owner + self reads only (no host order verbs).
// Cost: a few verbs, no allocation, no locks.
// Thread: game thread, tick phase that may read entities.
// Unit: —
// Thread level: Game
// Phase: game thread, tick phase that may read entities.
// Price: Costly — a few verbs, no allocation, no locks.
// Source: —
// Since: —
inline AbilityState CAbility::State() const noexcept {
  if (!h_.IsValid())
    return AbilityState::Broken;
  if (IsPassive())
    return AbilityState::Broken;
  if (IsHidden())
    return AbilityState::Hidden;
  if (Level() <= 0 && !IsItemAbility())
    return AbilityState::NotLearned;
  const CNPC caster = GetOwnerNPC();
  if (!caster)
    return AbilityState::Broken;
  if (caster.IsHexed())
    return AbilityState::Hexed;
  if (caster.IsStunned())
    return AbilityState::Stunned;
  if (IsItemAbility() ? !caster.CanUseItems() : caster.IsSilenced())
    return IsItemAbility() ? AbilityState::Muted : AbilityState::Silenced;
  if (Cooldown() > 0.05f)
    return AbilityState::Cooldown;
  if (!HasCharge())
    return AbilityState::NoCharges;
  if (ManaCost() > caster.Mana().ValueOr(0.0f) + 0.01f)
    return AbilityState::NoMana;
  if (HealthCost() > 0.0f &&
      HealthCost() >= static_cast<float>(caster.Hp().ValueOr(0)))
    return AbilityState::NoHealth;
  if (caster.IsChannellingAbility() && !IsChannelling())
    return AbilityState::Channeling;
  return AbilityState::Ready;
}
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline void CItem::GiveTo(const CNPC &ally, bool queue) const noexcept {
  if (!ally.Id().IsValid())
    return;
  SubmitItemOrder(OrderType::GiveItem, ally.Id(), {}, queue, 0);
}
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline void CAbility::Cast(const CNPC &target, bool queue) const noexcept {
  CastTarget(target, queue, false, false);
}
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline void CAbility::Cast(const CNPC &target, Enum::OrderPriority prio,
                           bool queue) const noexcept {
  CastTarget(target, prio, queue, false, false);
}
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline void CAbility::CastTarget(const CNPC &target, bool queue, bool push,
                                 bool execute_fast,
                                 int32_t prio) const noexcept {
  SubmitAbilityOrder(OrderType::CastTarget, target.Id(), {}, queue, !push,
                     execute_fast, prio);
}
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline void CAbility::CastTarget(const CNPC &target, Enum::OrderPriority prio,
                                 bool queue, bool push,
                                 bool execute_fast) const noexcept {
  CastTarget(target, queue, push, execute_fast, static_cast<int32_t>(prio));
}
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline void CAbility::CastTarget(const CNPC &target, bool queue, bool push,
                                 bool execute_fast,
                                 Enum::OrderPriority prio) const noexcept {
  CastTarget(target, queue, push, execute_fast, static_cast<int32_t>(prio));
}
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline bool CAbility::CastSmart(const CNPC &target,
                                Enum::OrderPriority prio) const noexcept {
  if (!detail::g_Api || !detail::g_Api->Ability_GetSnapshot)
    return false;
  const auto *inf = detail::g_Api->Ability_GetSnapshot(h_);
  if (!inf || !inf->is_ready)
    return false;
  const int32_t p = static_cast<int32_t>(prio);
  if (HasFlag(inf->behavior, AbilityBehavior::UnitTarget)) {
    CastTarget(target, false, false, false, p);
    return true;
  }
  if (HasFlag(inf->behavior, AbilityBehavior::Point)) {
    CastPosition(target.PredictPos(inf->cast_point + inf->delay, true), false,
                 false, false, p);
    return true;
  }
  CastNoTarget(false, false, false, p);
  return true;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline size_t CEntity::GetHeroesInRadiusInto(std::span<CHero> out, float radius,
                                             Enum::TeamType type,
                                             bool omit_illusions,
                                             bool omit_dormant) const noexcept {
  if (!detail::g_Api || !detail::g_Api->Heroes_InRadius || out.empty())
    return 0;
  Handle raw_buf[64]{};
  size_t n = detail::g_Api->Heroes_InRadius(
      Pos().ValueOr(Vector{}), radius, Team(), type, omit_illusions,
      omit_dormant, raw_buf, 64);
  if (n > 64)
    n = 64;
  if (n > out.size())
    n = out.size();
  for (size_t i = 0; i < n; ++i)
    out[i] = CHero(raw_buf[i]);
  return n;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline size_t CEntity::GetHeroesInRadiusInto(std::span<CHero> out,
                                             Distance radius,
                                             Enum::TeamType type,
                                             bool omit_illusions,
                                             bool omit_dormant) const noexcept {
  return GetHeroesInRadiusInto(out, radius.units, type, omit_illusions,
                               omit_dormant);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline std::span<const CHero>
CEntity::GetHeroesInRadius(float radius, Enum::TeamType type,
                           bool omit_illusions,
                           bool omit_dormant) const noexcept {
  // legacy: shared static buffer, kept for source compatibility only.
  DOTA_SCRATCH_TLS std::array<CHero, 64> s_buf{};
  size_t n = GetHeroesInRadiusInto(std::span<CHero>(s_buf.data(), 64), radius,
                                   type, omit_illusions, omit_dormant);
  return {s_buf.data(), n};
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline std::span<const CHero>
CEntity::GetHeroesInRadius(Distance radius, Enum::TeamType type,
                           bool omit_illusions,
                           bool omit_dormant) const noexcept {
  // legacy: shared static buffer, kept for source compatibility only.
  DOTA_SCRATCH_TLS std::array<CHero, 64> s_buf{};
  size_t n = GetHeroesInRadiusInto(std::span<CHero>(s_buf.data(), 64), radius,
                                   type, omit_illusions, omit_dormant);
  return {s_buf.data(), n};
}

namespace Log {

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline void Debug(std::string_view msg) noexcept {
  if (detail::g_Api && detail::g_Api->Log_Write)
    detail::g_Api->Log_Write(0, msg);
}
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline void Info(std::string_view msg) noexcept {
  if (detail::g_Api && detail::g_Api->Log_Write)
    detail::g_Api->Log_Write(1, msg);
}
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline void Warn(std::string_view msg) noexcept {
  if (detail::g_Api && detail::g_Api->Log_Write)
    detail::g_Api->Log_Write(2, msg);
}
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline void Error(std::string_view msg) noexcept {
  if (detail::g_Api && detail::g_Api->Log_Write)
    detail::g_Api->Log_Write(3, msg);
}
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline void Fatal(std::string_view msg) noexcept {
  if (detail::g_Api && detail::g_Api->Log_Write)
    detail::g_Api->Log_Write(3, msg);
}
inline void Assert(bool ok, std::string_view msg = {}) noexcept {
  if (!ok)
    Fatal(msg);
}

} // namespace Log

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline Damage CNPC::TrueDamage(const CNPC &target,
                               bool maximum) const noexcept {
  if (!maximum)
    return EstimatedAttackDamageTo(target, true);
  Damage raw = AttackDamageMax();
  if (target.IsCreep() &&
      (HasItemById(static_cast<Hash32>(ItemId::QuellingBlade)) ||
       HasItemById(static_cast<Hash32>(ItemId::Bfury)))) {
    raw.value += IsRanged() ? 8.0f : 12.0f;
  }
  float dealt = raw.value * target.ArmorDamageMultiplier();
  return Damage{dealt > 0.0f ? dealt : 0.0f};
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline AttackClock CNPC::MeasureAttack(const CEntity &target) const noexcept {
  AttackClock clock{};
  clock.base_attack_time = BaseAttackTime();
  clock.seconds_per_attack = SecondsPerAttack();
  clock.point = AttackPoint();
  clock.projectile_speed = ProjectileSpeed();
  clock.turn =
      target ? TurnTime(target.Pos().ValueOr(Vector{})) : Duration{0.0f};
  if (IsRanged() && clock.projectile_speed > 1.0f && target) {
    clock.projectile =
        Duration{DistanceTo(target).units / clock.projectile_speed};
  }
  clock.landing = clock.point + clock.projectile + clock.turn;
  clock.min_damage = AttackDamageMin();
  clock.max_damage = AttackDamageMax();
  if (target) {
    CNPC as_npc(target.Id());
    if (as_npc) {
      clock.true_min = TrueDamage(as_npc, false);
      clock.true_max = TrueDamage(as_npc, true);
    }
  }
  return clock;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline DamagePacket CNPC::ApplyDamage(const CNPC &target, Damage raw,
                                      Enum::DamageType type) const noexcept {
  DamagePacket packet{};
  packet.raw = raw;
  packet.type = type;
  float amplified = raw.value;
  if (type == Enum::DamageType::Magical) {
    float amp = SpellAmp();
    if (amp > 0.0f)
      amplified *= 1.0f + amp / 100.0f;
  }
  packet.amplified = Damage{amplified > 0.0f ? amplified : 0.0f};
  float mult = 1.0f;
  if (type == Enum::DamageType::Physical)
    mult = target.ArmorDamageMultiplier();
  else if (type == Enum::DamageType::Magical)
    mult = target.MagicalDamageMultiplier();
  packet.resist_multiplier = mult;
  float after = amplified * mult;
  // SAM-205: снятие здоровья игнорирует барьеры (не зовём верб).
  if (type != Enum::DamageType::HPRemoval) {
    float barrier = target.GetBarrier(type);
    if (barrier > 0.0f)
      after -= barrier;
  }
  packet.dealt = Damage{after > 0.0f ? after : 0.0f};
  return packet;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline Duration CAbility::DeliveryDelay(const CNPC &caster,
                                          WorldPos target) const noexcept {
  float point = CastPoint();
  float turn = caster ? caster.TurnTime(target).seconds : 0.0f;
  float ping = (detail::g_Api && detail::g_Api->GameRules_GetPing)
                   ? detail::g_Api->GameRules_GetPing()
                   : 0.0f;
  float total = (point > 0.0f ? point : 0.0f) + (turn > 0.0f ? turn : 0.0f) +
                (ping > 0.0f ? ping * 0.5f : 0.0f);
  return Duration{total};
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline CastReport CAbility::Judge(const CNPC &caster) const noexcept {
  if (!h_.IsValid())
    return CastReport{CastFail::NoAbility};
  if (!caster)
    return CastReport{CastFail::NoAbility};
  if (IsPassive())
    return CastReport{CastFail::Passive};
  if (IsHidden())
    return CastReport{CastFail::Hidden};
  if (Level() <= 0 && !IsItemAbility())
    return CastReport{CastFail::NotLearned};
  if (caster.IsStunned() || caster.IsHexed())
    return CastReport{CastFail::Stunned};
  if (IsItemAbility() ? !caster.CanUseItems() : caster.IsSilenced())
    return CastReport{IsItemAbility() ? CastFail::Muted : CastFail::Silenced};
  if (Cooldown() > 0.05f)
    return CastReport{CastFail::Cooldown};
  if (ManaCost() > caster.Mana().ValueOr(0.0f) + 0.01f)
    return CastReport{CastFail::NoMana};
  float hp_cost = HealthCost();
  if (hp_cost > 0.0f &&
      hp_cost >= static_cast<float>(caster.Hp().ValueOr(0)))
    return CastReport{CastFail::NoHealth};
  if (caster.IsChannellingAbility() && !IsChannelling())
    return CastReport{CastFail::Channeling};
  if (IsUnitTarget())
    return CastReport{CastFail::NeedTarget};
  return CastReport{CastFail::Ready};
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline CastReport CAbility::JudgeOn(const CNPC &caster, const CNPC &target,
                                    Distance buffer) const noexcept {
  CastReport self = Judge(caster);
  if (!self && self.fail != CastFail::NeedTarget)
    return self;
  if (!target || !target.IsAlive())
    return CastReport{CastFail::NeedTarget};
  if (target.IsWaitingToSpawn())
    return CastReport{CastFail::WaitingToSpawn};
  if (target.IsInvulnerable())
    return CastReport{CastFail::Invulnerable};
  Enum::DamageType dtype = DamageTypeOf();
  bool pierces = false;
  if (const auto *spec = host_data::FindAbility(static_cast<AbilityId>(NameHash())))
    pierces = spec->pierces_immunity;
  if (dtype == Enum::DamageType::Magical && target.IsMagicImmune() && !pierces)
    return CastReport{CastFail::MagicImmune};
  SpellShield shield = target.Shields();
  if (IsUnitTarget() && shield.linken)
    return CastReport{CastFail::Linken};
  if (IsUnitTarget() && (shield.lotus || shield.counterspell))
    return CastReport{CastFail::Lotus};
  float range = CastRange();
  if (range > 0.0f && caster.DistanceTo(target).units > range + buffer.units)
    return CastReport{CastFail::OutOfRange};
  return CastReport{CastFail::Ready};
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline DamagePacket CAbility::DealtTo(const CNPC &caster,
                                      const CNPC &target) const noexcept {
  return caster.ApplyDamage(target, RawSpellDamage(), DamageTypeOf());
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline bool CAbility::WillKill(const CNPC &caster,
                               const CNPC &target) const noexcept {
  if (!target.IsAlive() || target.IsUnkillable() || target.IsInvulnerable())
    return false;
  return DealtTo(caster, target).dealt.value + 0.5f >=
         static_cast<float>(target.Hp().ValueOr(0));
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline CastError CAbility::CheckCast(const CNPC &caster,
                                     const CNPC &target) const noexcept {
  return ToCastError(JudgeOn(caster, target).fail);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline CastError CAbility::CheckCast(const CNPC &target) const noexcept {
  return CheckCast(GetOwnerNPC(), target);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline fn::Result<bool, CastError>
CAbility::CanCast(const CNPC &caster, const CNPC &target) const noexcept {
  const CastError err = CheckCast(caster, target);
  if (err == CastError::Ready)
    return fn::Ok(true);
  return fn::Err(err);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline fn::Result<bool, CastError>
CAbility::CanCast(const CNPC &target) const noexcept {
  return CanCast(GetOwnerNPC(), target);
}

// Доменные структуры колбэков (§4.1, SAM-63): авторские OnEntityHurt /
// OnEntityKilled получают домен, а не Abi-транспорт. AutoWire
// (menu_and_callbacks.hpp) строит их из EntityHurtEventAbi /
// EntityKilledEventAbi на границе; Abi-ветки там же — legacy для старого
// кода, новые подписчики используют эти структуры (гейт G11).
struct EntityHurtEvent {
  CEntity source{};
  CEntity target{};
  CAbility ability{};
  float damage = 0.0f;
  float game_time = 0.0f;
};

struct EntityKilledEvent {
  CEntity source{};
  CEntity target{};
  CAbility ability{};
  float game_time = 0.0f;
};

class Storage {
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
public:
  static void SetRoot(const char *root) noexcept {
    if (detail::g_Api && detail::g_Api->Storage_SetRoot)
      detail::g_Api->Storage_SetRoot(root);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  static const char *GetRoot() noexcept {
    return detail::g_Api && detail::g_Api->Storage_GetRoot
               ? detail::g_Api->Storage_GetRoot()
               : "";
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  static bool Get(uint32_t key, void *out, size_t size,
                  size_t *out_size = nullptr) noexcept {
    return detail::g_Api && detail::g_Api->Storage_Get
               ? detail::g_Api->Storage_Get(key, out, size, out_size)
               : false;
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  static bool Set(uint32_t key, const void *data, size_t size) noexcept {
    return detail::g_Api && detail::g_Api->Storage_Set
               ? detail::g_Api->Storage_Set(key, data, size)
               : false;
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  template <typename T> static bool GetT(uint32_t key, T &out) noexcept {
    return Get(key, &out, sizeof(T));
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  template <typename T>
  static bool SetT(uint32_t key, const T &value) noexcept {
    return Set(key, &value, sizeof(T));
  }
};

class Http {
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
public:
  static bool Get(const char *url, char *out, size_t out_len,
                  size_t *out_used = nullptr) noexcept {
    return detail::g_Api && detail::g_Api->Http_Get
               ? detail::g_Api->Http_Get(url, out, out_len, out_used)
               : false;
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  static bool Request(HttpMethod method, const char *url, const char *body,
                      char *out, size_t out_len,
                      size_t *out_used = nullptr) noexcept {
    if (detail::g_Api && detail::g_Api->Http_Request) {
      return detail::g_Api->Http_Request(static_cast<uint32_t>(method), url,
                                         body, out, out_len, out_used);
    }
    if (method == HttpMethod::Get)
      return Get(url, out, out_len, out_used);
    return false;
  }
};

// SAM-177 (plan_v3 D-13): every domain wrapper stays a thin handle pair
// (Handle + module scope, no vtable, no extra members); generated
// per-hero/per-ability/per-item wrappers assert the same in their own
// files (check_gen_headers.py R2).
static_assert(sizeof(CEntity) == sizeof(CObject));
static_assert(std::is_trivially_copyable_v<CEntity>);
static_assert(!std::is_polymorphic_v<CEntity>);
static_assert(sizeof(CNPC) == sizeof(CObject));
static_assert(std::is_trivially_copyable_v<CNPC>);
static_assert(!std::is_polymorphic_v<CNPC>);
static_assert(sizeof(CHero) == sizeof(CObject));
static_assert(std::is_trivially_copyable_v<CHero>);
static_assert(!std::is_polymorphic_v<CHero>);
static_assert(sizeof(CAbility) == sizeof(CObject));
static_assert(std::is_trivially_copyable_v<CAbility>);
static_assert(!std::is_polymorphic_v<CAbility>);
static_assert(sizeof(CItem) == sizeof(CObject));
static_assert(std::is_trivially_copyable_v<CItem>);
static_assert(!std::is_polymorphic_v<CItem>);

// SAM-198 (plan_v3 B3-2 §A-03): канонические имена (A-25). Creep/Building —
// пока CNPC, остальное — в В3-24. Алиаса Unit нет: dota::Unit — строка
// снимка SAM-173 (columns.hpp); живой тип — CNPC, Hero : CNPC (ниже).
using Hero = CHero;
using Creep = CNPC;
using Building = CNPC;
using Ability = CAbility;
using Item = CItem;
static_assert(std::is_same_v<Hero, CHero>);
static_assert(std::is_same_v<Creep, CNPC>);
static_assert(std::is_same_v<Building, CNPC>);
static_assert(std::is_convertible_v<Hero *, CNPC *>);

} // namespace dota
