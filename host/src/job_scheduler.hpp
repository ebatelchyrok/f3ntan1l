// job_scheduler.hpp — R6 planning policy: EDF, aging, inheritance, DRR,
// admission (SAM-121). Host-only, без зависимостей от SDK и WinAPI.
//
// Контракт узла (duck-typing, шаблонный параметр Node):
//   uint64_t owner_token; uint32_t deadline_tick; std::atomic<uint8_t> lane;
//   uint32_t enqueue_tick; uint64_t enqueue_seq; uint64_t wait_id;
//   std::atomic<uint32_t> state (Node::kQueued == 0 — ещё в очереди);
//   Node *sched_next, *sched_prev (интрузивный список, только пока в очереди).
//
// Точный admission — НЕ здесь: счётчики на (owner, полоса) живут в OwnerState
// вызывающего (см. schema_bridge_internal.hpp) и покрывают любое число owner
// без коллизий. Здесь только механика: шарды по hash(owner), сортированная
// вставка Critical (EDF), FIFO остальных, deficit round robin между шардами
// Default/Background. Горячий путь — без глобального мьютекса и аллокаций.
//
// shortcut: линейная EDF-вставка O(n) при переполненном слоте; если бенч
// покажет регресс Spawn под нагрузкой — заменить слот на heap по (deadline,
// seq) с тем же spinlock.
#pragma once

// COFF/host separation: COFF plugin targets must never see this.
#ifdef DOTA_BUILD_COFF
#error "job_scheduler.hpp is host-only (DOTA_HOST_BUILD)."
#endif

#include <atomic>
#include <cstddef>
#include <cstdint>
#include <thread>

namespace host {

// Коды отказа submit (числовой контракт с dota::RejectReason в jobs_abi.hpp:
// None=0, Busy=1, Expired=2, NoPool=3, BadDesc=4). Планировщик и пул носят
// uint8_t; типизация — на границе SDK-обёртки.
namespace SchedReject {
inline constexpr uint8_t kNone = 0;
inline constexpr uint8_t kBusy = 1;
inline constexpr uint8_t kExpired = 2;
inline constexpr uint8_t kNoPool = 3;
inline constexpr uint8_t kBadDesc = 4;
} // namespace SchedReject

// Снапшот конфига хоста на один вызов (атомики пула читаются один раз выше).
struct SchedParams {
  uint32_t aging_k = 8;       // Background старше K тиков -> Default (0 = выкл.)
  uint32_t quantum = 1;       // DRR: задач за визит, умножается на вес
  uint32_t max_queued = 4096; // admission: задач на (owner, полоса)
};

// Вес плагина задаёт владелец в конфиге хоста, не автор в манифесте
// (решение SAM-104); по умолчанию веса равны (1). Фиксированная таблица,
// lock-free чтения; записи — холодный путь под локом вызывающего.
struct OwnerWeightTable {
  static constexpr size_t kEntries = 64;
  struct Entry {
    std::atomic<uint64_t> owner{0}; // 0 = пусто (owner 0 вес не настраивает)
    std::atomic<uint32_t> weight{1};
  };
  Entry entries[kEntries];
  std::atomic<uint64_t> epoch{1}; // бамп на каждое изменение (слоты кэшируют)

  uint32_t Lookup(uint64_t owner) const noexcept {
    if (owner == 0)
      return 1;
    for (const auto &e : entries) {
      if (e.owner.load(std::memory_order_relaxed) == owner)
        return e.weight.load(std::memory_order_relaxed);
    }
    return 1;
  }

  void Set(uint64_t owner, uint32_t w) noexcept {
    if (owner == 0)
      return;
    if (w == 0)
      w = 1;
    for (auto &e : entries) {
      if (e.owner.load(std::memory_order_relaxed) == owner) {
        e.weight.store(w, std::memory_order_relaxed);
        epoch.fetch_add(1, std::memory_order_release);
        return;
      }
    }
    for (auto &e : entries) {
      uint64_t expect = 0;
      if (e.owner.compare_exchange_strong(expect, owner,
                                          std::memory_order_relaxed,
                                          std::memory_order_relaxed)) {
        e.weight.store(w, std::memory_order_relaxed);
        epoch.fetch_add(1, std::memory_order_release);
        return;
      }
    }
    // Таблица полна (64 явных веса): молча игнорируем, вес остаётся 1.
  }
};

// Шард-спин без OS-примитивов: contention — только конкурентный submit одного
// owner (редко); pop идёт через try_lock и пропускает занятое.
class SlotSpin {
  std::atomic_flag flag_ = ATOMIC_FLAG_INIT;

public:
  void lock() noexcept {
    unsigned spins = 0;
    while (flag_.test_and_set(std::memory_order_acquire)) {
      if ((++spins & 63u) == 0)
        std::this_thread::yield();
    }
  }
  bool try_lock() noexcept {
    return !flag_.test_and_set(std::memory_order_acquire);
  }
  void unlock() noexcept { flag_.clear(std::memory_order_release); }
};

// Очередь одной полосы. Non-copyable (spinlock + атомики).
template <typename Node, size_t kSlots = 64> class LaneQueue {
  static_assert(kSlots >= 2 && (kSlots & (kSlots - 1)) == 0,
                "slot count must be a power of two");

public:
  enum class PopOutcome : uint8_t { kEmpty, kTask, kExpired, kAged };

  static constexpr size_t kSlotCount = kSlots;

  LaneQueue() = default;
  LaneQueue(const LaneQueue &) = delete;
  LaneQueue &operator=(const LaneQueue &) = delete;

  // Хэш owner в слот. Коллизии легальны: корректность сохраняется (общий
  // список), деградирует только точность DRR-справедливости; веса и дефицит
  // в коллизии — общие на слот. Admission точный и от шардов не зависит
  // (счётчики — в OwnerState вызывающего).
  // Slot::owner is only an "in use" mark: host/test jobs carry owner_token
  // 0, which would read as an empty slot and never be popped (hang).
  static uint64_t UsedMark(uint64_t owner) noexcept {
    return owner != 0 ? owner : ~uint64_t{0};
  }

  static size_t SlotOf(uint64_t owner) noexcept {
    uint64_t x = owner + 0x9E3779B97F4A7C15ULL;
    x = (x ^ (x >> 30)) * 0xBF58476D1CE4E5B9ULL;
    x = (x ^ (x >> 27)) * 0x94D049BB133111EBULL;
    return static_cast<size_t>((x ^ (x >> 31)) & (kSlots - 1));
  }

  // Постановка: edf_ordered=true — вставка по (deadline||INF, seq), иначе в
  // хвост. Лимита здесь нет (admission — точный, на вызывающем до Push).
  void Push(Node *n, const OwnerWeightTable &wt, bool edf_ordered) noexcept {
    if (!n)
      return;
    Slot &s = slots_[SlotOf(n->owner_token)];
    s.spin.lock();
    RefreshWeight(s, wt, n->owner_token);
    if (s.owner.load(std::memory_order_relaxed) == 0)
      s.owner.store(UsedMark(n->owner_token), std::memory_order_relaxed);
    n->sched_next = nullptr;
    n->sched_prev = nullptr;
    if (edf_ordered)
      InsertEdf(s, n);
    else
      Append(s, n);
    ++s.count;
    total_.fetch_add(1, std::memory_order_relaxed);
    s.spin.unlock();
  }

  // Постановка в голову (только срочные внутренние перемещения — старение:
  // состарившийся узел уже выждал своё и идёт раньше FIFO-хвоста полосы).
  void PushHead(Node *n, const OwnerWeightTable &wt) noexcept {
    if (!n)
      return;
    Slot &s = slots_[SlotOf(n->owner_token)];
    s.spin.lock();
    RefreshWeight(s, wt, n->owner_token);
    if (s.owner.load(std::memory_order_relaxed) == 0)
      s.owner.store(UsedMark(n->owner_token), std::memory_order_relaxed);
    n->sched_next = s.head;
    n->sched_prev = nullptr;
    if (s.head)
      s.head->sched_prev = n;
    else
      s.tail = n;
    s.head = n;
    ++s.count;
    total_.fetch_add(1, std::memory_order_relaxed);
    s.spin.unlock();
  }

  // Выборка. EDF-полоса (Critical): глобальный минимум по головам всех
  // слотов — порядок по deadline_tick не зависит от owner/slot/cursor.
  // Остальные полосы — DRR: слоты обходятся с курсора, каждому визиту —
  // quantum*weight. Любой исход (task/expired/aged) тратит квант визита:
  // дрей старых голов тоже двигает очередь, бесплатного дрейна нет.
  // Возвращает первую годную задачу; протухшие (kExpired) и состарившиеся
  // (kAged, только при check_aging) отдаются вызывающему для Drop/promote.
  PopOutcome Pop(uint32_t now_tick, const SchedParams &p,
                 const OwnerWeightTable &wt, bool edf_ordered,
                 bool check_aging, Node *&out) noexcept {
    out = nullptr;
    if (edf_ordered)
      return PopEdf(now_tick, p, check_aging, out);
    return PopDrr(now_tick, p, wt, check_aging, out);
  }

  // Изъятие конкретного queued-узла (наследование при join, §R6). Проверяет
  // wait_id под замком слота: узел могли освободить и переиспользовать между
  // DecodeHandle и вызовом — чужую инкарнацию не трогаем.
  bool Remove(Node *n, uint64_t expected_wait_id) noexcept {
    if (!n)
      return false;
    Slot &s = slots_[SlotOf(n->owner_token)];
    s.spin.lock();
    for (Node *c = s.head; c; c = c->sched_next) {
      if (c == n) {
        if (c->wait_id != expected_wait_id ||
            c->state.load(std::memory_order_acquire) != Node::kQueued) {
          s.spin.unlock();
          return false;
        }
        Unlink(s, c);
        --s.count;
        total_.fetch_add(-1, std::memory_order_relaxed);
        s.spin.unlock();
        return true;
      }
    }
    s.spin.unlock();
    return false;
  }

  // Забрать голову указанного слота (срочное обслуживание состарившейся
  // головы мимо DRR-курсора: вызывающий уже проверил её возраст peek'ом).
  // try_lock: занятый слот пропускаем (попробует следующий опрос).
  bool PopSlotHead(size_t slot, Node *&out) noexcept {
    out = nullptr;
    Slot &s = slots_[slot & (kSlots - 1)];
    if (s.owner.load(std::memory_order_relaxed) == 0)
      return false;
    if (!s.spin.try_lock())
      return false;
    Node *n = s.head;
    if (n) {
      Unlink(s, n);
      --s.count;
      total_.fetch_add(-1, std::memory_order_relaxed);
      if (s.count == 0)
        s.deficit = 0;
      out = n;
      s.spin.unlock();
      return true;
    }
    s.spin.unlock();
    return false;
  }

  // Забрать состарившуюся голову слота (тик-гейтованный свип старения —
  // только FIFO-полосы; головы достаточно: моложе головы в FIFO нет).
  // try_lock: занятый слот пропускается (его очередь дойдёт в следующем свипе).
  bool TakeAgedHead(size_t slot, uint32_t now_tick, uint32_t aging_k,
                    Node *&out) noexcept {
    out = nullptr;
    if (aging_k == 0)
      return false;
    Slot &s = slots_[slot & (kSlots - 1)];
    if (s.owner.load(std::memory_order_relaxed) == 0)
      return false;
    if (!s.spin.try_lock())
      return false;
    Node *h = s.head;
    bool aged = (h != nullptr &&
                 Age(now_tick, h->enqueue_tick) >
                     static_cast<int32_t>(aging_k));
    if (aged) {
      Unlink(s, h);
      --s.count;
      total_.fetch_add(-1, std::memory_order_relaxed);
      out = h;
    }
    s.spin.unlock();
    return aged;
  }

  // Поднять первый состарившийся узел слота в голову (тик-гейтованный свип).
  // Нужен EDF-полосам (SAM-163: Default сортируется по дедлайну — голова
  // молода, а глубже лежит состарившийся Strategy с INF; без подъёма
  // urgent-peek голов его не видит). Возвращает true при подъёме. try_lock:
  // занятый слот пропускаем. Порядок остальных узлов не меняется (Unlink +
  // вставка в голову); EDF-порядок головы осознанно нарушается — старение
  // старше дедлайна, как Promotion в Default через PushHead.
  bool PromoteAgedToHead(size_t slot, uint32_t now_tick,
                         uint32_t aging_k) noexcept {
    if (aging_k == 0)
      return false;
    Slot &s = slots_[slot & (kSlots - 1)];
    if (s.owner.load(std::memory_order_relaxed) == 0)
      return false;
    if (!s.spin.try_lock())
      return false;
    Node *aged = nullptr;
    for (Node *c = s.head; c; c = c->sched_next) {
      if (Age(now_tick, c->enqueue_tick) > static_cast<int32_t>(aging_k)) {
        aged = c;
        break;
      }
    }
    const bool moved = (aged != nullptr && aged != s.head);
    if (moved) {
      Unlink(s, aged);
      aged->sched_next = s.head;
      aged->sched_prev = nullptr;
      if (s.head)
        s.head->sched_prev = aged;
      else
        s.tail = aged;
      s.head = aged;
    }
    s.spin.unlock();
    return moved;
  }

  // Peek головы слота под try_lock (возраст для urgent-обслуживания).
  // Занятый слот — как пустой (пропускаем без ожидания). Возвращает true
  // и кладёт индекс слота, если голова есть и состарилась (>K).
  bool SlotHeadAged(size_t slot, uint32_t now_tick, uint32_t aging_k,
                    size_t &aged_slot) noexcept {
    Slot &s = slots_[slot & (kSlots - 1)];
    if (s.owner.load(std::memory_order_relaxed) == 0)
      return false;
    if (!s.spin.try_lock())
      return false;
    Node *h = s.head;
    const bool aged = (h != nullptr && aging_k != 0 &&
                       Age(now_tick, h->enqueue_tick) >
                           static_cast<int32_t>(aging_k));
    s.spin.unlock();
    if (aged)
      aged_slot = slot & (kSlots - 1);
    return aged;
  }

  // Холодный дрейн (Shutdown/assist под mtx_): блокирующий спин, занятый слот
  // НЕ пропускается. Дедлока нет: слот-лок никогда не держится через mtx_
  // (Push/Pop/Remove освобождают его до возврата вызывающему, который уже
  // потом берёт mtx_ на побудку), поэтому дрейн под mtx_ всегда сходится.
  bool DrainOne(Node *&out) noexcept {
    out = nullptr;
    for (size_t i = 0; i < kSlots; ++i) {
      Slot &s = slots_[i];
      if (s.owner.load(std::memory_order_relaxed) == 0)
        continue;
      s.spin.lock();
      Node *n = s.head;
      if (n) {
        Unlink(s, n);
        --s.count;
        total_.fetch_add(-1, std::memory_order_relaxed);
        out = n;
        s.spin.unlock();
        return true;
      }
      s.spin.unlock();
    }
    return false;
  }

  bool Empty() const noexcept {
    return total_.load(std::memory_order_acquire) <= 0;
  }
  int64_t SizeApprox() const noexcept {
    const int64_t v = total_.load(std::memory_order_acquire);
    return v > 0 ? v : 0;
  }

private:
  static constexpr int64_t kDeficitCap = int64_t{1} << 40;

  struct Slot {
    SlotSpin spin;
    std::atomic<uint64_t> owner{0}; // 0 = слот ещё не использовался
    Node *head = nullptr;           // под spin
    Node *tail = nullptr;           // под spin
    uint32_t count = 0;             // под spin (занятость слота)
    int64_t deficit = 0;            // под spin (DRR: остаток текущего turn)
    bool consuming = false;         // под spin (turn открыт: квант уже начислен)
    uint32_t weight = 1;            // под spin (кэш таблицы весов)
    uint64_t weights_epoch = 0;     // под spin
  };

  static uint32_t EffDeadline(const Node *n) noexcept {
    return n->deadline_tick != 0 ? n->deadline_tick : 0xFFFFFFFFu;
  }

  // Знаковый возраст: терпит небольшой откат тиков назад (отрицательный
  // возраст — «ещё не состарился», а не огромный беззнаковый).
  static int32_t Age(uint32_t now_tick, uint32_t then_tick) noexcept {
    return static_cast<int32_t>(now_tick - then_tick);
  }

  static void RefreshWeight(Slot &s, const OwnerWeightTable &wt,
                            uint64_t owner) noexcept {
    const uint64_t e = wt.epoch.load(std::memory_order_acquire);
    if (s.weights_epoch != e) {
      s.weight = wt.Lookup(owner);
      if (s.weight == 0)
        s.weight = 1;
      s.weights_epoch = e;
    }
  }

  static PopOutcome Classify(Node *n, uint32_t now_tick, const SchedParams &p,
                             bool check_aging) noexcept {
    if (n->deadline_tick != 0 && Age(now_tick, n->deadline_tick) > 0)
      return PopOutcome::kExpired;
    if (check_aging && p.aging_k != 0 &&
        Age(now_tick, n->enqueue_tick) > static_cast<int32_t>(p.aging_k))
      return PopOutcome::kAged;
    return PopOutcome::kTask;
  }

  // Глобальный EDF: минимум (deadline||INF, seq) по головам всех слотов.
  // try_lock никогда не блокируется, поэтому держать все взятые замки во
  // время скана безопасно (порядок не важен, взаимной блокировки нет);
  // занятые чужой операцией слоты в этом опросе не видны — их очередь дойдёт
  // в следующем (публикация связи — под тем же замком, пропуск транзиентен).
  PopOutcome PopEdf(uint32_t now_tick, const SchedParams &p, bool check_aging,
                    Node *&out) noexcept {
    out = nullptr;
    size_t held[kSlots];
    size_t nheld = 0;
    for (size_t i = 0; i < kSlots; ++i) {
      if (slots_[i].spin.try_lock())
        held[nheld++] = i;
    }
    size_t best = kSlots;
    uint32_t best_d = 0;
    uint64_t best_s = 0;
    for (size_t k = 0; k < nheld; ++k) {
      Node *h = slots_[held[k]].head;
      if (!h)
        continue;
      const uint32_t d = EffDeadline(h);
      if (best == kSlots || d < best_d ||
          (d == best_d && h->enqueue_seq < best_s)) {
        best = held[k];
        best_d = d;
        best_s = h->enqueue_seq;
      }
    }
    PopOutcome r = PopOutcome::kEmpty;
    if (best != kSlots) {
      Slot &s = slots_[best];
      Node *n = s.head;
      r = Classify(n, now_tick, p, check_aging);
      Unlink(s, n);
      --s.count;
      total_.fetch_add(-1, std::memory_order_relaxed);
      out = n;
    }
    for (size_t k = 0; k < nheld; ++k)
      slots_[held[k]].spin.unlock();
    return r;
  }

  PopOutcome PopDrr(uint32_t now_tick, const SchedParams &p,
                    const OwnerWeightTable &wt, bool check_aging,
                    Node *&out) noexcept {
    out = nullptr;
    const size_t start =
        cursor_.load(std::memory_order_relaxed) & (kSlots - 1);
    for (size_t v = 0; v < kSlots; ++v) {
      const size_t i = (start + v) & (kSlots - 1);
      Slot &s = slots_[i];
      if (s.owner.load(std::memory_order_relaxed) == 0)
        continue;
      if (!s.spin.try_lock())
        continue;
      if (s.count == 0) {
        s.deficit = 0;
        s.consuming = false;
        s.spin.unlock();
        continue;
      }
      RefreshWeight(s, wt, s.head->owner_token);
      if (!s.consuming) {
        // Начало turn: квант начисляется один раз и делится между ворами;
        // повторные визиты того же turn только тратят остаток.
        s.deficit += static_cast<int64_t>(p.quantum) *
                     static_cast<int64_t>(s.weight);
        if (s.deficit > kDeficitCap)
          s.deficit = kDeficitCap;
        s.consuming = true;
      }
      Node *n = s.head;
      const PopOutcome r = Classify(n, now_tick, p, check_aging);
      Unlink(s, n);
      --s.count;
      total_.fetch_add(-1, std::memory_order_relaxed);
      if (--s.deficit < 1 || s.count == 0) {
        if (s.count == 0)
          s.deficit = 0;
        s.consuming = false; // turn закрыт — следующий визит начислит заново
        cursor_.store(i + 1, std::memory_order_relaxed);
      } else {
        cursor_.store(i, std::memory_order_relaxed); // квант остался — стоим
      }
      out = n;
      s.spin.unlock();
      return r;
    }
    return PopOutcome::kEmpty;
  }

  // Под spin: вставка с сохранением (deadline||INF, seq). Вызывать только
  // когда это нужно (Critical); FIFO-полосы идут через Append.
  static void InsertEdf(Slot &s, Node *n) noexcept {
    const uint32_t kd = EffDeadline(n);
    Node *c = s.head;
    while (c) {
      const uint32_t cd = EffDeadline(c);
      if (cd > kd || (cd == kd && c->enqueue_seq > n->enqueue_seq))
        break;
      c = c->sched_next;
    }
    if (!c) {
      Append(s, n);
      return;
    }
    n->sched_next = c;
    n->sched_prev = c->sched_prev;
    if (c->sched_prev)
      c->sched_prev->sched_next = n;
    else
      s.head = n;
    c->sched_prev = n;
  }

  static void Append(Slot &s, Node *n) noexcept {
    n->sched_next = nullptr;
    n->sched_prev = s.tail;
    if (s.tail)
      s.tail->sched_next = n;
    else
      s.head = n;
    s.tail = n;
  }

  static void Unlink(Slot &s, Node *n) noexcept {
    if (n->sched_prev)
      n->sched_prev->sched_next = n->sched_next;
    else
      s.head = n->sched_next;
    if (n->sched_next)
      n->sched_next->sched_prev = n->sched_prev;
    else
      s.tail = n->sched_prev;
    n->sched_next = nullptr;
    n->sched_prev = nullptr;
  }

  Slot slots_[kSlots];
  std::atomic<uint64_t> cursor_{0};
  std::atomic<int64_t> total_{0};
};

} // namespace host
