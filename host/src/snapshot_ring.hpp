#pragma once

// SAM-162 [plan v3 R-05 step 2]: кольцо версий снимка на кусках колонок
// с копированием при записи (COW).
//
// Модель из отчёта В0-1 (docs/snapshot_measurements.md §2): снимок — это
// колонки; версия снимка — таблица ссылок на куски; новая версия копирует
// только куски с изменившимися байтами. Рекомендованный размер куска — 4 КБ.
//
// Поколоночная нарезка (а не конкатенация всех колонок): каждая колонка —
// ровно один кусок ёмкостью max(4 КБ, bytes). Только так указатели
// SoAEntityView остаются валидными: колонка никогда не пересекает границу
// куска. Цена — таблица из 7 ссылок на версию (56 Б) вместо 24 Б
// конкатенации; байты COW за кластерный тик B совпадают с отчётом: 2 грязные
// колонки = 2 куска = 8192 Б, доля общих 5/7.
// shortcut: колонка больше 16 КБ копируется целиком, а не режется на куски
// 4–16 КБ, — иначе вид потерял бы непрерывность; нарезать — когда канон
// превысит 16 КБ на колонку (сейчас максимум 3720 Б).
//
// Потоки: публикует только игровой тик (один писатель), читатели закрепляют
// эпоху через Acquire/Release из любого потока. Вид и пин берутся только
// вместе через FillViewAndPin (иначе публикация между ними разводила бы вид
// и пин по разным версиям); все методы сериализуются внутренним мьютексом
// кольца (порядок: g_Ind.mtx -> мьютекс кольца; методы кольца других локов
// не берут, цикла нет).
//
// Счётчик ссылок куска — shared_ptr (ручной refs не нужен): кусок жив, пока
// его держит хоть одна версия в кольце или хоть один закреплённый пин.
// Версия сверх кольца N=8 живёт на пинах; «вечный читатель» виден только
// счётчиками Stats (pinned_epochs / oldest_pinned_age / eternal_pins),
// принудительного отъёма нет — так требует план R-05.
//
// Host-only: std::mutex/shared_ptr/deque/thread здесь можно (это хост,
// не COFF-плагин). Исключений не бросаем, аллокации — как везде в хосте.

#include "dota/types.hpp"
#include "fn/rand.hpp"

#include <array>
#include <atomic>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <deque>
#include <memory>
#include <mutex>
#include <thread>
#include <unordered_map>
#include <vector>

namespace host {

// Размер куска — из отчёта В0-1, §2 (4 КБ: столько же COW-байт за тик B, что
// и 8 КБ, вдвое меньше 16 КБ; таблица и фрагментация пренебрежимы).
inline constexpr size_t kSnapChunkBytes = 4096;
// Колонок в SoA-виде: handles, positions, healths, max_healths, manas,
// teams, flags — тот же порядок, что в dota::MeasureSnapshotColumns.
inline constexpr size_t kSnapColumns = 7;
// SAM-173: порядок обязан совпадать с dota::ColumnId (типизированные колонки
// строятся поверх этого же SoA-вида, per-cell тики — их достройка).
// Кросс-сверка порядка живёт в schema_bridge.cpp (один TU тянет
// dota/columns.hpp); сюда гигантский сгенерированный schema-трейт не тянем
// ради двух static_assert во всех TU кольца.
// Опубликованных версий в кольце. Пины сверх кольца держат версии живыми.
inline constexpr size_t kSnapRingCap = 8;
// R-05: закрепление дольше этого — «вечное», только счётчик в профиль.
inline constexpr uint64_t kSnapEternalPinTicks = 30;

// Один кусок: байты одной колонки одной (или нескольких, пока shared)
// версий. Делится через shared_ptr — это и есть счётчик ссылок.
struct SnapChunk {
  size_t bytes = 0; // валидных байт колонки
  size_t cap = 0;   // выделено: max(4 КБ, bytes)
  std::unique_ptr<uint8_t[]> data;
};

// Версия снимка: тик, число строк и таблица ссылок на куски колонок.
// col_tick[c] — тик последнего изменения колонки c (D-07 lite: COW решает
// по диффу байт, тик — метаданные для проверок и будущих ветвей W-01).
struct SnapVersion {
  uint64_t id = 0;
  uint32_t tick = 0;
  size_t rows = 0;
  std::array<std::shared_ptr<SnapChunk>, kSnapColumns> cols{};
  std::array<uint32_t, kSnapColumns> col_tick{};
  // Пины живут в SnapshotRing::pins_ (handle -> версия); счётчик здесь не нужен.
};

// Вход Publish: сырые байты колонок в порядке kSnapColumns.
struct SnapColumnBytes {
  const void* data = nullptr;
  size_t bytes = 0;
};

// Срез метрик для тестов/профиля/бенча (POD, торчит в хостовые экспорты).
struct SnapshotRingStatsData {
  uint64_t tick = 0;              // тик head-версии (0 — версий нет)
  uint64_t versions_published = 0;// всего Publish с последнего Reset
  uint64_t ring_used = 0;         // версий в кольце (<= kSnapRingCap)
  uint64_t chunks_live = 0;       // живых кусков (кольцо + пины)
  uint64_t chunk_bytes_live = 0;  // их суммарная ёмкость (cap)
  uint64_t head_version_bytes = 0;// сумма cap кусков head
  uint64_t head_shared_chunks = 0;// кусков head, разделяемых с предыдущей
  uint64_t head_total_chunks = 0; // ненулевых кусков head
  uint64_t pinned_epochs = 0;     // закреплённых эпох (Acquire без Release)
  uint64_t oldest_pinned_age = 0; // max(now - tick пина), тиков
  uint64_t eternal_pins = 0;      // пинов старше kSnapEternalPinTicks
  uint64_t acquire_miss_total = 0;// Acquire мимо тика (пинили head)
};

// Итог стресс-теста (POD для хостового экспорта).
struct SnapshotRingStressStats {
  uint64_t writer_ticks = 0;
  uint64_t reads = 0;
  uint64_t tears = 0;         // несоответствий байт (разорванных чтений)
  uint64_t leaked_bytes = 0;  // живых cap-байт после Reset (ожидается 0)
  uint64_t versions_live = 0; // версий после Reset (ожидается 0)
};

class SnapshotRing {
 public:
  SnapshotRing() = default;
  SnapshotRing(const SnapshotRing&) = delete;
  SnapshotRing& operator=(const SnapshotRing&) = delete;

  // Новая версия из staging-колонок. Чистые колонки (размер + memcmp
  // совпали) делят кусок с head, грязные копируются в новые куски.
  uint64_t Publish(uint32_t tick, size_t rows,
                   const SnapColumnBytes (&cols)[kSnapColumns]) {
    std::lock_guard<std::mutex> lock(mtx_);
    std::shared_ptr<SnapVersion> head =
        ring_.empty() ? nullptr : ring_.back();
    auto ver = std::make_shared<SnapVersion>();
    ver->id = ++next_version_;
    ver->tick = tick;
    ver->rows = rows;
    for (size_t c = 0; c < kSnapColumns; ++c) {
      const uint8_t* src = static_cast<const uint8_t*>(cols[c].data);
      const size_t n = (src == nullptr) ? 0 : cols[c].bytes;
      if (n == 0) {
        ver->cols[c] = nullptr; // пустая колонка — нулевой кусок, без фантомных 4 КБ
        ver->col_tick[c] = (head && !head->cols[c]) ? head->col_tick[c] : tick;
        continue;
      }
      const std::shared_ptr<SnapChunk>& hc = head ? head->cols[c] : nullptr;
      if (hc && hc->bytes == n && std::memcmp(hc->data.get(), src, n) == 0) {
        ver->cols[c] = hc; // чистый кусок — делим, не копируем
        ver->col_tick[c] = head->col_tick[c];
      } else {
        auto ch = std::make_shared<SnapChunk>();
        ch->bytes = n;
        ch->cap = n < kSnapChunkBytes ? kSnapChunkBytes : n;
        if (n > 0) {
          ch->data = std::make_unique<uint8_t[]>(ch->cap);
          std::memcpy(ch->data.get(), src, n);
        }
        ver->cols[c] = std::move(ch);
        ver->col_tick[c] = tick;
      }
    }
    ring_.push_back(ver);
    while (ring_.size() > kSnapRingCap)
      ring_.pop_front(); // вытесненная живёт на пинах, иначе освободится
    last_tick_ = tick;
    ++published_;
    return ver->id;
  }

  // Вид head-версии + пин именно этой версии за вызывающим потоком, атомарно
  // под одним локом. Убирает гонку «вид раньше, пин позже»: следующий Acquire
  // того же потока с тем же тиком забирает этот пин (см. Acquire). Незабранный
  // пин (SnapshotNow/SoA без Acquire) держит версию до следующего среза этого
  // потока; сброс чистит все. Возвращает handle пина (0 — кольцо пусто).
  uint64_t FillViewAndPin(dota::SoAEntityView& out, uint32_t* tick_out) {
    std::lock_guard<std::mutex> lock(mtx_);
    out = dota::SoAEntityView{};
    if (tick_out)
      *tick_out = 0;
    if (ring_.empty())
      return 0;
    const std::shared_ptr<SnapVersion>& head = ring_.back();
    FillViewLocked(out, head);
    // Защищён только последний срез потока: предыдущий незабранный пин снять.
    const std::thread::id self = std::this_thread::get_id();
    auto pit = pending_pins_.find(self);
    if (pit != pending_pins_.end()) {
      pins_.erase(pit->second);
      pending_pins_.erase(pit);
    }
    const uint64_t id = ++next_pin_;
    pins_[id] = head;
    pending_pins_[self] = id;
    if (tick_out)
      *tick_out = head->tick;
    return id;
  }

  // Закрепить эпоху по тику: 0 — head; нет такой — head + счётчик промахов
  // (читатель получает новую согласованную версию, никогда разорванную;
  // контракт держит Suite 57 §7). Пустое кольцо — 0.
  // Сначала — хэндовер вида: FillViewAndPin уже закрепил версию, чей вид
  // лежит у этого потока; точное совпадение тика забирает тот же handle,
  // а не второй пин. Несовпадение — обычный пин ниже, вид всё равно защищён.
  uint64_t Acquire(uint32_t tick) {
    std::lock_guard<std::mutex> lock(mtx_);
    if (ring_.empty())
      return 0;
    auto pit = pending_pins_.find(std::this_thread::get_id());
    if (pit != pending_pins_.end()) {
      auto pin_it = pins_.find(pit->second);
      // Точный тик — та же версия, что лежит в виде потока; 0 — только пока
      // она ещё head (иначе честно пиним новый head ниже, вид хранит свой пин).
      if (pin_it != pins_.end() && pin_it->second &&
          (pin_it->second->tick == tick ||
           (tick == 0 && pin_it->second == ring_.back()))) {
        const uint64_t id = pit->second;
        pending_pins_.erase(pit); // пин переходит вызывающему
        return id;
      }
    }
    std::shared_ptr<SnapVersion> ver = ring_.back();
    if (tick != 0) {
      std::shared_ptr<SnapVersion> found;
      for (auto it = ring_.rbegin(); it != ring_.rend(); ++it) {
        if ((*it)->tick == tick) {
          found = *it;
          break;
        }
      }
      if (found) {
        ver = found;
      } else {
        ++acquire_miss_;
      }
    }
    const uint64_t id = ++next_pin_;
    pins_[id] = ver;
    return id;
  }

  // Снять закрепление. 0, чужой и повторный handle — no-op.
  void Release(uint64_t handle) {
    if (handle == 0)
      return;
    std::lock_guard<std::mutex> lock(mtx_);
    auto it = pins_.find(handle);
    if (it == pins_.end())
      return;
    pins_.erase(it); // последний shared_ptr тут же освобождает версию/чанки
  }

  // Head-версия без пина: вид + тик + per-column тики изменений для
  // хостового обновления per-cell таблицы (SAM-173: PublishSnapshotLocked
  // сверяет staging против этого вида через dota::UpdateColumnTicks).
  // Только под g_Ind.mtx вызывающего (порядок: g_Ind.mtx -> мьютекс
  // кольца); чанки живы минимум до следующей публикации. Пустое кольцо —
  // false, вид сброшен. col_tick_out — kSnapColumns записей или null.
  bool HeadView(dota::SoAEntityView& out, uint32_t* tick_out,
                uint32_t* col_tick_out) {
    std::lock_guard<std::mutex> lock(mtx_);
    out = dota::SoAEntityView{};
    if (tick_out)
      *tick_out = 0;
    if (ring_.empty())
      return false;
    const std::shared_ptr<SnapVersion>& head = ring_.back();
    FillViewLocked(out, head);
    if (tick_out)
      *tick_out = head->tick;
    if (col_tick_out) {
      for (size_t c = 0; c < kSnapColumns; ++c)
        col_tick_out[c] = head->col_tick[c];
    }
    return true;
  }

  // Версия за handle (для проверок читателей). 0/void — nullptr.
  std::shared_ptr<SnapVersion> Lookup(uint64_t handle) const {
    std::lock_guard<std::mutex> lock(mtx_);
    auto it = pins_.find(handle);
    return it == pins_.end() ? nullptr : it->second;
  }

  // Срез метрик: байты версии, доля общих кусков, закреплённые эпохи.
  SnapshotRingStatsData Stats() const {
    SnapshotRingStatsData s{};
    std::lock_guard<std::mutex> lock(mtx_);
    s.versions_published = published_;
    s.ring_used = ring_.size();
    s.acquire_miss_total = acquire_miss_;
    if (ring_.empty())
      return s;
    const std::shared_ptr<SnapVersion>& head = ring_.back();
    s.tick = head->tick;
    uint64_t bytes = 0, shared = 0, total = 0;
    for (size_t c = 0; c < kSnapColumns; ++c) {
      if (!head->cols[c])
        continue;
      ++total;
      bytes += head->cols[c]->cap;
    }
    if (ring_.size() >= 2) {
      const std::shared_ptr<SnapVersion>& prev =
          ring_[ring_.size() - 2];
      for (size_t c = 0; c < kSnapColumns; ++c) {
        if (head->cols[c] && head->cols[c] == prev->cols[c])
          ++shared;
      }
    }
    s.head_version_bytes = bytes;
    s.head_total_chunks = total;
    s.head_shared_chunks = shared;
    // Живые куски — объединение кольца и пинов (дедуп указателей).
    std::vector<const SnapChunk*> seen;
    seen.reserve((ring_.size() + pins_.size()) * kSnapColumns);
    auto note = [&](const std::shared_ptr<SnapVersion>& v) {
      if (!v)
        return;
      for (size_t c = 0; c < kSnapColumns; ++c) {
        const SnapChunk* p = v->cols[c].get();
        if (!p)
          continue;
        bool dup = false;
        for (const SnapChunk* q : seen) {
          if (q == p) {
            dup = true;
            break;
          }
        }
        if (!dup) {
          seen.push_back(p);
          s.chunks_live += 1;
          s.chunk_bytes_live += v->cols[c]->cap;
        }
      }
    };
    for (const auto& v : ring_)
      note(v);
    for (const auto& kv : pins_)
      note(kv.second);
    s.pinned_epochs = pins_.size();
    uint64_t oldest = 0, eternal = 0;
    for (const auto& kv : pins_) {
      if (!kv.second)
        continue;
      // Знаковый дельта: переживает оборот 2^32 при шаге < 2^31 тиков;
      // откат тика без Reset даёт 0, а не ложный огромный возраст.
      const int64_t raw =
          static_cast<int64_t>(last_tick_) - static_cast<int64_t>(kv.second->tick);
      const uint64_t age = raw < 0 ? 0 : static_cast<uint64_t>(raw);
      if (age > oldest)
        oldest = age;
      if (age > kSnapEternalPinTicks)
        ++eternal;
    }
    s.oldest_pinned_age = oldest;
    s.eternal_pins = eternal;
    return s;
  }

  // Полный сброс (MockReset / рестарт пула). Пины снимаются, версии и чанки
  // освобождаются, счётчики обнуляются — детерминированная база для тестов.
  // next_pin_/next_version_ монотонны сквозь сброс: старый handle после сброса
  // не совпадёт с новым пином, устаревший Release — безопасный no-op.
  void Reset() {
    std::lock_guard<std::mutex> lock(mtx_);
    ring_.clear();
    pins_.clear();
    pending_pins_.clear();
    last_tick_ = 0;
    published_ = 0;
    acquire_miss_ = 0;
  }

  // --- Стресс QA (1 писатель + N читателей, свой локальный экземпляр) ---
  //
  // Синтетические колонки: байт j колонки c при col_tick t — детерминированная
  // функция FillPattern(t, c, j), поэтому читатель проверяет любую версию по
  // её col_tick без хранения истории. Разрыв = несовпадение хотя бы байта.
  static void FillPatternPartial(uint32_t tick, size_t rows,
                                 uint8_t* outs[kSnapColumns], size_t dirty_a,
                                 size_t dirty_b) {
    for (size_t c = 0; c < kSnapColumns; ++c) {
      if (c != dirty_a && c != dirty_b)
        continue;
      const size_t n = kStressColBytes[c] > rows * kStressColElem[c]
                           ? rows * kStressColElem[c]
                           : kStressColBytes[c];
      fn::Pcg32 rng(static_cast<uint64_t>(tick),
                    static_cast<uint64_t>(c + 1));
      for (size_t j = 0; j < n; ++j) {
        uint8_t* p = outs[c];
        if (p)
          p[j] = static_cast<uint8_t>(rng.NextU32() >> 9);
      }
    }
  }

  // Сверка версии с паттерном её col_tick. Возвращает число несовпадений.
  static uint64_t VerifyVersion(const SnapVersion& ver) {
    uint64_t bad = 0;
    for (size_t c = 0; c < kSnapColumns; ++c) {
      const std::shared_ptr<SnapChunk>& ch = ver.cols[c];
      if (!ch || ch->bytes == 0)
        continue;
      fn::Pcg32 rng(static_cast<uint64_t>(ver.col_tick[c]),
                    static_cast<uint64_t>(c + 1));
      const uint8_t* p = ch->data.get();
      for (size_t j = 0; j < ch->bytes; ++j) {
        if (p[j] != static_cast<uint8_t>(rng.NextU32() >> 9))
          ++bad;
      }
    }
    return bad;
  }

  // Писатель публикует writer_ticks версий (каждый тик грязные 1–2 случайные
  // колонки), читатели закрепляют случайные версии из последних 8, сверяют
  // байты и отпускают со случайной задержкой. Детерминировано сидом.
  static SnapshotRingStressStats Stress(uint64_t seed, uint32_t writer_ticks,
                                        uint32_t reader_count) {
    SnapshotRingStressStats out{};
    out.writer_ticks = writer_ticks;
    SnapshotRing ring;
    const uint32_t base = 1000;
    const size_t rows = 37;
    std::vector<uint8_t> b[kSnapColumns];
    for (size_t c = 0; c < kSnapColumns; ++c)
      b[c].assign(kStressColBytes[c], 0);
    // Базовая версия тика base: все колонки «грязные», дальше только диффы.
    // Паттерн сеется тем же тиком, что публикуется: иначе col_tick=base не
    // совпадёт с байтами и VerifyVersion насчитает разрывы на shared-колонках.
    {
      uint8_t* outs[kSnapColumns];
      for (size_t c = 0; c < kSnapColumns; ++c)
        outs[c] = b[c].data();
      FillPatternPartial(base, rows, outs, 0, 1);
      FillPatternPartial(base, rows, outs, 2, 3);
      FillPatternPartial(base, rows, outs, 4, 5);
      FillPatternPartial(base, rows, outs, 6, 6);
      SnapColumnBytes cols[kSnapColumns];
      for (size_t c = 0; c < kSnapColumns; ++c) {
        cols[c].data = b[c].data();
        cols[c].bytes = rows * kStressColElem[c];
      }
      ring.Publish(base, rows, cols);
    }
    auto w = std::make_unique<fn::Pcg32>(seed ^ 0x9E3779B97F4A7C15ULL);
    uint32_t (fn::Pcg32::*next)() = &fn::Pcg32::NextU32;
    std::atomic<uint32_t> latest{base};
    std::atomic<uint64_t> tears{0};
    std::atomic<uint64_t> reads{0};
    // Писатель — в этом потоке: мьютекс кольца сериализует его с читателями.
    auto writer = [&]() {
      uint8_t* outs[kSnapColumns];
      for (size_t c = 0; c < kSnapColumns; ++c)
        outs[c] = b[c].data();
      SnapColumnBytes cols[kSnapColumns];
      for (size_t c = 0; c < kSnapColumns; ++c)
        cols[c].bytes = rows * kStressColElem[c];
      for (uint32_t i = 0; i < writer_ticks; ++i) {
        const uint32_t tick = base + 1 + i;
        const size_t dirty_a = (((*w).*next)()) % kSnapColumns;
        size_t dirty_b = (((*w).*next)()) % kSnapColumns;
        if (dirty_b == dirty_a)
          dirty_b = (dirty_b + 1) % kSnapColumns;
        FillPatternPartial(tick, rows, outs, dirty_a, dirty_b);
        for (size_t c = 0; c < kSnapColumns; ++c)
          cols[c].data = b[c].data();
        ring.Publish(tick, rows, cols);
        latest.store(tick, std::memory_order_release);
      }
    };
    auto reader = [&](uint64_t rseed) {
      fn::Pcg32 r(rseed);
      const uint64_t iters =
          reader_count == 0 ? 0 : writer_ticks / reader_count;
      for (uint64_t i = 0; i < iters; ++i) {
        uint32_t t = latest.load(std::memory_order_acquire);
        const uint32_t span = t > base ? t - base : 0;
        if (span > kSnapRingCap - 1)
          t = t - static_cast<uint32_t>(r.NextU32() % kSnapRingCap); // из 8
        const uint64_t h = ring.Acquire(t);
        if (h == 0)
          continue; // кольцо ещё пустое — писатель не успел
        const std::shared_ptr<SnapVersion> ver = ring.Lookup(h);
        if (ver)
          tears.fetch_add(VerifyVersion(*ver), std::memory_order_relaxed);
        reads.fetch_add(1, std::memory_order_relaxed);
        for (volatile uint32_t d = 0, n = r.NextU32() % 300; d < n; ++d) {
        }
        ring.Release(h);
      }
    };
    std::vector<std::thread> peers;
    for (uint32_t k = 0; k < reader_count; ++k)
      peers.emplace_back(reader, seed + 0x1000ULL * (k + 1));
    writer();
    for (auto& th : peers)
      th.join();
    out.reads = reads.load();
    out.tears = tears.load();
    // Все пины сняты: живы только версии кольца. Сброс — и счётчик кусков
    // обязан вернуться к нулю (нет утечек).
    ring.Reset();
    const SnapshotRingStatsData s = ring.Stats();
    out.leaked_bytes = s.chunk_bytes_live;
    out.versions_live = s.ring_used + s.pinned_epochs;
    return out;
  }

 private:
  // Заполнение вида из версии; вызывающий держит mtx_.
  static void FillViewLocked(dota::SoAEntityView& out,
                             const std::shared_ptr<SnapVersion>& ver) {
    out = dota::SoAEntityView{};
    if (!ver)
      return;
    out.count = ver->rows;
    if (ver->rows == 0)
      return;
    const uint8_t* p[kSnapColumns] = {};
    for (size_t c = 0; c < kSnapColumns; ++c)
      p[c] = ver->cols[c] ? ver->cols[c]->data.get() : nullptr;
    // Порядок колонок фиксирован (см. kSnapColumns выше).
    out.handles = reinterpret_cast<const dota::Handle*>(p[0]);
    out.positions = reinterpret_cast<const dota::Vec3*>(p[1]);
    out.healths = reinterpret_cast<const float*>(p[2]);
    out.max_healths = reinterpret_cast<const float*>(p[3]);
    out.manas = reinterpret_cast<const float*>(p[4]);
    out.teams = p[5];
    out.flags = reinterpret_cast<const uint32_t*>(p[6]);
  }

  // Синтетика стресса: строки и байт/элемент на колонку (все < 4 КБ).
  static constexpr size_t kStressColElem[kSnapColumns] = {8, 12, 4, 4,
                                                          4, 1,  4};
  static constexpr size_t kStressColBytes[kSnapColumns] = {
      37 * 8, 37 * 12, 37 * 4, 37 * 4, 37 * 4, 37 * 1, 37 * 4};

  mutable std::mutex mtx_;
  std::deque<std::shared_ptr<SnapVersion>> ring_;
  std::unordered_map<uint64_t, std::shared_ptr<SnapVersion>> pins_;
  // Незабранные пины FillViewAndPin: поток -> handle в pins_. Защищён только
  // последний срез потока; id потоков мёртвых воркеров затираются при
  // переиспользовании id новым потоком, число записей ограничено числом живых
  // потоков (пул хоста долгоживущий).
  std::unordered_map<std::thread::id, uint64_t> pending_pins_;
  uint32_t last_tick_ = 0;
  uint64_t published_ = 0;
  uint64_t next_version_ = 0;
  uint64_t next_pin_ = 0;
  uint64_t acquire_miss_ = 0;
};

} // namespace host
