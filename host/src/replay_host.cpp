// SAM-123 [R11]: привязка replay-рекордера к хосту.
// Собирает ReplayTick из g_Runtime/g_Mock в конце FentanylTick и ордера
// из Order_Submit. Локи берутся по очереди (сначала g_Runtime, потом
// g_Mock, без вложенности), чтобы не инвертировать порядок MockSetInput
// (g_Mock -> g_Runtime). Всё, что тяжелее копирования полей, делает
// фоновый поток Recorder.

#include "host_core.hpp"
#include "replay.hpp"
#include "schema_bridge_internal.hpp"

#include <algorithm>
#include <cstdio>
#include <mutex>
#include <vector>

namespace host {
namespace {

fentanyl::replay::Recorder g_ReplayRecorder;
std::mutex g_ReplayMetaMtx;
std::string g_ReplayPlugin;
std::string g_ReplayPath;
uint64_t g_ReplayLastRenderCalls = 0;
// SAM-214 [В4-2] §12: слив журнала решений (FlightRecorder, chain_id) в тик.
// Окно (last, cur]: записи старых тиков уже слиты, будущих быть не должно.
// Кап на тик — чанки остаются малыми (дешёвый игровой поток, см. replay.cpp);
// переполнение капа ждёт в spill и уходит в следующий тик, а не режется.
uint32_t g_ReplayLastDecisionTick = 0;
inline constexpr size_t kMaxDecisionsPerTick = 256;
// Остаток переполнения прошлого тика (старейшие впереди); под g_ReplayMetaMtx.
std::vector<fentanyl::replay::ReplayDecision> g_DecisionSpill;
// Буфер слива кольца (96 КБ): thread-local, не стек тика и не аллокация.
thread_local dota::FlightRecordEntry t_Recent[2048];

} // namespace

bool ReplayStartRecording(const std::string &path, const std::string &plugin,
                          uint64_t max_bytes) {
  if (path.empty() || plugin.empty())
    return false;
  std::lock_guard<std::mutex> lock(g_ReplayMetaMtx);
  if (g_ReplayRecorder.IsRecording())
    return false;
  const uint64_t cap =
      max_bytes != 0 ? max_bytes : fentanyl::replay::kDefaultMaxBytes;
  if (!g_ReplayRecorder.Start(path, plugin, cap))
    return false;
  g_ReplayPlugin = plugin;
  g_ReplayPath = path;
  g_ReplayLastRenderCalls = GetRenderCallCount();
  // Записи кольца до старта — не наши (матч уже идёт): окно слива
  // начинается с текущего тика, иначе первый чанк вберёт чужой хвост.
  {
    std::lock_guard<std::recursive_mutex> rlock(g_Runtime.mtx);
    g_ReplayLastDecisionTick = g_Runtime.tick_count;
  }
  return true;
}

void ReplayStopRecording() {
  std::string path;
  {
    std::lock_guard<std::mutex> lock(g_ReplayMetaMtx);
    g_ReplayRecorder.Stop();
    path = g_ReplayPath;
  }
  // SAM-178 (plan_v3 K-16): the core journal rides along with the match
  // recording as a `<path>.journal` sidecar (one text line per event).
  // Best-effort: a failed sidecar never fails the stop itself.
  if (!path.empty()) {
    CoreEventRecord snap[CoreJournal::kCap];
    const size_t n = HostJournal().Snapshot(snap, CoreJournal::kCap);
    const std::string sidecar = path + ".journal";
    std::FILE *f = std::fopen(sidecar.c_str(), "wb");
    if (!f) {
      OutputDebugStringA("[Fentanyl] corejournal sidecar write failed\n");
      return;
    }
    std::fprintf(f, "# fentanyl-corejournal v1 count=%zu\n", n);
    for (size_t i = 0; i < n; ++i) {
      const CoreEventRecord &r = snap[i];
      std::fprintf(f, "%llu %u %u %llu %u %llu\n",
                   static_cast<unsigned long long>(r.seq), r.tick,
                   static_cast<unsigned>(r.kind),
                   static_cast<unsigned long long>(r.plugin_hash), r.code,
                   static_cast<unsigned long long>(r.duration_us));
    }
    std::fclose(f);
  }
}

bool ReplayIsRecording() { return g_ReplayRecorder.IsRecording(); }

uint32_t ReplayTicksWritten() { return g_ReplayRecorder.sealed_ticks(); }

std::string ReplayLastError() { return g_ReplayRecorder.last_error(); }

std::string ReplayActivePlugin() {
  std::lock_guard<std::mutex> lock(g_ReplayMetaMtx);
  return g_ReplayPlugin;
}

std::string ReplayActivePath() {
  std::lock_guard<std::mutex> lock(g_ReplayMetaMtx);
  return g_ReplayPath;
}

void ReplayOnTickEnd(uint32_t tick_no) {
  if (!g_ReplayRecorder.IsRecording())
    return;
  fentanyl::replay::ReplayTick meta{};
  meta.tick_no = tick_no;
  {
    std::lock_guard<std::recursive_mutex> rlock(g_Runtime.mtx);
    meta.game_time = g_Runtime.game_time;
    meta.dota_time = g_Runtime.dota_time;
    meta.game_state = static_cast<int32_t>(g_Runtime.game_state);
    meta.is_daytime = g_Runtime.is_daytime ? 1 : 0;
    meta.time_of_day = g_Runtime.time_of_day;
    meta.local_hero = g_Runtime.local_hero.raw;
    meta.local_player_id = g_Runtime.local_player_id;
    for (size_t i = 0; i < 15; ++i) {
      meta.glyph_cd[i] = g_Runtime.glyph_cd[i];
      meta.scan_cd[i] = g_Runtime.scan_cd[i];
      meta.scan_charges[i] = g_Runtime.scan_charges[i];
    }
  }
  {
    std::lock_guard<std::mutex> mlock(g_Mock.mtx);
    meta.game_paused = g_Mock.game_paused ? 1 : 0;
    meta.input_captured = g_Mock.input_captured ? 1 : 0;
    if (g_Mock.enabled)
      meta.is_daytime = g_Mock.is_daytime ? 1 : 0;
    meta.next_handle_seq = g_Mock.next_handle_seq;
    meta.cursor_screen[0] = g_Mock.input.cursor_screen.x;
    meta.cursor_screen[1] = g_Mock.input.cursor_screen.y;
    meta.cursor_world[0] = g_Mock.input.cursor_world.x;
    meta.cursor_world[1] = g_Mock.input.cursor_world.y;
    meta.cursor_world[2] = g_Mock.input.cursor_world.z;
    meta.under_cursor = g_Mock.input.under_cursor.raw;
    uint32_t vk = 0;
    for (const auto &[code, down] : g_Mock.input.keys_down) {
      if (down && (vk == 0 || code < vk))
        vk = code;
    }
    meta.down_vk = vk;
    meta.cam_pos[0] = g_Mock.camera.pos.x;
    meta.cam_pos[1] = g_Mock.camera.pos.y;
    meta.cam_pos[2] = g_Mock.camera.pos.z;
    meta.cam_angles[0] = g_Mock.camera.angles.pitch;
    meta.cam_angles[1] = g_Mock.camera.angles.yaw;
    meta.cam_angles[2] = g_Mock.camera.angles.roll;
    meta.cam_distance = g_Mock.camera.distance;
    meta.cam_fov = g_Mock.camera.fov;
  }
  {
    std::lock_guard<std::mutex> lock(g_ReplayMetaMtx);
    const uint64_t cur = GetRenderCallCount();
    meta.render_delta =
        cur >= g_ReplayLastRenderCalls ? cur - g_ReplayLastRenderCalls : 0;
    g_ReplayLastRenderCalls = cur;
    // SAM-214 §12: новые записи FlightRecorder этого тика (oldest-first,
    // канон — SortReplayTick в NoteTickBoundary). Верб только читает кольцо.
    // Кольцо хоста глобальное (все плагины сразу — поля plugin в записи
    // нет), поэтому §12 в файле host-wide, без разбивки по плагинам.
    const size_t n = host_impl::Recorder_GetRecent(t_Recent, 2048);
    std::vector<fentanyl::replay::ReplayDecision> fresh;
    for (size_t i = 0; i < n; ++i) {
      const dota::FlightRecordEntry &e = t_Recent[i];
      if (e.tick <= g_ReplayLastDecisionTick || e.tick > tick_no)
        continue;
      fentanyl::replay::ReplayDecision d{};
      d.tick = e.tick;
      d.game_time = e.game_time;
      d.category = e.category;
      d.channel_mask = e.channel_mask;
      d.priority = e.priority;
      d.tag_hash = e.tag_hash;
      d.actor = e.actor.raw;
      d.pos[0] = e.pos.x;
      d.pos[1] = e.pos.y;
      d.pos[2] = e.pos.z;
      d.chain_id = e.chain_id;
      fresh.push_back(d);
    }
    g_ReplayLastDecisionTick = tick_no;
    // Spill прошлого тика старше — впереди; в тик первые 256, остаток ждёт.
    const size_t take_spill =
        (std::min)(g_DecisionSpill.size(), kMaxDecisionsPerTick);
    meta.decisions.insert(meta.decisions.end(), g_DecisionSpill.begin(),
                          g_DecisionSpill.begin() + take_spill);
    g_DecisionSpill.erase(g_DecisionSpill.begin(),
                          g_DecisionSpill.begin() + take_spill);
    const size_t room = kMaxDecisionsPerTick - meta.decisions.size();
    const size_t take_fresh = (std::min)(fresh.size(), room);
    meta.decisions.insert(meta.decisions.end(), fresh.begin(),
                          fresh.begin() + take_fresh);
    g_DecisionSpill.insert(g_DecisionSpill.end(), fresh.begin() + take_fresh,
                           fresh.end());
  }
  g_ReplayRecorder.NoteTickBoundary(meta);
}

void ReplayNoteOrder(const dota::OrderEvent &order) {
  if (!g_ReplayRecorder.IsRecording())
    return;
  uint32_t tick = 0;
  {
    std::lock_guard<std::recursive_mutex> rlock(g_Runtime.mtx);
    tick = g_Runtime.tick_count;
  }
  fentanyl::replay::ReplayOrder r{};
  r.order = static_cast<uint32_t>(order.order);
  r.issuer = order.issuer.raw;
  r.target_unit = order.target_unit.raw;
  r.target_pos[0] = order.target_pos.x;
  r.target_pos[1] = order.target_pos.y;
  r.target_pos[2] = order.target_pos.z;
  r.ability = order.ability.raw;
  r.queue = order.queue ? 1 : 0;
  r.show_effects = order.show_effects ? 1 : 0;
  r.execute_fast = order.execute_fast ? 1 : 0;
  r.is_from_script = order.is_from_script ? 1 : 0;
  r.vector_direction[0] = order.vector_direction.x;
  r.vector_direction[1] = order.vector_direction.y;
  r.vector_direction[2] = order.vector_direction.z;
  r.int_param = order.int_param;
  g_ReplayRecorder.NoteOrder(tick, r);
}

} // namespace host
