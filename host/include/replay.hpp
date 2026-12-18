#pragma once
// SAM-123 [R11]: запись и воспроизведение входов плагина.
// Самодостаточный кодек формата `docs/sdk_v4_replay_format.md`, только std:
// включается и хостом, и тест-бинарником. Без WinAPI, без dota-заголовков —
// glue с ABI-структурами живёт в вызывающих TU (replay_host.cpp, тесты).
//
// Профиль R11 + §12 (v2, SAM-214): тик-мета (§1) + входы (§2) + камера
// (§3) + живой снапшот (§4–§8) + события (§9) + omni (§10) + выходы (§11)
// + журнал решений (§12, только v2). Пустые секции валидны
// (счётчик 0 — тик без юнитов/событий); ненулевые читаются полностью.
// Значения, которые возвращают вербы чтения (specials, schema-поля, convars,
// цены/стоки, экономики), — это и есть секции §5/§7/§8: проигрыватель
// восстанавливает их в MockWorld, и чтения дают те же значения, что в записи.

#include <algorithm>
#include <atomic>
#include <condition_variable>
#include <cstdint>
#include <cstring>
#include <deque>
#include <fstream>
#include <mutex>
#include <string>
#include <thread>
#include <utility>
#include <vector>

namespace fentanyl::replay {

// ---- Формат ----------------------------------------------------------------
inline constexpr char kMagic[4] = {'F', 'D', 'R', 'P'};
inline constexpr uint16_t kVersion = 2;
inline constexpr uint32_t kTickRateHz = 30;
// SAM-214: заголовок реально занимает 36 байт (4+2+2+4+4+16+4); старое
// значение 40 не совпадало с писателем (EncodeHeader) и сдвигало чанки
// на 4 байта. Файлов с 40-байтным заголовком существовать не может —
// писатель всегда отдавал 36, — поэтому константа просто исправлена.
inline constexpr size_t kHeaderSize = 36;
inline constexpr size_t kMaxPluginName = 16;
// Лимит записи по умолчанию: 256 МБ (рекордер останавливается сам).
inline constexpr uint64_t kDefaultMaxBytes = 256ull << 20;

struct ReplayOrder {
  uint32_t order = 0;
  uint64_t issuer = 0;
  uint64_t target_unit = 0;
  float target_pos[3] = {0, 0, 0};
  uint64_t ability = 0;
  uint8_t queue = 0;
  uint8_t show_effects = 0;
  uint8_t execute_fast = 0;
  uint8_t is_from_script = 0;
  float vector_direction[3] = {0, 0, 0};
  int32_t int_param = 0;
};

// ---- §12 (v2): журнал решений тика (зеркало dota::FlightRecordEntry).
// Только новые с прошлого тика, oldest-first только на проводе; в памяти и
// в каноне — полный порядок по (tick, chain_id, tag_hash, priority,
// category, channel_mask, actor, game_time, pos) (см. SortReplayTick).
// chain_id связывает «событие → решение → ордер» (0 = вне цепочки).
struct ReplayDecision {
  uint32_t tick = 0;
  float game_time = 0.0f;
  uint8_t category = 0;
  uint8_t channel_mask = 0;
  uint16_t priority = 0;
  uint32_t tag_hash = 0;
  uint64_t actor = 0;
  float pos[3] = {0, 0, 0};
  uint64_t chain_id = 0;
};

// ---- §4–§10: живой снапшот/события/omni (зеркала ABI, только POD+std) ----
// Канонический порядок vec — по handle/ключу (см. SortReplayTick); события
// §9 — строго oldest-first, не сортируются (важен порядок прихода);
// решения §12 — полный канонический порядок, не oldest-first.
struct ReplayUnit {
  uint64_t handle = 0;
  uint8_t is_local = 0;
  std::string name;
  std::string class_name;
  uint32_t class_hash = 0;
  uint32_t name_hash = 0;
  uint8_t kind = 0;
  uint8_t team = 0;
  uint8_t life_state = 0;
  uint8_t is_alive = 0;
  uint8_t is_dormant = 0;
  uint8_t is_illusion = 0;
  uint8_t is_clone = 0;
  uint64_t real_hero = 0;
  float pos[3] = {0, 0, 0};
  float yaw = 0.0f;
  float hp = 0.0f;
  float max_hp = 0.0f;
  float hp_regen = 0.0f;
  float mana = 0.0f;
  float max_mana = 0.0f;
  float mana_regen = 0.0f;
  float armor = 0.0f;
  float magic_resist = 0.0f;
  float move_speed = 0.0f;
  float attack_range = 0.0f;
  uint8_t level = 0;
  float str = 0.0f;
  float agi = 0.0f;
  float intel = 0.0f;
  uint64_t states = 0;
  uint32_t visible_by_teams = 0;
  std::vector<uint64_t> abilities;
  std::vector<uint64_t> items;
  std::vector<uint64_t> buffs;
};

struct ReplayAction {
  uint64_t handle = 0;
  uint64_t owner = 0;
  std::string name;
  int32_t charges = 0;
  int32_t cost = 0;
  uint8_t is_item = 0;
  uint64_t info_id = 0;
  uint64_t info_owner = 0;
  uint32_t name_hash = 0;
  uint8_t slot = 0;
  uint8_t level = 0;
  uint8_t is_learned = 0;
  uint8_t is_ready = 0;
  uint8_t is_toggled = 0;
  uint8_t is_in_phase = 0;
  uint8_t is_hidden = 0;
  uint8_t is_autocast = 0;
  uint8_t is_in_backpack = 0;
  uint8_t is_in_stash = 0;
  float cd_rem = 0.0f;
  float cd_max = 0.0f;
  float mana_cost = 0.0f;
  float cast_range = 0.0f;
  float cast_point = 0.0f;
  float delay = 0.0f;
  float stun_duration = 0.0f;
  uint64_t behavior = 0;
  // Значения верба чтения GetSpecialValue: (action,key) -> float.
  std::vector<std::pair<uint32_t, float>> specials;
};

struct ReplayBuff {
  uint64_t handle = 0;
  uint64_t parent = 0;
  std::string name;
  uint32_t name_hash = 0;
  float duration = 0.0f;
  float die_time = 0.0f;
  int32_t stacks = 0;
  uint8_t is_debuff = 0;
  uint64_t caster = 0;
  uint64_t ability = 0;
};

// Значение верба чтения Schema_ReadField: (target,field) -> байты.
struct ReplaySchemaField {
  uint64_t target = 0;
  uint32_t key = 0;
  std::vector<uint8_t> bytes;
};

struct ReplayTree {
  uint64_t id = 0;
  uint32_t tree_id = 0;
  float pos[3] = {0, 0, 0};
  uint8_t is_alive = 0;
  uint8_t is_temp = 0;
};

struct ReplayRune {
  uint64_t id = 0;
  int32_t type = 0;
  float pos[3] = {0, 0, 0};
  float spawn_time = 0.0f;
};

struct ReplayPhysItem {
  uint64_t id = 0;
  uint64_t item = 0;
  uint32_t item_hash = 0;
  float pos[3] = {0, 0, 0};
  float spawn_time = 0.0f;
};

struct ReplayThinker {
  uint64_t id = 0;
  uint64_t caster = 0;
  uint64_t ability = 0;
  uint32_t modifier_hash = 0;
  float pos[3] = {0, 0, 0};
  float radius = 0.0f;
  float create_time = 0.0f;
  float expire_time = 0.0f;
};

struct ReplayWard {
  uint64_t id = 0;
  uint64_t owner = 0;
  uint8_t team = 0;
  float pos[3] = {0, 0, 0};
  uint8_t is_sentry = 0;
  float vision_range = 0.0f;
  float spawn_time = 0.0f;
  float expire_time = 0.0f;
};

struct ReplayTrackProj {
  uint64_t source = 0;
  uint64_t target = 0;
  uint64_t ability = 0;
  float pos[3] = {0, 0, 0};
  float target_pos[3] = {0, 0, 0};
  float speed = 0.0f;
  uint8_t dodgeable = 0;
  uint8_t is_attack = 0;
  uint32_t handle_id = 0;
};

struct ReplayLinearProj {
  uint64_t source = 0;
  uint64_t ability = 0;
  float origin[3] = {0, 0, 0};
  float velocity[3] = {0, 0, 0};
  float max_dist = 0.0f;
  float max_speed = 0.0f;
  float fow_radius = 0.0f;
  uint32_t handle_id = 0;
};

struct ReplayAttack {
  uint64_t source = 0;
  uint64_t target = 0;
  float source_pos[3] = {0, 0, 0};
  float target_pos[3] = {0, 0, 0};
  float start_time = 0.0f;
  float attack_point = 0.0f;
  float impact_time = 0.0f;
  float damage = 0.0f;
  uint8_t is_ranged = 0;
  uint8_t is_crit = 0;
};

// Значения вербов чтения экономики/идентичности/статей (по player_id/team).
struct ReplayEconomy {
  int32_t player_id = -1;
  uint8_t team = 0;
  uint64_t hero = 0;
  int32_t reliable_gold = 0;
  int32_t unreliable_gold = 0;
  int32_t total_gold = 0;
  int32_t net_worth = 0;
  int32_t last_hits = 0;
  int32_t denies = 0;
  int32_t kills = 0;
  int32_t deaths = 0;
  int32_t assists = 0;
  int32_t buyback_cost = 0;
  float buyback_cooldown = 0.0f;
  uint8_t can_buyback = 0;
  float gpm = 0.0f;
  float xpm = 0.0f;
  uint32_t valid_mask = 0;
  int32_t level = 0;
  int32_t streak = 0;
  int32_t respawn_seconds = 0;
  int32_t total_earned_gold = 0;
  int32_t total_earned_xp = 0;
  float hero_damage = 0.0f;
  float tower_damage = 0.0f;
};

struct ReplayIdentity {
  int32_t player_id = -1;
  uint8_t team = 0;
  uint32_t name_hash = 0;
  uint64_t xuid = 0;
  int32_t userid = -1;
  uint8_t is_bot = 0;
  uint8_t is_hltv = 0;
  uint8_t has_identity = 0;
};

struct ReplayTeamStats {
  uint8_t team = 0;
  uint64_t entity = 0;
  uint8_t valid = 0;
  uint8_t read_mask = 0;
  int32_t score = 0;
  int32_t hero_kills = 0;
  int32_t tower_kills = 0;
  int32_t barracks_kills = 0;
  uint32_t name_hash = 0;
};

struct ReplayQuickBuy {
  int32_t player_id = 0;
  std::vector<uint32_t> items;
};

struct ReplayCostEntry {
  uint32_t hash = 0;
  int32_t cost = 0;
};

struct ReplayStockEntry {
  uint32_t hash = 0;
  int32_t stock[15] = {};
};

// Значения вербов чтения convar: (hash -> значение).
struct ReplayCvarFloat {
  uint32_t hash = 0;
  float value = 0.0f;
};
struct ReplayCvarInt {
  uint32_t hash = 0;
  int32_t value = 0;
};
struct ReplayCvarStr {
  uint32_t hash = 0;
  std::string value;
};
struct ReplayPanel {
  uint32_t hash = 0;
  float rect[4] = {0, 0, 0, 0};
};
struct ReplayPanelVis {
  uint32_t hash = 0;
  uint8_t visible = 0;
};

// §9: только новые с прошлого тика, oldest-first (порядок не меняется).
struct ReplayChat {
  uint32_t channel = 0;
  uint64_t sender = 0;
  std::string text; // ≤96 байт, на проводе всегда ровно 96×u8
};
struct ReplayOverhead {
  uint64_t unit = 0;
  uint32_t alert = 0;
  int32_t value = 0;
};
struct ReplayText {
  uint32_t codepoint = 0;
  uint16_t vk = 0;
};
struct ReplayGame {
  uint32_t name = 0;
  uint64_t entity = 0;
  int32_t n = 0;
  float f = 0.0f;
};
struct ReplayGameExValue {
  uint32_t key_hash = 0;
  uint8_t type = 0;
  int64_t i = 0;
  float f = 0.0f;
};
struct ReplayGameEx {
  uint32_t name = 0;
  uint64_t entity = 0;
  std::vector<ReplayGameExValue> values; // ≤24
};
struct ReplayGesture {
  uint64_t unit = 0;
  int32_t activity = 0;
  float rate = 0.0f;
};

struct ReplayRoshan {
  uint8_t is_alive = 0;
  float hp = 0.0f;
  float pos[3] = {0, 0, 0};
  uint8_t loc = 0;
  float respawn_min = 0.0f;
  float respawn_max = 0.0f;
};
struct ReplayTp {
  uint64_t hero = 0;
  float start_pos[3] = {0, 0, 0};
  float end_pos[3] = {0, 0, 0};
  uint8_t color[4] = {0, 0, 0, 0};
  float end_time = 0.0f;
};
struct ReplayCamp {
  uint32_t id = 0;
  uint8_t tier = 0;
  float pos[3] = {0, 0, 0};
  uint8_t stacked = 0;
};

struct ReplayTick {
  uint32_t tick_no = 0;
  float game_time = 0.0f;
  float dota_time = 0.0f;
  int32_t game_state = 0;
  uint8_t is_daytime = 0;
  uint8_t game_paused = 0;
  uint8_t input_captured = 0;
  float time_of_day = 0.0f;
  uint64_t local_hero = 0;
  int32_t local_player_id = 0;
  uint64_t next_handle_seq = 0;
  float glyph_cd[15] = {};
  float scan_cd[15] = {};
  int32_t scan_charges[15] = {};
  float cursor_screen[2] = {0, 0};
  float cursor_world[3] = {0, 0, 0};
  uint64_t under_cursor = 0;
  // R11: одна нажатая клавиша (MockSetInput) как одноэлементные карты.
  uint32_t down_vk = 0;
  float cam_pos[3] = {0, 0, 0};
  float cam_angles[3] = {0, 0, 0};
  float cam_distance = 0.0f;
  float cam_fov = 0.0f;
  // §4–§6: живой снапшот сущностей.
  std::vector<ReplayUnit> units;
  std::vector<ReplayAction> actions;
  std::vector<ReplayBuff> buffs;
  // §7: значения Schema_ReadField (target,field) -> байты.
  std::vector<ReplaySchemaField> schema_fields;
  // §8: массивы мира и карты.
  std::vector<ReplayTree> trees;
  std::vector<ReplayRune> runes;
  std::vector<ReplayPhysItem> phys_items;
  std::vector<ReplayThinker> thinkers;
  std::vector<ReplayWard> wards;
  std::vector<ReplayTrackProj> track_projs;
  std::vector<ReplayLinearProj> linear_projs;
  std::vector<ReplayAttack> attacks;
  std::vector<ReplayTrackProj> pending_track;
  std::vector<ReplayAttack> pending_attack;
  std::vector<ReplayEconomy> economies;
  std::vector<ReplayIdentity> identities;
  std::vector<ReplayTeamStats> team_stats;
  std::vector<ReplayQuickBuy> quickbuy;
  std::vector<ReplayCostEntry> item_costs;
  std::vector<ReplayStockEntry> item_stock;
  std::vector<ReplayCvarFloat> cvar_floats;
  std::vector<ReplayCvarInt> cvar_ints;
  std::vector<ReplayCvarStr> cvar_strs;
  std::vector<ReplayPanel> panels;
  std::vector<ReplayPanelVis> panel_visible;
  // §9: новые события тика.
  std::vector<ReplayChat> chat;
  std::vector<ReplayOverhead> overhead;
  std::vector<ReplayText> text_ev;
  std::vector<ReplayGame> game_ev;
  std::vector<ReplayGameEx> gameex;
  std::vector<ReplayGesture> gestures;
  std::vector<uint64_t> spawned;
  std::vector<uint64_t> dying;
  // §10: omni.
  ReplayRoshan roshan;
  std::vector<ReplayTp> tps;
  std::vector<ReplayCamp> camps;
  std::vector<ReplayOrder> orders; // канонический порядок (см. SortOrders)
  uint64_t render_delta = 0;
  // §12 (v2): решения тика с цепочками; в файлах v1 пусто.
  std::vector<ReplayDecision> decisions;
};

struct ReplayFile {
  std::string plugin_name;
  std::vector<ReplayTick> ticks;
};

// Канонический порядок выходов тика: порядок подачи через воркеры —
// планирование, а не семантика; сравнение идёт по канонической форме.
// Сравнение float — по битовому полному порядку (NaN консистентны и не
// нарушают строгий слабый порядок, в отличие от прямого `<`).
inline uint32_t FloatOrderKey(float v) {
  uint32_t u = 0;
  std::memcpy(&u, &v, sizeof(u));
  // Полный порядок: отрицательные (включая -0) идут первыми, NaN —
  // стабильно в конце своей знаковой половины.
  return (u & 0x80000000u) != 0u ? ~u : (u ^ 0x80000000u);
}
inline void SortOrders(std::vector<ReplayOrder> &orders) {
  // Полный ключ (зеркало canonical_tick в tools/f3n_replay.py) + stable:
  // равные по старому ключу ордера (флаги, vector_direction) не
  // переставляются между C++ и Python decode→encode.
  std::stable_sort(orders.begin(), orders.end(), [](const ReplayOrder &a,
                                                    const ReplayOrder &b) {
    if (a.order != b.order)
      return a.order < b.order;
    if (a.issuer != b.issuer)
      return a.issuer < b.issuer;
    if (a.target_unit != b.target_unit)
      return a.target_unit < b.target_unit;
    if (a.ability != b.ability)
      return a.ability < b.ability;
    for (int i = 0; i < 3; ++i) {
      const uint32_t ka = FloatOrderKey(a.target_pos[i]);
      const uint32_t kb = FloatOrderKey(b.target_pos[i]);
      if (ka != kb)
        return ka < kb;
    }
    if (a.int_param != b.int_param)
      return a.int_param < b.int_param;
    if (a.queue != b.queue)
      return a.queue < b.queue;
    if (a.show_effects != b.show_effects)
      return a.show_effects < b.show_effects;
    if (a.execute_fast != b.execute_fast)
      return a.execute_fast < b.execute_fast;
    if (a.is_from_script != b.is_from_script)
      return a.is_from_script < b.is_from_script;
    for (int i = 0; i < 3; ++i) {
      const uint32_t ka = FloatOrderKey(a.vector_direction[i]);
      const uint32_t kb = FloatOrderKey(b.vector_direction[i]);
      if (ka != kb)
        return ka < kb;
    }
    return false;
  });
}

// Канонический порядок секций тика: миры — по handle/ключу, ордера и
// решения §12 — полный ключ (см. SortOrders); события §9 — oldest-first
// и не трогаются. Вызывается перед encode (рекордер, тесты) и после
// decode (толерантность к неупорядоченным файлам): decode→encode
// байт-стабилен, воркеры дают одинаковые байты при 1 и 6.
inline void SortReplayTick(ReplayTick &t) {
  std::sort(t.units.begin(), t.units.end(),
            [](const ReplayUnit &a, const ReplayUnit &b) {
              return a.handle < b.handle;
            });
  std::sort(t.actions.begin(), t.actions.end(),
            [](const ReplayAction &a, const ReplayAction &b) {
              return a.handle < b.handle;
            });
  std::sort(t.buffs.begin(), t.buffs.end(),
            [](const ReplayBuff &a, const ReplayBuff &b) {
              return a.handle < b.handle;
            });
  for (auto &a : t.actions)
    std::sort(a.specials.begin(), a.specials.end(),
              [](const std::pair<uint32_t, float> &x,
                 const std::pair<uint32_t, float> &y) {
                return x.first < y.first;
              });
  std::sort(t.schema_fields.begin(), t.schema_fields.end(),
            [](const ReplaySchemaField &a, const ReplaySchemaField &b) {
              return a.target != b.target ? a.target < b.target
                                          : a.key < b.key;
            });
  std::sort(t.trees.begin(), t.trees.end(),
            [](const ReplayTree &a, const ReplayTree &b) { return a.id < b.id; });
  std::sort(t.runes.begin(), t.runes.end(),
            [](const ReplayRune &a, const ReplayRune &b) { return a.id < b.id; });
  std::sort(t.phys_items.begin(), t.phys_items.end(),
            [](const ReplayPhysItem &a, const ReplayPhysItem &b) {
              return a.id < b.id;
            });
  std::sort(t.thinkers.begin(), t.thinkers.end(),
            [](const ReplayThinker &a, const ReplayThinker &b) {
              return a.id < b.id;
            });
  std::sort(t.wards.begin(), t.wards.end(),
            [](const ReplayWard &a, const ReplayWard &b) { return a.id < b.id; });
  std::sort(t.track_projs.begin(), t.track_projs.end(),
            [](const ReplayTrackProj &a, const ReplayTrackProj &b) {
              return a.handle_id < b.handle_id;
            });
  std::sort(t.linear_projs.begin(), t.linear_projs.end(),
            [](const ReplayLinearProj &a, const ReplayLinearProj &b) {
              return a.handle_id < b.handle_id;
            });
  std::sort(t.economies.begin(), t.economies.end(),
            [](const ReplayEconomy &a, const ReplayEconomy &b) {
              return a.player_id < b.player_id;
            });
  std::sort(t.identities.begin(), t.identities.end(),
            [](const ReplayIdentity &a, const ReplayIdentity &b) {
              return a.player_id < b.player_id;
            });
  std::sort(t.team_stats.begin(), t.team_stats.end(),
            [](const ReplayTeamStats &a, const ReplayTeamStats &b) {
              return a.team < b.team;
            });
  std::sort(t.quickbuy.begin(), t.quickbuy.end(),
            [](const ReplayQuickBuy &a, const ReplayQuickBuy &b) {
              return a.player_id < b.player_id;
            });
  std::sort(t.item_costs.begin(), t.item_costs.end(),
            [](const ReplayCostEntry &a, const ReplayCostEntry &b) {
              return a.hash < b.hash;
            });
  std::sort(t.item_stock.begin(), t.item_stock.end(),
            [](const ReplayStockEntry &a, const ReplayStockEntry &b) {
              return a.hash < b.hash;
            });
  std::sort(t.cvar_floats.begin(), t.cvar_floats.end(),
            [](const ReplayCvarFloat &a, const ReplayCvarFloat &b) {
              return a.hash < b.hash;
            });
  std::sort(t.cvar_ints.begin(), t.cvar_ints.end(),
            [](const ReplayCvarInt &a, const ReplayCvarInt &b) {
              return a.hash < b.hash;
            });
  std::sort(t.cvar_strs.begin(), t.cvar_strs.end(),
            [](const ReplayCvarStr &a, const ReplayCvarStr &b) {
              return a.hash < b.hash;
            });
  std::sort(t.panels.begin(), t.panels.end(),
            [](const ReplayPanel &a, const ReplayPanel &b) {
              return a.hash < b.hash;
            });
  std::sort(t.panel_visible.begin(), t.panel_visible.end(),
            [](const ReplayPanelVis &a, const ReplayPanelVis &b) {
              return a.hash < b.hash;
            });
  std::sort(t.camps.begin(), t.camps.end(),
            [](const ReplayCamp &a, const ReplayCamp &b) { return a.id < b.id; });
  // Полный ключ (зеркало canonical_tick в tools/f3n_replay.py) + stable:
  // равные по (tick, chain_id, tag_hash) записи упорядочены остальными
  // полями, а не переставляются между C++ и Python decode→encode.
  std::stable_sort(t.decisions.begin(), t.decisions.end(),
                   [](const ReplayDecision &a, const ReplayDecision &b) {
                     if (a.tick != b.tick)
                       return a.tick < b.tick;
                     if (a.chain_id != b.chain_id)
                       return a.chain_id < b.chain_id;
                     if (a.tag_hash != b.tag_hash)
                       return a.tag_hash < b.tag_hash;
                     if (a.priority != b.priority)
                       return a.priority < b.priority;
                     if (a.category != b.category)
                       return a.category < b.category;
                     if (a.channel_mask != b.channel_mask)
                       return a.channel_mask < b.channel_mask;
                     if (a.actor != b.actor)
                       return a.actor < b.actor;
                     const uint32_t ga = FloatOrderKey(a.game_time);
                     const uint32_t gb = FloatOrderKey(b.game_time);
                     if (ga != gb)
                       return ga < gb;
                     for (int i = 0; i < 3; ++i) {
                       const uint32_t ka = FloatOrderKey(a.pos[i]);
                       const uint32_t kb = FloatOrderKey(b.pos[i]);
                       if (ka != kb)
                         return ka < kb;
                     }
                     return false;
                   });
  SortOrders(t.orders);
}

// ---- LE-кодек ---------------------------------------------------------------
namespace detail {
inline void PutU8(std::vector<uint8_t> &o, uint8_t v) { o.push_back(v); }
inline void PutU16(std::vector<uint8_t> &o, uint16_t v) {
  o.push_back(static_cast<uint8_t>(v));
  o.push_back(static_cast<uint8_t>(v >> 8));
}
inline void PutU32(std::vector<uint8_t> &o, uint32_t v) {
  for (int i = 0; i < 4; ++i)
    o.push_back(static_cast<uint8_t>(v >> (8 * i)));
}
inline void PutU64(std::vector<uint8_t> &o, uint64_t v) {
  for (int i = 0; i < 8; ++i)
    o.push_back(static_cast<uint8_t>(v >> (8 * i)));
}
inline void PutI32(std::vector<uint8_t> &o, int32_t v) {
  PutU32(o, static_cast<uint32_t>(v));
}
inline void PutF32(std::vector<uint8_t> &o, float v) {
  uint32_t u = 0;
  std::memcpy(&u, &v, sizeof(u));
  PutU32(o, u);
}
inline void PutF32x3(std::vector<uint8_t> &o, const float v[3]) {
  PutF32(o, v[0]);
  PutF32(o, v[1]);
  PutF32(o, v[2]);
}
// Лимиты против OOM на битых файлах (не part of формата).
inline constexpr size_t kMaxReplayStr = 1024;
inline constexpr size_t kMaxReplayBytes = 1u << 20;
inline constexpr uint32_t kMaxReplayVec = 65536;
inline constexpr uint8_t kMaxReplayGameExValues = 24;
// Строка формата: u32 len + len байт UTF-8 (без NUL).
inline void PutStr(std::vector<uint8_t> &o, const std::string &s) {
  PutU32(o, static_cast<uint32_t>(s.size()));
  o.insert(o.end(), s.begin(), s.end());
}

struct Reader {
  const uint8_t *p;
  size_t left;
  bool ok = true;
  Reader(const uint8_t *data, size_t size) : p(data), left(size) {}
  bool Need(size_t n) {
    if (left < n) {
      ok = false;
      return false;
    }
    return true;
  }
  uint8_t U8() {
    if (!Need(1))
      return 0;
    const uint8_t v = *p;
    ++p;
    --left;
    return v;
  }
  uint16_t U16() {
    if (!Need(2))
      return 0;
    const uint16_t v =
        static_cast<uint16_t>(p[0] | (static_cast<uint16_t>(p[1]) << 8));
    p += 2;
    left -= 2;
    return v;
  }
  uint32_t U32() {
    if (!Need(4))
      return 0;
    uint32_t v = 0;
    for (int i = 0; i < 4; ++i)
      v |= static_cast<uint32_t>(p[i]) << (8 * i);
    p += 4;
    left -= 4;
    return v;
  }
  uint64_t U64() {
    if (!Need(8))
      return 0;
    uint64_t v = 0;
    for (int i = 0; i < 8; ++i)
      v |= static_cast<uint64_t>(p[i]) << (8 * i);
    p += 8;
    left -= 8;
    return v;
  }
  int32_t I32() { return static_cast<int32_t>(U32()); }
  float F32() {
    const uint32_t u = U32();
    float v = 0;
    std::memcpy(&v, &u, sizeof(v));
    return v;
  }
  void F32x3(float v[3]) {
    v[0] = F32();
    v[1] = F32();
    v[2] = F32();
  }
};

// Чтение строки формата; false + ok=false при обрыве или превышении лимита.
inline bool GetStr(Reader &r, std::string &out, size_t cap = kMaxReplayStr) {
  const uint32_t n = r.U32();
  if (!r.ok)
    return false;
  if (n > cap || !r.Need(n)) {
    r.ok = false;
    return false;
  }
  out.assign(reinterpret_cast<const char *>(r.p), n);
  r.p += n;
  r.left -= n;
  return true;
}
// Счётчик vec; false при обрыве или превышении лимита.
inline bool GetCount(Reader &r, uint32_t &out,
                     uint32_t cap = kMaxReplayVec) {
  const uint32_t n = r.U32();
  if (!r.ok)
    return false;
  if (n > cap) {
    r.ok = false;
    return false;
  }
  out = n;
  return true;
}
// Байт-вектор формата: u32 len + len байт.
inline bool GetBytes(Reader &r, std::vector<uint8_t> &out,
                     size_t cap = kMaxReplayBytes) {
  const uint32_t n = r.U32();
  if (!r.ok)
    return false;
  if (n > cap || !r.Need(n)) {
    r.ok = false;
    return false;
  }
  out.assign(r.p, r.p + n);
  r.p += n;
  r.left -= n;
  return true;
}
inline void PutBytes(std::vector<uint8_t> &o,
                     const std::vector<uint8_t> &v) {
  PutU32(o, static_cast<uint32_t>(v.size()));
  o.insert(o.end(), v.begin(), v.end());
}
} // namespace detail

// ---- Кодек секций §4–§10 (порядок полей = контракт, менять только с bump) --
inline void PutU64Vec(std::vector<uint8_t> &o,
                      const std::vector<uint64_t> &v) {
  detail::PutU32(o, static_cast<uint32_t>(v.size()));
  for (uint64_t h : v)
    detail::PutU64(o, h);
}
inline void PutU8x4(std::vector<uint8_t> &o, const uint8_t v[4]) {
  for (int i = 0; i < 4; ++i)
    detail::PutU8(o, v[i]);
}

inline void EncodeUnit(std::vector<uint8_t> &o, const ReplayUnit &u) {
  using namespace detail;
  PutU64(o, u.handle);
  PutU8(o, u.is_local);
  PutStr(o, u.name);
  PutStr(o, u.class_name);
  PutU32(o, u.class_hash);
  PutU32(o, u.name_hash);
  PutU8(o, u.kind);
  PutU8(o, u.team);
  PutU8(o, u.life_state);
  PutU8(o, u.is_alive);
  PutU8(o, u.is_dormant);
  PutU8(o, u.is_illusion);
  PutU8(o, u.is_clone);
  PutU64(o, u.real_hero);
  PutF32x3(o, u.pos);
  PutF32(o, u.yaw);
  PutF32(o, u.hp);
  PutF32(o, u.max_hp);
  PutF32(o, u.hp_regen);
  PutF32(o, u.mana);
  PutF32(o, u.max_mana);
  PutF32(o, u.mana_regen);
  PutF32(o, u.armor);
  PutF32(o, u.magic_resist);
  PutF32(o, u.move_speed);
  PutF32(o, u.attack_range);
  PutU8(o, u.level);
  PutF32(o, u.str);
  PutF32(o, u.agi);
  PutF32(o, u.intel);
  PutU64(o, u.states);
  PutU32(o, u.visible_by_teams);
  PutU64Vec(o, u.abilities);
  PutU64Vec(o, u.items);
  PutU64Vec(o, u.buffs);
}

inline void EncodeAction(std::vector<uint8_t> &o, const ReplayAction &a) {
  using namespace detail;
  PutU64(o, a.handle);
  PutU64(o, a.owner);
  PutStr(o, a.name);
  PutI32(o, a.charges);
  PutI32(o, a.cost);
  PutU8(o, a.is_item);
  PutU64(o, a.info_id);
  PutU64(o, a.info_owner);
  PutU32(o, a.name_hash);
  PutU8(o, a.slot);
  PutU8(o, a.level);
  PutU8(o, a.is_learned);
  PutU8(o, a.is_ready);
  PutU8(o, a.is_toggled);
  PutU8(o, a.is_in_phase);
  PutU8(o, a.is_hidden);
  PutU8(o, a.is_autocast);
  PutU8(o, a.is_in_backpack);
  PutU8(o, a.is_in_stash);
  PutF32(o, a.cd_rem);
  PutF32(o, a.cd_max);
  PutF32(o, a.mana_cost);
  PutF32(o, a.cast_range);
  PutF32(o, a.cast_point);
  PutF32(o, a.delay);
  PutF32(o, a.stun_duration);
  PutU64(o, a.behavior);
  PutU32(o, static_cast<uint32_t>(a.specials.size()));
  for (const auto &kv : a.specials) {
    PutU32(o, kv.first);
    PutF32(o, kv.second);
  }
}

inline void EncodeBuff(std::vector<uint8_t> &o, const ReplayBuff &b) {
  using namespace detail;
  PutU64(o, b.handle);
  PutU64(o, b.parent);
  PutStr(o, b.name);
  PutU32(o, b.name_hash);
  PutF32(o, b.duration);
  PutF32(o, b.die_time);
  PutI32(o, b.stacks);
  PutU8(o, b.is_debuff);
  PutU64(o, b.caster);
  PutU64(o, b.ability);
}

inline void EncodeSchemaField(std::vector<uint8_t> &o,
                              const ReplaySchemaField &f) {
  using namespace detail;
  PutU64(o, f.target);
  PutU32(o, f.key);
  PutBytes(o, f.bytes);
}

inline void EncodeEconomy(std::vector<uint8_t> &o, const ReplayEconomy &e) {
  using namespace detail;
  PutI32(o, e.player_id);
  PutU8(o, e.team);
  PutU64(o, e.hero);
  PutI32(o, e.reliable_gold);
  PutI32(o, e.unreliable_gold);
  PutI32(o, e.total_gold);
  PutI32(o, e.net_worth);
  PutI32(o, e.last_hits);
  PutI32(o, e.denies);
  PutI32(o, e.kills);
  PutI32(o, e.deaths);
  PutI32(o, e.assists);
  PutI32(o, e.buyback_cost);
  PutF32(o, e.buyback_cooldown);
  PutU8(o, e.can_buyback);
  PutF32(o, e.gpm);
  PutF32(o, e.xpm);
  PutU32(o, e.valid_mask);
  PutI32(o, e.level);
  PutI32(o, e.streak);
  PutI32(o, e.respawn_seconds);
  PutI32(o, e.total_earned_gold);
  PutI32(o, e.total_earned_xp);
  PutF32(o, e.hero_damage);
  PutF32(o, e.tower_damage);
}

inline void EncodeChat(std::vector<uint8_t> &o, const ReplayChat &c) {
  using namespace detail;
  PutU32(o, c.channel);
  PutU64(o, c.sender);
  // Фиксированные 96×u8 по спеке (C-строка, NUL-паддинг).
  const size_t n = c.text.size() < 96 ? c.text.size() : 96;
  o.insert(o.end(), c.text.begin(), c.text.begin() + n);
  for (size_t i = n; i < 96; ++i)
    o.push_back(0);
}

inline void EncodeDecision(std::vector<uint8_t> &o, const ReplayDecision &d) {
  using namespace detail;
  PutU32(o, d.tick);
  PutF32(o, d.game_time);
  PutU8(o, d.category);
  PutU8(o, d.channel_mask);
  PutU16(o, d.priority);
  PutU32(o, d.tag_hash);
  PutU64(o, d.actor);
  PutF32x3(o, d.pos);
  PutU64(o, d.chain_id);
}

inline void EncodeGameEx(std::vector<uint8_t> &o, const ReplayGameEx &e) {
  using namespace detail;
  PutU32(o, e.name);
  PutU64(o, e.entity);
  const size_t n =
      e.values.size() < kMaxReplayGameExValues ? e.values.size() : kMaxReplayGameExValues;
  PutU8(o, static_cast<uint8_t>(n));
  for (size_t i = 0; i < n; ++i) {
    PutU32(o, e.values[i].key_hash);
    PutU8(o, e.values[i].type);
    PutU64(o, static_cast<uint64_t>(e.values[i].i));
    PutF32(o, e.values[i].f);
  }
}

// Сериализация одного тика (§1–§11, все секции живые).
inline void EncodeTickPayload(std::vector<uint8_t> &o, const ReplayTick &t) {
  using namespace detail;
  PutU32(o, t.tick_no);
  PutF32(o, t.game_time);
  PutF32(o, t.dota_time);
  PutI32(o, t.game_state);
  PutU8(o, t.is_daytime);
  PutU8(o, t.game_paused);
  PutU8(o, t.input_captured);
  PutU8(o, 0); // pad
  PutF32(o, t.time_of_day);
  PutU64(o, t.local_hero);
  PutI32(o, t.local_player_id);
  PutU64(o, t.next_handle_seq);
  for (float v : t.glyph_cd)
    PutF32(o, v);
  for (float v : t.scan_cd)
    PutF32(o, v);
  for (int32_t v : t.scan_charges)
    PutI32(o, v);
  // §2 входы: курсор, мир, под курсором, 3 одноэлементные карты клавиш.
  PutF32(o, t.cursor_screen[0]);
  PutF32(o, t.cursor_screen[1]);
  PutF32x3(o, t.cursor_world);
  PutU64(o, t.under_cursor);
  for (int m = 0; m < 3; ++m) {
    if (t.down_vk != 0) {
      PutU32(o, 1);
      PutU32(o, t.down_vk);
      PutU8(o, 1);
    } else {
      PutU32(o, 0);
    }
  }
  // §3 камера.
  PutF32x3(o, t.cam_pos);
  PutF32x3(o, t.cam_angles);
  PutF32(o, t.cam_distance);
  PutF32(o, t.cam_fov);
  // §4: юниты.
  PutU32(o, static_cast<uint32_t>(t.units.size()));
  for (const ReplayUnit &u : t.units)
    EncodeUnit(o, u);
  // §5: действия (+ значения GetSpecialValue).
  PutU32(o, static_cast<uint32_t>(t.actions.size()));
  for (const ReplayAction &a : t.actions)
    EncodeAction(o, a);
  // §6: баффы.
  PutU32(o, static_cast<uint32_t>(t.buffs.size()));
  for (const ReplayBuff &b : t.buffs)
    EncodeBuff(o, b);
  // §7: значения Schema_ReadField.
  PutU32(o, static_cast<uint32_t>(t.schema_fields.size()));
  for (const ReplaySchemaField &f : t.schema_fields)
    EncodeSchemaField(o, f);
  // §8: массивы мира.
  PutU32(o, static_cast<uint32_t>(t.trees.size()));
  for (const ReplayTree &e : t.trees) {
    PutU64(o, e.id);
    PutU32(o, e.tree_id);
    PutF32x3(o, e.pos);
    PutU8(o, e.is_alive);
    PutU8(o, e.is_temp);
  }
  PutU32(o, static_cast<uint32_t>(t.runes.size()));
  for (const ReplayRune &e : t.runes) {
    PutU64(o, e.id);
    PutI32(o, e.type);
    PutF32x3(o, e.pos);
    PutF32(o, e.spawn_time);
  }
  PutU32(o, static_cast<uint32_t>(t.phys_items.size()));
  for (const ReplayPhysItem &e : t.phys_items) {
    PutU64(o, e.id);
    PutU64(o, e.item);
    PutU32(o, e.item_hash);
    PutF32x3(o, e.pos);
    PutF32(o, e.spawn_time);
  }
  PutU32(o, static_cast<uint32_t>(t.thinkers.size()));
  for (const ReplayThinker &e : t.thinkers) {
    PutU64(o, e.id);
    PutU64(o, e.caster);
    PutU64(o, e.ability);
    PutU32(o, e.modifier_hash);
    PutF32x3(o, e.pos);
    PutF32(o, e.radius);
    PutF32(o, e.create_time);
    PutF32(o, e.expire_time);
  }
  PutU32(o, static_cast<uint32_t>(t.wards.size()));
  for (const ReplayWard &e : t.wards) {
    PutU64(o, e.id);
    PutU64(o, e.owner);
    PutU8(o, e.team);
    PutF32x3(o, e.pos);
    PutU8(o, e.is_sentry);
    PutF32(o, e.vision_range);
    PutF32(o, e.spawn_time);
    PutF32(o, e.expire_time);
  }
  const auto put_track = [&o](const ReplayTrackProj &e) {
    PutU64(o, e.source);
    PutU64(o, e.target);
    PutU64(o, e.ability);
    PutF32x3(o, e.pos);
    PutF32x3(o, e.target_pos);
    PutF32(o, e.speed);
    PutU8(o, e.dodgeable);
    PutU8(o, e.is_attack);
    PutU32(o, e.handle_id);
  };
  PutU32(o, static_cast<uint32_t>(t.track_projs.size()));
  for (const ReplayTrackProj &e : t.track_projs)
    put_track(e);
  PutU32(o, static_cast<uint32_t>(t.linear_projs.size()));
  for (const ReplayLinearProj &e : t.linear_projs) {
    PutU64(o, e.source);
    PutU64(o, e.ability);
    PutF32x3(o, e.origin);
    PutF32x3(o, e.velocity);
    PutF32(o, e.max_dist);
    PutF32(o, e.max_speed);
    PutF32(o, e.fow_radius);
    PutU32(o, e.handle_id);
  }
  const auto put_attack = [&o](const ReplayAttack &e) {
    PutU64(o, e.source);
    PutU64(o, e.target);
    PutF32x3(o, e.source_pos);
    PutF32x3(o, e.target_pos);
    PutF32(o, e.start_time);
    PutF32(o, e.attack_point);
    PutF32(o, e.impact_time);
    PutF32(o, e.damage);
    PutU8(o, e.is_ranged);
    PutU8(o, e.is_crit);
  };
  PutU32(o, static_cast<uint32_t>(t.attacks.size()));
  for (const ReplayAttack &e : t.attacks)
    put_attack(e);
  PutU32(o, static_cast<uint32_t>(t.pending_track.size()));
  for (const ReplayTrackProj &e : t.pending_track)
    put_track(e);
  PutU32(o, static_cast<uint32_t>(t.pending_attack.size()));
  for (const ReplayAttack &e : t.pending_attack)
    put_attack(e);
  // §8: карты (значения вербов чтения экономики/convar/квикбая).
  PutU32(o, static_cast<uint32_t>(t.economies.size()));
  for (const ReplayEconomy &e : t.economies)
    EncodeEconomy(o, e);
  PutU32(o, static_cast<uint32_t>(t.identities.size()));
  for (const ReplayIdentity &e : t.identities) {
    PutI32(o, e.player_id);
    PutU8(o, e.team);
    PutU32(o, e.name_hash);
    PutU64(o, e.xuid);
    PutI32(o, e.userid);
    PutU8(o, e.is_bot);
    PutU8(o, e.is_hltv);
    PutU8(o, e.has_identity);
  }
  PutU32(o, static_cast<uint32_t>(t.team_stats.size()));
  for (const ReplayTeamStats &e : t.team_stats) {
    PutU8(o, e.team);
    PutU64(o, e.entity);
    PutU8(o, e.valid);
    PutU8(o, e.read_mask);
    PutI32(o, e.score);
    PutI32(o, e.hero_kills);
    PutI32(o, e.tower_kills);
    PutI32(o, e.barracks_kills);
    PutU32(o, e.name_hash);
  }
  PutU32(o, static_cast<uint32_t>(t.quickbuy.size()));
  for (const ReplayQuickBuy &e : t.quickbuy) {
    PutI32(o, e.player_id);
    PutU32(o, static_cast<uint32_t>(e.items.size()));
    for (uint32_t h : e.items)
      PutU32(o, h);
  }
  PutU32(o, static_cast<uint32_t>(t.item_costs.size()));
  for (const ReplayCostEntry &e : t.item_costs) {
    PutU32(o, e.hash);
    PutI32(o, e.cost);
  }
  PutU32(o, static_cast<uint32_t>(t.item_stock.size()));
  for (const ReplayStockEntry &e : t.item_stock) {
    PutU32(o, e.hash);
    for (int32_t v : e.stock)
      PutI32(o, v);
  }
  PutU32(o, static_cast<uint32_t>(t.cvar_floats.size()));
  for (const ReplayCvarFloat &e : t.cvar_floats) {
    PutU32(o, e.hash);
    PutF32(o, e.value);
  }
  PutU32(o, static_cast<uint32_t>(t.cvar_ints.size()));
  for (const ReplayCvarInt &e : t.cvar_ints) {
    PutU32(o, e.hash);
    PutI32(o, e.value);
  }
  PutU32(o, static_cast<uint32_t>(t.cvar_strs.size()));
  for (const ReplayCvarStr &e : t.cvar_strs) {
    PutU32(o, e.hash);
    PutStr(o, e.value);
  }
  PutU32(o, static_cast<uint32_t>(t.panels.size()));
  for (const ReplayPanel &e : t.panels) {
    PutU32(o, e.hash);
    PutF32(o, e.rect[0]);
    PutF32(o, e.rect[1]);
    PutF32(o, e.rect[2]);
    PutF32(o, e.rect[3]);
  }
  PutU32(o, static_cast<uint32_t>(t.panel_visible.size()));
  for (const ReplayPanelVis &e : t.panel_visible) {
    PutU32(o, e.hash);
    PutU8(o, e.visible);
  }
  // §9: новые события тика (oldest-first).
  PutU32(o, static_cast<uint32_t>(t.chat.size()));
  for (const ReplayChat &e : t.chat)
    EncodeChat(o, e);
  PutU32(o, static_cast<uint32_t>(t.overhead.size()));
  for (const ReplayOverhead &e : t.overhead) {
    PutU64(o, e.unit);
    PutU32(o, e.alert);
    PutI32(o, e.value);
  }
  PutU32(o, static_cast<uint32_t>(t.text_ev.size()));
  for (const ReplayText &e : t.text_ev) {
    PutU32(o, e.codepoint);
    PutU16(o, e.vk);
  }
  PutU32(o, static_cast<uint32_t>(t.game_ev.size()));
  for (const ReplayGame &e : t.game_ev) {
    PutU32(o, e.name);
    PutU64(o, e.entity);
    PutI32(o, e.n);
    PutF32(o, e.f);
  }
  PutU32(o, static_cast<uint32_t>(t.gameex.size()));
  for (const ReplayGameEx &e : t.gameex)
    EncodeGameEx(o, e);
  PutU32(o, static_cast<uint32_t>(t.gestures.size()));
  for (const ReplayGesture &e : t.gestures) {
    PutU64(o, e.unit);
    PutI32(o, e.activity);
    PutF32(o, e.rate);
  }
  PutU64Vec(o, t.spawned);
  PutU64Vec(o, t.dying);
  // §10: Рошан + tps + camps.
  PutU8(o, t.roshan.is_alive);
  PutF32(o, t.roshan.hp);
  PutF32x3(o, t.roshan.pos);
  PutU8(o, t.roshan.loc);
  PutF32(o, t.roshan.respawn_min);
  PutF32(o, t.roshan.respawn_max);
  PutU32(o, static_cast<uint32_t>(t.tps.size()));
  for (const ReplayTp &e : t.tps) {
    PutU64(o, e.hero);
    PutF32x3(o, e.start_pos);
    PutF32x3(o, e.end_pos);
    PutU8x4(o, e.color);
    PutF32(o, e.end_time);
  }
  PutU32(o, static_cast<uint32_t>(t.camps.size()));
  for (const ReplayCamp &e : t.camps) {
    PutU32(o, e.id);
    PutU8(o, e.tier);
    PutF32x3(o, e.pos);
    PutU8(o, e.stacked);
  }
  // §11 выходы.
  PutU32(o, static_cast<uint32_t>(t.orders.size()));
  for (const ReplayOrder &e : t.orders) {
    PutU32(o, e.order);
    PutU64(o, e.issuer);
    PutU64(o, e.target_unit);
    PutF32x3(o, e.target_pos);
    PutU64(o, e.ability);
    PutU8(o, e.queue);
    PutU8(o, e.show_effects);
    PutU8(o, e.execute_fast);
    PutU8(o, e.is_from_script);
    PutF32x3(o, e.vector_direction);
    PutI32(o, e.int_param);
  }
  PutU64(o, t.render_delta);
  // §12 (v2): журнал решений тика; файлы v1 заканчиваются на render_delta.
  PutU32(o, static_cast<uint32_t>(t.decisions.size()));
  for (const ReplayDecision &e : t.decisions)
    EncodeDecision(o, e);
}

inline void EncodeHeader(std::vector<uint8_t> &o, const std::string &plugin,
                         uint32_t tick_count) {
  using namespace detail;
  PutU8(o, static_cast<uint8_t>(kMagic[0]));
  PutU8(o, static_cast<uint8_t>(kMagic[1]));
  PutU8(o, static_cast<uint8_t>(kMagic[2]));
  PutU8(o, static_cast<uint8_t>(kMagic[3]));
  PutU16(o, kVersion);
  PutU16(o, 0); // flags
  PutU32(o, tick_count);
  PutU32(o, kTickRateHz);
  for (size_t i = 0; i < kMaxPluginName; ++i)
    PutU8(o, i < plugin.size() ? static_cast<uint8_t>(plugin[i]) : 0);
  PutU32(o, 0); // reserved
}

inline std::vector<uint8_t> EncodeChunk(const ReplayTick &t) {
  std::vector<uint8_t> payload;
  EncodeTickPayload(payload, t);
  std::vector<uint8_t> chunk;
  detail::PutU32(chunk, static_cast<uint32_t>(payload.size()));
  chunk.insert(chunk.end(), payload.begin(), payload.end());
  return chunk;
}

inline std::vector<uint8_t> EncodeFile(const std::string &plugin,
                                       const std::vector<ReplayTick> &ticks) {
  std::vector<uint8_t> o;
  EncodeHeader(o, plugin, static_cast<uint32_t>(ticks.size()));
  for (const ReplayTick &t : ticks) {
    const std::vector<uint8_t> chunk = EncodeChunk(t);
    o.insert(o.end(), chunk.begin(), chunk.end());
  }
  return o;
}

// ---- Декод секций §4–§10 (зеркало encode; r.ok=false на любом обрыве) -----
inline bool GetU64Vec(detail::Reader &r, std::vector<uint64_t> &v) {
  uint32_t n = 0;
  if (!GetCount(r, n))
    return false;
  v.resize(n);
  for (uint32_t i = 0; i < n; ++i)
    v[i] = r.U64();
  return r.ok;
}
inline bool DecodeUnit(detail::Reader &r, ReplayUnit &u) {
  u.handle = r.U64();
  u.is_local = r.U8();
  if (!GetStr(r, u.name) || !GetStr(r, u.class_name))
    return false;
  u.class_hash = r.U32();
  u.name_hash = r.U32();
  u.kind = r.U8();
  u.team = r.U8();
  u.life_state = r.U8();
  u.is_alive = r.U8();
  u.is_dormant = r.U8();
  u.is_illusion = r.U8();
  u.is_clone = r.U8();
  u.real_hero = r.U64();
  r.F32x3(u.pos);
  u.yaw = r.F32();
  u.hp = r.F32();
  u.max_hp = r.F32();
  u.hp_regen = r.F32();
  u.mana = r.F32();
  u.max_mana = r.F32();
  u.mana_regen = r.F32();
  u.armor = r.F32();
  u.magic_resist = r.F32();
  u.move_speed = r.F32();
  u.attack_range = r.F32();
  u.level = r.U8();
  u.str = r.F32();
  u.agi = r.F32();
  u.intel = r.F32();
  u.states = r.U64();
  u.visible_by_teams = r.U32();
  return GetU64Vec(r, u.abilities) && GetU64Vec(r, u.items) &&
         GetU64Vec(r, u.buffs);
}
inline bool DecodeAction(detail::Reader &r, ReplayAction &a) {
  a.handle = r.U64();
  a.owner = r.U64();
  if (!GetStr(r, a.name))
    return false;
  a.charges = r.I32();
  a.cost = r.I32();
  a.is_item = r.U8();
  a.info_id = r.U64();
  a.info_owner = r.U64();
  a.name_hash = r.U32();
  a.slot = r.U8();
  a.level = r.U8();
  a.is_learned = r.U8();
  a.is_ready = r.U8();
  a.is_toggled = r.U8();
  a.is_in_phase = r.U8();
  a.is_hidden = r.U8();
  a.is_autocast = r.U8();
  a.is_in_backpack = r.U8();
  a.is_in_stash = r.U8();
  a.cd_rem = r.F32();
  a.cd_max = r.F32();
  a.mana_cost = r.F32();
  a.cast_range = r.F32();
  a.cast_point = r.F32();
  a.delay = r.F32();
  a.stun_duration = r.F32();
  a.behavior = r.U64();
  uint32_t n = 0;
  if (!GetCount(r, n))
    return false;
  a.specials.resize(n);
  for (uint32_t i = 0; i < n; ++i) {
    a.specials[i].first = r.U32();
    a.specials[i].second = r.F32();
  }
  return r.ok;
}
inline bool DecodeBuff(detail::Reader &r, ReplayBuff &b) {
  b.handle = r.U64();
  b.parent = r.U64();
  if (!GetStr(r, b.name))
    return false;
  b.name_hash = r.U32();
  b.duration = r.F32();
  b.die_time = r.F32();
  b.stacks = r.I32();
  b.is_debuff = r.U8();
  b.caster = r.U64();
  b.ability = r.U64();
  return r.ok;
}
inline bool DecodeEconomy(detail::Reader &r, ReplayEconomy &e) {
  e.player_id = r.I32();
  e.team = r.U8();
  e.hero = r.U64();
  e.reliable_gold = r.I32();
  e.unreliable_gold = r.I32();
  e.total_gold = r.I32();
  e.net_worth = r.I32();
  e.last_hits = r.I32();
  e.denies = r.I32();
  e.kills = r.I32();
  e.deaths = r.I32();
  e.assists = r.I32();
  e.buyback_cost = r.I32();
  e.buyback_cooldown = r.F32();
  e.can_buyback = r.U8();
  e.gpm = r.F32();
  e.xpm = r.F32();
  e.valid_mask = r.U32();
  e.level = r.I32();
  e.streak = r.I32();
  e.respawn_seconds = r.I32();
  e.total_earned_gold = r.I32();
  e.total_earned_xp = r.I32();
  e.hero_damage = r.F32();
  e.tower_damage = r.F32();
  return r.ok;
}
inline bool DecodeChat(detail::Reader &r, ReplayChat &c) {
  c.channel = r.U32();
  c.sender = r.U64();
  if (!r.Need(96))
    return false;
  const char *p = reinterpret_cast<const char *>(r.p);
  size_t n = 0;
  while (n < 96 && p[n] != '\0')
    ++n;
  c.text.assign(p, n);
  r.p += 96;
  r.left -= 96;
  return r.ok;
}
inline bool DecodeGameEx(detail::Reader &r, ReplayGameEx &e) {
  e.name = r.U32();
  e.entity = r.U64();
  const uint8_t n = r.U8();
  if (!r.ok || n > detail::kMaxReplayGameExValues) {
    r.ok = false;
    return false;
  }
  e.values.resize(n);
  for (uint8_t i = 0; i < n; ++i) {
    e.values[i].key_hash = r.U32();
    e.values[i].type = r.U8();
    e.values[i].i = static_cast<int64_t>(r.U64());
    e.values[i].f = r.F32();
  }
  return r.ok;
}
// Декод одного чанка (payload без u32 len-префикса). Общая для
// DecodeFile и проигрывателя (ReplayPlayer): один код — один
// контракт, расхождений толкований формата быть не может.
// file_version — версия из заголовка файла (1: чанк кончается на
// render_delta; 2: дальше идёт §12 решений).
inline bool DecodeTickPayload(const uint8_t *payload, size_t len,
                              ReplayTick &t, uint32_t tick_idx,
                              size_t have, std::string &err,
                              uint16_t file_version = kVersion) {
  detail::Reader r(payload, len);
  t.tick_no = r.U32();
  t.game_time = r.F32();
  t.dota_time = r.F32();
  t.game_state = r.I32();
  t.is_daytime = r.U8();
  t.game_paused = r.U8();
  t.input_captured = r.U8();
  (void)r.U8(); // pad
  t.time_of_day = r.F32();
  t.local_hero = r.U64();
  t.local_player_id = r.I32();
  t.next_handle_seq = r.U64();
  for (float &v : t.glyph_cd)
    v = r.F32();
  for (float &v : t.scan_cd)
    v = r.F32();
  for (int32_t &v : t.scan_charges)
    v = r.I32();
  t.cursor_screen[0] = r.F32();
  t.cursor_screen[1] = r.F32();
  r.F32x3(t.cursor_world);
  t.under_cursor = r.U64();
  t.down_vk = 0;
  for (int m = 0; m < 3; ++m) {
    const uint32_t count = r.U32();
    if (!r.ok)
      break;
    if (count > 64) {
      err = "tick " + std::to_string(t.tick_no) + ": input map too large";
      return false;
    }
    for (uint32_t i = 0; i < count; ++i) {
      const uint32_t vk = r.U32();
      const uint8_t v = r.U8();
      if (m == 0 && i == 0 && v != 0)
        t.down_vk = vk;
    }
  }
  r.F32x3(t.cam_pos);
  r.F32x3(t.cam_angles);
  t.cam_distance = r.F32();
  t.cam_fov = r.F32();
  // §4: юниты.
  uint32_t nu = 0;
  if (!GetCount(r, nu))
    return false;
  t.units.resize(nu);
  for (uint32_t i = 0; i < nu && r.ok; ++i)
    DecodeUnit(r, t.units[i]);
  // §5: действия.
  uint32_t na = 0;
  if (!GetCount(r, na))
    return false;
  t.actions.resize(na);
  for (uint32_t i = 0; i < na && r.ok; ++i)
    DecodeAction(r, t.actions[i]);
  // §6: баффы.
  uint32_t nb = 0;
  if (!GetCount(r, nb))
    return false;
  t.buffs.resize(nb);
  for (uint32_t i = 0; i < nb && r.ok; ++i)
    DecodeBuff(r, t.buffs[i]);
  // §7: schema-поля.
  uint32_t ns = 0;
  if (!GetCount(r, ns))
    return false;
  t.schema_fields.resize(ns);
  for (uint32_t i = 0; i < ns && r.ok; ++i) {
    t.schema_fields[i].target = r.U64();
    t.schema_fields[i].key = r.U32();
    if (!GetBytes(r, t.schema_fields[i].bytes))
      break;
  }
  // §8: массивы мира.
  const auto get_tree = [&r](ReplayTree &e) {
    e.id = r.U64();
    e.tree_id = r.U32();
    r.F32x3(e.pos);
    e.is_alive = r.U8();
    e.is_temp = r.U8();
  };
  uint32_t n = 0;
  if (!GetCount(r, n))
    return false;
  t.trees.resize(n);
  for (uint32_t i = 0; i < n && r.ok; ++i)
    get_tree(t.trees[i]);
  if (!GetCount(r, n))
    return false;
  t.runes.resize(n);
  for (uint32_t i = 0; i < n && r.ok; ++i) {
    t.runes[i].id = r.U64();
    t.runes[i].type = r.I32();
    r.F32x3(t.runes[i].pos);
    t.runes[i].spawn_time = r.F32();
  }
  if (!GetCount(r, n))
    return false;
  t.phys_items.resize(n);
  for (uint32_t i = 0; i < n && r.ok; ++i) {
    t.phys_items[i].id = r.U64();
    t.phys_items[i].item = r.U64();
    t.phys_items[i].item_hash = r.U32();
    r.F32x3(t.phys_items[i].pos);
    t.phys_items[i].spawn_time = r.F32();
  }
  if (!GetCount(r, n))
    return false;
  t.thinkers.resize(n);
  for (uint32_t i = 0; i < n && r.ok; ++i) {
    t.thinkers[i].id = r.U64();
    t.thinkers[i].caster = r.U64();
    t.thinkers[i].ability = r.U64();
    t.thinkers[i].modifier_hash = r.U32();
    r.F32x3(t.thinkers[i].pos);
    t.thinkers[i].radius = r.F32();
    t.thinkers[i].create_time = r.F32();
    t.thinkers[i].expire_time = r.F32();
  }
  if (!GetCount(r, n))
    return false;
  t.wards.resize(n);
  for (uint32_t i = 0; i < n && r.ok; ++i) {
    t.wards[i].id = r.U64();
    t.wards[i].owner = r.U64();
    t.wards[i].team = r.U8();
    r.F32x3(t.wards[i].pos);
    t.wards[i].is_sentry = r.U8();
    t.wards[i].vision_range = r.F32();
    t.wards[i].spawn_time = r.F32();
    t.wards[i].expire_time = r.F32();
  }
  const auto get_track = [&r](ReplayTrackProj &e) {
    e.source = r.U64();
    e.target = r.U64();
    e.ability = r.U64();
    r.F32x3(e.pos);
    r.F32x3(e.target_pos);
    e.speed = r.F32();
    e.dodgeable = r.U8();
    e.is_attack = r.U8();
    e.handle_id = r.U32();
  };
  if (!GetCount(r, n))
    return false;
  t.track_projs.resize(n);
  for (uint32_t i = 0; i < n && r.ok; ++i)
    get_track(t.track_projs[i]);
  if (!GetCount(r, n))
    return false;
  t.linear_projs.resize(n);
  for (uint32_t i = 0; i < n && r.ok; ++i) {
    t.linear_projs[i].source = r.U64();
    t.linear_projs[i].ability = r.U64();
    r.F32x3(t.linear_projs[i].origin);
    r.F32x3(t.linear_projs[i].velocity);
    t.linear_projs[i].max_dist = r.F32();
    t.linear_projs[i].max_speed = r.F32();
    t.linear_projs[i].fow_radius = r.F32();
    t.linear_projs[i].handle_id = r.U32();
  }
  const auto get_attack = [&r](ReplayAttack &e) {
    e.source = r.U64();
    e.target = r.U64();
    r.F32x3(e.source_pos);
    r.F32x3(e.target_pos);
    e.start_time = r.F32();
    e.attack_point = r.F32();
    e.impact_time = r.F32();
    e.damage = r.F32();
    e.is_ranged = r.U8();
    e.is_crit = r.U8();
  };
  if (!GetCount(r, n))
    return false;
  t.attacks.resize(n);
  for (uint32_t i = 0; i < n && r.ok; ++i)
    get_attack(t.attacks[i]);
  if (!GetCount(r, n))
    return false;
  t.pending_track.resize(n);
  for (uint32_t i = 0; i < n && r.ok; ++i)
    get_track(t.pending_track[i]);
  if (!GetCount(r, n))
    return false;
  t.pending_attack.resize(n);
  for (uint32_t i = 0; i < n && r.ok; ++i)
    get_attack(t.pending_attack[i]);
  // §8: карты.
  if (!GetCount(r, n))
    return false;
  t.economies.resize(n);
  for (uint32_t i = 0; i < n && r.ok; ++i)
    DecodeEconomy(r, t.economies[i]);
  if (!GetCount(r, n))
    return false;
  t.identities.resize(n);
  for (uint32_t i = 0; i < n && r.ok; ++i) {
    t.identities[i].player_id = r.I32();
    t.identities[i].team = r.U8();
    t.identities[i].name_hash = r.U32();
    t.identities[i].xuid = r.U64();
    t.identities[i].userid = r.I32();
    t.identities[i].is_bot = r.U8();
    t.identities[i].is_hltv = r.U8();
    t.identities[i].has_identity = r.U8();
  }
  if (!GetCount(r, n))
    return false;
  t.team_stats.resize(n);
  for (uint32_t i = 0; i < n && r.ok; ++i) {
    t.team_stats[i].team = r.U8();
    t.team_stats[i].entity = r.U64();
    t.team_stats[i].valid = r.U8();
    t.team_stats[i].read_mask = r.U8();
    t.team_stats[i].score = r.I32();
    t.team_stats[i].hero_kills = r.I32();
    t.team_stats[i].tower_kills = r.I32();
    t.team_stats[i].barracks_kills = r.I32();
    t.team_stats[i].name_hash = r.U32();
  }
  if (!GetCount(r, n))
    return false;
  t.quickbuy.resize(n);
  for (uint32_t i = 0; i < n && r.ok; ++i) {
    t.quickbuy[i].player_id = r.I32();
    uint32_t m = 0;
    if (!GetCount(r, m))
      break;
    t.quickbuy[i].items.resize(m);
    for (uint32_t j = 0; j < m; ++j)
      t.quickbuy[i].items[j] = r.U32();
  }
  if (!GetCount(r, n))
    return false;
  t.item_costs.resize(n);
  for (uint32_t i = 0; i < n && r.ok; ++i) {
    t.item_costs[i].hash = r.U32();
    t.item_costs[i].cost = r.I32();
  }
  if (!GetCount(r, n))
    return false;
  t.item_stock.resize(n);
  for (uint32_t i = 0; i < n && r.ok; ++i) {
    t.item_stock[i].hash = r.U32();
    for (int32_t &v : t.item_stock[i].stock)
      v = r.I32();
  }
  if (!GetCount(r, n))
    return false;
  t.cvar_floats.resize(n);
  for (uint32_t i = 0; i < n && r.ok; ++i) {
    t.cvar_floats[i].hash = r.U32();
    t.cvar_floats[i].value = r.F32();
  }
  if (!GetCount(r, n))
    return false;
  t.cvar_ints.resize(n);
  for (uint32_t i = 0; i < n && r.ok; ++i) {
    t.cvar_ints[i].hash = r.U32();
    t.cvar_ints[i].value = r.I32();
  }
  if (!GetCount(r, n))
    return false;
  t.cvar_strs.resize(n);
  for (uint32_t i = 0; i < n && r.ok; ++i) {
    t.cvar_strs[i].hash = r.U32();
    if (!GetStr(r, t.cvar_strs[i].value))
      break;
  }
  if (!GetCount(r, n))
    return false;
  t.panels.resize(n);
  for (uint32_t i = 0; i < n && r.ok; ++i) {
    t.panels[i].hash = r.U32();
    t.panels[i].rect[0] = r.F32();
    t.panels[i].rect[1] = r.F32();
    t.panels[i].rect[2] = r.F32();
    t.panels[i].rect[3] = r.F32();
  }
  if (!GetCount(r, n))
    return false;
  t.panel_visible.resize(n);
  for (uint32_t i = 0; i < n && r.ok; ++i) {
    t.panel_visible[i].hash = r.U32();
    t.panel_visible[i].visible = r.U8();
  }
  // §9: события тика.
  if (!GetCount(r, n))
    return false;
  t.chat.resize(n);
  for (uint32_t i = 0; i < n && r.ok; ++i)
    DecodeChat(r, t.chat[i]);
  if (!GetCount(r, n))
    return false;
  t.overhead.resize(n);
  for (uint32_t i = 0; i < n && r.ok; ++i) {
    t.overhead[i].unit = r.U64();
    t.overhead[i].alert = r.U32();
    t.overhead[i].value = r.I32();
  }
  if (!GetCount(r, n))
    return false;
  t.text_ev.resize(n);
  for (uint32_t i = 0; i < n && r.ok; ++i) {
    t.text_ev[i].codepoint = r.U32();
    t.text_ev[i].vk = r.U16();
  }
  if (!GetCount(r, n))
    return false;
  t.game_ev.resize(n);
  for (uint32_t i = 0; i < n && r.ok; ++i) {
    t.game_ev[i].name = r.U32();
    t.game_ev[i].entity = r.U64();
    t.game_ev[i].n = r.I32();
    t.game_ev[i].f = r.F32();
  }
  if (!GetCount(r, n))
    return false;
  t.gameex.resize(n);
  for (uint32_t i = 0; i < n && r.ok; ++i)
    DecodeGameEx(r, t.gameex[i]);
  if (!GetCount(r, n))
    return false;
  t.gestures.resize(n);
  for (uint32_t i = 0; i < n && r.ok; ++i) {
    t.gestures[i].unit = r.U64();
    t.gestures[i].activity = r.I32();
    t.gestures[i].rate = r.F32();
  }
  if (!GetU64Vec(r, t.spawned) || !GetU64Vec(r, t.dying))
    return false;
  // §10: Рошан + tps + camps.
  t.roshan.is_alive = r.U8();
  t.roshan.hp = r.F32();
  r.F32x3(t.roshan.pos);
  t.roshan.loc = r.U8();
  t.roshan.respawn_min = r.F32();
  t.roshan.respawn_max = r.F32();
  if (!GetCount(r, n))
    return false;
  t.tps.resize(n);
  for (uint32_t i = 0; i < n && r.ok; ++i) {
    t.tps[i].hero = r.U64();
    r.F32x3(t.tps[i].start_pos);
    r.F32x3(t.tps[i].end_pos);
    t.tps[i].color[0] = r.U8();
    t.tps[i].color[1] = r.U8();
    t.tps[i].color[2] = r.U8();
    t.tps[i].color[3] = r.U8();
    t.tps[i].end_time = r.F32();
  }
  if (!GetCount(r, n))
    return false;
  t.camps.resize(n);
  for (uint32_t i = 0; i < n && r.ok; ++i) {
    t.camps[i].id = r.U32();
    t.camps[i].tier = r.U8();
    r.F32x3(t.camps[i].pos);
    t.camps[i].stacked = r.U8();
  }
  const uint32_t order_count = r.U32();
  if (!r.ok || order_count > 4096) {
    err = "tick " + std::to_string(t.tick_no) + ": bad order count";
    return false;
  }
  t.orders.reserve(order_count);
  for (uint32_t i = 0; i < order_count; ++i) {
    ReplayOrder e;
    e.order = r.U32();
    e.issuer = r.U64();
    e.target_unit = r.U64();
    r.F32x3(e.target_pos);
    e.ability = r.U64();
    e.queue = r.U8();
    e.show_effects = r.U8();
    e.execute_fast = r.U8();
    e.is_from_script = r.U8();
    r.F32x3(e.vector_direction);
    e.int_param = r.I32();
    t.orders.push_back(e);
  }
  t.render_delta = r.U64();
  // §12 (v2): журнал решений; в v1 чанк здесь заканчивается.
  t.decisions.clear();
  if (file_version >= 2) {
    if (!GetCount(r, n))
      return false;
    t.decisions.resize(n);
    for (uint32_t i = 0; i < n && r.ok; ++i) {
      t.decisions[i].tick = r.U32();
      t.decisions[i].game_time = r.F32();
      t.decisions[i].category = r.U8();
      t.decisions[i].channel_mask = r.U8();
      t.decisions[i].priority = r.U16();
      t.decisions[i].tag_hash = r.U32();
      t.decisions[i].actor = r.U64();
      r.F32x3(t.decisions[i].pos);
      t.decisions[i].chain_id = r.U64();
    }
  }
  if (!r.ok) {
    err = "truncated at tick " + std::to_string(t.tick_no) + " (need " +
          std::to_string(len) + " bytes, have " +
          std::to_string(have) + ")";
    return false;
  }
  SortReplayTick(t);
  return true;
}
// Чтение файла; false + текст причины (без крэша на битых данных).
inline bool DecodeFile(const std::vector<uint8_t> &bytes, ReplayFile &out,
                       std::string &err) {
  using namespace detail;
  out = ReplayFile{};
  err.clear();
  if (bytes.size() < kHeaderSize) {
    err = "truncated header (need " + std::to_string(kHeaderSize) + " bytes, have " +
          std::to_string(bytes.size()) + ")";
    return false;
  }
  Reader h(bytes.data(), kHeaderSize);
  uint8_t magic[4] = {h.U8(), h.U8(), h.U8(), h.U8()};
  if (magic[0] != static_cast<uint8_t>(kMagic[0]) ||
      magic[1] != static_cast<uint8_t>(kMagic[1]) ||
      magic[2] != static_cast<uint8_t>(kMagic[2]) ||
      magic[3] != static_cast<uint8_t>(kMagic[3])) {
    err = "not a replay file";
    return false;
  }
  const uint16_t version = h.U16();
  if (version != 1 && version != kVersion) {
    err = "unsupported replay version " + std::to_string(version) +
          " (expected " + std::to_string(kVersion) + ")";
    return false;
  }
  const uint16_t flags = h.U16();
  if (flags != 0) {
    err = "unsupported replay flags " + std::to_string(flags) + " (expected 0)";
    return false;
  }
  const uint32_t tick_count = h.U32();
  (void)h.U32(); // tick_rate_hz: информация, не часы replay
  char name[kMaxPluginName + 1] = {};
  for (size_t i = 0; i < kMaxPluginName; ++i)
    name[i] = static_cast<char>(h.U8());
  name[kMaxPluginName] = '\0';
  out.plugin_name = name;
  (void)h.U32(); // reserved: толерантность вперёд
  size_t off = kHeaderSize;
  for (uint32_t tick_idx = 0; tick_idx < tick_count; ++tick_idx) {
    if (bytes.size() - off < 4) {
      err = "truncated at tick " + std::to_string(tick_idx) + " (need 4 bytes, have " +
            std::to_string(bytes.size() - off) + ")";
      return false;
    }
    uint32_t len = 0;
    for (int i = 0; i < 4; ++i)
      len |= static_cast<uint32_t>(bytes[off + i]) << (8 * i);
    off += 4;
    if (bytes.size() - off < len) {
      err = "truncated at tick " + std::to_string(tick_idx) + " (need " +
            std::to_string(len) + " bytes, have " +
            std::to_string(bytes.size() - off) + ")";
      return false;
    }
    ReplayTick t;
    if (!DecodeTickPayload(bytes.data() + off, len, t, tick_idx,
                           bytes.size() - off, err, version))
      return false;
    out.ticks.push_back(std::move(t));
    off += len;
  }
  if (out.ticks.size() != tick_count) {
    err = "truncated at tick " + std::to_string(out.ticks.size()) +
          " (header declares " + std::to_string(tick_count) + ")";
    return false;
  }
  return true;
}

// Сравнение выходов: пусто = совпали; иначе первый расходящийся тик/ордер/поле.
inline std::string CompareOutputs(const std::vector<ReplayTick> &want,
                                  const std::vector<ReplayTick> &got) {
  if (want.size() != got.size())
    return "tick count differs: file has " + std::to_string(want.size()) +
           ", run has " + std::to_string(got.size());
  for (size_t n = 0; n < want.size(); ++n) {
    const ReplayTick &a = want[n];
    const ReplayTick &b = got[n];
    if (a.tick_no != b.tick_no)
      return "tick " + std::to_string(n) + ": tick_no differs (file " +
             std::to_string(a.tick_no) + ", run " + std::to_string(b.tick_no) +
             ")";
    if (a.orders.size() != b.orders.size())
      return "tick " + std::to_string(a.tick_no) + ": order count differs" +
             " (file " + std::to_string(a.orders.size()) + ", run " +
             std::to_string(b.orders.size()) + ")";
    for (size_t i = 0; i < a.orders.size(); ++i) {
      const ReplayOrder &x = a.orders[i];
      const ReplayOrder &y = b.orders[i];
      const char *field = nullptr;
      if (x.order != y.order)
        field = "order";
      else if (x.issuer != y.issuer)
        field = "issuer";
      else if (x.target_unit != y.target_unit)
        field = "target";
      else if (x.target_pos[0] != y.target_pos[0] ||
               x.target_pos[1] != y.target_pos[1] ||
               x.target_pos[2] != y.target_pos[2])
        field = "target_pos";
      else if (x.ability != y.ability)
        field = "ability";
      else if (x.queue != y.queue || x.show_effects != y.show_effects ||
               x.execute_fast != y.execute_fast ||
               x.is_from_script != y.is_from_script)
        field = "flags";
      else if (x.vector_direction[0] != y.vector_direction[0] ||
               x.vector_direction[1] != y.vector_direction[1] ||
               x.vector_direction[2] != y.vector_direction[2])
        field = "vector_direction";
      else if (x.int_param != y.int_param)
        field = "int_param";
      if (field != nullptr)
        return "tick " + std::to_string(a.tick_no) + " order " +
               std::to_string(i) + " field '" + field + "' differs";
    }
    if (a.render_delta != b.render_delta)
      return "tick " + std::to_string(a.tick_no) +
             ": render_delta differs (file " + std::to_string(a.render_delta) +
             ", run " + std::to_string(b.render_delta) + ")";
  }
  return "";
}

// ---- Проигрыватель / time-travel -------------------------------------------
// SAM-214 [В4-2]: перемотка к тику N, шаг назад/вперёд, состояние мира тика,
// «почему принято решение» (цепочки §12) и diff прогонов. Только std, без
// диска и хоста: вход — байты файла. Инвариант: Load сбрасывает позицию
// на первый тик; Seek/Step за границами позицию не меняют.
class ReplayPlayer {
public:
  ReplayPlayer() = default;

  bool Load(const std::vector<uint8_t> &bytes, std::string &err) {
    ReplayFile f;
    if (!DecodeFile(bytes, f, err))
      return false;
    file_ = std::move(f);
    idx_ = 0;
    return true;
  }

  size_t TickCount() const { return file_.ticks.size(); }
  size_t Index() const { return idx_; }
  const std::string &PluginName() const { return file_.plugin_name; }

  const ReplayTick *Current() const {
    return idx_ < file_.ticks.size() ? &file_.ticks[idx_] : nullptr;
  }

  // Перемотка к первому тику с номером tick_no; false — такого тика нет.
  bool SeekToTick(uint32_t tick_no) {
    for (size_t i = 0; i < file_.ticks.size(); ++i) {
      if (file_.ticks[i].tick_no == tick_no) {
        idx_ = i;
        return true;
      }
    }
    return false;
  }

  bool StepForward() {
    if (idx_ + 1 >= file_.ticks.size())
      return false;
    ++idx_;
    return true;
  }

  bool StepBack() {
    if (idx_ == 0)
      return false;
    --idx_;
    return true;
  }

  // Ненулевые chain_id решений текущего тика, по возрастанию.
  std::vector<uint64_t> CurrentChains() const {
    std::vector<uint64_t> out;
    const ReplayTick *t = Current();
    if (t == nullptr)
      return out;
    for (const ReplayDecision &d : t->decisions) {
      if (d.chain_id != 0)
        out.push_back(d.chain_id);
    }
    std::sort(out.begin(), out.end());
    out.erase(std::unique(out.begin(), out.end()), out.end());
    return out;
  }

  // Решения текущего тика с этим chain_id (копии, в каноническом порядке
  // тика — см. SortReplayTick, не oldest-first).
  std::vector<ReplayDecision> CurrentDecisions(uint64_t chain_id) const {
    std::vector<ReplayDecision> out;
    const ReplayTick *t = Current();
    if (t == nullptr || chain_id == 0)
      return out;
    for (const ReplayDecision &d : t->decisions) {
      if (d.chain_id == chain_id)
        out.push_back(d);
    }
    return out;
  }

  // «Почему принято решение»: записи цепочки + ордера того же тика
  // (ордера chain_id не несут — связка идёт через журнал решений,
  // конвенция A-19; пустая строка — цепочки нет в текущем тике).
  std::string Explain(uint64_t chain_id) const {
    const ReplayTick *t = Current();
    if (t == nullptr || chain_id == 0)
      return "";
    const std::vector<ReplayDecision> ds = CurrentDecisions(chain_id);
    if (ds.empty())
      return "";
    std::string s = "tick " + std::to_string(t->tick_no) + " chain " +
                    std::to_string(chain_id) + ": " +
                    std::to_string(ds.size()) + " decision(s)";
    for (const ReplayDecision &d : ds) {
      s += " [cat=" + std::to_string(d.category) +
           " tag=" + std::to_string(d.tag_hash) +
           " prio=" + std::to_string(d.priority) +
           " actor=" + std::to_string(d.actor) + "]";
    }
    s += " -> " + std::to_string(t->orders.size()) + " order(s)";
    for (const ReplayOrder &o : t->orders) {
      s += " [order=" + std::to_string(o.order) +
           " issuer=" + std::to_string(o.issuer) +
           " target=" + std::to_string(o.target_unit) + "]";
    }
    return s;
  }

  // Diff двух прогонов по тикам (до/после правки): пусто — ордера совпали,
  // иначе первый расходящийся тик/ордер/поле; err — ошибка чтения файлов.
  static std::string DiffRuns(const std::vector<uint8_t> &a_bytes,
                              const std::vector<uint8_t> &b_bytes,
                              std::string &err) {
    ReplayFile a;
    if (!DecodeFile(a_bytes, a, err))
      return "left: " + err;
    ReplayFile b;
    if (!DecodeFile(b_bytes, b, err))
      return "right: " + err;
    err.clear();
    return CompareOutputs(a.ticks, b.ticks);
  }

private:
  ReplayFile file_;
  size_t idx_ = 0;
};

// ---- Рекордер ---------------------------------------------------------------
class Recorder {
public:
  Recorder();
  ~Recorder();
  Recorder(const Recorder &) = delete;
  Recorder &operator=(const Recorder &) = delete;

  bool Start(std::string path, std::string plugin, uint64_t max_bytes);
  void NoteOrder(uint32_t tick_no, const ReplayOrder &order);
  void NoteTickBoundary(const ReplayTick &meta);
  void Stop();
  bool IsRecording() const { return recording_.load(std::memory_order_acquire); }
  uint32_t sealed_ticks() const;
  bool limit_hit() const;
  std::string last_error() const;
  std::string path() const {
    std::lock_guard<std::mutex> lock(mtx_);
    return path_;
  }

private:
  void WriterLoop();
  void SealPendingLocked();

  mutable std::mutex mtx_;
  std::condition_variable cv_;
  std::atomic<bool> recording_{false};
  std::string path_;
  std::ofstream out_;
  std::deque<std::vector<uint8_t>> queue_;
  ReplayTick pending_;
  bool have_pending_ = false;
  uint32_t sealed_ = 0; // чанков передано писателю
  uint32_t written_chunks_ = 0; // чанков реально на диске (ими патчится заголовок)
  uint64_t written_ = 0;
  uint64_t max_bytes_ = kDefaultMaxBytes;
  bool limit_hit_ = false;
  std::string last_error_;
  std::thread writer_;
  bool stop_thread_ = false;
};

} // namespace fentanyl::replay