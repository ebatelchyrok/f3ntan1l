// `--emit heroes` -> heroes/<stem>.gen.hpp per hero +
// heroes/all_heroes.gen.hpp.
//
// Port of tools/gen_domain_sdk.py:write_hero_headers. The reference emits one
// header per hero class plus an umbrella that includes every shard; that split
// is reproduced here (the ability shard split is not - see emit_abilities.cpp).
//
// Per hero: the class name / HeroId pin, the hero schema-field getters, the
// hero -> ability getters (wrapper ability folder, with the reference's pinned
// Tinker/ArcWarden rows and the ArcWarden::ActiveClone helper), and the rich
// API block (kSpec, Ultimate/Talents/TalentAt/Facets/Facet/Role/Roles/
// Complexity) built from the VPK hero block + Lua gameplay spec. Every hero
// gets the same rich shape; a class with no data block (thin) keeps the empty
// fallbacks instead of failing.
//
// Tinker and ArcWarden also carry the canonical ability classes the reference
// defines in their shard, because the generated abilities umbrella excludes
// the pinned class renames (`CANONICAL_ABILITY_CLASS_MAP`).
//
// Shard stems are resolved by the table builder (`.shard`), so this file is a
// pure formatting step.

#include "domain_render.hpp"

#include <algorithm>
#include <cstddef>
#include <set>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace fentanyl::codegen {
namespace {

std::string_view SourceOf(const DomainTables &tables, std::string_view key) {
  const auto it = tables.sources.find(std::string(key));
  return it == tables.sources.end() ? std::string_view("none")
                                    : std::string_view(it->second);
}

void AppendField(std::string &out, const DomainSchemaField &field) {
  out += "    ";
  out += field.cpp_type;
  out += ' ';
  out += field.method;
  out += "() const noexcept { return ReadField<";
  out += field.cpp_type;
  out += ">(schema::FieldId::";
  out += field.raw_name;
  out += "); } // ";
  out += field.raw_name;
  out += '\n';
}

void AppendAbilityGetter(std::string &out, const DomainHeroAbility &getter) {
  out += "    abilities::";
  out += getter.cls;
  out += ' ';
  out += getter.method;
  out += "() const noexcept { ";
  if (!getter.alias.empty()) {
    out += "return ";
    out += getter.alias;
    out += "();";
  } else {
    out += "return GetAbility<abilities::";
    out += getter.cls;
    out += ">();";
  }
  out += " }\n";
}

void AppendSpecial(std::string &out, const DomainSpecialAccessor &row) {
  out += "    ";
  out += row.type;
  out += ' ';
  out += row.method;
  out += "(int32_t lvl = -1) const noexcept { return ReadSpecial<";
  out += row.type;
  out += ">(SpecialKey::";
  out += row.key_ident;
  out += ", lvl); }\n";
}

// Same class shape as the abilities umbrella (the reference's pinned
// hand-written accessors and deprecated `Special_*` aliases stay a documented
// gap of the port).
void AppendCanonicalAbility(std::string &out, const DomainAbilityClass &row) {
  out += "class ";
  out += row.cls;
  out += " : public ";
  out += row.base;
  out += " {\npublic:\n";
  out += "    static constexpr AbilityId kId = AbilityId::";
  out += row.ident;
  out += ";\n    using ";
  out += row.base;
  out += "::";
  out += row.base;
  out += ";\n";
  for (const DomainSpecialAccessor &special : row.specials) {
    AppendSpecial(out, special);
  }
  out += "};\n\n";
}

// Reference `_cpp_str_literal`.
void AppendCppString(std::string &out, std::string_view text) {
  out += '"';
  for (const char c : text) {
    if (c == '\\' || c == '"') {
      out += '\\';
    }
    out += c;
  }
  out += '"';
}

// Reference `emit_rich_hero_api`: identical body on every hero; `roles` and
// `complexity` carry the data and are empty/0 for a thin class.
void AppendRichApi(std::string &out, const DomainHeroClass &hero) {
  out += "    // ---- Rich hero API (code-generated from the VPK hero block + "
         "game DB;\n";
  out += "    // same shape on every hero, empty fallbacks when the VPK block "
         "is absent).\n";
  out += "    // Hides CHero::Ultimate/Talents/TalentAt/Facets with per-hero "
         "data-driven\n";
  out += "    // versions.\n";
  out += "    static constexpr const db::HeroSpec* kSpec = "
         "db::FindHero(kHeroId);\n";
  if (!hero.ultimate_cls.empty()) {
    out += "    CAbility Ultimate() const noexcept { return "
           "CAbility(GetAbility<abilities::";
    out += hero.ultimate_cls;
    out += ">().Id()); }\n";
  } else {
    out += "    CAbility Ultimate() const noexcept { return CHero::Ultimate(); "
           "}\n";
  }
  out +=
      "    fn::SmallVec<AbilityId, 8> Talents() const noexcept {\n"
      "        fn::SmallVec<AbilityId, 8> out;\n"
      "        for (AbilityId id : db::TalentsFor(kHeroId)) out.Push(id);\n"
      "        return out;\n"
      "    }\n"
      "    fn::Option<AbilityId> TalentAt(int level) const noexcept {\n"
      "        if (level < 10 || level > 25 || ((level - 10) % 5) != 0) return "
      "{};\n"
      "        const size_t tier = static_cast<size_t>(level - 10) / 5;\n"
      "        std::span<const AbilityId> list = db::TalentsFor(kHeroId);\n"
      "        if (list.size() < tier * 2 + 2) return {};\n"
      "        const AbilityId a = list[tier * 2];\n"
      "        const AbilityId b = list[tier * 2 + 1];\n"
      "        if (TalentIsLearned(a)) return a;\n"
      "        if (TalentIsLearned(b)) return b;\n"
      "        return {};\n"
      "    }\n"
      "    fn::SmallVec<FacetId, 8> Facets() const noexcept {\n"
      "        fn::SmallVec<FacetId, 8> out;\n"
      "        for (const db::HeroFacetSpec& f : db::FacetsFor(kHeroId))\n"
      "            out.Push(static_cast<FacetId>(f.name_hash));\n"
      "        return out;\n"
      "    }\n"
      "    fn::Option<FacetId> Facet() const noexcept {\n"
      "        const int32_t id = GetFacetID();\n"
      "        if (id == 0) return {};\n"
      "        const uint32_t as_hash = static_cast<uint32_t>(id);\n"
      "        if (db::FindFacet(kHeroId, as_hash))\n"
      "            return static_cast<FacetId>(as_hash);\n"
      "        // Live games report a 1-based facet slot; map it "
      "positionally.\n"
      "        std::span<const db::HeroFacetSpec> list = "
      "db::FacetsFor(kHeroId);\n"
      "        if (id > 0 && static_cast<size_t>(id) <= list.size())\n"
      "            return "
      "static_cast<FacetId>(list[static_cast<size_t>(id) - 1].name_hash);\n"
      "        return {};\n"
      "    }\n";
  if (!hero.roles.empty()) {
    out += "    fn::Option<std::string_view> Role() const noexcept { return "
           "std::string_view{";
    AppendCppString(out, hero.roles.front());
    out += "}; }\n";
    out += "    fn::SmallVec<std::string_view, 8> Roles() const noexcept {\n"
           "        fn::SmallVec<std::string_view, 8> out;\n";
    for (const std::string &role : hero.roles) {
      out += "        out.Push(std::string_view{";
      AppendCppString(out, role);
      out += "});\n";
    }
    out += "        return out;\n    }\n";
  } else {
    out += "    fn::Option<std::string_view> Role() const noexcept { return "
           "{}; }\n";
    out += "    fn::SmallVec<std::string_view, 8> Roles() const noexcept {\n"
           "        return {};\n"
           "    }\n";
  }
  out += "    int Complexity() const noexcept { return ";
  out += std::to_string(hero.complexity);
  out += "; }\n";
}

// Reference hardcoded `ArcWarden::ActiveClone` helper (no gameplay-data
// equivalent, so it is rendered verbatim).
void AppendActiveClone(std::string &out) {
  out +=
      "    nx::Option<ArcWarden> ActiveClone() const noexcept {\n"
      "        if (!detail::g_Api || !detail::g_Api->Heroes_GetTempestDouble) "
      "return {};\n"
      "        Handle td = detail::g_Api->Heroes_GetTempestDouble();\n"
      "        if (!td.IsValid()) return {};\n"
      "        return ArcWarden(td);\n"
      "    }\n";
}

std::string RenderShard(const DomainTables &tables,
                        const DomainHeroClass &hero) {
  std::string out;
  out += "#pragma once\n\n";
  out +=
      "// Auto-generated by fenv-codegen --emit heroes (C++20, no Python).\n";
  out += "// Port of tools/gen_domain_sdk.py:write_hero_headers - hero ";
  out += hero.cls;
  out += " (per-hero split; umbrella: all_heroes.gen.hpp)\n";
  out += "// engine: ";
  out += hero.engine;
  out += " source: ";
  out += hero.source.empty() ? std::string_view("none")
                             : std::string_view(hero.source);
  out += " shard: heroes/";
  out += hero.shard;
  out += ".gen.hpp\n";
  out += "// sources: scripts=";
  out += std::string(SourceOf(tables, "scripts"));
  out += " lua=";
  out += std::string(SourceOf(tables, "lua"));
  out += " wrapper=";
  out += std::string(SourceOf(tables, "wrapper"));
  out += '\n';
  out += "// Gaps: no per-hero ability shards (the abilities umbrella is "
         "included),\n";
  out += "// no pinned hand-written ability accessors / deprecated Special_* "
         "aliases.\n\n";
  out += "#include \"dota/core_entities.hpp\"\n";
  out += "#include \"dota/generated/abilities.gen.hpp\"\n\n";

  if (!hero.canonical_abilities.empty()) {
    out += "namespace dota::abilities {\n\n";
    for (const DomainAbilityClass &ability : hero.canonical_abilities) {
      AppendCanonicalAbility(out, ability);
    }
    for (const auto &[alias, target] : hero.ability_aliases) {
      out += "using ";
      out += alias;
      out += " = ";
      out += target;
      out += ";\n";
    }
    out += "} // namespace dota::abilities\n\n";
  }

  out += "namespace dota::heroes {\n\n";
  out += "class ";
  out += hero.cls;
  out += " : public CHero {\npublic:\n";
  out += "    static constexpr HeroId kHeroId = HeroId::";
  out += hero.ident;
  out += ";\n";
  out += "    using CHero::CHero;\n";

  if (hero.pinned_getters) {
    for (const DomainHeroAbility &getter : hero.abilities) {
      AppendAbilityGetter(out, getter);
    }
    if (hero.has_active_clone) {
      out += '\n';
      AppendActiveClone(out);
    }
    for (const DomainSchemaField &field : hero.fields) {
      AppendField(out, field);
    }
    for (const DomainHeroAbility &getter : hero.extra_abilities) {
      AppendAbilityGetter(out, getter);
    }
  } else {
    for (const DomainSchemaField &field : hero.fields) {
      AppendField(out, field);
    }
    for (const DomainHeroAbility &getter : hero.abilities) {
      AppendAbilityGetter(out, getter);
    }
  }

  AppendRichApi(out, hero);
  out += "};\n\n} // namespace dota::heroes\n";
  return out;
}

} // namespace

bool RenderHeroShards(const DomainTables &tables,
                      std::vector<DomainArtifactFile> &files,
                      std::string &error) {
  error.clear();
  files.clear();

  // The umbrella is emitted first so a caller that takes files.front() still
  // sees the artifact name reported by DomainArtifactName.
  DomainArtifactFile umbrella;
  umbrella.relative_path = fs::path("heroes") / "all_heroes.gen.hpp";
  umbrella.text =
      "#pragma once\n\n"
      "// Auto-generated by fenv-codegen --emit heroes (C++20, no Python) - "
      "every hero class\n"
      "//\n"
      "// Per-hero split: each class lives in heroes/<hero>.gen.hpp; this\n"
      "// umbrella keeps the full surface for code that includes it directly.\n"
      "// sources: scripts=";
  umbrella.text += std::string(SourceOf(tables, "scripts"));
  umbrella.text += " lua=";
  umbrella.text += std::string(SourceOf(tables, "lua"));
  umbrella.text += " wrapper=";
  umbrella.text += std::string(SourceOf(tables, "wrapper"));
  umbrella.text += '\n';
  std::vector<std::string> stems;
  stems.reserve(tables.hero_classes.size());
  for (const DomainHeroClass &hero : tables.hero_classes) {
    stems.push_back(hero.shard);
  }
  std::vector<std::string> sorted_stems = stems;
  std::sort(sorted_stems.begin(), sorted_stems.end());
  for (const std::string &stem : sorted_stems) {
    umbrella.text += "#include \"dota/generated/heroes/";
    umbrella.text += stem;
    umbrella.text += ".gen.hpp\"\n";
  }
  umbrella.text += "\nnamespace dota::heroes {\n\n";
  const auto alias = [&umbrella](const char *from, const char *to,
                                 const std::set<std::string> &classes) {
    if (classes.find(to) != classes.end() &&
        classes.find(from) == classes.end()) {
      umbrella.text += "using ";
      umbrella.text += from;
      umbrella.text += " = ";
      umbrella.text += to;
      umbrella.text += ";\n";
    }
  };
  std::set<std::string> idents;
  for (const DomainHeroClass &hero : tables.hero_classes) {
    idents.insert(hero.cls);
  }
  alias("AntiMage", "Antimage", idents);
  alias("QueenOfPain", "Queenofpain", idents);
  alias("VengefulSpirit", "Vengefulspirit", idents);
  umbrella.text += "\n} // namespace dota::heroes\n";
  files.push_back(std::move(umbrella));

  for (const DomainHeroClass &hero : tables.hero_classes) {
    DomainArtifactFile shard;
    shard.relative_path = fs::path("heroes") / (hero.shard + ".gen.hpp");
    shard.text = RenderShard(tables, hero);
    files.push_back(std::move(shard));
  }
  return true;
}

bool RenderHeroUmbrella(const DomainTables &tables, std::string &out,
                        std::string &error) {
  std::vector<DomainArtifactFile> files;
  if (!RenderHeroShards(tables, files, error)) {
    return false;
  }
  out = files.empty() ? std::string() : files.front().text;
  return true;
}

} // namespace fentanyl::codegen
