// SAM-178 (plan_v3 K-11/K-01): ordered-load fixture, provider half. Exposes
// one versioned service; the consumer declares DotaPluginDeps on this name,
// so LoadPluginsOrdered must run OnLoad here first whatever the input file
// order. Layout mirror: Sam178ProviderMirror in fentanyl_sdk_tests.cpp
// (Suite SAM-178) - keep in sync.
#include <dota/coff_caps.hpp>
#include <dota/omni.hpp>
#include <dota/reliability.hpp>
#include <fn/manifest.hpp>

namespace {

// Versioned service of the provider.
struct Sam178ProviderSvc {
  static constexpr ::dota::Hash64 kServiceId =
      ::dota::Hash64Str("Sam178/ProviderService");
  static constexpr ::dota::SemVer kMinVersion{1, 0, 0};
  static constexpr ::dota::SemVer kVersion{1, 0, 0};
  uint32_t magic = 0x1789;
};

}  // namespace

class Sam178Provider {
  Sam178ProviderSvc svc_{};

 public:
  bool OnLoad() {
    // Best-effort: the suite asserts the query, so a caps denial surfaces
    // there instead of failing the load with no diagnosis.
    (void)::dota::SDK::ExposeVersioned(&svc_, Sam178ProviderSvc::kVersion);
    return true;
  }
  void OnUnload() {}
};

// Single-source manifest (plan_v3 K-03/K-08): raw pre-load exports mirror
// kManifest; any drift fails the build here via static_assert, never
// silently at load (fn::ManifestExportsMatch).
constexpr ::fn::Manifest kSam178ProviderManifest{
    "sam178_provider",
    {1, 0, 0},
    ::fn::kModeAny,
    "",
    ::dota::coff::kCapServices,
    0,
    ""};

DOTA_EXPORT_ATTR const uint64_t DotaPluginCaps =
    kSam178ProviderManifest.caps_required;
DOTA_EXPORT_ATTR const uint64_t DotaPluginCapsOptional =
    kSam178ProviderManifest.caps_optional;
DOTA_EXPORT_ATTR const char DotaPluginName[] = "sam178_provider";
DOTA_EXPORT_ATTR const char DotaPluginDeps[] = "";

// NOTE: literals, not DotaPluginName/DotaPluginDeps: reading a
// __declspec(dllexport) variable is not a constant expression (MSVC C2131).
static_assert(::fn::ManifestExportsMatch("sam178_provider", "",
                                         kSam178ProviderManifest),
              "raw manifest exports must mirror fn::Manifest");
static_assert(::fn::CheckManifest(kSam178ProviderManifest) ==
                  ::fn::ManifestError::Ok,
              "fixture manifest must be valid");

DOTA_SCRIPT(Sam178Provider)
