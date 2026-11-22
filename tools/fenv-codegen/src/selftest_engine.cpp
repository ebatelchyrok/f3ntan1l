// fenv-codegen: the engine interface registry (--emit engine-interfaces) and
// its self-test.
//
// The registry is a compile-time ladder of CreateInterface descriptors: no
// offsets, no RVAs, tamper rejection and parity with the committed v1 headers.

#include <algorithm>
#include <array>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <map>
#include <set>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

#include "emit_commands.hpp"
#include "fentanyl/codegen/emit_engine_interfaces.hpp"
#include "fentanyl/codegen/text_io.hpp"
#include "fnv.hpp"
#include "pipeline.hpp"
#include "selftest.hpp"

int CommandEmitEngineInterfaces(const Cli &cli) {
  if (IsUnderSdkInclude(cli.repo_root, cli.out_dir)) {
    std::fprintf(stderr,
                 "[%s] ERROR: refusing to write the generated engine interface "
                 "registry under sdk/include (%s); pass --out-dir for a build "
                 "artifact path\n",
                 kTool, fentanyl::codegen::PathForLog(cli.out_dir).c_str());
    return kExitUsage;
  }
  std::string error;
  const fentanyl::codegen::EngineInterfaceRegistry registry =
      fentanyl::codegen::BuildEngineInterfaceRegistry(error);
  if (!error.empty()) {
    std::fprintf(stderr,
                 "[%s] ERROR: engine interface registry is invalid: %s\n",
                 kTool, error.c_str());
    return kExitFailure;
  }
  std::size_t callable = 0;
  std::size_t lookup_only = 0;
  std::size_t status_only = 0;
  std::size_t probes = 0;
  for (const auto &spec : registry.specs) {
    switch (spec.status) {
    case fentanyl::codegen::EngineCallStatus::Callable:
      ++callable;
      break;
    case fentanyl::codegen::EngineCallStatus::LookupOnly:
      ++lookup_only;
      break;
    case fentanyl::codegen::EngineCallStatus::StatusOnly:
      ++status_only;
      break;
    }
    if (spec.vt_probe) {
      ++probes;
    }
  }
  std::size_t bytes = 0;
  if (!fentanyl::codegen::WriteEngineInterfacesArtifact(registry, cli.out_dir,
                                                        bytes, error)) {
    std::fprintf(stderr, "[%s] ERROR: %s\n", kTool, error.c_str());
    return kExitFailure;
  }
  std::fprintf(
      stdout,
      "[%s] emit engine-interfaces: registry=v%u source=%s "
      "descriptors=%zu/%zu callable=%zu lookup_only=%zu "
      "status_only=%zu vt_probes=%zu ladder=%zu\n",
      kTool,
      static_cast<unsigned>(fentanyl::codegen::kEngineInterfaceRegistryVersion),
      registry.source.c_str(), registry.specs.size(),
      fentanyl::codegen::kCommittedEngineInterfaceCount, callable, lookup_only,
      status_only, probes, fentanyl::codegen::kEngineInterfaceLadderSize);
  std::fprintf(
      stdout, "[%s] wrote %s (%zu bytes)\n", kTool,
      fentanyl::codegen::PathForLog(
          cli.out_dir / fentanyl::codegen::kEngineInterfacesArtifactName)
          .c_str(),
      bytes);
  return kExitOk;
}

void SelfTestEngineInterfaces(TestState &test, const Cli &cli) {
  // 19. Engine interface registry (v2): ladder/shape invariants, tamper
  // rejection, byte stability and parity with the committed v1 headers.
  {
    using namespace fentanyl::codegen;
    std::string error;
    const EngineInterfaceRegistry registry =
        BuildEngineInterfaceRegistry(error);
    test.Check(error.empty() && !registry.specs.empty() &&
                   registry.specs.size() == kCommittedEngineInterfaceCount,
               "engine-interfaces: seed builds and matches the committed count",
               error);

    const auto id_key = [](std::string_view module,
                           std::string_view name) -> std::string {
      std::string stem(module);
      if (stem.size() >= 4 && stem.compare(stem.size() - 4, 4, ".dll") == 0) {
        stem.resize(stem.size() - 4);
      }
      stem += "_dll::";
      stem += name;
      return stem;
    };

    bool ladder_ok = true;
    bool ladder_count_ok = true;
    bool hashes_ok = true;
    std::map<std::uint32_t, std::string> ids;
    for (const EngineInterfaceDescriptor &spec : registry.specs) {
      const std::string_view module = spec.module == nullptr
                                          ? std::string_view{}
                                          : std::string_view{spec.module};
      const std::string_view name = spec.names[0] == nullptr
                                        ? std::string_view{}
                                        : std::string_view{spec.names[0]};
      if (spec.names[0] == nullptr || spec.names[1] != nullptr ||
          spec.names[2] != nullptr || spec.names[3] != nullptr) {
        ladder_ok = false;
      }
      std::size_t rungs = 0;
      for (const char *rung : spec.names) {
        if (rung != nullptr) {
          ++rungs;
        }
      }
      if (rungs != 1) {
        ladder_count_ok = false;
      }
      if (spec.module_hash != Fnv1a32(module) ||
          spec.name_hash != Fnv1a32(name) ||
          spec.id != Fnv1a32(id_key(module, name))) {
        hashes_ok = false;
      }
      ids.emplace(spec.id, std::string(module) + "/" + std::string(name));
    }
    test.Check(ladder_ok,
               "engine-interfaces: every ladder is primary-only (rungs 1..3 "
               "null)");
    test.Check(ladder_count_ok,
               "engine-interfaces: every ladder has exactly one rung");
    test.Check(hashes_ok,
               "engine-interfaces: module_hash/name_hash/id recompute from the "
               "strings");
    test.Check(ids.size() == registry.specs.size(),
               "engine-interfaces: ids are unique",
               std::to_string(ids.size()) + "/" +
                   std::to_string(registry.specs.size()));

    // Pinned facts from docs/ida_contracts/interfaces_full.md: four callable
    // interfaces, one lookup-only, three status-only. A seed edit that
    // changes a callability claim has to change this table in the same
    // commit.
    struct EngineExpectation {
      const char *module;
      const char *name;
      EngineFeature feature;
      EngineCallStatus status;
    };
    const EngineExpectation expectations[] = {
        {"schemasystem.dll", "SchemaSystem_001", EngineFeature::Schema,
         EngineCallStatus::Callable},
        {"tier0.dll", "VEngineCvar007", EngineFeature::Cvars,
         EngineCallStatus::LookupOnly},
        {"localize.dll", "Localize_001", EngineFeature::Localization,
         EngineCallStatus::Callable},
        {"inputsystem.dll", "InputSystemVersion001", EngineFeature::Input,
         EngineCallStatus::Callable},
        {"particles.dll", "ParticleSystemMgr003", EngineFeature::Particles,
         EngineCallStatus::Callable},
        {"panorama.dll", "PanoramaUIEngine001", EngineFeature::Panorama,
         EngineCallStatus::StatusOnly},
        {"resourcesystem.dll", "ResourceSystem013", EngineFeature::Resources,
         EngineCallStatus::StatusOnly},
        {"navsystem.dll", "NavSystem001", EngineFeature::Navigation,
         EngineCallStatus::StatusOnly},
    };
    bool pinned_ok =
        registry.specs.size() == sizeof(expectations) / sizeof(expectations[0]);
    std::size_t callable = 0;
    std::size_t lookup_only = 0;
    std::size_t status_only = 0;
    std::size_t probes = 0;
    if (pinned_ok) {
      for (const EngineExpectation &expected : expectations) {
        const EngineInterfaceDescriptor *found = nullptr;
        for (const EngineInterfaceDescriptor &spec : registry.specs) {
          if (spec.module != nullptr && spec.names[0] != nullptr &&
              std::string_view{spec.module} == expected.module &&
              std::string_view{spec.names[0]} == expected.name) {
            found = &spec;
            break;
          }
        }
        if (found == nullptr || found->feature != expected.feature ||
            found->status != expected.status ||
            found->vt_probe !=
                (expected.status != EngineCallStatus::StatusOnly)) {
          pinned_ok = false;
          break;
        }
      }
    }
    for (const EngineInterfaceDescriptor &spec : registry.specs) {
      switch (spec.status) {
      case EngineCallStatus::Callable:
        ++callable;
        break;
      case EngineCallStatus::LookupOnly:
        ++lookup_only;
        break;
      case EngineCallStatus::StatusOnly:
        ++status_only;
        break;
      }
      if (spec.vt_probe) {
        ++probes;
      }
    }
    test.Check(pinned_ok, "engine-interfaces: pinned feature/status/vt_probe");
    test.Check(
        callable == 4 && lookup_only == 1 && status_only == 3 && probes == 5,
        "engine-interfaces: callability split 4/1/3, five vt probes",
        std::to_string(callable) + "/" + std::to_string(lookup_only) + "/" +
            std::to_string(status_only) + " probes=" + std::to_string(probes));

    std::string first_text;
    std::string second_text;
    std::string render_error;
    const bool rendered =
        RenderEngineInterfaces(registry, first_text, render_error) &&
        RenderEngineInterfaces(registry, second_text, render_error);
    const auto has = [&first_text](std::string_view needle) {
      return first_text.find(needle) != std::string::npos;
    };
    test.Check(rendered && first_text == second_text && !first_text.empty() &&
                   first_text.back() == '\n' &&
                   (first_text.size() < 2 ||
                    first_text[first_text.size() - 2] != '\n') &&
                   first_text.find('\r') == std::string::npos,
               "engine-interfaces: double-render byte-identical, LF, one "
               "trailing newline");
    test.Check(
        rendered &&
            has("inline constexpr std::uint32_t "
                "kInterfaceRegistryVersion = 2u;") &&
            has("inline constexpr std::size_t kInterfaceLadderSize = 4u;") &&
            has("inline constexpr std::size_t kInterfaceDescriptorCount = "
                "8u;") &&
            has("struct InterfaceSpec {") &&
            has("const char* names[kInterfaceLadderSize];") &&
            has("].name_hash == Fnv1a32(kInterfaceSpecs[0].names[0])") &&
            has("static_assert(InterfaceIdsAreUnique(),") &&
            has("constexpr const InterfaceSpec* FindInterfaceSpec("),
        "engine-interfaces: emitted header carries the v2 contract",
        render_error);

    {
      EngineInterfaceRegistry tampered = registry;
      tampered.specs[0].name_hash ^= 1u;
      std::string tamper_error;
      test.Check(!ValidateEngineInterfaceRegistry(tampered, tamper_error),
                 "engine-interfaces: name_hash drift is rejected",
                 tamper_error);
    }
    {
      EngineInterfaceRegistry tampered = registry;
      tampered.specs[1].id = tampered.specs[0].id;
      std::string tamper_error;
      test.Check(!ValidateEngineInterfaceRegistry(tampered, tamper_error),
                 "engine-interfaces: duplicate id is rejected", tamper_error);
    }
    {
      EngineInterfaceRegistry tampered = registry;
      tampered.specs[2].names[1] = "UnverifiedFallback001";
      std::string tamper_error;
      test.Check(!ValidateEngineInterfaceRegistry(tampered, tamper_error),
                 "engine-interfaces: an invented fallback rung is rejected",
                 tamper_error);
    }
    {
      EngineInterfaceRegistry tampered = registry;
      tampered.specs.pop_back();
      std::string tamper_error;
      test.Check(!ValidateEngineInterfaceRegistry(tampered, tamper_error),
                 "engine-interfaces: a dropped descriptor is rejected",
                 tamper_error);
    }

    const fs::path committed =
        cli.repo_root / "sdk" / "include" / "dota" / "generated";
    const EngineInterfaceParity parity =
        CheckCommittedEngineInterfaceParity(registry, committed);
    if (!parity.available) {
      std::fprintf(stdout, "[%s] SKIP engine-interfaces parity: %s\n", kTool,
                   parity.reason.c_str());
    } else {
      std::string detail =
          "matched " + std::to_string(parity.matched) + "/" +
          std::to_string(parity.compared) + ", missing " +
          std::to_string(parity.missing) + ", id drift " +
          std::to_string(parity.id_mismatched) + ", hash drift " +
          std::to_string(parity.hash_mismatched) + ", committed enum rows " +
          std::to_string(parity.committed_enum_rows);
      for (std::size_t i = 0; i < parity.mismatches.size() && i < 3; ++i) {
        detail += " | " + parity.mismatches[i];
      }
      std::fprintf(stdout, "[%s] engine-interfaces parity: %s\n", kTool,
                   detail.c_str());
      test.Check(parity.matched == registry.specs.size() &&
                     parity.missing == 0 && parity.id_mismatched == 0 &&
                     parity.hash_mismatched == 0,
                 "engine-interfaces: committed v1 parity (id/module/name hash)",
                 detail);
    }
  }
}
