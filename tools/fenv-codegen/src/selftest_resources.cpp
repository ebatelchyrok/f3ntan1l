// fenv-codegen: resource registry (--emit resources) and its self-test.
//
// The registry is Panorama layout paths plus the documented resource-manifest
// identities. Layout rows cross-reference the HUD panel ids by normalized name
// key; no layout file is parsed and no address, slot or offset is recorded.

#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <filesystem>
#include <map>
#include <set>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

#include "emit_commands.hpp"
#include "fentanyl/codegen/emit_hud.hpp"
#include "fentanyl/codegen/emit_resources.hpp"
#include "fentanyl/codegen/ir_load.hpp"
#include "fentanyl/codegen/text_io.hpp"
#include "fnv.hpp"
#include "pipeline.hpp"
#include "selftest.hpp"

int CommandEmitResources(const Cli &cli) {
  if (IsUnderSdkInclude(cli.repo_root, cli.out_dir)) {
    std::fprintf(stderr,
                 "[%s] ERROR: refusing to write the generated resource "
                 "registry under sdk/include (%s); pass --out-dir for a build "
                 "artifact path\n",
                 kTool, fentanyl::codegen::PathForLog(cli.out_dir).c_str());
    return kExitUsage;
  }
  fentanyl::codegen::DiagSink diag;
  PipelineResult pipeline = RunPipeline(cli, diag);
  diag.PrintTo(stderr, kTool);
  PrintReportWarnings(pipeline.report);
  const fentanyl::codegen::VpkSnapshot snapshot =
      fentanyl::codegen::LoadVpkSnapshot(MakeLoadOptions(cli));
  // The panel ids come from the same HUD collector rows, so both registries
  // describe one snapshot.
  const fentanyl::codegen::HudTables hud = fentanyl::codegen::BuildHudTables(
      pipeline.normalized, &snapshot.layout_files, snapshot.source);
  const fentanyl::codegen::ResourceTables tables =
      fentanyl::codegen::BuildResourceTables(
          pipeline.normalized, &snapshot.layout_files, hud, snapshot.source);
  for (const auto &[key, count] : tables.skips) {
    if (count != 0) {
      std::fprintf(stderr, "[%s] resources-skip: %s=%llu\n", kTool, key.c_str(),
                   static_cast<unsigned long long>(count));
    }
  }
  const auto count_of = [&tables](const char *key) -> unsigned long long {
    const auto it = tables.counts.find(key);
    return it == tables.counts.end()
               ? 0ull
               : static_cast<unsigned long long>(it->second);
  };
  if (!fentanyl::codegen::ResourceTablesHaveEvidence(tables)) {
    // Documented manifest identities alone are not a registry: without any
    // collected layout path there is nothing to back them. Leave any existing
    // artifact untouched.
    std::fprintf(stderr,
                 "[%s] SKIP resources: no panorama/layout/* path collected "
                 "(layout source '%s', interface source '%s'); no artifact "
                 "written\n",
                 kTool, tables.layout_source.c_str(),
                 tables.interface_source.c_str());
    return kExitOk;
  }
  std::string error;
  if (!fentanyl::codegen::ValidateResourceTables(tables, error)) {
    std::fprintf(stderr, "[%s] ERROR: resource registry is invalid: %s\n",
                 kTool, error.c_str());
    return kExitFailure;
  }
  std::size_t bytes = 0;
  if (!fentanyl::codegen::WriteResourcesArtifact(tables, cli.out_dir, bytes,
                                                 error)) {
    std::fprintf(stderr, "[%s] ERROR: %s\n", kTool, error.c_str());
    return kExitFailure;
  }
  std::fprintf(stdout,
               "[%s] emit resources: layouts=%llu panel_linked=%llu "
               "manifests=%llu manifests_in_dump=%llu source=%s\n",
               kTool, count_of("resources_layouts"),
               count_of("resources_layouts_panel_linked"),
               count_of("resources_manifests"),
               count_of("resources_manifests_in_dump"),
               tables.layout_source.c_str());
  std::fprintf(stdout, "[%s] wrote %s (%zu bytes)\n", kTool,
               fentanyl::codegen::PathForLog(
                   cli.out_dir / fentanyl::codegen::kResourcesArtifactName)
                   .c_str(),
               bytes);
  return kExitOk;
}

void SelfTestResources(TestState &test) {
  // 23. Resource registry: Panorama layout paths, manifest pins and the HUD
  // panel cross-reference, with tamper rejection, empty-input SKIP semantics
  // and byte stability.
  {
    using namespace fentanyl::codegen;
    DumpIR synthetic;
    synthetic.meta.sources["interfaces"] = "dump_json";
    ModuleIR module;
    module.name = "resourcesystem.dll";
    module.interfaces = {"ResourceSystem013", "VFileSystem017"};
    synthetic.modules.push_back(module);

    // HUD rows for the cross-reference: the pinned panel literals, no classes
    // (the layout paths below are the only collected evidence there).
    const std::set<std::string> layouts = {
        "panorama/layout/hud.xml",         // key "hud": no panel
        "panorama/layout/hud_chat.xml",    // key "hudchat": HudChat
        "panorama/layout/minimap.xml",     // key "minimap": Minimap
        "panorama/layout/unrelated.xml",   // key "unrelated": no panel
        "panorama/images/hud_icon.vtex_c", // outside the layout prefix
    };
    const HudTables hud = BuildHudTables(synthetic, &layouts, "cache");
    const ResourceTables tables =
        BuildResourceTables(synthetic, &layouts, hud, "cache");

    const auto count_of = [&tables](const char *key) -> std::uint64_t {
      const auto it = tables.counts.find(key);
      return it == tables.counts.end() ? 0 : it->second;
    };
    const auto skip_of = [&tables](const char *key) -> std::uint64_t {
      const auto it = tables.skips.find(key);
      return it == tables.skips.end() ? 0 : it->second;
    };

    test.Check(
        count_of("resources_layouts") == 4 &&
            count_of("resources_layouts_panel_linked") == 2 &&
            count_of("resources_manifests") == 4 &&
            count_of("resources_manifests_in_dump") == 1,
        "resources: synthetic counts (layouts/linked/manifests)",
        "layouts=" + std::to_string(count_of("resources_layouts")) +
            " linked=" +
            std::to_string(count_of("resources_layouts_panel_linked")) +
            " manifests=" + std::to_string(count_of("resources_manifests")));
    test.Check(skip_of("resources_layout_outside_prefix") == 1 &&
                   skip_of("resources_layout_panel_unmatched") == 2,
               "resources: off-prefix and unlinked layouts are counted");
    test.Check(tables.layout_source == "cache" &&
                   tables.interface_source == "dump_json",
               "resources: source labels follow the inputs");

    const std::uint32_t chat_id = Fnv1a32(std::string_view{"HudChat"});
    const std::uint32_t minimap_id = Fnv1a32(std::string_view{"Minimap"});
    const ResourceLayoutRow *chat = FindResourceLayoutForPanel(tables, chat_id);
    const ResourceLayoutRow *minimap =
        FindResourceLayoutForPanel(tables, minimap_id);
    test.Check(chat != nullptr &&
                   chat->path == "panorama/layout/hud_chat.xml" &&
                   chat->panel == "HudChat" && chat->panel_id == chat_id,
               "resources: normalized layout stem links the HUD panel",
               chat == nullptr ? std::string("unlinked") : chat->path);
    test.Check(minimap != nullptr && minimap->panel == "Minimap",
               "resources: second panel link resolves independently");
    test.Check(FindResourceLayoutForPanel(tables, 0) == nullptr &&
                   FindResourceLayoutForPanel(tables, 0xDEADBEEFu) == nullptr,
               "resources: unlinked/unknown panel ids return null");

    const ResourceLayoutRow *unrelated = FindResourceLayout(
        tables, Fnv1a32(std::string_view{"panorama/layout/unrelated.xml"}));
    test.Check(unrelated != nullptr && unrelated->panel.empty() &&
                   unrelated->panel_id == 0,
               "resources: a layout with no panel match stays unlinked",
               unrelated == nullptr ? std::string("missing")
                                    : unrelated->panel);
    // The bare "hud.xml" stem is NOT "DotaHud": no prefix/suffix guessing.
    const ResourceLayoutRow *bare_hud = FindResourceLayout(
        tables, Fnv1a32(std::string_view{"panorama/layout/hud.xml"}));
    test.Check(bare_hud != nullptr && bare_hud->panel_id == 0,
               "resources: cross-reference never guesses from a name prefix");

    const ResourceManifestRow *system = FindResourceManifest(
        tables, Fnv1a32(std::string_view{"ResourceSystem013"}));
    const ResourceManifestRow *registry = FindResourceManifest(
        tables, Fnv1a32(std::string_view{"ResourceManifestRegistry001"}));
    test.Check(
        system != nullptr &&
            system->obtain == std::string(kResourceObtainCreateInterface) &&
            system->in_dump,
        "resources: ResourceSystem013 is create-interface and in the dump",
        system == nullptr ? std::string("missing") : system->obtain);
    test.Check(registry != nullptr &&
                   registry->obtain ==
                       std::string(kResourceObtainQueryInterface) &&
                   !registry->in_dump,
               "resources: ResourceManifestRegistry001 is query-interface-only",
               registry == nullptr ? std::string("missing") : registry->obtain);
    test.Check(FindResourceManifest(tables, 0xDEADBEEFu) == nullptr,
               "resources: unknown manifest hash returns null");

    std::string validation_error;
    test.Check(ResourceTablesHaveEvidence(tables) &&
                   ValidateResourceTables(tables, validation_error),
               "resources: synthetic tables validate", validation_error);
    {
      ResourceTables tampered = tables;
      tampered.layouts[0].path_hash ^= 1u;
      std::string error;
      test.Check(!ValidateResourceTables(tampered, error),
                 "resources: layout path_hash drift is rejected", error);
    }
    {
      ResourceTables tampered = tables;
      for (ResourceLayoutRow &row : tampered.layouts) {
        if (!row.panel.empty()) {
          row.panel_id = 0;
          break;
        }
      }
      std::string error;
      test.Check(!ValidateResourceTables(tampered, error),
                 "resources: panel/panel_id disagreement is rejected", error);
    }
    {
      ResourceTables tampered = tables;
      for (ResourceLayoutRow &row : tampered.layouts) {
        row.panel = "DotaHud";
        row.panel_id = Fnv1a32(std::string_view{"DotaHud"});
        break;
      }
      std::string error;
      test.Check(!ValidateResourceTables(tampered, error),
                 "resources: a cross-reference to a non-matching panel is "
                 "rejected",
                 error);
    }
    {
      ResourceTables tampered = tables;
      tampered.manifests[0].obtain =
          std::string(kResourceObtainCreateInterface);
      bool all_are_create = true;
      for (const ResourceManifestRow &row : tampered.manifests) {
        all_are_create =
            all_are_create &&
            row.obtain == std::string(kResourceObtainCreateInterface);
      }
      std::string error;
      test.Check(!all_are_create && !ValidateResourceTables(tampered, error),
                 "resources: manifest acquisition drift is rejected", error);
    }

    // Empty inputs: no layout path, no evidence, no artifact.
    {
      DumpIR empty;
      const HudTables no_hud = BuildHudTables(empty, nullptr, "none");
      const ResourceTables none =
          BuildResourceTables(empty, nullptr, no_hud, "none");
      std::string error;
      test.Check(!ResourceTablesHaveEvidence(none) &&
                     !ValidateResourceTables(none, error) &&
                     !RenderResources(none, error, error),
                 "resources: empty inputs carry no evidence and refuse to "
                 "render",
                 error);
    }

    std::string first_text;
    std::string second_text;
    std::string render_error;
    const bool rendered = RenderResources(tables, first_text, render_error) &&
                          RenderResources(tables, second_text, render_error);
    const auto has = [&first_text](std::string_view needle) {
      return first_text.find(needle) != std::string::npos;
    };
    test.Check(rendered && first_text == second_text && !first_text.empty() &&
                   first_text.back() == '\n' &&
                   (first_text.size() < 2 ||
                    first_text[first_text.size() - 2] != '\n') &&
                   first_text.find('\r') == std::string::npos,
               "resources: double-render byte-identical, LF, one trailing "
               "newline");
    test.Check(
        rendered && has("namespace dota::resources {") &&
            has("kResourceRegistryVersion = 1u;") &&
            has("inline constexpr std::size_t kResourceManifestCount = 4u;") &&
            has("inline constexpr std::size_t kResourceLayoutCount = 4u;") &&
            has("inline constexpr std::size_t kResourcePanelLinkedCount = "
                "2u;") &&
            has("struct ResourceManifestSpec {") &&
            has("struct ResourceLayoutSpec {") &&
            has("FindResourceLayoutForPanel(") &&
            has("static_assert(ResourceHashesMatchStrings(),") &&
            has("static_assert(ResourceLayoutsAreSorted(),") &&
            has("ResourceManifestRegistry001"),
        "resources: emitted header carries the registry contract",
        render_error);
    test.Check(rendered && first_text.find("0x180") == std::string::npos &&
                   first_text.find("RVA") == std::string::npos &&
                   first_text.find("vtable") == std::string::npos &&
                   first_text.find("+0x") == std::string::npos,
               "resources: artifact carries no RVAs, vtables or offsets");
  }
}
