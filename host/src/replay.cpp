// SAM-123 [R11]: асинхронный рекордер replay. Игровой поток только
// сериализует чанк в память (доли миллисекунды) и кладёт в очередь;
// пишет на диск фоновый поток. Лимит размера останавливает запись сам.

#include "replay.hpp"

namespace fentanyl::replay {

Recorder::Recorder() = default;

Recorder::~Recorder() { Stop(); }

bool Recorder::Start(std::string path, std::string plugin, uint64_t max_bytes) {
  std::lock_guard<std::mutex> lock(mtx_);
  if (recording_)
    return false;
  // Заголовок с tick_count=0; Stop() патчит реальное число.
  // NB: файл открывается сразу в out_: фоновый WriterLoop пишет только в
  // out_, локальный поток оставлял бы его закрытым и запись падала бы
  // с "write failed" на первом же чанке.
  out_.open(path, std::ios::binary | std::ios::trunc);
  if (!out_)
    return false;
  std::vector<uint8_t> head;
  EncodeHeader(head, plugin, 0);
  out_.write(reinterpret_cast<const char *>(head.data()),
             static_cast<std::streamsize>(head.size()));
  if (!out_) {
    out_.close();
    return false;
  }
  path_ = std::move(path);
  queue_.clear();
  pending_ = ReplayTick{};
  have_pending_ = false;
  sealed_ = 0;
  written_chunks_ = 0;
  written_ = kHeaderSize;
  max_bytes_ = max_bytes > kHeaderSize ? max_bytes : kHeaderSize;
  limit_hit_ = false;
  last_error_.clear();
  recording_ = true;
  stop_thread_ = false;
  writer_ = std::thread([this] { WriterLoop(); });
  return true;
}

void Recorder::NoteOrder(uint32_t tick_no, const ReplayOrder &order) {
  std::lock_guard<std::mutex> lock(mtx_);
  if (!recording_)
    return;
  if (!have_pending_ || pending_.tick_no != tick_no) {
    SealPendingLocked();
    pending_ = ReplayTick{};
    pending_.tick_no = tick_no;
    have_pending_ = true;
  }
  pending_.orders.push_back(order);
}

void Recorder::NoteTickBoundary(const ReplayTick &meta) {
  std::vector<uint8_t> chunk;
  {
    std::lock_guard<std::mutex> lock(mtx_);
    if (!recording_)
      return;
    if (have_pending_ && pending_.tick_no != meta.tick_no)
      SealPendingLocked();
    pending_.orders.insert(pending_.orders.end(), meta.orders.begin(),
                           meta.orders.end());
    ReplayTick sealed = pending_;
    sealed.tick_no = meta.tick_no;
    sealed.game_time = meta.game_time;
    sealed.dota_time = meta.dota_time;
    sealed.game_state = meta.game_state;
    sealed.is_daytime = meta.is_daytime;
    sealed.game_paused = meta.game_paused;
    sealed.input_captured = meta.input_captured;
    sealed.time_of_day = meta.time_of_day;
    sealed.local_hero = meta.local_hero;
    sealed.local_player_id = meta.local_player_id;
    sealed.next_handle_seq = meta.next_handle_seq;
    std::memcpy(sealed.glyph_cd, meta.glyph_cd, sizeof(sealed.glyph_cd));
    std::memcpy(sealed.scan_cd, meta.scan_cd, sizeof(sealed.scan_cd));
    std::memcpy(sealed.scan_charges, meta.scan_charges,
                sizeof(sealed.scan_charges));
    std::memcpy(sealed.cursor_screen, meta.cursor_screen,
                sizeof(sealed.cursor_screen));
    std::memcpy(sealed.cursor_world, meta.cursor_world,
                sizeof(sealed.cursor_world));
    sealed.under_cursor = meta.under_cursor;
    sealed.down_vk = meta.down_vk;
    std::memcpy(sealed.cam_pos, meta.cam_pos, sizeof(sealed.cam_pos));
    std::memcpy(sealed.cam_angles, meta.cam_angles, sizeof(sealed.cam_angles));
    sealed.cam_distance = meta.cam_distance;
    sealed.cam_fov = meta.cam_fov;
    sealed.render_delta = meta.render_delta;
    SortOrders(sealed.orders);
    have_pending_ = false;
    pending_ = ReplayTick{};
    chunk = EncodeChunk(sealed);
    ++sealed_;
    queue_.push_back(std::move(chunk));
  }
  cv_.notify_one();
}

void Recorder::SealPendingLocked() {
  if (!have_pending_)
    return;
  SortOrders(pending_.orders);
  queue_.push_back(EncodeChunk(pending_));
  ++sealed_;
  have_pending_ = false;
  pending_ = ReplayTick{};
}

void Recorder::Stop() {
  std::thread worker;
  std::string path;
  uint32_t chunks = 0;
  {
    std::lock_guard<std::mutex> lock(mtx_);
    if (!writer_.joinable())
      return;
    SealPendingLocked();
    recording_ = false;
    stop_thread_ = true;
    worker = std::move(writer_);
    path = path_;
  }
  cv_.notify_one();
  if (worker.joinable())
    worker.join();
  std::lock_guard<std::mutex> lock(mtx_);
  chunks = written_chunks_;
  // Патчим tick_count реальным числом чанков на диске (при сработке лимита
  // хвост отбрасывается, файл остаётся валидным).
  std::fstream f(path, std::ios::binary | std::ios::in | std::ios::out);
  if (f) {
    f.seekp(8, std::ios::beg);
    uint8_t n[4];
    for (int i = 0; i < 4; ++i)
      n[i] = static_cast<uint8_t>(chunks >> (8 * i));
    f.write(reinterpret_cast<const char *>(n), 4);
  }
  out_.flush();
  out_.close();
}

void Recorder::WriterLoop() {
  for (;;) {
    std::vector<uint8_t> chunk;
    {
      std::unique_lock<std::mutex> lock(mtx_);
      cv_.wait(lock, [this] { return stop_thread_ || !queue_.empty(); });
      if (queue_.empty()) {
        if (stop_thread_)
          return;
        continue;
      }
      chunk = std::move(queue_.front());
      queue_.pop_front();
    }
    if (written_ + chunk.size() > max_bytes_) {
      std::lock_guard<std::mutex> lock(mtx_);
      limit_hit_ = true;
      last_error_ = "size limit reached (" + std::to_string(max_bytes_) +
                    " bytes), recording stopped";
      // Сливаем очередь молча: файл остаётся валидным (чанк просто не влез).
      queue_.clear();
      // Останавливаем приём новых чанков, поток завершается на Stop().
      recording_ = false;
      return;
    }
    out_.write(reinterpret_cast<const char *>(chunk.data()),
               static_cast<std::streamsize>(chunk.size()));
    if (!out_) {
      std::lock_guard<std::mutex> lock(mtx_);
      last_error_ = "write failed, recording stopped";
      recording_ = false;
      queue_.clear();
      return;
    }
    written_ += chunk.size();
    {
      std::lock_guard<std::mutex> lock(mtx_);
      ++written_chunks_;
    }
  }
}

uint32_t Recorder::sealed_ticks() const {
  std::lock_guard<std::mutex> lock(mtx_);
  return written_chunks_;
}

bool Recorder::limit_hit() const {
  std::lock_guard<std::mutex> lock(mtx_);
  return limit_hit_;
}

std::string Recorder::last_error() const {
  std::lock_guard<std::mutex> lock(mtx_);
  return last_error_;
}

} // namespace fentanyl::replay
