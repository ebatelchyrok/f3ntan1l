// fenv-codegen: HUD collector (--emit hud) and its self-test.
//
// HUD is not schema: classes are collected from RTTI, layouts from VPK paths
// and panels are bound by CreateInterface name only - no offsets, slots or
// RVAs.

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
#include "fentanyl/codegen/emit_hud.hpp"
#include "fentanyl/codegen/ir_load.hpp"
#include "fentanyl/codegen/text_io.hpp"
#include "fnv.hpp"
#include "pipeline.hpp"
#include "selftest.hpp"

int CommandEmitHud(const Cli &cli) {
  if (IsUnderSdkInclude(cli.repo_root, cli.out_dir)) {
    std::fprintf(stderr,
                 "[%s] ERROR: refusing to write the generated hud registry "
                 "under sdk/include (%s); pass --out-dir for a build artifact "
                 "path\n",
                 kTool, fentanyl::codegen::PathForLog(cli.out_dir).c_str());
    return kExitUsage;
  }
  fentanyl::codegen::DiagSink diag;
  PipelineResult pipeline = RunPipeline(cli, diag);
  diag.PrintTo(stderr, kTool);
  PrintReportWarnings(pipeline.report);
  const fentanyl::codegen::VpkSnapshot snapshot =
      fentanyl::codegen::LoadVpkSnapshot(MakeLoadOptions(cli));
  const fentanyl::codegen::HudTables tables = fentanyl::codegen::BuildHudTables(
      pipeline.normalized, &snapshot.layout_files, snapshot.source);
  for (const auto &[key, count] : tables.skips) {
    if (count != 0) {
      std::fprintf(stderr, "[%s] hud-skip: %s=%llu\n", kTool, key.c_str(),
                   static_cast<unsigned long long>(count));
    }
  }
  const auto count_of = [&tables](const char *key) -> unsigned long long {
    const auto it = tables.counts.find(key);
    return it == tables.counts.end()
               ? 0ull
               : static_cast<unsigned long long>(it->second);
  };
  if (!fentanyl::codegen::HudTablesHaveEvidence(tables)) {
    // No RTTI class and no layout path means there is nothing collected to
    // register. Panel-id pins alone are not emitted: that would be a
    // fabricated registry. Leave any existing artifact untouched.
    std::fprintf(stderr,
                 "[%s] SKIP hud: no CDOTA_HUD_* class and no "
                 "panorama/layout/* path (rtti source '%s', layout source "
                 "'%s'); no artifact written\n",
                 kTool, tables.rtti_source.c_str(),
                 tables.layout_source.c_str());
    return kExitOk;
  }
  std::string error;
  if (!fentanyl::codegen::ValidateHudTables(tables, error)) {
    std::fprintf(stderr, "[%s] ERROR: hud registry is invalid: %s\n", kTool,
                 error.c_str());
    return kExitFailure;
  }
  std::size_t bytes = 0;
  if (!fentanyl::codegen::WriteHudArtifact(tables, cli.out_dir, bytes, error)) {
    std::fprintf(stderr, "[%s] ERROR: %s\n", kTool, error.c_str());
    return kExitFailure;
  }
  std::fprintf(stdout,
               "[%s] emit hud: rtti=%s layouts=%s classes=%llu "
               "panels_verified=%llu panels_unverified=%llu layouts=%llu\n",
               kTool, tables.rtti_source.c_str(), tables.layout_source.c_str(),
               count_of("hud_classes"), count_of("hud_panels_verified"),
               count_of("hud_panels_unverified"), count_of("hud_layouts"));
  std::fprintf(stdout, "[%s] wrote %s (%zu bytes)\n", kTool,
               fentanyl::codegen::PathForLog(
                   cli.out_dir / fentanyl::codegen::kHudArtifactName)
                   .c_str(),
               bytes);
  return kExitOk;
}

void SelfTestHud(TestState &test) {
  // 22. HUD collector: synthetic RTTI/VPK fixtures, pinned panel set,
  // byte stability, empty-input SKIP. HUD is NOT schema: no offsets, no
  // slots, binding by CreateInterface name only.
  {
    using namespace fentanyl::codegen;
    const auto make_class = [](const char *name, const char *parent,
                               const char *module,
                               std::vector<std::string> inheritance = {}) {
      ClassIR row;
      row.name = name;
      row.hash = Fnv1a32(std::string_view(name));
      row.module = module;
      row.parent = parent;
      row.inheritance = std::move(inheritance);
      return row;
    };

    DumpIR synthetic;
    synthetic.meta.sources["schema"] = "dump_json";
    synthetic.classes.push_back(
        make_class("CDOTA_HUD_Root", "CPanel2D", "client.dll"));
    synthetic.classes.push_back(
        make_class("CDOTA_HUD_Chat", "", "client.dll", {"CPanel2D"}));
    synthetic.classes.push_back(
        make_class("CDOTA_HUD_Chat", "", "client.dll", {"CPanel2D"}));
    synthetic.classes.push_back(make_class("CDOTA_Buff", "", "server.dll"));
    synthetic.classes.push_back(make_class("C_Foo", "", "client.dll"));

    const std::set<std::string> layouts = {
        "panorama/layout/hud.xml",
        "panorama/layout/hud_chat.xml",
        "panorama/images/hud_icon_png.vtex_c", // outside prefix, skipped
    };

    const HudTables tables = BuildHudTables(synthetic, &layouts, "cache");
    const auto count_of = [&tables](const char *key) -> std::uint64_t {
      const auto it = tables.counts.find(key);
      return it == tables.counts.end() ? 0 : it->second;
    };
    const auto skip_of = [&tables](const char *key) -> std::uint64_t {
      const auto it = tables.skips.find(key);
      return it == tables.skips.end() ? 0 : it->second;
    };

    test.Check(count_of("hud_classes") == 2 && count_of("hud_panels") == 5 &&
                   count_of("hud_panels_verified") == 4 &&
                   count_of("hud_panels_unverified") == 1 &&
                   count_of("hud_layouts") == 2,
               "hud: synthetic collector counts (classes/panels/layouts)",
               "classes=" + std::to_string(count_of("hud_classes")) +
                   " panels=" + std::to_string(count_of("hud_panels")) +
                   " layouts=" + std::to_string(count_of("hud_layouts")));
    test.Check(
        skip_of("hud_class_duplicate_rows") == 1 &&
            skip_of("hud_layout_outside_prefix") == 1,
        "hud: class duplicates and off-prefix paths are counted, not kept");
    test.Check(tables.rtti_source == "dump_json" &&
                   tables.layout_source == "cache",
               "hud: source labels follow the inputs");

    const HudClassRow *root =
        FindHudClass(tables, Fnv1a32(std::string_view{"CDOTA_HUD_Root"}));
    const HudClassRow *chat =
        FindHudClass(tables, Fnv1a32(std::string_view{"CDOTA_HUD_Chat"}));
    test.Check(root != nullptr && root->base == "CPanel2D" &&
                   root->module == "client.dll" &&
                   root->name_hash ==
                       Fnv1a32(std::string_view{"CDOTA_HUD_Root"}),
               "hud: parent-stated base is recorded",
               root == nullptr ? std::string("missing") : root->base);
    test.Check(chat != nullptr && chat->base == "CPanel2D",
               "hud: inheritance-stated base is recorded",
               chat == nullptr ? std::string("missing") : chat->base);
    test.Check(
        FindHudClass(tables, Fnv1a32(std::string_view{"C_Foo"})) == nullptr &&
            FindHudClass(tables, Fnv1a32(std::string_view{"CDOTA_Buff"})) ==
                nullptr,
        "hud: non-HUD classes never enter the registry");

    bool pinned_ok = true;
    for (const std::string_view name : kHudVerifiedPanels) {
      const HudPanelRow *panel = FindHudPanel(tables, Fnv1a32(name));
      pinned_ok = pinned_ok && panel != nullptr && panel->verified &&
                  panel->name_hash == panel->id;
    }
    const HudPanelRow *shop =
        FindHudPanel(tables, Fnv1a32(kHudUnverifiedPanel));
    test.Check(pinned_ok,
               "hud: verified panel pins resolve with verified=true");
    test.Check(shop != nullptr && !shop->verified,
               "hud: shop stays UNVERIFIED (handle-fallback only)",
               shop == nullptr ? std::string("missing shop row")
                               : std::string("verified=") +
                                     (shop->verified ? "true" : "false"));
    test.Check(FindHudPanel(tables, 0xDEADBEEFu) == nullptr,
               "hud: missing panel id returns null");

    const HudLayoutRow *layout = FindHudLayout(
        tables, Fnv1a32(std::string_view{"panorama/layout/hud.xml"}));
    test.Check(layout != nullptr &&
                   layout->path_hash ==
                       Fnv1a32(std::string_view{"panorama/layout/hud.xml"}),
               "hud: layout path lookup by hash",
               layout == nullptr ? std::string("missing") : layout->path);

    // Unstated base is "unknown", never guessed.
    {
      DumpIR unstated;
      unstated.meta.sources["schema"] = "dump_json";
      unstated.classes.push_back(make_class("CDOTA_HUD_X", "", ""));
      const std::set<std::string> one = {"panorama/layout/x.xml"};
      const HudTables partial = BuildHudTables(unstated, &one, "cache");
      test.Check(partial.classes.size() == 1 &&
                     partial.classes[0].base == "unknown",
                 "hud: unstated base stays unknown");
    }

    std::string validation_error;
    test.Check(HudTablesHaveEvidence(tables) &&
                   ValidateHudTables(tables, validation_error),
               "hud: synthetic tables validate", validation_error);
    {
      HudTables tampered = tables;
      tampered.panels[0].verified = false;
      std::string error;
      test.Check(!ValidateHudTables(tampered, error),
                 "hud: a demoted verified panel is rejected", error);
    }
    {
      HudTables tampered = tables;
      for (HudPanelRow &row : tampered.panels) {
        if (row.name == std::string(kHudUnverifiedPanel)) {
          row.verified = true;
        }
      }
      std::string error;
      test.Check(!ValidateHudTables(tampered, error),
                 "hud: a verified shop row is rejected", error);
    }
    {
      HudTables tampered = tables;
      tampered.classes[0].name_hash ^= 1u;
      std::string error;
      test.Check(!ValidateHudTables(tampered, error),
                 "hud: class name_hash drift is rejected", error);
    }
    {
      HudTables tampered = tables;
      if (tampered.classes.size() > 1) {
        std::swap(tampered.classes[0], tampered.classes[1]);
      }
      std::string error;
      const bool expect_reject = tampered.classes.size() > 1;
      test.Check(!expect_reject || !ValidateHudTables(tampered, error),
                 "hud: unsorted class rows are rejected", error);
    }

    // Empty inputs: no evidence, no artifact.
    {
      DumpIR empty;
      const HudTables none = BuildHudTables(empty, nullptr, "none");
      std::string error;
      test.Check(
          !HudTablesHaveEvidence(none) && !ValidateHudTables(none, error) &&
              !RenderHudArtifact(none, error, error),
          "hud: empty inputs carry no evidence and refuse to render", error);
    }

    // Layouts without classes: evidence exists but no artifact is emitted
    // (a zero-size C array would not compile).
    {
      DumpIR layout_only;
      layout_only.meta.sources["schema"] = "dump_json";
      const std::set<std::string> one = {"panorama/layout/hud.xml"};
      const HudTables partial =
          BuildHudTables(layout_only, &one, "layout-only");
      std::string error;
      test.Check(HudTablesHaveEvidence(partial) &&
                     !ValidateHudTables(partial, error) &&
                     !RenderHudArtifact(partial, error, error),
                 "hud: layouts alone are evidence but refuse to render", error);
    }

    std::string first_text;
    std::string second_text;
    std::string render_error;
    const bool rendered = RenderHudArtifact(tables, first_text, render_error) &&
                          RenderHudArtifact(tables, second_text, render_error);
    const auto has = [&first_text](std::string_view needle) {
      return first_text.find(needle) != std::string::npos;
    };
    test.Check(rendered && first_text == second_text && !first_text.empty() &&
                   first_text.back() == '\n' &&
                   (first_text.size() < 2 ||
                    first_text[first_text.size() - 2] != '\n') &&
                   first_text.find('\r') == std::string::npos,
               "hud: double-render byte-identical, LF, one trailing newline");
    test.Check(
        rendered && has("namespace dota::hud {") &&
            has("inline constexpr std::uint32_t kHudRegistryVersion = 1u;") &&
            has("inline constexpr std::size_t kHudClassCount = 2u;") &&
            has("inline constexpr std::size_t kHudPanelCount = 5u;") &&
            has("inline constexpr std::size_t kHudLayoutCount = 2u;") &&
            has("struct HudClassSpec {") && has("struct HudPanelSpec {") &&
            has("struct HudLayoutSpec {") &&
            has("constexpr const HudPanelSpec* FindHudPanel(") &&
            has("static_assert(HudIdsAreUnique(),") &&
            has("static_assert(HudHashesMatchStrings(),") &&
            has("PanoramaUIEngine001") && has("CreateInterface"),
        "hud: emitted header carries the registry contract", render_error);

    // The artifact is address-free and slot-free: no RVA, no vtable index,
    // no build-specific slot. Hashes (0x........u) are FNV identity, not
    // addresses; image-base spellings must not appear.
    test.Check(rendered && first_text.find("0x180") == std::string::npos &&
                   first_text.find("vtable") == std::string::npos &&
                   first_text.find("slot ") == std::string::npos &&
                   first_text.find("Slot ") == std::string::npos &&
                   first_text.find("RVA") == std::string::npos &&
                   first_text.find("+0x") == std::string::npos,
               "hud: artifact carries no RVAs, vtables or slot numbers");
  }
}
