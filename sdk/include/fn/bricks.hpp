#pragma once

// SAM-199 (plan_v3 Y-01/Y-02/Y-23): кирпичи со статусом и трассой.
//
// Общий статус BrickStatus (Idle/Running/Success/Failure/Cancelled) и
// трассируемый узел Node с кольцом записей NodeTrace. Адаптеры между
// формами живут в dota/bricks.hpp (им нужен dota::Task); здесь только
// то, что собирается без dota-слоя. Новых вербов ABI нет.

#include "fn/crt.hpp"
#include "fn/exec_core.hpp"

#include <cstdint>
#include <type_traits>

namespace fn {

// Общий статус кирпичей (plan_v3 Y-02): один для Task и Node.
// Idle — создан, но не запущен; Running — в работе; Success/Failure —
// терминальные; Cancelled — снят структурной отменой (R-12). Ордерный
// Overridden (M) маппится сюда как Cancelled, см. dota::ToBrickStatus.
enum class BrickStatus : uint8_t {
  Idle = 0,
  Running = 1,
  Success = 2,
  Failure = 3,
  Cancelled = 4,
};

// What: человекочитаемый текст статуса (статика, никогда null).
// Low-level: чистый switch, без вербов хоста.
// Cost: нет аллокаций, нет блокировок, constexpr.
// Thread: любой поток, любая фаза тика.
// Unit: —
// Thread level: Any
// Phase: любой поток, любая фаза тика.
// Price: Cheap — нет аллокаций, нет блокировок, constexpr.
// Source: —
// Since: —
constexpr const char *Describe(BrickStatus s) noexcept {
  switch (s) {
  case BrickStatus::Idle: return "idle";
  case BrickStatus::Running: return "running";
  case BrickStatus::Success: return "success";
  case BrickStatus::Failure: return "failure";
  case BrickStatus::Cancelled: return "cancelled";
  }
  return "unknown BrickStatus";
}

// What: терминален ли статус (дальше не поменяется без сброса).
// Low-level: сравнение с Success/Failure/Cancelled, без вербов.
// Cost: нет.
// Thread: любой.
// Unit: —
// Thread level: Any
// Phase: —
// Price: нет.
// Source: —
// Since: —
constexpr bool IsTerminal(BrickStatus s) noexcept {
  return s == BrickStatus::Success || s == BrickStatus::Failure ||
         s == BrickStatus::Cancelled;
}

// Единая запись трассы узла (plan_v3 Y-23): узел, статус, вход, выход,
// время, причина. Всё — Hash-идентификаторы и секунды, без строк и
// указателей: запись переживает перезагрузку и читается инспектором U.
// What: POD-запись трассы; агрегат, копируется тривиально.
// Low-level: только скаляры, без вербов.
// Cost: нет.
// Thread: owning thread узла.
struct NodeTrace {
  uint64_t node = 0;
  BrickStatus status = BrickStatus::Idle;
  uint64_t input = 0;
  uint64_t output = 0;
  float time_sec = 0.0f;
  uint64_t reason = 0;
};
static_assert(std::is_trivially_copyable_v<NodeTrace>,
              "fn::NodeTrace must stay trivially copyable");

// Трассируемый узел графа (plan_v3 Y-01/Y-23): имя + статус + кольцо
// последних записей. Статус двигается только через SetStatus/Complete/
// Fail/Cancel — каждая смена пишет NodeTrace. Done() — ожидание терминала
// для co_await из dota::Task.
struct NodeDone;
class Node {
public:
  // What: глубина кольца трассы (последние записи для инспектора U).
  // Low-level: константа.
  // Cost: нет.
  // Thread: any.
  static constexpr uint8_t kTraceCap = 8;

  // What: узел с именем-хэшем, стартовый статус Idle.
  // Low-level: поля, без вербов.
  // Cost: нет.
  // Thread: owning thread.
  explicit Node(uint64_t name) noexcept : name_(name) {}

  Node(const Node &) = default;
  Node &operator=(const Node &) = default;

  // What: имя-хэш узла (ключ в трассах и инспекторе).
  // Low-level: чтение поля, без вербов.
  // Cost: нет.
  // Thread: any.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: нет.
  // Source: —
  // Since: —
  uint64_t Name() const noexcept { return name_; }

  // What: текущий статус узла.
  // Low-level: чтение поля, без вербов.
  // Cost: нет.
  // Thread: owning thread (пишет только он).
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: нет.
  // Source: —
  // Since: —
  BrickStatus Status() const noexcept { return status_; }

  // What: терминален ли узел (Success/Failure/Cancelled).
  // Low-level: fn::IsTerminal над полем, без вербов.
  // Cost: нет.
  // Thread: owning thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: нет.
  // Source: —
  // Since: —
  bool IsTerminal() const noexcept { return ::fn::IsTerminal(status_); }

  // What: смена статуса + запись в кольцо трассы.
  // Low-level: запись полей и кольцевого слота, без вербов.
  // Cost: O(1), без аллокаций и блокировок.
  // Thread: owning thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(1), без аллокаций и блокировок.
  // Source: —
  // Since: —
  void SetStatus(BrickStatus s, uint64_t input, uint64_t output,
                 float time_sec, uint64_t reason) noexcept {
    status_ = s;
    NodeTrace t{};
    t.node = name_;
    t.status = s;
    t.input = input;
    t.output = output;
    t.time_sec = time_sec;
    t.reason = reason;
    if (count_ < kTraceCap) {
      ring_[(head_ + count_) % kTraceCap] = t;
      ++count_;
    } else {
      ring_[head_] = t;
      head_ = static_cast<uint8_t>((head_ + 1) % kTraceCap);
    }
    ++total_;
  }

  // What: терминальный успех (пишет трассу с выходом).
  // Low-level: SetStatus(Success), без вербов.
  // Cost: O(1).
  // Thread: owning thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: O(1).
  // Source: —
  // Since: —
  void Complete(uint64_t output, float time_sec,
                uint64_t reason = 0) noexcept {
    SetStatus(BrickStatus::Success, 0, output, time_sec, reason);
  }

  // What: терминальный провал (пишет трассу с причиной).
  // Low-level: SetStatus(Failure), без вербов.
  // Cost: O(1).
  // Thread: owning thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: O(1).
  // Source: —
  // Since: —
  void Fail(uint64_t reason, float time_sec) noexcept {
    SetStatus(BrickStatus::Failure, 0, 0, time_sec, reason);
  }

  // What: структурная отмена (R-12): узел снят владельцем.
  // Low-level: SetStatus(Cancelled), без вербов.
  // Cost: O(1).
  // Thread: owning thread (или отменяющий владелец).
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: O(1).
  // Source: —
  // Since: —
  void Cancel(uint64_t reason, float time_sec) noexcept {
    SetStatus(BrickStatus::Cancelled, 0, 0, time_sec, reason);
  }

  // What: число записей в кольце (не больше kTraceCap).
  // Low-level: чтение счётчика, без вербов.
  // Cost: нет.
  // Thread: owning thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: нет.
  // Source: —
  // Since: —
  uint8_t TraceSize() const noexcept { return count_; }

  // What: всего записей за жизнь узла (кольцо хранит последние).
  // Low-level: чтение счётчика, без вербов.
  // Cost: нет.
  // Thread: owning thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: нет.
  // Source: —
  // Since: —
  uint32_t TraceTotal() const noexcept { return total_; }

  // What: i-я запись от старой к новой (i < TraceSize; инспектор U).
  // Low-level: индекс в кольцо, без вербов.
  // Cost: O(1).
  // Thread: owning thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: O(1).
  // Source: —
  // Since: —
  const NodeTrace &TraceAt(uint8_t i) const noexcept {
    FN_ASSERT(i < count_, "fn::Node::TraceAt out of range");
    return ring_[(head_ + (i < count_ ? i : 0)) % kTraceCap];
  }

  // What: ожидание терминала (`co_await node.Done()` из dota::Task).
  // Узел обязан пережить ожидание (borrow: чтение статуса без владения).
  // Low-level: GameTick-перепроверка IsTerminal, см. NodeDone.
  // Cost: ноль до постановки; диспетч на тик пока Running/Idle.
  // Thread: постановка — игровой тик внутри Task.
  // Unit: —
  // Thread level: Game
  // Phase: постановка — игровой тик внутри Task.
  // Price: ноль до постановки; диспетч на тик пока Running/Idle.
  // Source: —
  // Since: —
  NodeDone Done(uint32_t timeout_ticks = 150) noexcept;

private:
  uint64_t name_ = 0;
  BrickStatus status_ = BrickStatus::Idle;
  uint8_t count_ = 0;
  uint8_t head_ = 0;
  uint32_t total_ = 0;
  NodeTrace ring_[kTraceCap]{};
};

// Ожидание терминала узла как GameTick-сендер (plan_v3 Y-06:
// `co_await node.Done()`). Завершается значением терминального статуса;
// без терминала за бюджет — SetError(Timeout), вечного ожидания нет.
struct NodeDone : exec::detail::SenderTag {
  using value_type = BrickStatus;
  using error_type = exec::ExecError;
  static constexpr bool kNeedsMainTick = true;

  Node *node = nullptr;
  uint32_t timeout_ticks = 150;

  template <typename Rcvr> struct Op {
    Node *node = nullptr;
    uint32_t left = 0;
    Rcvr rcvr;

    // What: построить операцию ожидания узла.
    // Low-level: поля, без вербов.
    // Cost: нет.
    // Thread: игровой.
    Op(Node *n, uint32_t budget, Rcvr r) noexcept
        : node(n), left(budget), rcvr(std::move(r)) {}
    Op(const Op &) = delete;
    Op &operator=(const Op &) = delete;
    Op(Op &&) = delete;
    Op &operator=(Op &&) = delete;

    // What: быстрый путь (узел уже терминален), иначе встать на GameTick.
    // Low-level: чтение статуса; GameTick().Enqueue на ожидание.
    // Cost: O(1) + диспетч на тик пока не терминален.
    // Thread: игровой тик.
    // Unit: —
    // Thread level: Game
    // Phase: игровой тик.
    // Price: O(1) + диспетч на тик пока не терминален.
    // Source: —
    // Since: —
    void Start() noexcept {
      if (node == nullptr) {
        rcvr.SetError(exec::ExecError::InvalidArg);
        return;
      }
      if constexpr (requires(const Rcvr &r) { r.Abandoned(); }) {
        if (rcvr.Abandoned()) {
          rcvr.SetStopped();
          return;
        }
      }
      if (node->IsTerminal()) {
        rcvr.SetValue(node->Status());
        return;
      }
      exec::GameTick().Enqueue(&Dispatch, this);
    }

    // What: GameTick-диспетч: терминал, кап бюджета или перепроверка.
    // Low-level: чтение статуса + счётчик; re-enqueue пока pending.
    // Cost: O(1) на диспетч.
    // Thread: игровой тик.
    // Unit: —
    // Thread level: Game
    // Phase: игровой тик.
    // Price: O(1) на диспетч.
    // Source: —
    // Since: —
    static void Dispatch(void *ctx) noexcept {
      auto *self = static_cast<Op *>(ctx);
      if constexpr (requires(const Rcvr &r) { r.Abandoned(); }) {
        if (self->rcvr.Abandoned()) {
          self->rcvr.SetStopped();
          return;
        }
      }
      if (self->node == nullptr) {
        self->rcvr.SetError(exec::ExecError::InvalidArg);
        return;
      }
      if (self->node->IsTerminal()) {
        self->rcvr.SetValue(self->node->Status());
        return;
      }
      if (self->left == 0) {
        self->rcvr.SetError(exec::ExecError::Timeout);
        return;
      }
      --self->left;
      exec::GameTick().Enqueue(&Dispatch, self);
    }
  };

  // What: связать ожидание с получателем (rvalue-сендер).
  // Low-level: построение Op, без вербов.
  // Cost: ноль (постановка — в Start).
  // Thread: игровой.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: ноль (постановка — в Start).
  // Source: —
  // Since: —
  template <typename Rcvr> Op<Rcvr> Connect(Rcvr rcvr) &&noexcept {
    return Op<Rcvr>{node, timeout_ticks, std::move(rcvr)};
  }
  // What: связать ожидание с получателем (константный доступ).
  // Low-level: построение Op, без вербов.
  // Cost: ноль (постановка — в Start).
  // Thread: игровой.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: ноль (постановка — в Start).
  // Source: —
  // Since: —
  template <typename Rcvr> Op<Rcvr> Connect(Rcvr rcvr) const &noexcept {
    return Op<Rcvr>{node, timeout_ticks, std::move(rcvr)};
  }
};

// What: реализация Node::Done (объявлен выше, узел уже полон).
// Low-level: поля сендера, без вербов.
// Cost: ноль.
// Thread: owning thread узла.
// Unit: —
// Thread level: Any
// Phase: —
// Price: ноль.
// Source: —
// Since: —
inline NodeDone Node::Done(uint32_t timeout_ticks) noexcept {
  return NodeDone{{}, this, timeout_ticks};
}

} // namespace fn
