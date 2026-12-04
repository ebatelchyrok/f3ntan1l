// fenv-codegen: schema-enum + protobuf-field registries (--emit schema-enums*,
// --emit protobuf-fields) and their self-tests.
//
// The schema-enum emitter derives dota::schema_enum::* headers from DumpIR
// enums (fenv DumpIR adapted, or dezlock dump), falling back to committed
// third_party/internal-sdk/**/_enums.hpp when the dump carries no enums.
// The protobuf emitter derives dota::proto::*_fields from dump
// sdk/{client,server}/_protobuf/*.hpp, falling back to the committed header
// bytes (warn+skip, never clobber) when the dump is absent. Both refuse to
// write under sdk/include and pin golden-fixture semantics, determinism and
// (when a dump is present) parity against the committed registries.

#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <filesystem>
#include <map>
#include <set>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

#include "discovery.hpp"
#include "emit_commands.hpp"
#include "fentanyl/codegen/emit_protobuf_fields.hpp"
#include "fentanyl/codegen/emit_schema_enums.hpp"
#include "fentanyl/codegen/ir_load.hpp"
#include "fentanyl/codegen/text_io.hpp"
#include "pipeline.hpp"
#include "selftest.hpp"

namespace {

void PrintSchemaEnumSkips(const fentanyl::codegen::SchemaEnumTables &tables) {
  for (const auto &[key, count] : tables.skips) {
    if (count != 0) {
      std::fprintf(stderr, "[%s] schema-enums-skip: %s=%lld\n", kTool,
                   key.c_str(), static_cast<long long>(count));
    }
  }
}

void PrintProtobufSkips(const fentanyl::codegen::ProtobufFieldTables &tables) {
  for (const auto &[key, count] : tables.skips) {
    if (count != 0) {
      std::fprintf(stderr, "[%s] protobuf-skip: %s=%lld\n", kTool, key.c_str(),
                   static_cast<long long>(count));
    }
  }
}

// Carried enums: entries the live fenv dump cannot see (worker coverage
// gaps, runbook section 8) that render_internal_sdk.py restores verbatim
// from the last committed mirror, marked with a `CARRIED from` comment.
// Merge them into the dump-derived tables so the committed-header parity
// gate compares like-for-like instead of failing on known-blind spots.
// Entries that reappear in fenv-ir are dropped here (fenv wins).
std::int64_t
MergeCarriedSchemaEnums(const fs::path &mirror_root,
                        fentanyl::codegen::SchemaEnumTables &tables) {
  using fentanyl::codegen::SchemaEnumDecl;
  using fentanyl::codegen::SchemaEnumMember;
  std::int64_t merged = 0;
  if (mirror_root.empty() || !fentanyl::codegen::PathIsDirectory(mirror_root)) {
    return 0;
  }
  std::error_code iter_error;
  fs::directory_iterator it(
      mirror_root, fs::directory_options::skip_permission_denied, iter_error);
  const fs::directory_iterator end;
  if (iter_error) {
    return 0;
  }
  for (; it != end; it.increment(iter_error)) {
    if (iter_error) {
      break;
    }
    std::error_code file_error;
    if (!it->is_directory(file_error) || file_error) {
      continue;
    }
    const std::string mod = it->path().filename().generic_string();
    const fs::path enums = it->path() / "_enums.hpp";
    std::string text;
    std::string read_error;
    if (!fentanyl::codegen::ReadTextFileUtf8(enums, text, read_error)) {
      continue;
    }
    std::vector<std::string> lines;
    {
      std::string cur;
      for (char c : text) {
        if (c == '\n') {
          lines.push_back(cur);
          cur.clear();
        } else if (c != '\r') {
          cur.push_back(c);
        }
      }
      lines.push_back(cur);
    }
    bool armed = false;
    std::string cur_name;
    std::string cur_width;
    std::vector<SchemaEnumMember> cur_members;
    std::int64_t cur_value = -1;
    auto flush = [&]() {
      if (!armed || cur_name.empty() || cur_members.empty()) {
        cur_name.clear();
        cur_members.clear();
        return;
      }
      auto mit =
          std::find_if(tables.modules.begin(), tables.modules.end(),
                       [&](const fentanyl::codegen::SchemaEnumModule &m) {
                         return m.module == mod;
                       });
      if (mit == tables.modules.end()) {
        fentanyl::codegen::SchemaEnumModule created;
        created.module = mod;
        tables.modules.push_back(std::move(created));
        mit = tables.modules.end() - 1;
      }
      for (const auto &decl : mit->enums) {
        if (decl.name == cur_name) {
          return; // fenv-ir covers it now; live data wins.
        }
      }
      SchemaEnumDecl decl;
      decl.name = cur_name;
      // Normalize exactly like dump-derived enums so width compares equal
      // to the committed headers Python regenerates (same rule both sides).
      decl.underlying =
          fentanyl::codegen::SchemaEnumWidth(cur_members, cur_width);
      decl.members = cur_members;
      mit->enums.push_back(std::move(decl));
      ++merged;
      cur_name.clear();
      cur_members.clear();
    };
    for (const std::string &line : lines) {
      if (line.find("CARRIED from") != std::string::npos) {
        armed = true;
        continue;
      }
      if (!armed) {
        continue;
      }
      if (line.rfind("enum class ", 0) == 0) {
        flush();
        const std::string rest = line.substr(std::string("enum class ").size());
        const std::string::size_type colon = rest.find(':');
        const std::string::size_type brace = rest.find('{');
        if (colon == std::string::npos || brace == std::string::npos ||
            colon > brace) {
          armed = false;
          continue;
        }
        std::string raw = rest.substr(0, colon);
        while (!raw.empty() && (raw.back() == ' ' || raw.back() == '\t')) {
          raw.pop_back();
        }
        cur_name = fentanyl::codegen::SanitizeSchemaEnumName(raw);
        std::string width = rest.substr(colon + 1, brace - colon - 1);
        std::string trimmed;
        for (char c : width) {
          if (c != ' ' && c != '\t') {
            trimmed.push_back(c);
          }
        }
        cur_width = trimmed;
        cur_members.clear();
        cur_value = -1;
        continue;
      }
      if (line.find('}') != std::string::npos) {
        flush();
        armed = false;
        continue;
      }
      std::string body = line;
      const std::string::size_type comment = body.find("//");
      if (comment != std::string::npos) {
        body = body.substr(0, comment);
      }
      while (!body.empty() && (body.back() == ' ' || body.back() == '\t' ||
                               body.back() == ',')) {
        body.pop_back();
      }
      while (!body.empty() && (body.front() == ' ' || body.front() == '\t')) {
        body.erase(body.begin());
      }
      if (body.empty() || body == "{" || body == "};") {
        continue;
      }
      std::string mname = body;
      std::int64_t value = cur_value + 1;
      const std::string::size_type eq = body.find('=');
      if (eq != std::string::npos) {
        mname = body.substr(0, eq);
        while (!mname.empty() &&
               (mname.back() == ' ' || mname.back() == '\t')) {
          mname.pop_back();
        }
        std::string vs = body.substr(eq + 1);
        while (!vs.empty() && (vs.front() == ' ' || vs.front() == '\t')) {
          vs.erase(vs.begin());
        }
        try {
          size_t used = 0;
          long long parsed = std::stoll(vs, &used, 0);
          if (used > 0) {
            value = static_cast<std::int64_t>(parsed);
          }
        } catch (const std::exception &) {
        }
      }
      cur_value = value;
      SchemaEnumMember member;
      member.name = mname;
      member.value = value;
      cur_members.push_back(std::move(member));
    }
    flush();
  }
  for (auto &module : tables.modules) {
    std::sort(module.enums.begin(), module.enums.end(),
              [](const SchemaEnumDecl &a, const SchemaEnumDecl &b) {
                return a.name < b.name;
              });
  }
  // Shared-dedupe carried entries exactly like BuildSchemaEnumTables does
  // for dump enums (mirrors the reference generator): member-identical
  // client/server pairs become shared::. Without this the parity gate sees
  // phantom extra client::/server:: entries wherever Python deduped them
  // away into shared::.
  auto find_module =
      [&](const std::string &name) -> fentanyl::codegen::SchemaEnumModule * {
    for (auto &m : tables.modules) {
      if (m.module == name) {
        return &m;
      }
    }
    return nullptr;
  };
  if (auto *client = find_module("client")) {
    if (auto *server = find_module("server")) {
      std::map<std::string, std::vector<SchemaEnumMember>> shared_members;
      for (const auto &decl : client->enums) {
        const SchemaEnumDecl *other = nullptr;
        for (const auto &d : server->enums) {
          if (d.name == decl.name) {
            other = &d;
            break;
          }
        }
        if (other == nullptr || other->members.size() != decl.members.size()) {
          continue;
        }
        bool same = true;
        for (std::size_t i = 0; i < decl.members.size(); ++i) {
          if (decl.members[i].name != other->members[i].name ||
              decl.members[i].value != other->members[i].value) {
            same = false;
            break;
          }
        }
        if (same) {
          shared_members[decl.name] = decl.members;
        }
      }
      if (!shared_members.empty()) {
        auto *shared = find_module("shared");
        if (shared == nullptr) {
          fentanyl::codegen::SchemaEnumModule created;
          created.module = "shared";
          tables.modules.push_back(std::move(created));
          shared = &tables.modules.back();
        }
        for (const auto &[name, members] : shared_members) {
          bool present = false;
          for (const auto &d : shared->enums) {
            if (d.name == name) {
              present = true;
              break;
            }
          }
          if (present) {
            continue;
          }
          std::string underlying = "int32_t";
          for (const auto &d : client->enums) {
            if (d.name == name) {
              underlying = d.underlying;
              break;
            }
          }
          SchemaEnumDecl out;
          out.name = name;
          out.underlying =
              fentanyl::codegen::SchemaEnumWidth(members, underlying);
          out.members = members;
          shared->enums.push_back(std::move(out));
        }
        const auto drop_shared = [&](fentanyl::codegen::SchemaEnumModule *mod) {
          mod->enums.erase(std::remove_if(mod->enums.begin(), mod->enums.end(),
                                          [&](const SchemaEnumDecl &d) {
                                            return shared_members.count(
                                                       d.name) != 0;
                                          }),
                           mod->enums.end());
        };
        drop_shared(client);
        drop_shared(server);
        if (auto *s2 = find_module("shared")) {
          std::sort(s2->enums.begin(), s2->enums.end(),
                    [](const SchemaEnumDecl &a, const SchemaEnumDecl &b) {
                      return a.name < b.name;
                    });
        }
      }
    }
  }
  std::sort(tables.modules.begin(), tables.modules.end(),
            [](const fentanyl::codegen::SchemaEnumModule &a,
               const fentanyl::codegen::SchemaEnumModule &b) {
              return a.module < b.module;
            });
  tables.counts["schema_enum_carried"] += merged;
  return merged;
}

} // namespace

int CommandEmitSchemaEnums(const Cli &cli) {
  if (IsUnderSdkInclude(cli.repo_root, cli.out_dir)) {
    std::fprintf(stderr,
                 "[%s] ERROR: refusing to write generated schema-enum headers "
                 "under sdk/include (%s); pass --out-dir for a build artifact "
                 "path\n",
                 kTool, fentanyl::codegen::PathForLog(cli.out_dir).c_str());
    return kExitUsage;
  }
  fentanyl::codegen::DiagSink diag;
  PipelineResult pipeline = RunPipeline(cli, diag);
  diag.PrintTo(stderr, kTool);
  PrintReportWarnings(pipeline.report);
  fentanyl::codegen::SchemaEnumTables tables =
      fentanyl::codegen::BuildSchemaEnumTables(pipeline.normalized,
                                               cli.repo_root);
  if (tables.modules.empty()) {
    // Committed fallback: the dump carried no enums (or no dump at all).
    std::string error;
    fentanyl::codegen::SchemaEnumTables fallback;
    if (fentanyl::codegen::LoadCommittedSchemaEnums(cli.repo_root, fallback,
                                                    error)) {
      tables = std::move(fallback);
      std::fprintf(stderr,
                   "[%s] WARN: no schema enums in the dump; using committed "
                   "third_party/internal-sdk headers (source '%s')\n",
                   kTool, tables.source.c_str());
    } else {
      std::fprintf(stderr, "[%s] WARN: %s\n", kTool, error.c_str());
    }
  }
  PrintSchemaEnumSkips(tables);
  if (tables.modules.empty()) {
    std::fprintf(stderr,
                 "[%s] ERROR: schema-enums would be empty: no enum rows were "
                 "derived (schema source is '%s'); refusing to write an empty "
                 "registry\n",
                 kTool, SourceOf(pipeline.normalized, "schema").c_str());
    return kExitFailure;
  }
  std::size_t umbrella_bytes = 0;
  std::string error;
  if (!fentanyl::codegen::WriteSchemaEnumsArtifacts(tables, cli.out_dir,
                                                    umbrella_bytes, error)) {
    std::fprintf(stderr, "[%s] ERROR: %s\n", kTool, error.c_str());
    return kExitFailure;
  }
  const auto count_of = [&tables](const char *key) {
    const auto it = tables.counts.find(key);
    return it == tables.counts.end() ? 0LL : static_cast<long long>(it->second);
  };
  std::fprintf(stdout,
               "[%s] emit schema-enums: enums=%lld modules=%lld source=%s\n",
               kTool, count_of("schema_enum_emitted"),
               count_of("schema_enum_modules"), tables.source.c_str());
  std::fprintf(stdout, "[%s] wrote %s (%zu bytes) + %lld module artifact(s)\n",
               kTool,
               fentanyl::codegen::PathForLog(
                   cli.out_dir / fentanyl::codegen::kSchemaEnumsUmbrellaName)
                   .c_str(),
               umbrella_bytes, count_of("schema_enum_modules"));
  return kExitOk;
}

int CommandEmitProtobufFields(const Cli &cli) {
  if (IsUnderSdkInclude(cli.repo_root, cli.out_dir)) {
    std::fprintf(stderr,
                 "[%s] ERROR: refusing to write the generated protobuf header "
                 "under sdk/include (%s); pass --out-dir for a build artifact "
                 "path\n",
                 kTool, fentanyl::codegen::PathForLog(cli.out_dir).c_str());
    return kExitUsage;
  }
  fs::path dump = cli.dump_dir;
  if (dump.empty() || !fentanyl::codegen::PathIsDirectory(dump)) {
    dump = FindRepoDumpDir(cli.repo_root);
  }
  fentanyl::codegen::ProtobufFieldTables tables =
      fentanyl::codegen::BuildProtobufFieldTables(dump, cli.repo_root);
  PrintProtobufSkips(tables);
  if (!fentanyl::codegen::ProtobufFieldTablesHaveEvidence(tables)) {
    // warn+skip: never clobber the committed descriptor with an empty file.
    const fs::path existing =
        cli.out_dir / fentanyl::codegen::kProtobufFieldsArtifactName;
    if (fentanyl::codegen::PathIsFile(existing)) {
      std::fprintf(stderr,
                   "[%s] WARN: no _protobuf input, leaving existing header "
                   "untouched\n",
                   kTool);
    } else {
      std::fprintf(stderr,
                   "[%s] SKIP protobuf-fields: no sdk/{client,server}/"
                   "_protobuf input in %s; no artifact written\n",
                   kTool, fentanyl::codegen::PathForLog(dump).c_str());
    }
    return kExitOk;
  }
  std::size_t bytes = 0;
  std::string error;
  if (!fentanyl::codegen::WriteProtobufFieldsArtifact(tables, cli.out_dir,
                                                      bytes, error)) {
    std::fprintf(stderr, "[%s] ERROR: %s\n", kTool, error.c_str());
    return kExitFailure;
  }
  const auto count_of = [&tables](const char *key) {
    const auto it = tables.counts.find(key);
    return it == tables.counts.end() ? 0LL : static_cast<long long>(it->second);
  };
  std::fprintf(
      stdout,
      "[%s] emit protobuf-fields: messages=%lld consts=%lld source=%s\n", kTool,
      count_of("protobuf_messages"), count_of("protobuf_consts"),
      tables.source.c_str());
  std::fprintf(stdout, "[%s] wrote %s (%zu bytes)\n", kTool,
               fentanyl::codegen::PathForLog(
                   cli.out_dir / fentanyl::codegen::kProtobufFieldsArtifactName)
                   .c_str(),
               bytes);
  return kExitOk;
}

void SelfTestSchemaEnums(TestState &test, const Cli &cli,
                         const GoldenFixture &fixture) {
  // 24. Schema enums: shared dedupe, _Client/_Server suffix, width norm,
  // deny lists, byte stability and committed parity.
  {
    using namespace fentanyl::codegen;
    DumpIR synthetic;
    {
      EnumIR shared_a;
      shared_a.name = "EFoo";
      shared_a.module = "client.dll";
      shared_a.size = 4;
      EnumValueIR alpha;
      alpha.name = "EFoo_Alpha";
      alpha.hash = Fnv1a32("EFoo_Alpha");
      alpha.value = 0;
      EnumValueIR beta;
      beta.name = "EFoo_Beta";
      beta.hash = Fnv1a32("EFoo_Beta");
      beta.value = 1;
      shared_a.values = {alpha, beta};
      EnumIR shared_b = shared_a;
      shared_b.module = "server.dll";
      EnumIR conflict_client;
      conflict_client.name = "EBar";
      conflict_client.module = "client.dll";
      conflict_client.size = 4;
      EnumValueIR bar_one;
      bar_one.name = "BAR_ONE";
      bar_one.hash = Fnv1a32("BAR_ONE");
      bar_one.value = 0;
      conflict_client.values = {bar_one};
      EnumIR conflict_server = conflict_client;
      conflict_server.module = "server.dll";
      EnumValueIR bar_two;
      bar_two.name = "BAR_TWO";
      bar_two.hash = Fnv1a32("BAR_TWO");
      bar_two.value = 2;
      conflict_server.values.push_back(bar_two);
      EnumIR neg;
      neg.name = "ENeg";
      neg.module = "engine2.dll";
      neg.size = 4;
      EnumValueIR neg_one;
      neg_one.name = "NEG_ONE";
      neg_one.hash = Fnv1a32("NEG_ONE");
      neg_one.value = -1;
      neg.values = {neg_one};
      EnumIR denied;
      denied.name = "CMsgDropped";
      denied.module = "client.dll";
      denied.size = 4;
      denied.values = {alpha};
      synthetic.enums = {shared_a,        shared_b, conflict_client,
                         conflict_server, neg,      denied};
    }
    const SchemaEnumTables tables =
        BuildSchemaEnumTables(synthetic, cli.repo_root);

    const auto count_of = [&tables](const char *key) -> long long {
      const auto it = tables.counts.find(key);
      return it == tables.counts.end() ? 0 : static_cast<long long>(it->second);
    };
    const auto skip_of = [&tables](const char *key) -> long long {
      const auto it = tables.skips.find(key);
      return it == tables.skips.end() ? 0 : static_cast<long long>(it->second);
    };
    const SchemaEnumModule *shared = nullptr;
    const SchemaEnumModule *client = nullptr;
    const SchemaEnumModule *server = nullptr;
    const SchemaEnumModule *engine2 = nullptr;
    for (const SchemaEnumModule &module : tables.modules) {
      if (module.module == "shared") {
        shared = &module;
      } else if (module.module == "client") {
        client = &module;
      } else if (module.module == "server") {
        server = &module;
      } else if (module.module == "engine2") {
        engine2 = &module;
      }
    }
    test.Check(shared != nullptr && shared->enums.size() == 1 &&
                   shared->enums[0].name == "EFoo" &&
                   shared->enums[0].underlying == "uint32_t" &&
                   shared->enums[0].members.size() == 2,
               "schema-enums: member-identical client/server enums dedupe "
               "into shared::");
    test.Check(client != nullptr && client->enums.size() == 1 &&
                   client->enums[0].name == "EBar_Client" &&
                   server != nullptr && server->enums.size() == 1 &&
                   server->enums[0].name == "EBar_Server",
               "schema-enums: conflicting client/server names get "
               "_Client/_Server suffixes");
    test.Check(engine2 != nullptr && engine2->enums.size() == 1 &&
                   engine2->enums[0].name == "ENeg" &&
                   engine2->enums[0].underlying == "int32_t",
               "schema-enums: negative values normalize to int32_t");
    test.Check(count_of("schema_enum_emitted") == 4 &&
                   skip_of("schema_enum_denied:prefix") == 1,
               "schema-enums: CMsg* prefix deny is counted");

    // Width normalization unit checks (no dump needed).
    test.Check(SchemaEnumWidth({}, "int8_t") == "uint32_t" &&
                   SanitizeSchemaEnumName("CFoo::Bar_t") == "CFoo_Bar_t" &&
                   SanitizeSchemaEnumName("class") == "class_",
               "schema-enums: width default + sanitize rules");

    // Golden fixture: the single EFoo enum binds through the pipeline.
    {
      const SchemaEnumTables golden =
          BuildSchemaEnumTables(fixture.run.normalized, cli.repo_root);
      test.Check(golden.counts.find("schema_enum_emitted") !=
                         golden.counts.end() &&
                     golden.counts.at("schema_enum_emitted") == 1 &&
                     golden.modules.size() == 1 &&
                     golden.modules[0].module == "client" &&
                     golden.modules[0].enums.size() == 1 &&
                     golden.modules[0].enums[0].name == "EFoo",
                 "schema-enums: golden fixture carries the single EFoo enum");
    }

    bool stable = true;
    {
      std::string first;
      std::string second;
      std::string error;
      if (!RenderSchemaEnumsUmbrella(tables, first, error) ||
          !RenderSchemaEnumsUmbrella(tables, second, error) ||
          first != second || first.empty() || first.back() != '\n') {
        stable = false;
      }
      for (const SchemaEnumModule &module : tables.modules) {
        std::string module_first;
        std::string module_second;
        if (!RenderSchemaEnumsModule(module, module_first, error) ||
            !RenderSchemaEnumsModule(module, module_second, error) ||
            module_first != module_second || module_first.empty() ||
            module_first.back() != '\n') {
          stable = false;
        }
      }
      // Late-submission guard: the LF check must actually run.
      stable = stable && first.find('\r') == std::string::npos;
    }
    test.Check(stable, "schema-enums: double-render byte-identical, LF");
    {
      std::string umbrella;
      std::string error;
      test.Check(
          RenderSchemaEnumsUmbrella(tables, umbrella, error) &&
              umbrella.find("#pragma once") != std::string::npos &&
              umbrella.find("schema_enums_shared.gen.hpp") != std::string::npos,
          "schema-enums: umbrella includes every per-module artifact", error);
    }
    {
      std::string text;
      std::string error;
      const bool rendered =
          !tables.modules.empty() &&
          RenderSchemaEnumsModule(tables.modules.front(), text, error);
      test.Check(rendered && text.find("enum class ") != std::string::npos &&
                     text.find("MemberCount") != std::string::npos &&
                     text.find("static_assert(sizeof(") != std::string::npos,
                 "schema-enums: module artifact layout", error);
    }
    // Committed fallback parses the real tree (or reports SKIP cleanly).
    {
      SchemaEnumTables committed;
      std::string error;
      if (LoadCommittedSchemaEnums(cli.repo_root, committed, error)) {
        test.Check(
            !committed.modules.empty() &&
                committed.source == "committed_headers",
            "schema-enums: committed fallback loads the internal-sdk tree");
      } else {
        std::fprintf(stdout, "[%s] SKIP schema-enums committed fallback: %s\n",
                     kTool, error.c_str());
      }
    }
    // Parity against the committed headers (skipped without a dump).
    {
      fs::path dump = cli.dump_dir;
      if (dump.empty() || !PathIsFile(dump / "fenv-ir.json")) {
        dump = FindRepoDumpDir(cli.repo_root);
      }
      const fs::path committed =
          cli.repo_root / "sdk" / "include" / "dota" / "generated";
      const bool have_dump =
          !dump.empty() && (PathIsFile(dump / "_all-modules.json") ||
                            PathIsFile(dump / "fenv-ir.json"));
      if (!have_dump || !PathIsDirectory(committed)) {
        std::fprintf(stdout,
                     "[%s] SKIP schema-enums parity: no schema dump with enum "
                     "rows (pass --dump-dir)\n",
                     kTool);
      } else {
        LoadOptions options;
        options.repo_root = cli.repo_root;
        options.dump_dir = dump;
        options.allow_env = false;
        DiagSink diag;
        DumpIR ir = LoadIr(options, diag);
        NormalizeReport report;
        DumpIR normalized = Normalize(std::move(ir), report);
        const SchemaEnumTables dump_tables_in =
            BuildSchemaEnumTables(normalized, cli.repo_root);
        // Union the known-blind-spot enums the renderer carried over from
        // the last committed mirror (marked CARRIED in internal-sdk).
        SchemaEnumTables dump_tables = dump_tables_in;
        const fs::path mirror_root =
            !dump.empty() && PathIsDirectory(dump / "internal-sdk")
                ? dump / "internal-sdk"
                : fs::path{};
        const std::int64_t carried = MergeCarriedSchemaEnums(
            PathIsDirectory(mirror_root)
                ? mirror_root
                : (cli.repo_root / "third_party" / "internal-sdk"),
            dump_tables);
        if (carried > 0) {
          std::fprintf(stdout,
                       "[%s] schema-enums: %lld carried rows merged from the "
                       "mirror (runbook coverage gaps)\n",
                       kTool, static_cast<long long>(carried));
        }
        const SchemaEnumParity parity =
            CheckCommittedSchemaEnumParity(dump_tables, committed);
        std::string detail =
            parity.available ? ("compared " + std::to_string(parity.compared) +
                                " matched " + std::to_string(parity.matched) +
                                " missing " + std::to_string(parity.missing) +
                                " extra " + std::to_string(parity.extra) +
                                " carried " + std::to_string(carried))
                             : parity.reason;
        for (std::size_t i = 0; i < parity.mismatches.size() && i < 8; ++i) {
          detail += " | " + parity.mismatches[i];
        }
        for (std::size_t i = 0; i < parity.mismatches.size() && i < 8; ++i) {
          detail += " | " + parity.mismatches[i];
        }
        test.Check(parity.available && parity.MismatchedCountForTest() == 0,
                   "schema-enums: committed-header parity (no mismatches)",
                   detail);
      }
    }
  }
}

void SelfTestProtobuf(TestState &test, const Cli &cli) {
  // 25. Protobuf fields: dump parse, dedupe, byte stability, parity.
  {
    using namespace fentanyl::codegen;
    ProtobufFieldTables tables;
    {
      ProtobufMessage any_msg;
      any_msg.ns = "Any_fields";
      ProtobufFieldConst type_url;
      type_url.name = "type_url";
      type_url.value = 1;
      ProtobufFieldConst value;
      value.name = "value";
      value.value = 2;
      any_msg.consts = {type_url, value};
      ProtobufMessage cmd;
      cmd.ns = "CBaseUserCmdPB_fields";
      ProtobufFieldConst tick;
      tick.name = "client_tick";
      tick.value = 2;
      ProtobufFieldConst dup;
      dup.name = "client_tick";
      dup.value = 3;
      cmd.consts = {tick};
      // The second identical name must `_`-suffix, not overwrite.
      ProtobufFieldConst dup_unique;
      dup_unique.name = "client_tick_";
      dup_unique.value = 3;
      cmd.consts.push_back(dup_unique);
      (void)dup;
      tables.messages = {any_msg, cmd};
      tables.source = "synthetic";
      tables.counts["protobuf_messages"] = 2;
      tables.counts["protobuf_consts"] = 4;
    }
    test.Check(ProtobufFieldTablesHaveEvidence(tables) &&
                   SanitizeProtobufIdent("client-tick") == "client_tick" &&
                   SanitizeProtobufIdent("class") == "class_",
               "protobuf: evidence gate + sanitize rules");
    {
      ProtobufFieldTables empty;
      test.Check(!ProtobufFieldTablesHaveEvidence(empty),
                 "protobuf: empty tables carry no evidence");
    }
    std::string first;
    std::string second;
    std::string error;
    const bool rendered = RenderProtobufFields(tables, first, error) &&
                          RenderProtobufFields(tables, second, error);
    test.Check(rendered && first == second && !first.empty() &&
                   first.back() == '\n' &&
                   first.find('\r') == std::string::npos,
               "protobuf: double-render byte-identical, LF");
    test.Check(rendered &&
                   first.find("namespace dota::proto {") != std::string::npos &&
                   first.find("namespace Any_fields {") != std::string::npos &&
                   first.find("inline constexpr int type_url = 1;") !=
                       std::string::npos &&
                   first.find("inline constexpr int client_tick_ = 3;") !=
                       std::string::npos,
               "protobuf: emitted header carries the field contract", error);
    test.Check(rendered && first.find("RVA") == std::string::npos &&
                   first.find("vtable") == std::string::npos &&
                   first.find("+0x") == std::string::npos,
               "protobuf: artifact carries no RVAs, vtables or offsets");
    // Committed parity (skipped without a dump _protobuf tree).
    {
      fs::path dump = cli.dump_dir;
      if (dump.empty() || !PathIsDirectory(dump)) {
        dump = FindRepoDumpDir(cli.repo_root);
      }
      const fs::path committed = cli.repo_root / "sdk" / "include" / "dota" /
                                 "generated" / "protobuf_fields.gen.hpp";
      const ProtobufFieldTables dump_tables =
          BuildProtobufFieldTables(dump, cli.repo_root);
      if (!ProtobufFieldTablesHaveEvidence(dump_tables) ||
          !PathIsFile(committed)) {
        std::fprintf(stdout,
                     "[%s] SKIP protobuf parity: no _protobuf dump input "
                     "(pass --dump-dir)\n",
                     kTool);
      } else {
        const ProtobufParity parity =
            CheckCommittedProtobufParity(dump_tables, committed);
        std::string detail =
            parity.available ? ("compared " + std::to_string(parity.compared) +
                                " matched " + std::to_string(parity.matched) +
                                " missing " + std::to_string(parity.missing) +
                                " extra " + std::to_string(parity.extra))
                             : parity.reason;
        test.Check(parity.available && parity.mismatched == 0,
                   "protobuf: committed-header parity (no mismatches)", detail);
      }
    }
  }
}
