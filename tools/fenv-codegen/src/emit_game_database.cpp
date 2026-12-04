// `--emit game-database` -> game_database.gen.hpp.
//
// Port of the data-driven core of
// tools/gen_domain_sdk.py:write_game_database_header. See
// emit_game_database.hpp for the contract and the shared recipe/talent/facet
// block renderers.

#include "fentanyl/codegen/emit_game_database.hpp"

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <map>
#include <set>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

#include "domain_committed.hpp"
#include "domain_render.hpp"
#include "fentanyl/codegen/text_io.hpp"
#include "fnv.hpp"

namespace fentanyl::codegen {
namespace {

// ---------------------------------------------------------------------------
// Enum resolution
// ---------------------------------------------------------------------------

using EnumIdents = std::map<std::uint32_t, std::string>;

// Hash -> enumerator with the same "first row in the reference's enum wins"
// rule: CANONICAL_* pins are emitted before the data-derived rows, so a pinned
// alias (item_cyclone -> EulsScepter) shadows a later spelling with the same
// hash (Cyclone) - exactly what `_read_emitted_enum_hash_map` sees in the
// committed domain_ids.gen.hpp. Among data-derived rows the table is sorted by
// identifier, so the first one is the smallest spelling.
EnumIdents HashToIdent(const DomainEnum &table) {
  EnumIdents out;
  std::map<std::uint32_t, bool> canonical;
  for (const DomainRow &row : table.rows) {
    const auto it = out.find(row.hash);
    if (it == out.end()) {
      out.emplace(row.hash, row.ident);
      canonical.emplace(row.hash, row.canonical);
      continue;
    }
    if (row.canonical && !canonical[row.hash]) {
      it->second = row.ident;
      canonical[row.hash] = true;
    }
  }
  return out;
}

std::string LowerAscii(std::string_view text) {
  std::string out;
  out.reserve(text.size());
  for (const char raw : text) {
    const auto c = static_cast<unsigned char>(raw);
    out.push_back(static_cast<char>(c >= 'A' && c <= 'Z' ? c - 'A' + 'a' : c));
  }
  return out;
}

std::string RemoveModifierPrefix(std::string_view name) {
  constexpr std::string_view kPrefix = "modifier_";
  if (name.rfind(kPrefix, 0) == 0) {
    return std::string(name.substr(kPrefix.size()));
  }
  return std::string(name);
}

// ---------------------------------------------------------------------------
// Lua value helpers (Python `spec.get(key)` analogues)
// ---------------------------------------------------------------------------

const LuaValue *Field(const LuaValue *table, std::string_view key) {
  return table == nullptr ? nullptr : table->Find(key);
}

double NumFirst(const LuaValue *value, double fallback = 0.0) {
  return value == nullptr ? fallback : value->FirstNumber(fallback);
}

double NumMax(const LuaValue *value, double fallback = 0.0) {
  return value == nullptr ? fallback : value->MaxNumber(fallback);
}

bool Truthy(const LuaValue *value) {
  return value != nullptr && value->Truthy();
}

bool IsTrue(const LuaValue *value) { // Python `value is True`
  return value != nullptr && value->kind == LuaValue::Kind::Bool &&
         value->boolean;
}

bool IsNotFalse(const LuaValue *value, bool fallback) { // `value is not False`
  if (value == nullptr) {
    return fallback;
  }
  return !(value->kind == LuaValue::Kind::Bool && !value->boolean);
}

// `str(value)` for the scalar spellings the reference compares against.
std::string Scalar(const LuaValue *value, std::string_view fallback) {
  if (value == nullptr) {
    return std::string(fallback);
  }
  switch (value->kind) {
  case LuaValue::Kind::String:
    return value->string;
  case LuaValue::Kind::Bool:
    return value->boolean ? "true" : "false";
  case LuaValue::Kind::Number: {
    char buffer[64];
    std::snprintf(buffer, sizeof(buffer), "%.17g", value->number);
    return std::string(buffer);
  }
  case LuaValue::Kind::Table:
    return "table";
  case LuaValue::Kind::Nil:
    break;
  }
  return std::string(fallback);
}

std::string Fixed(double value, int decimals) {
  char buffer[64];
  std::snprintf(buffer, sizeof(buffer), "%.*f", decimals, value);
  return std::string(buffer);
}

std::string Unsigned(std::uint32_t value) {
  return std::to_string(static_cast<unsigned long long>(value));
}

std::uint32_t ToUnsigned(double value) {
  return static_cast<std::uint32_t>(static_cast<long long>(value));
}

// `_format_bitmask`: `Enum::X::A | Enum::X::B`, `zero` when empty.
std::string FormatBitmask(const std::vector<std::string> &members,
                          std::string_view prefix, std::string_view zero) {
  if (members.empty()) {
    return std::string(zero);
  }
  std::string out;
  for (const std::string &member : members) {
    if (!out.empty()) {
      out += " | ";
    }
    out += prefix;
    out += "::";
    out += member;
  }
  return out;
}

// LUA_BEHAVIOR_TO_ENUM.
const char *BehaviorMember(std::string_view behavior) {
  static const std::map<std::string_view, const char *> kMap = {
      {"hidden", "Hidden"},         {"passive", "Passive"},
      {"no_target", "NoTarget"},    {"unit_target", "UnitTarget"},
      {"point", "Point"},           {"aoe", "AoE"},
      {"channelled", "Channelled"}, {"toggle", "Toggle"},
      {"autocast", "AutoCast"},     {"vector_targeting", "VectorTarget"},
  };
  const auto it = kMap.find(behavior);
  return it == kMap.end() ? nullptr : it->second;
}

// SAVE_KIND_TO_CPP.
const char *SaveKindMember(std::string_view kind) {
  static const std::map<std::string_view, const char *> kMap = {
      {"invuln", "Invuln"},
      {"dispel_basic", "DispelBasic"},
      {"dispel_strong", "DispelStrong"},
      {"magic_immune", "MagicImmune"},
      {"magic_barrier", "MagicBarrier"},
      {"magic_resist", "MagicResist"},
      {"reflect_target", "ReflectTarget"},
      {"invis", "Invis"},
      {"damage_block", "DamageBlock"},
      {"damage_return", "DamageReturn"},
      {"physical_immune", "PhysicalImmune"},
      {"displacement_perp", "DisplacementPerp"},
      {"displacement_far", "DisplacementFar"},
      {"displacement_blink", "DisplacementBlink"},
      {"displacement_at_source", "DisplacementAtSource"},
      {"channel_break", "ChannelBreak"},
      {"phase", "Phase"},
  };
  const auto it = kMap.find(kind);
  return it == kMap.end() ? nullptr : it->second;
}

struct BehaviorInfo {
  std::vector<std::string> members;
  bool is_channel = false;
  bool is_root_disabled = false;
};

BehaviorInfo BuildBehavior(const LuaValue *value, bool is_item) {
  BehaviorInfo info;
  if (is_item) {
    info.members.emplace_back("Item");
  }
  if (value == nullptr || !value->IsList()) {
    return info;
  }
  for (const LuaValue &entry : value->Positions()) {
    if (entry.kind != LuaValue::Kind::String) {
      continue;
    }
    const std::string &behavior = entry.string;
    if (behavior == "channelled") {
      info.is_channel = true;
    } else if (behavior == "root_disables") {
      info.is_root_disabled = true;
    }
    const char *member = BehaviorMember(behavior);
    if (member != nullptr &&
        std::find(info.members.begin(), info.members.end(),
                  std::string(member)) == info.members.end()) {
      info.members.emplace_back(member);
    }
  }
  return info;
}

// LINKENS_POPPER_PRIORITY / LINKENS_POPPER_EXCLUDED.
int LinkensPopperPriority(std::string_view item) {
  static const std::map<std::string_view, int> kPriority = {
      {"item_force_staff", 10},     {"item_hurricane_pike", 11},
      {"item_cyclone", 12},         {"item_wind_waker", 13},
      {"item_rod_of_atos", 14},     {"item_diffusal_blade", 15},
      {"item_heavens_halberd", 16}, {"item_ethereal_blade", 17},
      {"item_dagon", 18},           {"item_dagon_2", 19},
      {"item_dagon_3", 20},         {"item_dagon_4", 21},
      {"item_dagon_5", 22},         {"item_harpoon", 23},
      {"item_orchid", 24},          {"item_bloodthorn", 25},
      {"item_disperser", 26},       {"item_nullifier", 27},
      {"item_abyssal_blade", 28},   {"item_sheepstick", 29},
      {"item_phylactery", 30},      {"item_angels_demise", 31},
      {"item_spirit_vessel", 32},   {"item_urn_of_shadows", 33},
  };
  const auto it = kPriority.find(item);
  return it == kPriority.end() ? -1 : it->second;
}

bool IsExcludedPopper(std::string_view item) {
  static const std::set<std::string_view> kExcluded = {
      "item_tango",
      "item_tango_single",
      "item_bottle",
      "item_clarity",
      "item_flask",
      "item_enchanted_mango",
      "item_faerie_fire",
      "item_tpscroll",
      "item_courier",
      "item_moon_shard",
      "item_ultimate_scepter",
      "item_ultimate_scepter_2",
      "item_aegis",
      "item_branches",
      "item_ward_observer",
      "item_ward_sentry",
      "item_ward_dispenser",
      "item_bfury",
      "item_quelling_blade",
      "item_royal_jelly",
      "item_tome_of_aghanim",
  };
  return kExcluded.find(item) != kExcluded.end();
}

// ---------------------------------------------------------------------------
// Threat counter derivation (reference `derive_threat_counters`)
// ---------------------------------------------------------------------------

std::string FieldString(const LuaValue *profile, std::string_view key) {
  return Scalar(Field(profile, key), "");
}

std::vector<std::string> DeriveThreatCounters(const LuaValue *profile) {
  std::vector<std::string> order;
  const auto add = [&order](std::string_view kind) {
    if (std::find(order.begin(), order.end(), std::string(kind)) ==
        order.end()) {
      order.emplace_back(kind);
    }
  };
  const auto drop = [&order](std::string_view kind) {
    order.erase(std::remove(order.begin(), order.end(), std::string(kind)),
                order.end());
  };

  const bool pierces_full = IsTrue(Field(profile, "pierces_spell_immunity"));
  const std::string delivery = FieldString(profile, "delivery");
  const std::string school = FieldString(profile, "school");
  const std::string damage_type = Scalar(Field(profile, "damage_type"), "none");
  const std::string primary_harm = FieldString(profile, "primary_harm");
  const std::string timing = FieldString(profile, "timing");
  const bool positional = Truthy(Field(profile, "positional"));
  const bool targeted = Truthy(Field(profile, "targeted"));
  const bool forced_leash = Truthy(Field(profile, "forced_leash"));
  const std::string severity = FieldString(profile, "severity");
  const std::string dispellable = Scalar(Field(profile, "dispellable"), "none");

  const auto is_spell_delivery = [](std::string_view value) {
    return value == "spell" || value == "channel" ||
           value == "projectile_line" || value == "projectile_homing" ||
           value == "homing_charge" || value == "leap" ||
           value == "line_charge";
  };
  const bool latched =
      delivery == "projectile_homing" || delivery == "homing_charge";
  const bool zone_outlasts =
      positional && Truthy(Field(profile, "zone_outlasts_cyclone"));
  if (timing == "pre_cast" || (timing == "at_impact" && !latched)) {
    if (!zone_outlasts && !forced_leash) {
      add("invuln");
    }
  }

  if (school == "magical" && is_spell_delivery(delivery)) {
    if (!pierces_full && timing != "mid_channel") {
      add("magic_immune");
    }
  }
  if (damage_type == "magical" && primary_harm == "damage") {
    add("magic_barrier");
    if (severity == "survivable") {
      add("magic_resist");
    }
  }

  if (school == "physical" && delivery == "attack") {
    add("physical_immune");
    add("damage_block");
    if (!forced_leash && !Truthy(Field(profile, "already_locked_channel"))) {
      add("invis");
    }
    if (!forced_leash && !Truthy(Field(profile, "debuff_sticks_to_self"))) {
      add("displacement_far");
      add("displacement_perp");
    }
  }

  const bool debuff_present =
      timing == "mid_channel" || timing == "reactive" || timing == "post_apply";
  const bool dispel_ok = dispellable != "none" && dispellable != "None" &&
                         dispellable != "" && debuff_present &&
                         primary_harm != "displacement" &&
                         !Truthy(Field(profile, "enemy_self_buff")) &&
                         !Truthy(Field(profile, "attack_enabler"));
  if (dispel_ok) {
    if (dispellable == "basic") {
      add("dispel_basic");
      add("dispel_strong");
    } else if (dispellable == "strong") {
      add("dispel_strong");
    }
  }

  if (targeted && IsNotFalse(Field(profile, "lotus_reflectable"), true) &&
      delivery == "spell" && (school == "magical" || school == "pure") &&
      (primary_harm == "damage" || primary_harm == "disable") &&
      timing == "pre_cast") {
    add("reflect_target");
  }

  if (delivery == "projectile_line" || delivery == "line_charge") {
    add("displacement_perp");
    add("displacement_far");
    add("displacement_blink");
  } else if (delivery == "projectile_homing") {
    add("displacement_blink");
  } else if (delivery == "homing_charge") {
    add("displacement_at_source");
    add("displacement_perp");
  } else if (delivery == "leap") {
    if (!forced_leash) {
      add("invuln");
    }
    add("displacement_perp");
    add("displacement_blink");
  }

  if (delivery == "channel") {
    add("channel_break");
    add("displacement_at_source");
    if (!positional) {
      add("displacement_far");
      add("displacement_perp");
      add("displacement_blink");
    }
  }

  if ((delivery == "spell" || delivery == "channel") && !targeted &&
      positional) {
    add("displacement_perp");
    add("displacement_far");
    if (!Truthy(Field(profile, "blocks_forced_movement"))) {
      add("displacement_blink");
    } else {
      add("displacement_perp");
    }
  }

  const auto apply_kinds = [profile](std::string_view key, const auto &action) {
    const LuaValue *list = Field(profile, key);
    if (list == nullptr || !list->IsList()) {
      return;
    }
    for (const LuaValue &entry : list->Positions()) {
      if (entry.kind == LuaValue::Kind::String) {
        action(entry.string);
      }
    }
  };
  apply_kinds("drop_kinds", drop);
  apply_kinds("add_kinds", add);
  return order;
}

std::string DamageTypeExpr(std::string_view member) {
  if (member.empty()) {
    return "static_cast<Enum::DamageType>(0)";
  }
  return "Enum::DamageType::" + std::string(member);
}

std::string DamageTypeMember(std::string_view name) {
  if (name == "physical") {
    return "Physical";
  }
  if (name == "magical") {
    return "Magical";
  }
  if (name == "pure") {
    return "Pure";
  }
  return {};
}

// ---------------------------------------------------------------------------
// Builder
// ---------------------------------------------------------------------------

std::set<std::string> CollectDisableAbilityHints(const LuaGameDatabase &lua) {
  std::set<std::string> hints;
  for (const auto &[modifier, profile] : lua.threat_profiles) {
    if (FieldString(&profile, "primary_harm") == "disable") {
      hints.insert(RemoveModifierPrefix(modifier));
    }
  }
  for (const auto &[modifier, entry] : lua.threats_on_self) {
    if (Truthy(Field(&entry, "breaks_channel"))) {
      hints.insert(RemoveModifierPrefix(modifier));
    }
  }
  return hints;
}

} // namespace

GameDatabaseTables BuildGameDatabaseTables(const DomainTables &domain,
                                           const LuaGameDatabase &lua) {
  GameDatabaseTables tables;
  tables.sources["vdata"] = [&domain] {
    const auto it = domain.sources.find("vdata");
    return it == domain.sources.end() ? std::string("none") : it->second;
  }();
  tables.sources["scripts"] = [&domain] {
    const auto it = domain.sources.find("scripts");
    return it == domain.sources.end() ? std::string("none") : it->second;
  }();
  tables.sources["lua"] = lua.source;

  const EnumIdents item_ids = HashToIdent(domain.items);
  const EnumIdents ability_ids = HashToIdent(domain.abilities);
  const EnumIdents hero_ids = HashToIdent(domain.heroes);
  const EnumIdents buff_ids = HashToIdent(domain.buffs);

  if (lua.source != "lua") {
    tables.skips["game_database_lua_missing"] += 1;
  }

  // --- Items --------------------------------------------------------------
  std::map<std::uint32_t, GameDatabaseItemRow> item_rows;
  for (const auto &[iname, spec] : lua.items) {
    if (iname.rfind("item_", 0) != 0) {
      tables.skips["game_database_item_not_item"] += 1;
      continue;
    }
    const std::uint32_t hash = Fnv1a32(iname);
    const auto ident = item_ids.find(hash);
    if (ident == item_ids.end()) {
      tables.skips["game_database_item_enum_missing"] += 1;
      continue;
    }
    GameDatabaseItemRow row;
    row.hash = hash;
    row.ident = ident->second;
    row.numeric_id = ToUnsigned(NumFirst(Field(&spec, "id")));
    row.cost = ToUnsigned(NumFirst(Field(&spec, "cost")));
    row.neutral_tier = ToUnsigned(NumFirst(Field(&spec, "neutral_tier")));
    row.purchasable = IsNotFalse(Field(&spec, "purchasable"), true);
    row.active = Truthy(Field(&spec, "active"));
    const BehaviorInfo behavior = BuildBehavior(Field(&spec, "behavior"), true);
    row.behavior = behavior.members;
    row.is_channel = behavior.is_channel;
    row.is_root_disabled = behavior.is_root_disabled;
    const auto save_it = lua.save_kinds.find(iname);
    if (save_it != lua.save_kinds.end()) {
      for (const std::string &kind : save_it->second) {
        const char *member = SaveKindMember(kind);
        if (member == nullptr) {
          tables.skips["game_database_save_kind_unknown"] += 1;
          continue;
        }
        row.save_kinds.emplace_back(member);
      }
    }
    double push_distance = 0.0;
    double self_push_distance = 0.0;
    const auto geometry_it = lua.save_geometry.find(iname);
    if (geometry_it != lua.save_geometry.end()) {
      const LuaValue &geometry = geometry_it->second;
      const double range = NumFirst(Field(&geometry, "range"));
      const LuaValue *enemy_push = Field(&geometry, "enemy_push");
      const LuaValue *self_push = Field(&geometry, "self_push");
      push_distance =
          enemy_push != nullptr ? NumFirst(enemy_push, range) : range;
      self_push_distance =
          self_push != nullptr ? NumFirst(self_push, range) : range;
      if (push_distance <= 0.0) {
        push_distance = 0.0;
      }
      if (self_push_distance <= 0.0) {
        self_push_distance = 0.0;
      }
    }
    if (iname.size() >= 6 &&
        iname.compare(iname.size() - 6, 6, "_blink") == 0 &&
        push_distance <= 0.0) {
      push_distance = iname == "item_arcane_blink" ? 1400.0 : 1200.0;
      self_push_distance = push_distance;
    }
    row.cast_range = NumMax(Field(&spec, "cast_range"));
    row.cast_point = NumFirst(Field(&spec, "cast_point"));
    row.cooldown = NumMax(Field(&spec, "cooldown"));
    row.mana_cost = NumMax(Field(&spec, "mana"));
    row.push_distance = push_distance;
    row.self_push_distance = self_push_distance;
    item_rows.insert_or_assign(hash, std::move(row));
  }
  for (auto &[hash, row] : item_rows) {
    (void)hash;
    tables.items.push_back(std::move(row));
  }

  // --- Linken's poppers ---------------------------------------------------
  {
    struct Popper {
      int priority = 0;
      std::uint32_t cost = 0;
      std::string ident;
    };
    std::vector<Popper> poppers;
    // The popper rules need the engine spelling, which the emitted row no
    // longer carries: index the Lua table by the same FNV id.
    std::map<std::uint32_t, const std::string *> item_names;
    for (const auto &[name, value] : lua.items) {
      (void)value;
      item_names.emplace(Fnv1a32(name), &name);
    }
    for (const GameDatabaseItemRow &row : tables.items) {
      const auto name_it = item_names.find(row.hash);
      if (name_it == item_names.end()) {
        continue;
      }
      const std::string *iname = name_it->second;
      const auto spec_it = lua.items.find(*iname);
      if (spec_it == lua.items.end()) {
        continue;
      }
      const LuaValue *spec = &spec_it->second;
      if (IsExcludedPopper(*iname) || iname->rfind("item_recipe_", 0) == 0) {
        continue;
      }
      const LuaValue *behavior = Field(spec, "behavior");
      const LuaValue *target_team = Field(spec, "target_team");
      const bool active = Truthy(Field(spec, "active"));
      const bool unit_target =
          behavior != nullptr && behavior->IsList() &&
          std::find_if(behavior->Positions().begin(),
                       behavior->Positions().end(), [](const LuaValue &entry) {
                         return entry.kind == LuaValue::Kind::String &&
                                entry.string == "unit_target";
                       }) != behavior->Positions().end();
      if (!active || !unit_target) {
        continue;
      }
      const bool enemy_team =
          target_team != nullptr && target_team->IsList() &&
          std::find_if(
              target_team->Positions().begin(), target_team->Positions().end(),
              [](const LuaValue &entry) {
                return entry.kind == LuaValue::Kind::String &&
                       (entry.string == "enemy" || entry.string == "both");
              }) != target_team->Positions().end();
      const int priority = LinkensPopperPriority(*iname);
      if (!enemy_team && priority < 0) {
        continue;
      }
      Popper popper;
      popper.priority =
          priority >= 0
              ? priority
              : 1000 + static_cast<int>(NumFirst(Field(spec, "cost")));
      popper.cost = ToUnsigned(NumFirst(Field(spec, "cost")));
      popper.ident = row.ident;
      poppers.push_back(std::move(popper));
    }
    std::sort(poppers.begin(), poppers.end(),
              [](const Popper &a, const Popper &b) {
                if (a.priority != b.priority) {
                  return a.priority < b.priority;
                }
                if (a.cost != b.cost) {
                  return a.cost < b.cost;
                }
                return a.ident < b.ident;
              });
    for (const Popper &popper : poppers) {
      tables.linkens_poppers.push_back(popper.ident);
    }
  }

  // --- Abilities ----------------------------------------------------------
  const std::set<std::string> disable_hints = CollectDisableAbilityHints(lua);
  std::map<std::string, const DomainAbilityClass *> ability_by_class;
  for (const DomainAbilityClass &row : domain.ability_classes) {
    ability_by_class.emplace(LowerAscii(row.cls), &row);
  }
  std::map<std::uint32_t, GameDatabaseAbilityRow> ability_rows;
  for (const auto &[aname, spec] : lua.abilities) {
    const std::uint32_t hash = Fnv1a32(aname);
    const auto ident = ability_ids.find(hash);
    if (ident == ability_ids.end()) {
      tables.skips["game_database_ability_enum_missing"] += 1;
      continue;
    }
    GameDatabaseAbilityRow row;
    row.hash = hash;
    row.ident = ident->second;
    row.numeric_id = ToUnsigned(NumFirst(Field(&spec, "id")));
    const BehaviorInfo behavior =
        BuildBehavior(Field(&spec, "behavior"), false);
    row.behavior = behavior.members;
    row.is_channel = behavior.is_channel;
    row.damage_type = DamageTypeMember(Scalar(Field(&spec, "damage_type"), ""));
    const bool is_ultimate = Scalar(Field(&spec, "type"), "") == "ultimate";
    row.is_ultimate = is_ultimate;
    row.max_level = ToUnsigned(
        NumFirst(Field(&spec, "max_level"), is_ultimate ? 3.0 : 4.0));
    row.is_active = Truthy(Field(&spec, "active"));
    row.pierces_immunity =
        Scalar(Field(&spec, "spell_immunity"), "") == "enemies_yes";
    row.has_scepter = Truthy(Field(&spec, "has_scepter"));
    row.has_shard = Truthy(Field(&spec, "has_shard"));
    row.is_innate = Truthy(Field(&spec, "innate"));

    const LuaValue *values = Field(&spec, "values");
    const auto value_of = [values](std::string_view key) -> const LuaValue * {
      return values != nullptr && values->IsTable() ? values->Find(key)
                                                    : nullptr;
    };
    double stun_duration = 0.0;
    for (const char *key : {"stun_duration", "max_stun", "ministun_duration"}) {
      stun_duration = std::max(stun_duration, NumMax(value_of(key)));
    }
    bool has_disable_value = stun_duration > 0.0;
    for (const char *key : {"hex_duration", "root_duration", "ensnare_duration",
                            "cyclone_duration", "silence_duration",
                            "sleep_duration", "shackle_duration"}) {
      has_disable_value = has_disable_value || NumMax(value_of(key)) > 0.0;
    }
    // Reference lookup: disc.ability_map is keyed by the lowercased C++ class
    // name, so this only hits an ability whose engine name equals its class
    // spelling. The count is reported instead of pretending otherwise.
    const auto meta_it = ability_by_class.find(LowerAscii(aname));
    const DomainAbilityClass *meta =
        meta_it == ability_by_class.end() ? nullptr : meta_it->second;
    if (meta != nullptr) {
      tables.counts["game_database_ability_meta_hits"] += 1;
    }
    row.is_stun_or_disable = has_disable_value ||
                             (meta != nullptr && meta->is_disable) ||
                             disable_hints.find(aname) != disable_hints.end();

    double damage = NumMax(Field(&spec, "damage"));
    if (damage <= 0.0) {
      for (const char *key :
           {"damage", "ability_damage", "laser_damage", "spark_damage_base",
            "brain_sap_damage", "wave_damage", "max_damage"}) {
        damage = std::max(damage, NumMax(value_of(key)));
      }
    }
    row.is_nuke = damage > 0.0 || (meta != nullptr && meta->is_nuke);
    row.is_shield = (meta != nullptr && meta->is_shield) ||
                    value_of("damage_absorb") != nullptr ||
                    value_of("shield_absorb") != nullptr ||
                    value_of("barrier_amount") != nullptr;
    row.is_heal = (meta != nullptr && meta->is_health_restore) ||
                  value_of("heal") != nullptr ||
                  value_of("heal_amount") != nullptr ||
                  value_of("health_restore") != nullptr;
    row.is_mana_restore = (meta != nullptr && meta->is_mana_restore) ||
                          value_of("mana_restore") != nullptr ||
                          value_of("mana_gain") != nullptr;

    row.cast_range = NumFirst(Field(&spec, "cast_range"));
    row.cast_range_max = NumMax(Field(&spec, "cast_range"));
    row.cast_point = NumFirst(Field(&spec, "cast_point"));
    row.cooldown = NumFirst(Field(&spec, "cooldown"));
    row.cooldown_max = NumMax(Field(&spec, "cooldown"));
    row.mana_cost = NumMax(Field(&spec, "mana"));
    row.channel_time = NumMax(Field(&spec, "channel_time"));
    row.damage = damage;
    row.radius = std::max({NumMax(value_of("radius")),
                           NumMax(value_of("area_of_effect")),
                           NumMax(value_of("aoe_radius"))});
    row.projectile_speed = std::max({NumMax(value_of("projectile_speed")),
                                     NumMax(value_of("speed")),
                                     NumMax(value_of("missile_speed"))});
    row.stun_duration = stun_duration;
    ability_rows.insert_or_assign(hash, std::move(row));
  }
  for (auto &[hash, row] : ability_rows) {
    (void)hash;
    tables.abilities.push_back(std::move(row));
  }

  // --- Heroes -------------------------------------------------------------
  std::map<std::uint32_t, GameDatabaseHeroRow> hero_rows;
  for (const auto &[hname, spec] : lua.heroes) {
    const std::uint32_t hash = Fnv1a32(hname);
    const auto ident = hero_ids.find(hash);
    if (ident == hero_ids.end()) {
      tables.skips["game_database_hero_enum_missing"] += 1;
      continue;
    }
    GameDatabaseHeroRow row;
    row.hash = hash;
    row.ident = ident->second;
    row.numeric_id = ToUnsigned(NumFirst(Field(&spec, "id")));
    static const std::map<std::string, std::string> kAttr = {
        {"str", "Strength"},
        {"agi", "Agility"},
        {"int", "Intelligence"},
        {"all", "Universal"},
    };
    const std::string attr_raw =
        Scalar(Field(&spec, "primary_attribute"), "all");
    const auto attr = kAttr.find(attr_raw);
    row.primary_attr = attr == kAttr.end() ? "Universal" : attr->second;
    row.is_melee = Scalar(Field(&spec, "attack_type"), "") == "melee";
    row.attack_range =
        ToUnsigned(NumFirst(Field(&spec, "attack_range"), 150.0));
    row.move_speed = ToUnsigned(NumFirst(Field(&spec, "move_speed"), 300.0));
    row.attack_speed_base =
        ToUnsigned(NumFirst(Field(&spec, "attack_speed"), 100.0));
    row.projectile_speed =
        ToUnsigned(NumFirst(Field(&spec, "projectile_speed"), 0.0));
    row.vision_day = ToUnsigned(NumFirst(Field(&spec, "vision_day"), 1800.0));
    row.vision_night =
        ToUnsigned(NumFirst(Field(&spec, "vision_night"), 800.0));
    row.attack_point = NumFirst(Field(&spec, "attack_point"), 0.4);
    row.attack_rate = NumFirst(Field(&spec, "attack_rate"), 1.7);
    row.turn_rate = NumFirst(Field(&spec, "turn_rate"), 0.6);
    row.armor_base = NumFirst(Field(&spec, "armor"), 0.0);
    row.attack_min = NumFirst(Field(&spec, "attack_min"), 25.0);
    row.attack_max = NumFirst(Field(&spec, "attack_max"), 35.0);
    row.str_base = NumFirst(Field(&spec, "str_base"), 20.0);
    row.str_gain = NumFirst(Field(&spec, "str_gain"), 2.5);
    row.agi_base = NumFirst(Field(&spec, "agi_base"), 20.0);
    row.agi_gain = NumFirst(Field(&spec, "agi_gain"), 2.5);
    row.int_base = NumFirst(Field(&spec, "int_base"), 20.0);
    row.int_gain = NumFirst(Field(&spec, "int_gain"), 2.5);
    hero_rows.insert_or_assign(hash, std::move(row));
  }
  for (auto &[hash, row] : hero_rows) {
    (void)hash;
    tables.heroes.push_back(std::move(row));
  }

  // --- Threats ------------------------------------------------------------
  std::set<std::string> threat_names;
  for (const auto &[name, value] : lua.threat_profiles) {
    (void)value;
    threat_names.insert(name);
  }
  for (const auto &[name, value] : lua.tether_ranges) {
    (void)value;
    threat_names.insert(name);
  }
  for (const auto &[name, value] : lua.threats_on_self) {
    (void)value;
    threat_names.insert(name);
  }
  std::map<std::uint32_t, GameDatabaseThreatRow> threat_rows;
  static const std::map<std::string, std::string> kTiming = {
      {"pre_cast", "PreCast"},       {"at_impact", "AtImpact"},
      {"mid_channel", "MidChannel"}, {"reactive", "Reactive"},
      {"post_apply", "PostApply"},
  };
  static const std::map<std::string, std::string> kDelivery = {
      {"spell", "Spell"},
      {"channel", "Channel"},
      {"projectile_line", "ProjectileLine"},
      {"projectile_homing", "ProjectileHoming"},
      {"homing_charge", "HomingCharge"},
      {"leap", "Leap"},
      {"line_charge", "LineCharge"},
      {"attack", "Attack"},
  };
  for (const std::string &mname : threat_names) {
    const std::uint32_t hash = Fnv1a32(mname);
    const auto ident = buff_ids.find(hash);
    if (ident == buff_ids.end()) {
      tables.skips["game_database_threat_enum_missing"] += 1;
      continue;
    }
    const auto profile_it = lua.threat_profiles.find(mname);
    const LuaValue *profile =
        profile_it == lua.threat_profiles.end() ? nullptr : &profile_it->second;
    const bool have_profile = profile != nullptr && profile->Truthy();
    GameDatabaseThreatRow row;
    row.hash = hash;
    row.ident = ident->second;
    if (have_profile) {
      for (const std::string &kind : DeriveThreatCounters(profile)) {
        const char *member = SaveKindMember(kind);
        if (member == nullptr) {
          tables.skips["game_database_save_kind_unknown"] += 1;
          continue;
        }
        row.counter_mask.emplace_back(member);
      }
    }
    double tether = 0.0;
    const auto tether_it = lua.tether_ranges.find(mname);
    if (tether_it != lua.tether_ranges.end()) {
      tether = tether_it->second;
    }
    if (tether <= 0.0 && mname == "modifier_pudge_dismember") {
      const auto pull = lua.tether_ranges.find("modifier_pudge_dismember_pull");
      if (pull != lua.tether_ranges.end()) {
        tether = pull->second;
      }
    }
    row.tether_break_range = tether;
    const auto self_it = lua.threats_on_self.find(mname);
    row.breaks_channel = self_it != lua.threats_on_self.end() &&
                         Truthy(Field(&self_it->second, "breaks_channel"));
    if (have_profile) {
      const std::string timing = FieldString(profile, "timing");
      const auto timing_it = kTiming.find(timing);
      row.timing = timing_it == kTiming.end() ? "Unknown" : timing_it->second;
      const std::string delivery = FieldString(profile, "delivery");
      const auto delivery_it = kDelivery.find(delivery);
      row.delivery =
          delivery_it == kDelivery.end() ? "Unknown" : delivery_it->second;
      row.damage_type =
          DamageTypeMember(Scalar(Field(profile, "damage_type"), ""));
      row.pierces_immunity = IsTrue(Field(profile, "pierces_spell_immunity"));
      row.is_lethal = FieldString(profile, "severity") == "lethal";
      row.is_positional = Truthy(Field(profile, "positional"));
      row.is_targeted = Truthy(Field(profile, "targeted"));
      row.lotus_reflectable =
          IsNotFalse(Field(profile, "lotus_reflectable"), true);
    } else {
      row.timing = "Unknown";
      row.delivery = "Unknown";
    }
    threat_rows.insert_or_assign(hash, std::move(row));
  }
  for (auto &[hash, row] : threat_rows) {
    (void)hash;
    tables.threats.push_back(std::move(row));
  }

  // VPK-backed rows are already resolved and sorted by BuildDomainTables.
  // Copy them unchanged so the standalone and composite artifacts share the
  // exact same ids, ordering and row renderers.
  tables.recipes = domain.recipes;
  tables.hero_talents = domain.hero_talents;
  tables.hero_facets = domain.hero_facets;
  tables.recipe_component_slots = domain.recipe_component_slots;

  tables.counts["items"] = static_cast<std::int64_t>(tables.items.size());
  tables.counts["abilities"] =
      static_cast<std::int64_t>(tables.abilities.size());
  tables.counts["heroes"] = static_cast<std::int64_t>(tables.heroes.size());
  tables.counts["threats"] = static_cast<std::int64_t>(tables.threats.size());
  tables.counts["linkens_poppers"] =
      static_cast<std::int64_t>(tables.linkens_poppers.size());
  tables.counts["recipes"] = static_cast<std::int64_t>(tables.recipes.size());
  tables.counts["talents"] =
      static_cast<std::int64_t>(tables.hero_talents.size());
  tables.counts["facets"] =
      static_cast<std::int64_t>(tables.hero_facets.size());
  return tables;
}

// ---------------------------------------------------------------------------
// Renderer
// ---------------------------------------------------------------------------

bool RenderGameDatabase(const GameDatabaseTables &tables, std::string &out,
                        std::string &error) {
  error.clear();
  out.clear();
  out += "#pragma once\n";
  out += "\n";
  out += "// Auto-generated by fenv-codegen --emit game-database (C++20, no "
         "Python)\n";
  out += "// Data-driven game DB (zero CRT / zero heap), including recipes, "
         "talents "
         "and facets.\n";
  out += "\n";
  out += "#include \"dota/types.hpp\"\n";
  out += "#include \"dota/units.hpp\"\n";
  out += "#include \"dota/generated/domain_ids.gen.hpp\"\n";
  out += "#include <array>\n";
  out += "#include <cstdint>\n";
  out += "#include <span>\n";
  out += "\n";
  out += "namespace dota::db {\n";
  out += "\n";
  out += "enum class HeroAttr : uint8_t {\n";
  out += "    Unknown = 0,\n";
  out += "    Strength = 1,\n";
  out += "    Agility = 2,\n";
  out += "    Intelligence = 3,\n";
  out += "    Universal = 4,\n";
  out += "};\n";
  out += "\n";
  out += "enum class ThreatTiming : uint8_t {\n";
  out += "    Unknown = 0,\n";
  out += "    PreCast = 1,\n";
  out += "    AtImpact = 2,\n";
  out += "    MidChannel = 3,\n";
  out += "    Reactive = 4,\n";
  out += "    PostApply = 5,\n";
  out += "};\n";
  out += "\n";
  out += "enum class ThreatDelivery : uint8_t {\n";
  out += "    Unknown = 0,\n";
  out += "    Spell = 1,\n";
  out += "    Channel = 2,\n";
  out += "    ProjectileLine = 3,\n";
  out += "    ProjectileHoming = 4,\n";
  out += "    HomingCharge = 5,\n";
  out += "    Leap = 6,\n";
  out += "    LineCharge = 7,\n";
  out += "    Attack = 8,\n";
  out += "};\n";
  out += "\n";
  out += "struct ItemSpec {\n";
  out += "    ItemId id{};\n";
  out += "    uint16_t numeric_id = 0;\n";
  out += "    uint16_t cost = 0;\n";
  out += "    uint8_t neutral_tier = 0;\n";
  out += "    bool purchasable = true;\n";
  out += "    bool active = false;\n";
  out += "    bool is_channel = false;\n";
  out += "    bool is_root_disabled = false;\n";
  out += "    Enum::SaveKind save_kinds = Enum::SaveKind::None;\n";
  out += "    Enum::AbilityBehavior behavior = Enum::AbilityBehavior::None;\n";
  out += "    float cast_range = 0.0f;\n";
  out += "    float cast_point = 0.0f;\n";
  out += "    float cooldown = 0.0f;\n";
  out += "    float mana_cost = 0.0f;\n";
  out += "    float push_distance = 0.0f;\n";
  out += "    float self_push_distance = 0.0f;\n";
  out += "};\n";
  out += "\n";

  AppendRecipeSpec(tables.recipe_component_slots, out);
  AppendTalentSpec(out);
  AppendFacetSpec(out);

  out += "struct AbilitySpec {\n";
  out += "    AbilityId id{};\n";
  out += "    uint16_t numeric_id = 0;\n";
  out += "    Enum::AbilityBehavior behavior = Enum::AbilityBehavior::None;\n";
  out +=
      "    Enum::DamageType damage_type = static_cast<Enum::DamageType>(0);\n";
  out += "    uint8_t max_level = 4;\n";
  out += "    bool is_ultimate = false;\n";
  out += "    bool is_active = false;\n";
  out += "    bool is_channel = false;\n";
  out += "    bool pierces_immunity = false;\n";
  out += "    bool has_scepter = false;\n";
  out += "    bool has_shard = false;\n";
  out += "    bool is_innate = false;\n";
  out += "    bool is_stun_or_disable = false;\n";
  out += "    bool is_nuke = false;\n";
  out += "    bool is_shield = false;\n";
  out += "    bool is_heal = false;\n";
  out += "    bool is_mana_restore = false;\n";
  out += "    float cast_range = 0.0f;\n";
  out += "    float cast_range_max = 0.0f;\n";
  out += "    float cast_point = 0.0f;\n";
  out += "    float cooldown = 0.0f;\n";
  out += "    float cooldown_max = 0.0f;\n";
  out += "    float mana_cost = 0.0f;\n";
  out += "    float channel_time = 0.0f;\n";
  out += "    float damage = 0.0f;\n";
  out += "    float radius = 0.0f;\n";
  out += "    float projectile_speed = 0.0f;\n";
  out += "    float stun_duration = 0.0f;\n";
  out += "};\n";
  out += "\n";
  out += "struct HeroSpec {\n";
  out += "    HeroId id{};\n";
  out += "    uint16_t numeric_id = 0;\n";
  out += "    HeroAttr primary_attr = HeroAttr::Universal;\n";
  out += "    bool is_melee = false;\n";
  out += "    uint16_t attack_range = 150;\n";
  out += "    uint16_t move_speed = 300;\n";
  out += "    uint16_t attack_speed_base = 100;\n";
  out += "    uint16_t projectile_speed = 0;\n";
  out += "    uint16_t vision_day = 1800;\n";
  out += "    uint16_t vision_night = 800;\n";
  out += "    float attack_point = 0.4f;\n";
  out += "    float attack_rate = 1.7f;\n";
  out += "    float turn_rate = 0.6f;\n";
  out += "    float armor_base = 0.0f;\n";
  out += "    float attack_min = 25.0f;\n";
  out += "    float attack_max = 35.0f;\n";
  out += "    float str_base = 20.0f;\n";
  out += "    float str_gain = 2.5f;\n";
  out += "    float agi_base = 20.0f;\n";
  out += "    float agi_gain = 2.5f;\n";
  out += "    float int_base = 20.0f;\n";
  out += "    float int_gain = 2.5f;\n";
  out += "};\n";
  out += "\n";
  out += "struct ThreatSpec {\n";
  out += "    BuffId buff_id{};\n";
  out += "    Enum::SaveKind counter_mask = Enum::SaveKind::None;\n";
  out += "    ThreatTiming timing = ThreatTiming::Unknown;\n";
  out += "    ThreatDelivery delivery = ThreatDelivery::Unknown;\n";
  out +=
      "    Enum::DamageType damage_type = static_cast<Enum::DamageType>(0);\n";
  out += "    float tether_break_range = 0.0f;\n";
  out += "    bool pierces_immunity = false;\n";
  out += "    bool is_lethal = false;\n";
  out += "    bool is_positional = false;\n";
  out += "    bool is_targeted = false;\n";
  out += "    bool lotus_reflectable = false;\n";
  out += "    bool breaks_channel = false;\n";
  out += "};\n";
  out += "\n";

  out += "inline constexpr std::array<ItemSpec, ";
  out += std::to_string(tables.items.size());
  out += "> kItems = {{\n";
  for (const GameDatabaseItemRow &row : tables.items) {
    out += "    {ItemId::";
    out += row.ident;
    out += ", ";
    out += Unsigned(row.numeric_id);
    out += "u, ";
    out += Unsigned(row.cost);
    out += "u, ";
    out += Unsigned(row.neutral_tier);
    out += "u, ";
    out += row.purchasable ? "true" : "false";
    out += ", ";
    out += row.active ? "true" : "false";
    out += ", ";
    out += row.is_channel ? "true" : "false";
    out += ", ";
    out += row.is_root_disabled ? "true" : "false";
    out += ", ";
    out +=
        FormatBitmask(row.save_kinds, "Enum::SaveKind", "Enum::SaveKind::None");
    out += ", ";
    out += FormatBitmask(row.behavior, "Enum::AbilityBehavior",
                         "Enum::AbilityBehavior::None");
    out += ", ";
    out += Fixed(row.cast_range, 3);
    out += "f, ";
    out += Fixed(row.cast_point, 3);
    out += "f, ";
    out += Fixed(row.cooldown, 3);
    out += "f, ";
    out += Fixed(row.mana_cost, 3);
    out += "f, ";
    out += Fixed(row.push_distance, 3);
    out += "f, ";
    out += Fixed(row.self_push_distance, 3);
    out += "f},\n";
  }
  out += "}};\n";
  out += "\n";

  out += "inline constexpr std::array<ItemId, ";
  out += std::to_string(tables.linkens_poppers.size());
  out += "> kLinkensPoppers = {\n";
  for (const std::string &ident : tables.linkens_poppers) {
    out += "    ItemId::";
    out += ident;
    out += ",\n";
  }
  out += "};\n";
  out += "\n";

  AppendRecipeTable(tables.recipes, tables.recipe_component_slots, out);
  AppendTalentTable(tables.hero_talents, out);
  AppendFacetTable(tables.hero_facets, out);

  out += "inline constexpr std::array<AbilitySpec, ";
  out += std::to_string(tables.abilities.size());
  out += "> kAbilities = {{\n";
  for (const GameDatabaseAbilityRow &row : tables.abilities) {
    out += "    {AbilityId::";
    out += row.ident;
    out += ", ";
    out += Unsigned(row.numeric_id);
    out += "u, ";
    out += FormatBitmask(row.behavior, "Enum::AbilityBehavior",
                         "Enum::AbilityBehavior::None");
    out += ", ";
    out += DamageTypeExpr(row.damage_type);
    out += ", ";
    out += Unsigned(row.max_level);
    out += "u, ";
    out += row.is_ultimate ? "true" : "false";
    out += ", ";
    out += row.is_active ? "true" : "false";
    out += ", ";
    out += row.is_channel ? "true" : "false";
    out += ", ";
    out += row.pierces_immunity ? "true" : "false";
    out += ", ";
    out += row.has_scepter ? "true" : "false";
    out += ", ";
    out += row.has_shard ? "true" : "false";
    out += ", ";
    out += row.is_innate ? "true" : "false";
    out += ", ";
    out += row.is_stun_or_disable ? "true" : "false";
    out += ", ";
    out += row.is_nuke ? "true" : "false";
    out += ", ";
    out += row.is_shield ? "true" : "false";
    out += ", ";
    out += row.is_heal ? "true" : "false";
    out += ", ";
    out += row.is_mana_restore ? "true" : "false";
    out += ", ";
    out += Fixed(row.cast_range, 3);
    out += "f, ";
    out += Fixed(row.cast_range_max, 3);
    out += "f, ";
    out += Fixed(row.cast_point, 3);
    out += "f, ";
    out += Fixed(row.cooldown, 3);
    out += "f, ";
    out += Fixed(row.cooldown_max, 3);
    out += "f, ";
    out += Fixed(row.mana_cost, 3);
    out += "f, ";
    out += Fixed(row.channel_time, 3);
    out += "f, ";
    out += Fixed(row.damage, 3);
    out += "f, ";
    out += Fixed(row.radius, 3);
    out += "f, ";
    out += Fixed(row.projectile_speed, 3);
    out += "f, ";
    out += Fixed(row.stun_duration, 3);
    out += "f},\n";
  }
  out += "}};\n";
  out += "\n";

  out += "inline constexpr std::array<HeroSpec, ";
  out += std::to_string(tables.heroes.size());
  out += "> kHeroes = {{\n";
  for (const GameDatabaseHeroRow &row : tables.heroes) {
    out += "    {HeroId::";
    out += row.ident;
    out += ", ";
    out += Unsigned(row.numeric_id);
    out += "u, HeroAttr::";
    out += row.primary_attr;
    out += ", ";
    out += row.is_melee ? "true" : "false";
    out += ", ";
    out += Unsigned(row.attack_range);
    out += "u, ";
    out += Unsigned(row.move_speed);
    out += "u, ";
    out += Unsigned(row.attack_speed_base);
    out += "u, ";
    out += Unsigned(row.projectile_speed);
    out += "u, ";
    out += Unsigned(row.vision_day);
    out += "u, ";
    out += Unsigned(row.vision_night);
    out += "u, ";
    out += Fixed(row.attack_point, 3);
    out += "f, ";
    out += Fixed(row.attack_rate, 3);
    out += "f, ";
    out += Fixed(row.turn_rate, 3);
    out += "f, ";
    out += Fixed(row.armor_base, 2);
    out += "f, ";
    out += Fixed(row.attack_min, 1);
    out += "f, ";
    out += Fixed(row.attack_max, 1);
    out += "f, ";
    out += Fixed(row.str_base, 1);
    out += "f, ";
    out += Fixed(row.str_gain, 2);
    out += "f, ";
    out += Fixed(row.agi_base, 1);
    out += "f, ";
    out += Fixed(row.agi_gain, 2);
    out += "f, ";
    out += Fixed(row.int_base, 1);
    out += "f, ";
    out += Fixed(row.int_gain, 2);
    out += "f},\n";
  }
  out += "}};\n";
  out += "\n";

  out += "inline constexpr std::array<ThreatSpec, ";
  out += std::to_string(tables.threats.size());
  out += "> kThreats = {{\n";
  for (const GameDatabaseThreatRow &row : tables.threats) {
    out += "    {BuffId::";
    out += row.ident;
    out += ", ";
    out += FormatBitmask(row.counter_mask, "Enum::SaveKind",
                         "Enum::SaveKind::None");
    out += ", ThreatTiming::";
    out += row.timing;
    out += ", ThreatDelivery::";
    out += row.delivery;
    out += ", ";
    out += DamageTypeExpr(row.damage_type);
    out += ", ";
    out += Fixed(row.tether_break_range, 1);
    out += "f, ";
    out += row.pierces_immunity ? "true" : "false";
    out += ", ";
    out += row.is_lethal ? "true" : "false";
    out += ", ";
    out += row.is_positional ? "true" : "false";
    out += ", ";
    out += row.is_targeted ? "true" : "false";
    out += ", ";
    out += row.lotus_reflectable ? "true" : "false";
    out += ", ";
    out += row.breaks_channel ? "true" : "false";
    out += "},\n";
  }
  out += "}};\n";
  out += "\n";

  out += "namespace detail {\n";
  out += "\n";
  out += "template <typename EntryT, size_t N, typename KeyFn>\n";
  out += "constexpr const EntryT* BinaryFind(const std::array<EntryT, N>& arr, "
         "uint32_t key, KeyFn&& key_fn) noexcept {\n";
  out += "    size_t lo = 0;\n";
  out += "    size_t hi = N;\n";
  out += "    while (lo < hi) {\n";
  out += "        size_t mid = lo + ((hi - lo) >> 1);\n";
  out += "        uint32_t k = static_cast<uint32_t>(key_fn(arr[mid]));\n";
  out += "        if (k < key) lo = mid + 1;\n";
  out += "        else if (k > key) hi = mid;\n";
  out += "        else return &arr[mid];\n";
  out += "    }\n";
  out += "    return nullptr;\n";
  out += "}\n";
  out += "\n";
  out += "} // namespace detail\n";
  out += "\n";
  out += "constexpr const ItemSpec* FindItem(ItemId id) noexcept {\n";
  out += "    return detail::BinaryFind(kItems, static_cast<uint32_t>(id), "
         "[](const ItemSpec& s) noexcept { return s.id; });\n";
  out += "}\n";
  out += "\n";
  out += "// All alternative ingredient sets that combine into `result`.\n";
  out += "constexpr std::span<const RecipeSpec> RecipesFor(ItemId result) "
         "noexcept {\n";
  out += "    size_t first = 0;\n";
  out += "    while (first < kRecipes.size() && kRecipes[first].result < "
         "result)\n";
  out += "        ++first;\n";
  out += "    size_t last = first;\n";
  out +=
      "    while (last < kRecipes.size() && kRecipes[last].result == result)\n";
  out += "        ++last;\n";
  out += "    return {kRecipes.data() + first, last - first};\n";
  out += "}\n";
  out += "\n";
  out += "constexpr bool HasRecipe(ItemId result) noexcept {\n";
  out += "    return !RecipesFor(result).empty();\n";
  out += "}\n";
  out += "\n";
  out += "// Level 10..25 talent choices for a hero (may be empty).\n";
  out +=
      "constexpr std::span<const AbilityId> TalentsFor(HeroId hero) noexcept "
      "{\n";
  out += "    for (const HeroTalentSpec& t : kHeroTalents) {\n";
  out += "        if (t.hero == hero)\n";
  out += "            return {t.talents, t.talent_count};\n";
  out += "    }\n";
  out += "    return {};\n";
  out += "}\n";
  out += "\n";
  out += "constexpr bool HasTalent(HeroId hero, AbilityId talent) noexcept {\n";
  out += "    for (AbilityId id : TalentsFor(hero))\n";
  out += "        if (id == talent) return true;\n";
  out += "    return false;\n";
  out += "}\n";
  out += "\n";
  out += "// Selectable facets declared for a hero (name only).\n";
  out += "constexpr std::span<const HeroFacetSpec> FacetsFor(HeroId hero) "
         "noexcept {\n";
  out += "    size_t first = 0;\n";
  out += "    while (first < kHeroFacets.size() && kHeroFacets[first].hero < "
         "hero)\n";
  out += "        ++first;\n";
  out += "    size_t last = first;\n";
  out += "    while (last < kHeroFacets.size() && kHeroFacets[last].hero == "
         "hero)\n";
  out += "        ++last;\n";
  out += "    return {kHeroFacets.data() + first, last - first};\n";
  out += "}\n";
  out += "\n";
  out += "constexpr const HeroFacetSpec* FindFacet(HeroId hero, uint32_t "
         "name_hash) noexcept {\n";
  out += "    for (const HeroFacetSpec& f : FacetsFor(hero))\n";
  out += "        if (f.name_hash == name_hash) return &f;\n";
  out += "    return nullptr;\n";
  out += "}\n";
  out += "\n";
  out += "constexpr const AbilitySpec* FindAbility(AbilityId id) noexcept {\n";
  out += "    return detail::BinaryFind(kAbilities, static_cast<uint32_t>(id), "
         "[](const AbilitySpec& s) noexcept { return s.id; });\n";
  out += "}\n";
  out += "\n";
  out += "constexpr const HeroSpec* FindHero(HeroId id) noexcept {\n";
  out += "    return detail::BinaryFind(kHeroes, static_cast<uint32_t>(id), "
         "[](const HeroSpec& s) noexcept { return s.id; });\n";
  out += "}\n";
  out += "\n";
  out += "constexpr const ThreatSpec* FindThreat(BuffId id) noexcept {\n";
  out += "    return detail::BinaryFind(kThreats, static_cast<uint32_t>(id), "
         "[](const ThreatSpec& s) noexcept { return s.buff_id; });\n";
  out += "}\n";
  out += "\n";
  out += "constexpr int32_t ItemCost(ItemId id) noexcept {\n";
  out += "    const ItemSpec* s = FindItem(id);\n";
  out += "    return s ? static_cast<int32_t>(s->cost) : 0;\n";
  out += "}\n";
  out += "\n";
  out += "// Recipe gold paid upfront (ItemCost of the item_recipe_* item).\n";
  out += "constexpr uint16_t RecipeCost(ItemId result) noexcept {\n";
  out += "    for (const RecipeSpec& r : kRecipes)\n";
  out += "        if (r.result == result) return r.recipe_cost;\n";
  out += "    return 0;\n";
  out += "}\n";
  out += "\n";
  out += "// Components of the first recipe alternative (lexicographically\n";
  out += "// smallest); use RecipesFor() to enumerate all alternatives.\n";
  out +=
      "constexpr std::span<const ItemId> ComponentsOf(ItemId result) noexcept "
      "{\n";
  out += "    for (const RecipeSpec& r : kRecipes)\n";
  out += "        if (r.result == result) return {r.components, "
         "r.component_count};\n";
  out += "    return {};\n";
  out += "}\n";
  out += "\n";
  out += "// Cheapest full build price: recipe gold + cheapest alternative.\n";
  out += "constexpr int32_t BuildCost(ItemId result) noexcept {\n";
  out += "    int32_t best = -1;\n";
  out += "    for (const RecipeSpec& r : kRecipes) {\n";
  out += "        if (r.result != result) continue;\n";
  out += "        int32_t total = static_cast<int32_t>(r.recipe_cost);\n";
  out += "        for (uint8_t i = 0; i < r.component_count; ++i)\n";
  out += "            total += ItemCost(r.components[i]);\n";
  out += "        if (best < 0 || total < best) best = total;\n";
  out += "    }\n";
  out += "    return best < 0 ? 0 : best;\n";
  out += "}\n";
  out += "\n";
  out += "constexpr Enum::SaveKind ItemSaveKinds(ItemId id) noexcept {\n";
  out += "    const ItemSpec* s = FindItem(id);\n";
  out += "    return s ? s->save_kinds : Enum::SaveKind::None;\n";
  out += "}\n";
  out += "\n";
  out += "constexpr Distance ItemPushDistance(ItemId id) noexcept {\n";
  out += "    const ItemSpec* s = FindItem(id);\n";
  out += "    return Distance{s ? s->push_distance : 0.0f};\n";
  out += "}\n";
  out += "\n";
  out += "constexpr Distance ItemSelfPushDistance(ItemId id) noexcept {\n";
  out += "    const ItemSpec* s = FindItem(id);\n";
  out += "    return Distance{s ? s->self_push_distance : 0.0f};\n";
  out += "}\n";
  out += "\n";
  out += "constexpr Enum::SaveKind ThreatCounterMask(BuffId id) noexcept {\n";
  out += "    const ThreatSpec* t = FindThreat(id);\n";
  out += "    return t ? t->counter_mask : Enum::SaveKind::None;\n";
  out += "}\n";
  out += "\n";
  out += "constexpr Distance TetherBreakRange(BuffId id) noexcept {\n";
  out += "    const ThreatSpec* t = FindThreat(id);\n";
  out += "    return Distance{t ? t->tether_break_range : 0.0f};\n";
  out += "}\n";
  out += "\n";
  out += "constexpr std::span<const ItemId> LinkensPoppers() noexcept {\n";
  out += "    return {kLinkensPoppers.data(), kLinkensPoppers.size()};\n";
  out += "}\n";
  out += "\n";
  out += "constexpr bool IsNuke(const AbilitySpec& spec) noexcept {\n";
  out += "    return spec.is_nuke || spec.damage > 0.0f;\n";
  out += "}\n";
  out += "constexpr bool IsDisable(const AbilitySpec& spec) noexcept {\n";
  out += "    return spec.is_stun_or_disable;\n";
  out += "}\n";
  out += "constexpr bool IsSave(const AbilitySpec& spec) noexcept {\n";
  out += "    return spec.is_heal || spec.is_shield || spec.is_mana_restore;\n";
  out += "}\n";
  out += "constexpr bool IsNuke(AbilityId id) noexcept {\n";
  out += "    const AbilitySpec* spec = FindAbility(id);\n";
  out += "    return spec && IsNuke(*spec);\n";
  out += "}\n";
  out += "constexpr bool IsDisable(AbilityId id) noexcept {\n";
  out += "    const AbilitySpec* spec = FindAbility(id);\n";
  out += "    return spec && IsDisable(*spec);\n";
  out += "}\n";
  out += "constexpr bool IsSave(AbilityId id) noexcept {\n";
  out += "    const AbilitySpec* spec = FindAbility(id);\n";
  out += "    return spec && IsSave(*spec);\n";
  out += "}\n";
  out += "constexpr bool IsNeutralItem(ItemId id) noexcept {\n";
  out += "    const ItemSpec* spec = FindItem(id);\n";
  out += "    return spec && spec->neutral_tier > 0;\n";
  out += "}\n";
  out += "constexpr uint8_t NeutralTier(ItemId id) noexcept {\n";
  out += "    const ItemSpec* spec = FindItem(id);\n";
  out += "    return spec ? spec->neutral_tier : 0u;\n";
  out += "}\n";
  out += "\n";
  out += "} // namespace dota::db\n";
  return true;
}

bool WriteGameDatabaseArtifact(const GameDatabaseTables &tables,
                               const fs::path &out_dir,
                               std::size_t &bytes_written, std::string &error) {
  bytes_written = 0;
  std::string text;
  if (!RenderGameDatabase(tables, text, error)) {
    return false;
  }
  const fs::path path = out_dir / "game_database.gen.hpp";
  if (!WriteFileBytes(path, text, error)) {
    return false;
  }
  bytes_written = text.size();
  return true;
}

// ---------------------------------------------------------------------------
// Committed parity
// ---------------------------------------------------------------------------

GameDatabaseParity
CheckCommittedGameDatabaseParity(const GameDatabaseTables &tables,
                                 const fs::path &committed_dir) {
  namespace detail = domain_detail;
  GameDatabaseParity parity;
  std::string text;
  std::string error;
  const fs::path path = committed_dir / "game_database.gen.hpp";
  if (!ReadTextFileUtf8(path, text, error)) {
    parity.reason = "cannot read " + PathForLog(path);
    return parity;
  }
  const std::string committed = NormalizeNewlines(text);

  parity.committed_items =
      detail::FindArraySize(committed, "std::array<ItemSpec, ");
  parity.committed_abilities =
      detail::FindArraySize(committed, "std::array<AbilitySpec, ");
  parity.committed_heroes =
      detail::FindArraySize(committed, "std::array<HeroSpec, ");
  parity.committed_threats =
      detail::FindArraySize(committed, "std::array<ThreatSpec, ");
  parity.committed_poppers =
      detail::FindArraySize(committed, "std::array<ItemId, ");
  parity.committed_recipes =
      detail::FindArraySize(committed, "std::array<RecipeSpec, ");
  parity.committed_talents =
      detail::FindArraySize(committed, "std::array<HeroTalentSpec, ");
  parity.committed_facets =
      detail::FindArraySize(committed, "std::array<HeroFacetSpec, ");
  if (parity.committed_items == 0 || parity.committed_abilities == 0 ||
      parity.committed_heroes == 0 || parity.committed_threats == 0 ||
      parity.committed_poppers == 0 || parity.committed_recipes == 0 ||
      parity.committed_talents == 0 || parity.committed_facets == 0) {
    parity.reason = "committed game_database.gen.hpp arrays are not parseable";
    return parity;
  }
  parity.available = true;
  parity.emitted_items = tables.items.size();
  parity.emitted_abilities = tables.abilities.size();
  parity.emitted_heroes = tables.heroes.size();
  parity.emitted_threats = tables.threats.size();
  parity.emitted_poppers = tables.linkens_poppers.size();
  parity.emitted_recipes = tables.recipes.size();
  parity.emitted_talents = tables.hero_talents.size();
  parity.emitted_facets = tables.hero_facets.size();

  const auto report = [&parity](const char *label, std::size_t committed_size,
                                std::size_t emitted_size) {
    if (committed_size == emitted_size || parity.mismatches.size() >= 8) {
      return;
    }
    parity.mismatches.push_back(std::string("k") + label +
                                " count: committed " +
                                std::to_string(committed_size) +
                                " vs emitted " + std::to_string(emitted_size));
  };
  report("Items", parity.committed_items, parity.emitted_items);
  report("Abilities", parity.committed_abilities, parity.emitted_abilities);
  report("Heroes", parity.committed_heroes, parity.emitted_heroes);
  report("Threats", parity.committed_threats, parity.emitted_threats);
  report("LinkensPoppers", parity.committed_poppers, parity.emitted_poppers);
  report("Recipes", parity.committed_recipes, parity.emitted_recipes);
  report("HeroTalents", parity.committed_talents, parity.emitted_talents);
  report("HeroFacets", parity.committed_facets, parity.emitted_facets);

  // Struct ABI: field order and width are the compile-time contract.
  std::string emitted_text;
  if (RenderGameDatabase(tables, emitted_text, error)) {
    for (const char *name :
         {"ItemSpec", "RecipeSpec", "HeroTalentSpec", "HeroFacetSpec",
          "AbilitySpec", "HeroSpec", "ThreatSpec"}) {
      const std::vector<std::string> expected =
          detail::StructBlockLines(committed, name);
      const std::vector<std::string> actual =
          detail::StructBlockLines(emitted_text, name);
      const std::size_t shared = std::min(expected.size(), actual.size());
      for (std::size_t i = 0; i < shared; ++i) {
        if (expected[i] != actual[i]) {
          ++parity.mismatched_struct_lines;
        }
      }
      parity.mismatched_struct_lines += expected.size() - shared;
    }
  }
  return parity;
}

} // namespace fentanyl::codegen
