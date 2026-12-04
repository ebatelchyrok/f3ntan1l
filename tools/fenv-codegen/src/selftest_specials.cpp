// fenv-codegen: ability-specials and special-kinds emitters
// (--emit ability-specials|special-kinds) plus their self-test.
//
// special-kinds carries cross-run authority: a type already published by a
// generated header survives a heuristic change, so the pinned table is re-read
// from the previous artifact.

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
#include "fentanyl/codegen/emit_ability_specials.hpp"
#include "fentanyl/codegen/emit_domain.hpp"
#include "fentanyl/codegen/ir_load.hpp"
#include "fentanyl/codegen/text_io.hpp"
#include "fnv.hpp"
#include "pipeline.hpp"
#include "selftest.hpp"

int CommandEmitAbilitySpecials(const Cli &cli) {
  if (IsUnderSdkInclude(cli.repo_root, cli.out_dir)) {
    std::fprintf(stderr,
                 "[%s] ERROR: refusing to write the generated ability-specials "
                 "header under sdk/include (%s); pass --out-dir for a build "
                 "artifact path\n",
                 kTool, fentanyl::codegen::PathForLog(cli.out_dir).c_str());
    return kExitUsage;
  }
  const fentanyl::codegen::VpkSnapshot snapshot =
      fentanyl::codegen::LoadVpkSnapshot(MakeLoadOptions(cli));
  const fentanyl::codegen::AbilitySpecialTables tables =
      fentanyl::codegen::BuildAbilitySpecialTables(snapshot);
  for (const auto &[key, count] : tables.skips) {
    if (count != 0) {
      std::fprintf(stderr, "[%s] ability-specials-skip: %s=%lld\n", kTool,
                   key.c_str(), static_cast<long long>(count));
    }
  }
  if (tables.rows.empty()) {
    std::fprintf(stderr,
                 "[%s] WARN: no VPK/VPK-snapshot AbilityValues input; the "
                 "ability specials table will be empty\n",
                 kTool);
  }
  std::size_t bytes = 0;
  std::string error;
  if (!fentanyl::codegen::WriteAbilitySpecialsArtifact(tables, cli.out_dir,
                                                       bytes, error)) {
    std::fprintf(stderr, "[%s] ERROR: %s\n", kTool, error.c_str());
    return kExitFailure;
  }
  std::fprintf(
      stdout,
      "[%s] emit ability-specials: source=%s abilities=%zu rows=%zu "
      "floats=%zu talent=%zu scepter=%zu shard=%zu dynamic_skipped=%zu "
      "ambiguous_skipped=%zu\n",
      kTool, tables.source.c_str(), tables.abilities, tables.rows.size(),
      tables.pool.size(), tables.talent_rows, tables.scepter_rows,
      tables.shard_rows, tables.skipped_dynamic, tables.skipped_ambiguous);
  std::fprintf(
      stdout, "[%s] wrote %s (%zu bytes)\n", kTool,
      fentanyl::codegen::PathForLog(cli.out_dir / "ability_specials.gen.hpp")
          .c_str(),
      bytes);
  return kExitOk;
}

int CommandEmitSpecialKinds(const Cli &cli) {
  if (IsUnderSdkInclude(cli.repo_root, cli.out_dir)) {
    std::fprintf(stderr,
                 "[%s] ERROR: refusing to write the generated special-kinds "
                 "header under sdk/include (%s); pass --out-dir for a build "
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
  fentanyl::codegen::DomainOptions options;
  options.repo_root = cli.repo_root;
  options.dump_dir = cli.dump_dir;
  options.lua_lib_dir = cli.lua_lib;
  options.wrapper_zip = cli.wrapper_zip;
  const fentanyl::codegen::DomainTables tables =
      fentanyl::codegen::BuildDomainTables(pipeline.normalized, &snapshot,
                                           options);
  // Cross-run authority, exactly like the reference's
  // load_prev_special_kinds(): a type already published by a generated header
  // survives a heuristic change. An absent file means "nothing pinned yet".
  std::map<std::uint32_t, std::string> prev;
  const fs::path prev_path = cli.out_dir / "special_kinds.gen.hpp";
  std::size_t prev_rows = 0;
  if (fentanyl::codegen::PathIsFile(prev_path)) {
    std::string text;
    std::string error;
    if (fentanyl::codegen::ReadTextFileUtf8(prev_path, text, error)) {
      prev_rows = fentanyl::codegen::ParseSpecialKindPins(text, prev);
    } else {
      std::fprintf(stderr, "[%s] WARN: cannot read previous %s: %s\n", kTool,
                   fentanyl::codegen::PathForLog(prev_path).c_str(),
                   error.c_str());
    }
  }
  const std::vector<fentanyl::codegen::SpecialKindTableRow> rows =
      fentanyl::codegen::BuildSpecialKindRows(tables, prev);
  std::size_t bytes = 0;
  std::string error;
  if (!fentanyl::codegen::WriteSpecialKindsArtifact(rows, cli.out_dir, bytes,
                                                    error)) {
    std::fprintf(stderr, "[%s] ERROR: %s\n", kTool, error.c_str());
    return kExitFailure;
  }
  std::map<std::string, std::size_t> histogram;
  for (const auto &row : rows) {
    ++histogram[row.kind];
  }
  std::string hist;
  for (const auto &[kind, count] : histogram) {
    if (!hist.empty()) {
      hist += " ";
    }
    hist += kind;
    hist += "=";
    hist += std::to_string(count);
  }
  std::fprintf(stdout,
               "[%s] emit special-kinds: special_keys=%zu pinned=%zu "
               "prev_pins=%zu\n",
               kTool, tables.special_keys.rows.size(), rows.size(), prev_rows);
  std::fprintf(stdout, "[%s] special-kinds histogram: %s\n", kTool,
               hist.c_str());
  std::fprintf(
      stdout, "[%s] wrote %s (%zu bytes)\n", kTool,
      fentanyl::codegen::PathForLog(cli.out_dir / "special_kinds.gen.hpp")
          .c_str(),
      bytes);
  return kExitOk;
}

void SelfTestAbilitySpecials(TestState &test, const Cli &cli) {
  // 16. AbilityValues table + SpecialKey value-type table.
  {
    using namespace fentanyl::codegen;
    // Python repr() contract: the emitted literals must be byte-identical to
    // the reference's `repr()` + `f` spelling (fixed notation for a decimal
    // point in (-4, 16], `.0` for integral values).
    struct ReprCase {
      double value;
      const char *repr;
      const char *literal;
    };
    const ReprCase repr_cases[] = {
        {300.0, "300.0", "300.0f"},
        {5.5, "5.5", "5.5f"},
        {0.25, "0.25", "0.25f"},
        {0.0, "0.0", "0.0f"},
        {-1.0, "-1.0", "-1.0f"},
        {1200.0, "1200.0", "1200.0f"},
        {1.7999999999999998, "1.7999999999999998", "1.7999999999999998f"},
        {0.0001, "0.0001", "0.0001f"},
        {0.00001, "1e-05", "1e-05f"},
        {1e15, "1000000000000000.0", "1000000000000000.0f"},
        {1e16, "1e+16", "1e+16f"},
    };
    std::size_t repr_mismatches = 0;
    std::string repr_detail;
    for (const ReprCase &entry : repr_cases) {
      const std::string repr = PythonFloatRepr(entry.value);
      const std::string literal = CppFloatLiteral(entry.value);
      if (repr == entry.repr && literal == entry.literal) {
        continue;
      }
      if (repr_mismatches == 0) {
        repr_detail = std::string("value ") + std::to_string(entry.value) +
                      ": repr `" + repr + "` (want `" + entry.repr +
                      "`), literal `" + literal + "` (want `" + entry.literal +
                      "`)";
      }
      ++repr_mismatches;
    }
    test.Check(repr_mismatches == 0,
               "ability-specials: float literals match Python repr()",
               repr_detail);

    // One synthetic items.txt exercising every branch of the reference's
    // AbilityValues parser: base runs, scalar n=1, flag-only n=0, talent /
    // scepter / shard delta forms, facet gating and the three skip paths.
    const char *const kItemsFixture =
        "\"items\"\n"
        "{\n"
        "    \"item_fixture\"\n"
        "    {\n"
        "        \"AbilityValues\"\n"
        "        {\n"
        "            \"damage\"     \"10 20 30\"\n"
        "            \"duration\"   \"2.5\"\n"
        "            \"flag_only\"  \"1\"\n"
        "            \"flag_zero\"  \"0\"\n"
        "            \"weird\"     \"1f\"\n"
        "            \"dyn\"\n"
        "            {\n"
        "                \"value\" \"1\"\n"
        "                \"dynamic_value\" \"1\"\n"
        "            }\n"
        "            \"with_talent\"\n"
        "            {\n"
        "                \"value\" \"100\"\n"
        "                \"special_bonus_unique_x\" \"+50\"\n"
        "            }\n"
        "            \"with_pct\"\n"
        "            {\n"
        "                \"value\" \"200\"\n"
        "                \"special_bonus_scepter\" \"+25%\"\n"
        "            }\n"
        "            \"with_shard\"\n"
        "            {\n"
        "                \"value\" \"300 400\"\n"
        "                \"special_bonus_shard\" \"=500\"\n"
        "            }\n"
        "            \"facet_only\"\n"
        "            {\n"
        "                \"value\" \"5\"\n"
        "                \"special_bonus_facet_x\" \"+1\"\n"
        "            }\n"
        "            \"ambiguous\"\n"
        "            {\n"
        "                \"value\" \"5\"\n"
        "                \"special_bonus_unique_a\" \"+1\"\n"
        "                \"special_bonus_unique_b\" \"+2\"\n"
        "            }\n"
        "            \"delta_only\"\n"
        "            {\n"
        "                \"special_bonus_unique_y\" \"x2\"\n"
        "            }\n"
        "        }\n"
        "    }\n"
        "}\n";
    VpkSnapshot fixture;
    fixture.source = "vpk";
    fixture.texts["scripts/npc/items.txt"] = kItemsFixture;
    const AbilitySpecialTables fixture_tables =
        BuildAbilitySpecialTables(fixture);
    const AbilitySpecialTables fixture_tables_again =
        BuildAbilitySpecialTables(fixture);

    std::size_t sorted_violations = 0;
    for (std::size_t i = 1; i < fixture_tables.rows.size(); ++i) {
      const AbilitySpecialTableRow &prev = fixture_tables.rows[i - 1];
      const AbilitySpecialTableRow &cur = fixture_tables.rows[i];
      if (cur.ability_hash < prev.ability_hash ||
          (cur.ability_hash == prev.ability_hash &&
           cur.key_hash <= prev.key_hash)) {
        ++sorted_violations;
      }
    }
    test.Check(
        fixture_tables.rows.size() == 9 && fixture_tables.pool.size() == 15 &&
            fixture_tables.abilities == 1 && fixture_tables.talent_rows == 2 &&
            fixture_tables.scepter_rows == 1 &&
            fixture_tables.shard_rows == 1 &&
            fixture_tables.skipped_dynamic == 2 &&
            fixture_tables.skipped_ambiguous == 1,
        "ability-specials: fixture row/pool/skip accounting",
        "rows=" + std::to_string(fixture_tables.rows.size()) +
            " pool=" + std::to_string(fixture_tables.pool.size()) +
            " abilities=" + std::to_string(fixture_tables.abilities) +
            " talent=" + std::to_string(fixture_tables.talent_rows) +
            " scepter=" + std::to_string(fixture_tables.scepter_rows) +
            " shard=" + std::to_string(fixture_tables.shard_rows) +
            " dynamic=" + std::to_string(fixture_tables.skipped_dynamic) +
            " ambiguous=" + std::to_string(fixture_tables.skipped_ambiguous));
    test.Check(sorted_violations == 0,
               "ability-specials: rows are sorted by (ability, key) hash",
               std::to_string(sorted_violations) + " ordering violation(s)");

    const std::uint32_t fixture_ability = Fnv1a32("item_fixture");
    const auto find_row = [&fixture_tables, fixture_ability](const char *key) {
      const std::uint32_t key_hash = Fnv1a32(key);
      for (const AbilitySpecialTableRow &row : fixture_tables.rows) {
        if (row.ability_hash == fixture_ability && row.key_hash == key_hash) {
          return row;
        }
      }
      return AbilitySpecialTableRow{};
    };
    const auto run_values =
        [&fixture_tables](const AbilitySpecialPoolSpan &span) {
          std::vector<double> values;
          for (std::uint32_t i = 0; i < span.count; ++i) {
            values.push_back(fixture_tables.pool[span.offset + i]);
          }
          return values;
        };
    const AbilitySpecialTableRow damage = find_row("damage");
    const AbilitySpecialTableRow talent = find_row("with_talent");
    const AbilitySpecialTableRow scepter = find_row("with_pct");
    const AbilitySpecialTableRow shard = find_row("with_shard");
    const AbilitySpecialTableRow facet = find_row("facet_only");
    const AbilitySpecialTableRow delta = find_row("delta_only");
    const std::vector<double> damage_base = run_values(damage.base);
    const std::vector<double> talent_run = run_values(talent.talent);
    const std::vector<double> scepter_run = run_values(scepter.scepter);
    const std::vector<double> shard_run = run_values(shard.shard);
    const std::vector<double> delta_run = run_values(delta.talent);
    const bool values_ok =
        damage_base == std::vector<double>({10.0, 20.0, 30.0}) &&
        talent_run == std::vector<double>({50.0}) &&
        talent.talent_hash == Fnv1a32("special_bonus_unique_x") &&
        scepter_run == std::vector<double>({50.0}) &&
        shard_run == std::vector<double>({200.0}) && facet.base.count == 1 &&
        facet.talent.count == 0 && !delta_run.empty() &&
        delta_run.front() == 0.0 &&
        delta.talent_hash == Fnv1a32("special_bonus_unique_y");
    test.Check(values_ok,
               "ability-specials: base runs + additive talent/scepter/shard "
               "deltas",
               "damage=" + std::to_string(damage_base.size()) +
                   " talent=" + std::to_string(talent_run.size()) +
                   " scepter=" + std::to_string(scepter_run.size()) +
                   " shard=" + std::to_string(shard_run.size()) +
                   " delta=" + std::to_string(delta_run.size()) +
                   " facet-base=" + std::to_string(facet.base.count));

    std::string fixture_text;
    std::string fixture_text_again;
    std::string error;
    const bool rendered =
        RenderAbilitySpecialsArtifact(fixture_tables, fixture_text, error) &&
        RenderAbilitySpecialsArtifact(fixture_tables_again, fixture_text_again,
                                      error);
    test.Check(rendered && !fixture_text.empty() &&
                   fixture_text == fixture_text_again,
               "ability-specials: render is byte-stable", error);
    test.Check(fixture_text.find("{0x") != std::string::npos &&
                   fixture_text.compare(fixture_text.size() - 2, 2, "}\n") != 0,
               "ability-specials: header is a complete translation unit");

    // SpecialKey value types: canonical pin, previous table, then heuristic.
    DomainTables kinds;
    kinds.special_keys.enum_name = "SpecialKey";
    kinds.special_keys.rows = {
        {"damage", "Damage", Fnv1a32("damage"), "Damage", true},
        {"radius", "Radius", Fnv1a32("radius"), "Distance", true},
        {"custom_range_thing", "CustomRangeThing",
         Fnv1a32("custom_range_thing"), "", false},
        {"zzz_mystery", "ZzzMystery", Fnv1a32("zzz_mystery"), "", false},
        {"zzz_mystery_alias", "ZzzMysteryAlias", Fnv1a32("zzz_mystery_alias"),
         "", false},
    };
    const std::vector<SpecialKindTableRow> heuristic =
        BuildSpecialKindRows(kinds, {});
    std::map<std::uint32_t, std::string> pins;
    pins[Fnv1a32("zzz_mystery")] = "Bool";
    const std::vector<SpecialKindTableRow> seeded =
        BuildSpecialKindRows(kinds, pins);
    const auto kind_of = [](const std::vector<SpecialKindTableRow> &rows,
                            std::uint32_t hash) {
      for (const SpecialKindTableRow &row : rows) {
        if (row.hash == hash) {
          return row.kind;
        }
      }
      return std::string();
    };
    std::size_t prev_honored = 0;
    std::size_t heuristic_ok = 0;
    if (kind_of(heuristic, Fnv1a32("damage")) == "Damage") {
      ++heuristic_ok;
    }
    if (kind_of(heuristic, Fnv1a32("radius")) == "Distance") {
      ++heuristic_ok;
    }
    if (kind_of(heuristic, Fnv1a32("custom_range_thing")) == "Distance") {
      ++heuristic_ok;
    }
    if (kind_of(heuristic, Fnv1a32("zzz_mystery")) == "Float") {
      ++heuristic_ok;
    }
    if (kind_of(seeded, Fnv1a32("zzz_mystery")) == "Bool") {
      ++prev_honored;
    }
    if (kind_of(seeded, Fnv1a32("damage")) == "Damage") {
      ++prev_honored;
    }
    test.Check(heuristic_ok == 4,
               "special-kinds: canonical pins + naming heuristic",
               std::to_string(heuristic_ok) + "/4");
    test.Check(prev_honored == 2,
               "special-kinds: previous table is authoritative for its hashes",
               std::to_string(prev_honored) + "/2");

    std::string kinds_text;
    std::string kinds_again;
    const bool kinds_rendered =
        RenderSpecialKindsArtifact(seeded, kinds_text, error) &&
        RenderSpecialKindsArtifact(seeded, kinds_again, error);
    std::map<std::uint32_t, std::string> round_trip;
    const std::size_t parsed = ParseSpecialKindPins(kinds_text, round_trip);
    test.Check(kinds_rendered && kinds_text == kinds_again,
               "special-kinds: render is byte-stable", error);
    test.Check(parsed == seeded.size() && round_trip.size() == seeded.size(),
               "special-kinds: pin table round-trips through the parser",
               std::to_string(parsed) + " parsed");
  }

  // 17. Committed-header parity for ability_specials / special_kinds.
  {
    using namespace fentanyl::codegen;
    const fs::path committed =
        cli.repo_root / "sdk" / "include" / "dota" / "generated";
    if (!PathIsFile(committed / "ability_specials.gen.hpp") ||
        !PathIsFile(committed / "special_kinds.gen.hpp")) {
      std::fprintf(stdout,
                   "[%s] SKIP ability-specials/special-kinds parity: committed "
                   "headers missing\n",
                   kTool);
    } else {
      const VpkSnapshot snapshot = LoadVpkSnapshot(MakeLoadOptions(cli));
      const AbilitySpecialTables specials = BuildAbilitySpecialTables(snapshot);
      if (specials.rows.empty()) {
        std::fprintf(stdout,
                     "[%s] SKIP ability-specials parity: pass --vpk-dir/"
                     "--vpk-cache to read the AbilityValues blocks\n",
                     kTool);
      } else {
        const AbilitySpecialsParity parity =
            CheckCommittedAbilitySpecialsParity(specials, committed);
        std::string detail =
            std::to_string(parity.emitted_rows) + "/" +
            std::to_string(parity.committed_rows) + " rows, " +
            std::to_string(parity.emitted_pool) + "/" +
            std::to_string(parity.committed_pool) + " floats, talent " +
            std::to_string(specials.talent_rows) + "/" +
            std::to_string(parity.committed_talent_rows) + ", scepter " +
            std::to_string(specials.scepter_rows) + "/" +
            std::to_string(parity.committed_scepter_rows) + ", shard " +
            std::to_string(specials.shard_rows) + "/" +
            std::to_string(parity.committed_shard_rows) + ", " +
            std::to_string(parity.mismatched_lines) + " mismatched line(s)";
        for (std::size_t i = 0; i < parity.mismatches.size() && i < 4; ++i) {
          detail += " | " + parity.mismatches[i];
        }
        std::fprintf(stdout, "[%s] ability-specials parity: %s\n", kTool,
                     detail.c_str());
        // Exact contract: the committed pool/row text must be reproduced byte
        // for byte (no drift in counts, offsets, ordering or literals).
        test.Check(parity.available && parity.mismatched_lines == 0 &&
                       parity.emitted_rows == parity.committed_rows &&
                       parity.committed_rows == 10214 &&
                       parity.emitted_pool == parity.committed_pool &&
                       parity.committed_pool == 17489 &&
                       specials.talent_rows == 1245 &&
                       specials.scepter_rows == 394 &&
                       specials.shard_rows == 320,
                   "ability-specials: committed-header parity (pool + rows "
                   "byte-exact, 10214 rows / 17489 floats)",
                   detail);
      }

      // The special-kinds table needs the emitted SpecialKey set, i.e. the
      // full domain discovery (VPK scripts + wrapper snapshot + Lua dumps).
      const PipelineRun run =
          RunOnce(cli.repo_root, cli.dump_dir, cli.vpk_dir, cli.vpk_cache);
      DomainOptions options;
      options.repo_root = cli.repo_root;
      options.dump_dir = cli.dump_dir;
      options.lua_lib_dir = cli.lua_lib;
      options.wrapper_zip = cli.wrapper_zip;
      const VpkSnapshot snapshot_for_domain =
          LoadVpkSnapshot(MakeLoadOptions(cli));
      const DomainTables domain =
          BuildDomainTables(run.normalized, &snapshot_for_domain, options);
      if (domain.special_keys.rows.empty()) {
        std::fprintf(stdout,
                     "[%s] SKIP special-kinds parity: no SpecialKey discovery "
                     "input\n",
                     kTool);
      } else {
        // A committed table is the reference's `_PREV_SPECIAL_KINDS`: feeding
        // it back must not move a single kind.
        std::string committed_text;
        std::string committed_read_error;
        std::map<std::uint32_t, std::string> prev;
        if (ReadTextFileUtf8(committed / "special_kinds.gen.hpp",
                             committed_text, committed_read_error)) {
          ParseSpecialKindPins(committed_text, prev);
        }
        const std::vector<SpecialKindTableRow> heuristic =
            BuildSpecialKindRows(domain, {});
        const std::vector<SpecialKindTableRow> seeded =
            BuildSpecialKindRows(domain, prev);
        const SpecialKindsParity parity =
            CheckCommittedSpecialKindsParity(heuristic, committed);
        std::map<std::string, std::size_t> histogram;
        for (const SpecialKindTableRow &row : heuristic) {
          ++histogram[row.kind];
        }
        std::string detail =
            std::to_string(parity.emitted_rows) + "/" +
            std::to_string(parity.committed_rows) + " rows, " +
            std::to_string(parity.matched) + " matched, " +
            std::to_string(parity.missing) + " missing, " +
            std::to_string(parity.extra) + " extra, " +
            std::to_string(parity.kind_mismatches) + " kind mismatch(es), " +
            std::to_string(parity.mismatched_lines) + " mismatched line(s)";
        for (const auto &[kind, count] : histogram) {
          detail += " " + kind + "=" + std::to_string(count);
        }
        for (std::size_t i = 0; i < parity.mismatches.size() && i < 4; ++i) {
          detail += " | " + parity.mismatches[i];
        }
        std::fprintf(stdout, "[%s] special-kinds parity: %s\n", kTool,
                     detail.c_str());
        const bool seed_stable =
            seeded.size() == heuristic.size() &&
            std::equal(
                seeded.begin(), seeded.end(), heuristic.begin(),
                [](const SpecialKindTableRow &a, const SpecialKindTableRow &b) {
                  return a.hash == b.hash && a.kind == b.kind;
                });
        // The SpecialKey set is VPK-derived: without the gameplay scripts
        // only the canonical pins are discovered, so the exact gate is
        // skipped instead of failing on a partial input.
        const bool vpk_inputs = SourceOf(run.normalized, "vdata") == "vpk";
        if (!vpk_inputs) {
          std::fprintf(stdout,
                       "[%s] SKIP special-kinds parity: pass --vpk-dir/"
                       "--vpk-cache to derive the SpecialKey set\n",
                       kTool);
          test.Check(parity.available && parity.kind_mismatches == 0 &&
                         seed_stable,
                     "special-kinds: committed header is parseable and the "
                     "pin table is stable",
                     detail);
        } else {
          test.Check(parity.available && parity.mismatched_lines == 0 &&
                         parity.missing == 0 && parity.extra == 0 &&
                         parity.kind_mismatches == 0 &&
                         parity.committed_rows == 4407 && seed_stable,
                     "special-kinds: committed-header parity (4407 rows, "
                     "byte-exact table, prev-table stable)",
                     detail);
        }
      }
    }
  }
}
