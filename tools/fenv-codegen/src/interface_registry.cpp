// IDA-verified engine interface seed for `--emit engine-interfaces`.
//
// This is the only hand-maintained copy of the module / interface-name facts.
// Every row is taken from a live IDA Pro 9.5 session (image base 0x180000000,
// vtable reached from the module's `CreateInterface` export, class name decoded
// from the RTTI complete-object-locator) and is written down in
// docs/ida_contracts/interfaces_full.md. The companion `interfaces.md` still
// owns the acquisition rules. Nothing here is an RVA, a vtable index or a field
// offset: `id` and the two hashes are derived by
// BuildEngineInterfaceRegistry from the strings below.
//
// Row fields, in EngineInterfaceDescriptor order:
//   id, module, names[4], module_hash, name_hash, feature, status, vt_probe
// The seed leaves the three derived numbers at 0 on purpose, so a stale hash
// literal cannot outlive a renamed interface: the builder recomputes them and
// the emitted header re-asserts them at compile time.

#include "fentanyl/codegen/emit_engine_interfaces.hpp"

namespace fentanyl::codegen {
namespace {

constexpr EngineInterfaceDescriptor kSeed[] = {
    // schemasystem.dll / SchemaSystem_001
    // `sdk/include/dota/generated/engine_interfaces.gen.hpp` and
    // third_party/internal-sdk/schema_runtime.hpp resolve it through
    // CreateInterface("SchemaSystem_001"); the live SchemaSystem walker
    // (source2-dump/fenv-schema/worker) calls its slots, so the table shape is
    // proven by use as well as by the dump path.
    {0u,
     "schemasystem.dll",
     {"SchemaSystem_001", nullptr, nullptr, nullptr},
     0u,
     0u,
     EngineFeature::Schema,
     EngineCallStatus::Callable,
     true},

    // tier0.dll / VEngineCvar007 — interfaces_full.md §3, §9.
    // Lookup-only: FindConVar (slot 17), FindCommandBase (slot 11), the
    // enumerators (12/13, 18/19) and handle -> ConCommandBase* (44) are
    // CALLABLE; the ConVar value read/write path is not a vtable slot on this
    // build, so the interface as a whole is not classified Callable.
    {0u,
     "tier0.dll",
     {"VEngineCvar007", nullptr, nullptr, nullptr},
     0u,
     0u,
     EngineFeature::Cvars,
     EngineCallStatus::LookupOnly,
     true},

    // localize.dll / Localize_001 — interfaces_full.md §4, §9.
    // Slot 17 (FindSafe) / 19 (Find) / 46 (language) are CALLABLE. A miss
    // echoes the input token, so a lookup is not an existence test.
    {0u,
     "localize.dll",
     {"Localize_001", nullptr, nullptr, nullptr},
     0u,
     0u,
     EngineFeature::Localization,
     EngineCallStatus::Callable,
     true},

    // inputsystem.dll / InputSystemVersion001 — interfaces_full.md §5.1, §9.
    // Slot 47 GetCursorPosition and 63/64 cursor bias are CALLABLE; the
    // button/axis slots (19-22, 23-26) are CALLABLE* (raw bit-field accessors
    // whose semantic names are not proven).
    {0u,
     "inputsystem.dll",
     {"InputSystemVersion001", nullptr, nullptr, nullptr},
     0u,
     0u,
     EngineFeature::Input,
     EngineCallStatus::Callable,
     true},

    // particles.dll / ParticleSystemMgr003 — interfaces_full.md §6, §9.
    // Slot 17 CreateParticleCollection (or 14 -> 16) is CALLABLE; a bad name
    // silently substitutes error.vpcf, so a null check is not a validity check.
    {0u,
     "particles.dll",
     {"ParticleSystemMgr003", nullptr, nullptr, nullptr},
     0u,
     0u,
     EngineFeature::Particles,
     EngineCallStatus::Callable,
     true},

    // panorama.dll / PanoramaUIEngine001 — interfaces_full.md §7, §9.
    // Status-only at the interface level: slot 11 (initialise, mandatory before
    // anything else) and slot 16 (panel list) work, but find-panel / set-text
    // live in the 150-slot CUIEngineSource2 table that was not enumerated, so
    // no panel work may be called by guess.
    {0u,
     "panorama.dll",
     {"PanoramaUIEngine001", nullptr, nullptr, nullptr},
     0u,
     0u,
     EngineFeature::Panorama,
     EngineCallStatus::StatusOnly,
     false},

    // resourcesystem.dll / ResourceSystem013 — interfaces_full.md §8, §9.
    // Status-only: the singleton and its QueryInterface (slot 2, which is the
    // only route to ResourceManifestRegistry001 at +0x38) are reachable, but no
    // manifest enumeration accessor was identified.
    {0u,
     "resourcesystem.dll",
     {"ResourceSystem013", nullptr, nullptr, nullptr},
     0u,
     0u,
     EngineFeature::Resources,
     EngineCallStatus::StatusOnly,
     false},

    // navsystem.dll / NavSystem001 — status-only: the object is registered and
    // resolvable, but the navigation grid/mesh surface (see
    // docs/ida_contracts/nav_map_full.md) was not mapped onto a callable slot
    // set, so nothing may be invoked.
    {0u,
     "navsystem.dll",
     {"NavSystem001", nullptr, nullptr, nullptr},
     0u,
     0u,
     EngineFeature::Navigation,
     EngineCallStatus::StatusOnly,
     false},
};

} // namespace

std::span<const EngineInterfaceDescriptor> EngineInterfaceSeed() noexcept {
  return std::span<const EngineInterfaceDescriptor>(
      kSeed, sizeof(kSeed) / sizeof(kSeed[0]));
}

} // namespace fentanyl::codegen
