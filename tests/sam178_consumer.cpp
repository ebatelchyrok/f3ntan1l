// SAM-178 (plan_v3 K-11/K-01): ordered-load fixture, consumer half.
// Declares DotaPluginDeps on sam178_provider and opens its versioned
// service in OnLoad; LoadPluginsOrdered must serve the provider first, so
// provider_seen_in_onload is 1 in every input order and file-name layout.
// Layout mirror: Sam178ConsumerMirror in fentanyl_sdk_tests.cpp
// (Suite SAM-178) - keep in sync.
#include <dota/coff_caps.hpp>
#include <dota/omni.hpp>
#include <dota/reliability.hpp>
#include <fn/manifest.hpp>

namespace {

// Id/version mirror of the provider's service (same compile-time hashes).
struct Sam178ProviderSvc {
  static constexpr ::dota::Hash64 kServiceId =
      ::dota::Hash64Str("Sam178/ProviderService");
  static constexpr ::dota::SemVer kMinVersion{1, 0, 0};
  static constexpr ::dota::SemVer kVersion{1, 0, 0};
  uint32_t magic = 0x1789;
};

// Consumer probe: the suite reads provider_seen_in_onload after the batch.
struct Sam178ConsumerProbe {
  static constexpr ::dota::Hash64 kServiceId =
      ::dota::Hash64Str("Sam178/ConsumerProbe");
  static constexpr ::dota::SemVer kMinVersion{1, 0, 0};
  static constexpr ::dota::SemVer kVersion{1, 0, 0};
  uint32_t magic = 0x178C;
  uint32_t provider_seen_in_onload = 0;
};

}  // namespace

class Sam178Consumer {
  Sam178ConsumerProbe probe_{};

 public:
  bool OnLoad() {
    ::dota::SemVer actual{};
    const void* raw = ::dota::detail::ServiceQueryVersionedRaw(
        Sam178ProviderSvc::kServiceId, Sam178ProviderSvc::kMinVersion,
        &actual);
    probe_.provider_seen_in_onload = (raw != nullptr) ? 1u : 0u;
    // Best-effort: the suite asserts the flag, so a caps denial surfaces
    // there instead of failing the load with no diagnosis.
    (void)::dota::SDK::ExposeVersioned(&probe_,
                                       Sam178ConsumerProbe::kVersion);
    return true;
  }
  void OnUnload() {}
};

// Single-source manifest (plan_v3 K-03/K-08): raw pre-load exports mirror
// kManifest; any drift fails the build here via static_assert, never
// silently at load (fn::ManifestExportsMatch).
constexpr ::fn::Manifest kSam178ConsumerManifest{
    "sam178_consumer",
    {1, 0, 0},
    ::fn::kModeAny,
    "",
    ::dota::coff::kCapServices,
    0,
    "sam178_provider"};

DOTA_EXPORT_ATTR const uint64_t DotaPluginCaps =
    kSam178ConsumerManifest.caps_required;
DOTA_EXPORT_ATTR const uint64_t DotaPluginCapsOptional =
    kSam178ConsumerManifest.caps_optional;
DOTA_EXPORT_ATTR const char DotaPluginName[] = "sam178_consumer";
DOTA_EXPORT_ATTR const char DotaPluginDeps[] = "sam178_provider";

// NOTE: literals, not DotaPluginName/DotaPluginDeps: reading a
// __declspec(dllexport) variable is not a constant expression (MSVC C2131).
static_assert(::fn::ManifestExportsMatch("sam178_consumer", "sam178_provider",
                                         kSam178ConsumerManifest),
              "raw manifest exports must mirror fn::Manifest");
static_assert(::fn::CheckManifest(kSam178ConsumerManifest) ==
                  ::fn::ManifestError::Ok,
              "fixture manifest must be valid");

DOTA_SCRIPT(Sam178Consumer)
