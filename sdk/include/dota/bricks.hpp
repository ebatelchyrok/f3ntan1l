#pragma once

// SAM-199 (plan_v3 Y-01/Y-02/Y-05/Y-06): адаптеры между четырьмя кирпичами.
//
// Статус и узел — fn/bricks.hpp; здесь адаптеры (все — шаблоны без
// виртуальных вызовов на горячем пути) и ожидание почты. Всё header-only
// поверх GameTick, новых вербов ABI и бампа версии нет (K-17 не тронута).

#include "dota/async.hpp"
#include "dota/services.hpp"
#include "dota/ticket.hpp"
#include "fn/bricks.hpp"
#include "fn/defer.hpp"
#include "fn/exec_core.hpp"
#include "fn/signal.hpp"

#include <cstdint>
#include <type_traits>
#include <utility>

namespace fn {

// Адаптер «функция → Task» (plan_v3 Y-05): выполняет callable в задаче ядра
// и возвращает его значение. Кадр — из CoroFrameAlloc (арена задачи).
// What: обернуть nullary-callable в dota::Task c его значением.
// Low-level: корутина dota::Task поверх вызова, без вербов.
// Cost: один кадр корутины; тело вызывается один раз при Step.
// Thread: создание — любое; Step — игровой тик.
template <typename Fn>
  requires(!std::is_same_v<std::remove_cvref_t<Fn>, Node>)
auto AsTask(Fn &&fn) -> dota::Task<std::invoke_result_t<std::decay_t<Fn>>> {
  using R = std::invoke_result_t<std::decay_t<Fn>>;
  if constexpr (std::is_void_v<R>) {
    std::forward<Fn>(fn)();
    co_return;
  } else {
    co_return std::forward<Fn>(fn)();
  }
}

// Адаптер «узел → Task» (plan_v3 Y-02/Y-05): задача завершается терминальным
// статусом узла. Структурная отмена (R-12): смерть обёртки раньше терминала
// гасит узел через Defer-гард (деструкторы локалсов бегут при destroy).
// What: задача поверх узла; отмена обёртки отменяет узел.
// Low-level: co_await NodeDone + Defer-гард, без вербов сверх GameTick.
// Cost: один кадр + диспетч на тик пока узел не терминален.
// Thread: создание — любое; Step — игровой тик.
// Unit: —
// Thread level: Game
// Phase: создание — любое; Step — игровой тик.
// Price: один кадр + диспетч на тик пока узел не терминален.
// Source: —
// Since: —
inline dota::Task<BrickStatus> AsTask(Node &node,
                                      uint32_t timeout_ticks = 150) {
  ::fn::Defer guard([&]() noexcept {
    if (!node.IsTerminal())
      node.Cancel(0, 0.0f);
  });
  auto r = co_await node.Done(timeout_ticks);
  if (r.IsOk())
    co_return r.Value();
  co_return BrickStatus::Failure;
}

// Адаптер «результат задачи → Signal» (plan_v3 Y-05): публикует готовое
// значение завершённой задачи в сигнал. Пустой результат (задача не
// завершена) — false, сигнал не тронут.
// What: скопировать результат завершённой задачи в сигнал.
// Low-level: чтение Option + Signal::Set, без вербов.
// Cost: одна копия T при наличии значения; без аллокаций.
// Thread: owning thread сигнала.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — одна копия T при наличии значения; без аллокаций.
// Source: —
// Since: —
template <typename T> bool AsSignal(const dota::Task<T> &task, Signal<T> &out) {
  static_assert(!std::is_void_v<T>,
                "fn::AsSignal needs a valued Task; Task<void> carries none");
  const ::fn::Option<T> &r = task.Result();
  if (!r.HasValue())
    return false;
  out.Set(r.Value());
  return true;
}

// Адаптер «статус → Node» (plan_v3 Y-05): узел с именем и стартовым
// статусом; смена пишется в трассу.
// What: построить узел из имени и статуса.
// Low-level: Node + SetStatus, без вербов.
// Cost: O(1), без аллокаций.
// Thread: owning thread.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — O(1), без аллокаций.
// Source: —
// Since: —
inline Node AsNode(uint64_t name, BrickStatus status, uint64_t reason = 0,
                   float time_sec = 0.0f) {
  Node n(name);
  n.SetStatus(status, 0, 0, time_sec, reason);
  return n;
}

// Адаптер «сигнал статуса → Node» (plan_v3 Y-05): статус из сигнала без
// потерь (звено круга функция → Task → Signal → Node).
// What: построить узел из имени и сигнала BrickStatus.
// Low-level: Node + SetStatus, без вербов.
// Cost: O(1), без аллокаций.
// Thread: owning thread.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — O(1), без аллокаций.
// Source: —
// Since: —
inline Node AsNode(uint64_t name, const Signal<BrickStatus> &sig,
                   float time_sec = 0.0f) {
  return AsNode(name, sig.Get(), 0, time_sec);
}

// Адаптер «задача → Node» (plan_v3 Y-05: из корутины): статус по живости —
// Idle (пустая), Running (в работе), Success (завершена со значением),
// Failure (завершена без значения). Отмена задачи стирает кадр, поэтому
// Cancelled здесь ненаблюдаем и не выдумывается.
// What: построить узел из имени и живости задачи.
// Low-level: чтение IsRunning/IsDone/Result, без вербов.
// Cost: O(1), без аллокаций.
// Thread: owning thread.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — O(1), без аллокаций.
// Source: —
// Since: —
template <typename T>
Node AsNode(uint64_t name, const dota::Task<T> &task,
            float time_sec = 0.0f) {
  if (task.IsRunning())
    return AsNode(name, BrickStatus::Running, 0, time_sec);
  if (!task.IsDone())
    return AsNode(name, BrickStatus::Idle, 0, time_sec);
  if constexpr (std::is_void_v<T>) {
    return AsNode(name, BrickStatus::Success, 0, time_sec);
  } else {
    return AsNode(name,
                  task.Result().HasValue() ? BrickStatus::Success
                                           : BrickStatus::Failure,
                  0, time_sec);
  }
}

// Сток сообщений (plan_v3 Y-05: форма Message): тонкий адаптер почты в
// приёмник записей — Push складывает в Mailbox без аллокаций.
// What: сток записей поверх почтового ящика.
// Low-level: указатель на ящик, без вербов.
// Cost: нет.
// Thread: owning thread ящика.
template <typename T, size_t N> struct MessageSink {
  dota::svc::Mailbox<T, N> *box = nullptr;

  // What: доставить запись (false — ящик полон, запись отброшена).
  // Low-level: Mailbox::TryPush, без вербов.
  // Cost: O(1), одна копия T, без аллокаций.
  // Thread: owning thread ящика.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(1), одна копия T, без аллокаций.
  // Source: —
  // Since: —
  bool Push(const T &msg) noexcept(
      std::is_nothrow_copy_assignable_v<T>) {
    if (box == nullptr)
      return false;
    return box->TryPush(msg);
  }

  // What: число недоставленных (непрочитанных) записей.
  // Low-level: Mailbox::Size, без вербов.
  // Cost: нет.
  // Thread: owning thread ящика.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: нет.
  // Source: —
  // Since: —
  size_t Size() const noexcept { return box != nullptr ? box->Size() : 0; }
};

// Адаптер «почта → сток» (plan_v3 Y-05: форма Message).
// What: построить сток поверх ящика.
// Low-level: указатель, без вербов.
// Cost: нет.
// Thread: owning thread ящика.
// Unit: —
// Thread level: Any
// Phase: —
// Price: нет.
// Source: —
// Since: —
template <typename T, size_t N>
MessageSink<T, N> AsMessageSink(dota::svc::Mailbox<T, N> &box) noexcept {
  return MessageSink<T, N>{&box};
}

} // namespace fn

// Global size invariant (also flushes tools/api_docs.py past the fn block:
// that parser never pops a mid-file namespace on a bare }, so this ;
// line drops the depth level and pops fn — same trick as
// `struct GameOrders;` in dota/context.hpp).
static_assert(sizeof(fn::Node) <= 512, "fn::Node must stay inline (no heap)");

namespace dota {

// What: единый статус кирпичей из состояния тикета (Queued/Sent/Acked/
// Started в полёте → Running; Done → Success; Failed → Failure;
// Replaced (перебит приоритетом, M) → Cancelled).
// Low-level: чистый switch, без вербов хоста.
// Cost: нет аллокаций, нет блокировок, constexpr.
// Thread: любой поток, любая фаза тика.
// Unit: —
// Thread level: Any
// Phase: любой поток, любая фаза тика.
// Price: Cheap — нет аллокаций, нет блокировок, constexpr.
// Source: —
// Since: —
constexpr fn::BrickStatus ToBrickStatus(TicketState s) noexcept {
  switch (s) {
  case TicketState::Queued:
  case TicketState::Sent:
  case TicketState::Acked:
  case TicketState::Started: return fn::BrickStatus::Running;
  case TicketState::Done: return fn::BrickStatus::Success;
  case TicketState::Failed: return fn::BrickStatus::Failure;
  case TicketState::Replaced: return fn::BrickStatus::Cancelled;
  }
  return fn::BrickStatus::Failure;
}

namespace svc {

// Ожидание сообщения как GameTick-сендер (plan_v3 Y-06:
// `co_await mailbox.Receive()`). Завершается Option<T>: значение при
// доставке, пусто при капе бюджета. Без Close-семантики: ящик — transport
// без закрытия, конец — только бюджет.
template <typename T, size_t N>
struct MailboxReceive : fn::exec::detail::SenderTag {
  using value_type = fn::Option<T>;
  using error_type = fn::exec::ExecError;
  static constexpr bool kNeedsMainTick = true;

  Mailbox<T, N> *box = nullptr;
  uint32_t timeout_ticks = 150;

  template <typename Rcvr> struct Op {
    Mailbox<T, N> *box = nullptr;
    uint32_t left = 0;
    Rcvr rcvr;

    // What: построить операцию приёма.
    // Low-level: поля, без вербов.
    // Cost: нет.
    // Thread: игровой.
    Op(Mailbox<T, N> *b, uint32_t budget, Rcvr r) noexcept
        : box(b), left(budget), rcvr(std::move(r)) {}
    Op(const Op &) = delete;
    Op &operator=(const Op &) = delete;
    Op(Op &&) = delete;
    Op &operator=(Op &&) = delete;

    // What: быстрый путь (сообщение уже в ящике), иначе встать на GameTick.
    // Low-level: TryPop; GameTick().Enqueue на ожидание.
    // Cost: O(1) + диспетч на тик пока пусто.
    // Thread: игровой тик.
    // Unit: —
    // Thread level: Game
    // Phase: игровой тик.
    // Price: O(1) + диспетч на тик пока пусто.
    // Source: —
    // Since: —
    void Start() noexcept {
      if constexpr (requires(const Rcvr &r) { r.Abandoned(); }) {
        if (rcvr.Abandoned()) {
          rcvr.SetStopped();
          return;
        }
      }
      if (box == nullptr) {
        rcvr.SetValue(fn::Option<T>{});
        return;
      }
      T msg{};
      if (box->TryPop(msg)) {
        rcvr.SetValue(fn::Option<T>{std::move(msg)});
        return;
      }
      if (left == 0) {
        rcvr.SetValue(fn::Option<T>{});
        return;
      }
      fn::exec::GameTick().Enqueue(&Dispatch, this);
    }

    // What: GameTick-диспетч: сообщение, кап бюджета или перепроверка.
    // Low-level: TryPop + счётчик; re-enqueue пока pending.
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
      T msg{};
      if (self->box != nullptr && self->box->TryPop(msg)) {
        self->rcvr.SetValue(fn::Option<T>{std::move(msg)});
        return;
      }
      if (self->left == 0) {
        self->rcvr.SetValue(fn::Option<T>{});
        return;
      }
      --self->left;
      fn::exec::GameTick().Enqueue(&Dispatch, self);
    }
  };

  // What: связать приём с получателем (rvalue-сендер).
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
    return Op<Rcvr>{box, timeout_ticks, std::move(rcvr)};
  }
  // What: связать приём с получателем (константный доступ).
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
    return Op<Rcvr>{box, timeout_ticks, std::move(rcvr)};
  }
};

// What: определение Mailbox::Receive (объявлена в services.hpp).
// Low-level: поля сендера, без вербов.
// Cost: ноль.
// Thread: owning thread ящика.
// Unit: —
// Thread level: Any
// Phase: —
// Price: ноль.
// Source: —
// Since: —
template <typename T, size_t N>
MailboxReceive<T, N> Mailbox<T, N>::Receive(uint32_t timeout_ticks) noexcept {
  return MailboxReceive<T, N>{{}, this, timeout_ticks};
}

} // namespace svc
} // namespace dota
