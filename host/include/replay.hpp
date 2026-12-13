#pragma once
// SAM-123 [R11]: запись и воспроизведение входов плагина.
// Самодостаточный кодек формата `docs/sdk_v4_replay_format.md`, только std:
// включается и хостом, и тест-бинарником. Без WinAPI, без dota-заголовков —
// glue с ABI-структурами живёт в вызывающих TU (dllmain.cpp, тесты).
//
// Профиль R11: тик-мета (§1) + входы (§2) + камера (§3) + выходы (§11).
// Счётчики мировых секций (§4–§10) пишутся нулями, мир пересобирает сценарий;
// читатель отклоняет ненулевые счётчики понятной ошибкой (не крэшем).
// shortcut: полный дамп мировых секций — после учёта чтений колонок (ответ
// на вопрос 2 дизайна, §8); формат под это уже заложен версионированием.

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
inline constexpr uint16_t kVersion = 1;
inline constexpr uint32_t kTickRateHz = 30;
inline constexpr size_t kHeaderSize = 40;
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
  std::vector<ReplayOrder> orders; // канонический порядок (см. SortOrders)
  uint64_t render_delta = 0;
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
  std::sort(orders.begin(), orders.end(), [](const ReplayOrder &a,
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
    return a.int_param < b.int_param;
  });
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
  // Счётчик мировой секции R11: обязан быть 0 (мир даёт сценарий).
  bool ZeroSection(const char *what, std::string &err, uint32_t tick_no) {
    const uint32_t n = U32();
    if (!ok)
      return false;
    if (n != 0) {
      err = "tick " + std::to_string(tick_no) + ": section '" + what +
            "' has " + std::to_string(n) +
            " entries, R11 player supports scenario-only world (count 0)";
      ok = false;
      return false;
    }
    return true;
  }
};
} // namespace detail

// Сериализация одного тика (§1,§2,§3, нулевые §4–§10, §11).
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
  // §4–§9: нулевые счётчики (4 + 21 + 8 = 33 слова), затем §10: фиксированный
  // Рошан (26 байт) + tps + camps.
  for (int i = 0; i < 33; ++i)
    PutU32(o, 0);
  PutU8(o, 0); // roshan.is_alive
  PutF32(o, 0.0f); // roshan.hp
  const float zero3[3] = {0, 0, 0};
  PutF32x3(o, zero3); // roshan.pos
  PutU8(o, 0);        // roshan.loc
  PutF32(o, 0.0f);    // roshan.respawn_min
  PutF32(o, 0.0f);    // roshan.respawn_max
  PutU32(o, 0);       // tps
  PutU32(o, 0);       // camps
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
  if (version != kVersion) {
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
  for (uint32_t n = 0; n < tick_count; ++n) {
    if (bytes.size() - off < 4) {
      err = "truncated at tick " + std::to_string(n) + " (need 4 bytes, have " +
            std::to_string(bytes.size() - off) + ")";
      return false;
    }
    uint32_t len = 0;
    for (int i = 0; i < 4; ++i)
      len |= static_cast<uint32_t>(bytes[off + i]) << (8 * i);
    off += 4;
    if (bytes.size() - off < len) {
      err = "truncated at tick " + std::to_string(n) + " (need " +
            std::to_string(len) + " bytes, have " +
            std::to_string(bytes.size() - off) + ")";
      return false;
    }
    Reader r(bytes.data() + off, len);
    ReplayTick t;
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
    static const char *kWorldSections[33] = {
        "units",           "actions",          "buffs",
        "schema_fields",   "trees",            "runes",
        "physical_items",  "thinkers",         "wards",
        "tracking_projs",  "linear_projs",     "attacks",
        "pending_track",   "pending_attack",   "economies",
        "identities",      "team_stats",       "quickbuy",
        "item_costs",      "item_stock",       "cvar_floats",
        "cvar_ints",       "cvar_strings",     "panorama_panels",
        "panorama_visible", "chat",            "overhead",
        "text",            "game",             "gameex",
        "gesture",         "spawned",          "dying",
    };
    for (const char *s : kWorldSections) {
      if (!r.ZeroSection(s, err, t.tick_no))
        return false;
    }
    // §10 Рошан фиксированный.
    (void)r.U8();
    (void)r.F32();
    float drop[3] = {0, 0, 0};
    r.F32x3(drop);
    (void)r.U8();
    (void)r.F32();
    (void)r.F32();
    if (!r.ZeroSection("tps", err, t.tick_no))
      return false;
    if (!r.ZeroSection("camps", err, t.tick_no))
      return false;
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
    if (!r.ok) {
      err = "truncated at tick " + std::to_string(n) + " (need " +
            std::to_string(len) + " bytes, have " +
            std::to_string(bytes.size() - off) + ")";
      return false;
    }
    SortOrders(t.orders);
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