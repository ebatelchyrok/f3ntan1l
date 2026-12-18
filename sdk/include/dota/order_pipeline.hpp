#pragma once

// dota/order_pipeline.hpp — конвейер приказов (plan_v3 M-01/M-02/M-05…M-08,
// M-12/M-13/M-18/M-19, задача SAM-204).
//
// Единственный путь ордера в игру: луковичные звенья (onion `Next`), стадии
// Validate → Normalize → Policy → UserGuard → Dedupe → Arbitrate → Commit,
// арбитраж по юниту и слоту, нормализация + дедуп + коалесценция, проверка
// свежести мира, саги с компенсацией, права звеньев по caps и журнал
// конфликтов как контракт данных для панели.
//
// Всё header-only и чистое: ни одного верба хоста, ни одной аллокации,
// ноль макросов, только dota::/fn:: типы. Отправка остаётся за Ticket
// (EnsureSent); конвейер решает, Ticket везёт. Поэтому новых ABI-вербов нет
// и версия таблицы не бампится.
//
// Декларация звеньев — `constexpr LinkDecl<OrderCtx> kOrderLinks[]` рядом с
// `fn::kManifest` в файле плагина (порядок виден до загрузки, проверяется
// `f3n doctor`); резолвится один раз при загрузке через ResolveOrder.

#include "dota/detail/spaces_types.hpp"
#include "dota/orders.hpp"
#include "dota/ticket.hpp"
#include "dota/types.hpp"
#include "fn/crt.hpp"
#include "fn/manifest.hpp"
#include "fn/ring_buffer.hpp"

#include <bit>
#include <cstddef>
#include <cstdint>
#include <string_view>
#include <tuple>

namespace dota::order_pipe {

// Приоритетные тиры арбитража M-05: Override > Reflex > Combo > Action >
// Move > Idle. Маппинг существующих OrderPriority в тиры — в TierOf.
enum class OrderTier : uint8_t {
  Idle = 0,
  Move = 1,
  Action = 2,
  Combo = 3,
  Reflex = 4,
  Override = 5,
};

// What: арбитражный тир приоритета ордера (M-05).
// Low-level: чистый switch по OrderPriority, без вербов хоста.
// Cost: нет аллокаций, нет блокировок.
// Thread: любой поток, любая фаза тика.
constexpr OrderTier TierOf(Enum::OrderPriority p) noexcept {
  using P = Enum::OrderPriority;
  switch (p) {
  case P::Idle:
    return OrderTier::Idle;
  case P::Move:
  case P::Patrol:
  case P::Hold:
  case P::Reposition:
  case P::Refill:
    return OrderTier::Move;
  case P::StandardCast:
    return OrderTier::Action;
  case P::ComboCast:
    return OrderTier::Combo;
  case P::OrbwalkMove:
  case P::EscapeMove:
    return OrderTier::Reflex;
  case P::PanicInterrupt:
  case P::InstantPhase:
    return OrderTier::Override;
  }
  return OrderTier::Action;
}

// What: человекочитаемый текст тира (статическая строка, никогда null).
// Low-level: чистый switch, без вербов хоста.
// Cost: нет аллокаций, нет блокировок.
// Thread: любой поток, любая фаза тика.
constexpr const char *Describe(OrderTier t) noexcept {
  switch (t) {
  case OrderTier::Idle:
    return "idle";
  case OrderTier::Move:
    return "move";
  case OrderTier::Action:
    return "action";
  case OrderTier::Combo:
    return "combo";
  case OrderTier::Reflex:
    return "reflex";
  case OrderTier::Override:
    return "override";
  }
  return "unknown tier";
}

// Слот арбитража M-05: на каждый (юнит, слот) остаётся один победитель.
enum class OrderSlot : uint8_t {
  Move = 0,
  Attack = 1,
  Cast = 2,
  Other = 3,
};

// What: слот арбитража по виду ордера (движение/атака/каст/прочее).
// Low-level: чистый switch по UnitOrder, без вербов хоста.
// Cost: нет аллокаций, нет блокировок.
// Thread: любой поток, любая фаза тика.
constexpr OrderSlot SlotOf(Enum::UnitOrder o) noexcept {
  using U = Enum::UnitOrder;
  switch (o) {
  case U::MoveToPosition:
  case U::MoveToTarget:
  case U::MoveToDirection:
  case U::MoveRelative:
  case U::Patrol:
    return OrderSlot::Move;
  case U::AttackTarget:
  case U::AttackMove:
    return OrderSlot::Attack;
  case U::CastPosition:
  case U::CastTarget:
  case U::CastTargetTree:
  case U::CastNoTarget:
  case U::CastToggle:
  case U::CastToggleAuto:
  case U::CastRune:
  case U::VectorTargetPosition:
    return OrderSlot::Cast;
  default:
    return OrderSlot::Other;
  }
}

// What: человекочитаемый текст слота (статическая строка, никогда null).
// Low-level: чистый switch, без вербов хоста.
// Cost: нет аллокаций, нет блокировок.
// Thread: любой поток, любая фаза тика.
constexpr const char *Describe(OrderSlot s) noexcept {
  switch (s) {
  case OrderSlot::Move:
    return "move";
  case OrderSlot::Attack:
    return "attack";
  case OrderSlot::Cast:
    return "cast";
  case OrderSlot::Other:
    return "other";
  }
  return "unknown slot";
}

// Стадии конвейера M-02 (плагин-видимая часть; record/send — только хост).
enum class PipeStage : uint8_t {
  Validate = 0,
  Normalize = 1,
  Policy = 2,
  UserGuard = 3,
  Dedupe = 4,
  Arbitrate = 5,
  Commit = 6,
};

// What: человекочитаемый текст стадии (статическая строка, никогда null).
// Low-level: чистый switch, без вербов хоста.
// Cost: нет аллокаций, нет блокировок.
// Thread: любой поток, любая фаза тика.
constexpr const char *Describe(PipeStage s) noexcept {
  switch (s) {
  case PipeStage::Validate:
    return "validate";
  case PipeStage::Normalize:
    return "normalize";
  case PipeStage::Policy:
    return "policy";
  case PipeStage::UserGuard:
    return "user-guard";
  case PipeStage::Dedupe:
    return "dedupe";
  case PipeStage::Arbitrate:
    return "arbitrate";
  case PipeStage::Commit:
    return "commit";
  }
  return "unknown stage";
}

// Жизнь ордера M-02: Intent → Normalize → Policy → Arbitrate → Commit →
// Sent → Acked → Started → Done/Failed/Replaced.
enum class OrderLife : uint8_t {
  Intent = 0,
  Normalized = 1,
  PolicyChecked = 2,
  Arbitrated = 3,
  Committed = 4,
  Sent = 5,
  Acked = 6,
  Started = 7,
  Done = 8,
  Failed = 9,
  Replaced = 10,
};

// What: человекочитаемый текст состояния жизни (статическая строка).
// Low-level: чистый switch, без вербов хоста.
// Cost: нет аллокаций, нет блокировок.
// Thread: любой поток, любая фаза тика.
constexpr const char *Describe(OrderLife l) noexcept {
  switch (l) {
  case OrderLife::Intent:
    return "intent";
  case OrderLife::Normalized:
    return "normalized";
  case OrderLife::PolicyChecked:
    return "policy";
  case OrderLife::Arbitrated:
    return "arbitrated";
  case OrderLife::Committed:
    return "committed";
  case OrderLife::Sent:
    return "sent";
  case OrderLife::Acked:
    return "acked";
  case OrderLife::Started:
    return "started";
  case OrderLife::Done:
    return "done";
  case OrderLife::Failed:
    return "failed";
  case OrderLife::Replaced:
    return "replaced";
  }
  return "unknown life";
}

namespace detail_pipe {

// What: линейный ранг прогресса (Failed/Replaced — терминальные, вне шкалы).
// Low-level: чистый switch, без вербов хоста.
// Cost: нет аллокаций, нет блокировок.
// Thread: любой поток.
constexpr int LifeRank(OrderLife l) noexcept {
  switch (l) {
  case OrderLife::Intent:
    return 0;
  case OrderLife::Normalized:
    return 1;
  case OrderLife::PolicyChecked:
    return 2;
  case OrderLife::Arbitrated:
    return 3;
  case OrderLife::Committed:
    return 4;
  case OrderLife::Sent:
    return 5;
  case OrderLife::Acked:
    return 6;
  case OrderLife::Started:
    return 7;
  case OrderLife::Done:
    return 8;
  case OrderLife::Failed:
  case OrderLife::Replaced:
    return -1;
  }
  return -1;
}

// What: FNV-1a микширование соли в 64-битный id цепочки.
// Low-level: целочисленная арифметика, без вербов хоста.
// Cost: нет аллокаций, нет блокировок.
// Thread: любой поток.
constexpr uint64_t MixId(uint64_t base, uint64_t salt) noexcept {
  uint64_t h = 14695981039346656037ULL ^ salt;
  for (int i = 0; i < 8; ++i) {
    h ^= static_cast<uint64_t>((base >> (i * 8)) & 0xFFULL);
    h *= 1099511628211ULL;
  }
  return h != 0u ? h : 1u;
}

} // namespace detail_pipe

// Соли деривации id цепочки (M-02: событие → намерение → ордер).
inline constexpr uint64_t kChainIntentSalt = 0x9E3779B97F4A7C15ULL;
inline constexpr uint64_t kChainOrderSalt = 0xBF58476D1CE4E5B9ULL;

// Цепочка идентификаторов M-02 для рекордера: событие, решение и приказ
// с одним корнем, в replay видно «событие → решение → приказ → подтверждение».
struct OrderChain {
  uint64_t event = 0;
  uint64_t intent = 0;
  uint64_t order = 0;
};

// What: построить цепочку id от id события рекордера.
// Low-level: FNV-микширование константных солей, без вербов хоста.
// Cost: нет аллокаций, нет блокировок.
// Thread: любой поток, любая фаза тика.
constexpr OrderChain ChainFromEvent(uint64_t event_id) noexcept {
  OrderChain c{};
  c.event = event_id;
  c.intent = detail_pipe::MixId(event_id, kChainIntentSalt);
  c.order = detail_pipe::MixId(c.intent, kChainOrderSalt);
  return c;
}

// What: вывести дочерний id из базового (ветвление цепочки на повторе).
// Low-level: FNV-микширование, без вербов хоста.
// Cost: нет аллокаций, нет блокировок.
// Thread: любой поток, любая фаза тика.
constexpr uint64_t NextChainId(uint64_t base, uint64_t salt) noexcept {
  return detail_pipe::MixId(base, salt);
}

// Исход звена M-01: Continue — дальше по цепочке, Stop — обрыв (ордер не
// идёт дальше), Replace — звено подменило ордер и цепочка продолжается.
enum class LinkFlow : uint8_t {
  Continue = 0,
  Stop = 1,
  Replace = 2,
};

template <class Ctx> struct PipeRunner;
template <class Ctx> struct LinkDecl;

// What: луковичное `next()` M-01: код до вызова идёт вниз по цепочке, код
// после — возвращается вверх; без вызова цепочка обрывается. Вызов строго
// один раз (второй ловит отладочная сборка через FN_ASSERT).
// Low-level: индексный диспетч по резолвленной цепочке, без вербов хоста.
// Cost: O(1) на звено, без аллокаций.
// Thread: игровой поток, фаза Commit.
template <class Ctx> class Next {
public:
  // What: связать next с бегущей цепочкой (строит только RunPipe).
  // Low-level: два поля, без вербов хоста.
  // Cost: ноль.
  // Thread: игровой.
  constexpr Next(PipeRunner<Ctx> *r, uint32_t seq) noexcept;

  // What: передать контекст дальше по цепочке (ровно один раз).
  // Low-level: инкремент счётчика + диспетч следующего звена или терминала.
  // Cost: O(1) на звено.
  // Thread: игровой.
  LinkFlow Invoke(Ctx &ctx) noexcept;

private:
  PipeRunner<Ctx> *r_ = nullptr;
  uint32_t seq_ = 0;
};

// What: бегущая цепочка звеньев (порядок — выход ResolveOrder).
// Low-level: указатели на декларативный массив, без вербов хоста.
// Cost: ноль сверх диспетча.
// Thread: игровой поток, фаза Commit.
template <class Ctx> struct PipeRunner {
  const struct LinkDecl<Ctx> *const *chain = nullptr;
  uint32_t n = 0;
  uint32_t at = 0;
  uint32_t calls = 0;
  LinkFlow (*terminal)(Ctx &ctx) = nullptr;
};

// Декларация звена M-01/M-18: объявляется constexpr-массивом рядом с
// fn::kManifest (порядок виден до загрузки). `after`/`before` — имена других
// звеньев; цикл или ссылка на неизвестное — ошибка ResolveOrder, а не тихий
// порядок. `fn` — обычная функция (без захватов: цепочка живёт дольше кадра).
template <class Ctx> struct LinkDecl {
  std::string_view name{};
  PipeStage stage = PipeStage::Validate;
  int16_t prio = 0;
  uint32_t plugin = 0;
  LinkFlow (*fn)(Ctx &ctx, Next<Ctx> next) = nullptr;
  std::string_view after{};
  std::string_view before{};
};

// What: связать next с бегущей цепочкой (определение конструктора).
// Low-level: два поля, без вербов хоста.
// Cost: ноль.
// Thread: игровой.
template <class Ctx>
constexpr Next<Ctx>::Next(PipeRunner<Ctx> *r, uint32_t seq) noexcept
    : r_(r), seq_(seq) {}

// What: передать контекст дальше по цепочке (ровно один раз).
// Low-level: инкремент счётчика + диспетч следующего звена или терминала.
// Cost: O(1) на звено.
// Thread: игровой.
template <class Ctx> LinkFlow Next<Ctx>::Invoke(Ctx &ctx) noexcept {
  FN_ASSERT(r_ != nullptr, "Next without runner");
  FN_ASSERT(r_->calls == seq_, "Next called twice (onion next is single-shot)");
  ++r_->calls;
  if (r_->at < r_->n) {
    const LinkDecl<Ctx> *d = r_->chain[r_->at++];
    FN_ASSERT(d != nullptr && d->fn != nullptr, "Next hit null link");
    Next<Ctx> inner(r_, r_->calls);
    return d->fn(ctx, inner);
  }
  if (r_->terminal != nullptr)
    return r_->terminal(ctx);
  return LinkFlow::Continue;
}

// What: прогнать контекст через резолвленную цепочку звеньев.
// Low-level: диспетч LinkDecl::fn по порядку, без вербов хоста.
// Cost: O(число звеньев), без аллокаций.
// Thread: игровой поток, фаза Commit.
template <class Ctx>
LinkFlow RunPipe(PipeRunner<Ctx> &r, Ctx &ctx) noexcept {
  r.at = 0;
  Next<Ctx> nx(&r, r.calls);
  if (r.n == 0 || r.chain == nullptr) {
    if (r.terminal != nullptr)
      return r.terminal(ctx);
    return LinkFlow::Continue;
  }
  const LinkDecl<Ctx> *d = r.chain[r.at++];
  FN_ASSERT(d != nullptr && d->fn != nullptr, "RunPipe hit null link");
  return d->fn(ctx, nx);
}

// Исход резолва порядка M-18.
enum class ResolveError : uint8_t {
  Ok = 0,
  DuplicateName = 1, // два звена с одним именем
  UnknownEdge = 2,   // before:/after: на неизвестное имя
  Cycle = 3,         // цикл ограничений (текст + индекс в U-стиле ниже)
  TooMany = 4,       // звеньев больше Max
  NullFn = 5,        // звено без функции
};

// What: человекочитаемый текст исхода резолва (статическая строка).
// Low-level: чистый switch, без вербов хоста.
// Cost: нет аллокаций, нет блокировок.
// Thread: любой поток, любая фаза тика.
constexpr const char *Describe(ResolveError e) noexcept {
  switch (e) {
  case ResolveError::Ok:
    return "ok";
  case ResolveError::DuplicateName:
    return "duplicate link name";
  case ResolveError::UnknownEdge:
    return "before:/after: unknown link";
  case ResolveError::Cycle:
    return "before:/after: cycle";
  case ResolveError::TooMany:
    return "too many links";
  case ResolveError::NullFn:
    return "link without function";
  }
  return "unknown resolve error";
}

// Резолвленный порядок M-18: `seq` — индексы decls в порядке запуска.
template <class Ctx, size_t Max> struct OrderResolution {
  ResolveError error = ResolveError::Ok;
  uint32_t bad = 0; // индекс виновника при ошибке
  uint32_t seq[Max]{};
  uint32_t count = 0;
};

// What: резолв порядка звеньев M-18 (стадия → приоритет → стабильный ID
// плагина, затем before:/after: через топосорт; цикл — ошибка Cycle).
// Low-level: сортировка вставками + Kahn на стековом массиве, без вербов.
// Cost: O(n^2), n <= Max, без аллокаций.
// Thread: любой поток (вызывается один раз при загрузке плагина).
template <class Ctx, size_t Max>
OrderResolution<Ctx, Max> ResolveOrder(const LinkDecl<Ctx> *decls,
                                      uint32_t n) noexcept {
  OrderResolution<Ctx, Max> out{};
  if (n > Max) {
    out.error = ResolveError::TooMany;
    out.bad = n;
    return out;
  }
  for (uint32_t i = 0; i < n; ++i) {
    if (decls[i].name.empty() || decls[i].fn == nullptr) {
      out.error = ResolveError::NullFn;
      out.bad = i;
      return out;
    }
    for (uint32_t j = 0; j < i; ++j) {
      if (decls[j].name == decls[i].name) {
        out.error = ResolveError::DuplicateName;
        out.bad = i;
        return out;
      }
    }
  }
  // Базовый порядок: стадия, затем приоритет, затем стабильный ID плагина.
  uint32_t base[Max]{};
  for (uint32_t i = 0; i < n; ++i)
    base[i] = i;
  for (uint32_t i = 1; i < n; ++i) {
    const uint32_t cur = base[i];
    uint32_t j = i;
    auto before = [&](uint32_t a, uint32_t b) noexcept {
      if (decls[a].stage != decls[b].stage)
        return static_cast<uint8_t>(decls[a].stage) <
               static_cast<uint8_t>(decls[b].stage);
      if (decls[a].prio != decls[b].prio)
        return decls[a].prio < decls[b].prio;
      return decls[a].plugin < decls[b].plugin;
    };
    while (j > 0 && before(cur, base[j - 1])) {
      base[j] = base[j - 1];
      --j;
    }
    base[j] = cur;
  }
  // Рёбра before:/after: (индексы в decls; у звена их не больше двух).
  uint32_t indeg[Max]{};
  uint32_t edge_from[Max * 2]{};
  uint32_t edge_to[Max * 2]{};
  uint32_t n_edges = 0;
  auto find = [&](std::string_view name) noexcept -> uint32_t {
    for (uint32_t i = 0; i < n; ++i)
      if (decls[i].name == name)
        return i;
    return n;
  };
  for (uint32_t i = 0; i < n; ++i) {
    if (!decls[i].after.empty()) {
      const uint32_t dep = find(decls[i].after);
      if (dep == n) {
        out.error = ResolveError::UnknownEdge;
        out.bad = i;
        return out;
      }
      edge_from[n_edges] = dep;
      edge_to[n_edges] = i;
      ++n_edges;
      ++indeg[i];
    }
    if (!decls[i].before.empty()) {
      const uint32_t dep = find(decls[i].before);
      if (dep == n) {
        out.error = ResolveError::UnknownEdge;
        out.bad = i;
        return out;
      }
      edge_from[n_edges] = i;
      edge_to[n_edges] = dep;
      ++n_edges;
      ++indeg[dep];
    }
  }
  // Kahn с тай-брейком по базовому порядку: порядок не меняется во время тика.
  uint32_t rank_in_base[Max]{};
  for (uint32_t i = 0; i < n; ++i)
    rank_in_base[base[i]] = i;
  bool taken[Max]{};
  for (uint32_t step = 0; step < n; ++step) {
    uint32_t pick = n;
    for (uint32_t i = 0; i < n; ++i) {
      if (taken[i] || indeg[i] != 0)
        continue;
      if (pick == n || rank_in_base[i] < rank_in_base[pick])
        pick = i;
    }
    if (pick == n) {
      out.error = ResolveError::Cycle;
      uint32_t worst = n;
      for (uint32_t i = 0; i < n; ++i)
        if (!taken[i] &&
            (worst == n || rank_in_base[i] < rank_in_base[worst]))
          worst = i;
      out.bad = worst;
      out.count = 0;
      return out;
    }
    taken[pick] = true;
    out.seq[step] = pick;
    for (uint32_t e = 0; e < n_edges; ++e)
      if (edge_from[e] == pick)
        --indeg[edge_to[e]];
  }
  out.count = n;
  return out;
}

// Контекст ордера в конвейере: спека + выведенные тир/слот + жизнь +
// цепочка для рекордера + версии мира для оптимистической проверки.
struct OrderCtx {
  OrderSpec spec{};
  OrderSlot slot = OrderSlot::Other;
  OrderTier tier = OrderTier::Action;
  OrderLife life = OrderLife::Intent;
  OrderChain chain{};
  uint32_t plugin = 0; // стабильный ID: индекс в списке плагинов пользователя
  uint64_t tick = 0;
  bool started = false; // Ticket уже Started (инкумбент арбитража M-05 п.2)
  uint32_t target_version = 0; // тик изменения цели на момент решения (M-07)
  uint32_t unit_version = 0;   // тик изменения юнита на момент решения
  const char *note = nullptr;  // статическая причина Stop/Failed/Replaced
  bool coalesced = false;      // Replaced коалесценцией (уплотнить), не боем
  uint32_t replaced_by = 0;    // победитель при Replaced (kNoPlugin = нет)
  Ticket *ticket = nullptr;    // опциональный borrow: исход зеркалится в него

  // What: монотонно двинуть жизнь вперёд (назад — no-op, терминал — липкий).
  // Low-level: сравнение рангов, без вербов хоста.
  // Cost: ноль.
  // Thread: игровой.
  void Advance(OrderLife l) noexcept {
    if (life == OrderLife::Failed || life == OrderLife::Replaced)
      return;
    if (detail_pipe::LifeRank(l) > detail_pipe::LifeRank(life))
      life = l;
  }

  // What: перевести в Failed со статической причиной.
  // Low-level: поля, без вербов хоста.
  // Cost: ноль.
  // Thread: игровой.
  void Fail(const char *why) noexcept {
    if (life == OrderLife::Done)
      return;
    life = OrderLife::Failed;
    note = why;
  }

  // What: остановить звеном (M-01 Stop) со статической причиной.
  // Low-level: поля, без вербов хоста.
  // Cost: ноль.
  // Thread: игровой.
  void Stop(const char *why) noexcept {
    Fail(why);
  }

  // What: отметить перебитие победителем (M-05): жизнь Replaced, победитель
  // и причина — в контекст; зеркалится в привязанный Ticket (запись в общий
  // журнал конфликтов делает Arbitrate).
  // Low-level: поля + Ticket::NoteReplaced при bound-тикете, без вербов.
  // Cost: ноль.
  // Thread: игровой.
  void NoteReplacedBy(uint32_t winner, const char *why) noexcept {
    if (life == OrderLife::Done || life == OrderLife::Failed)
      return;
    life = OrderLife::Replaced;
    replaced_by = winner;
    note = why;
    if (ticket != nullptr)
      ticket->NoteReplaced();
  }

  // What: привязать Ticket для зеркалирования исхода (borrow, не владеет).
  // Low-level: указатель, без вербов хоста.
  // Cost: ноль.
  // Thread: игровой.
  void BindTicket(Ticket *t) noexcept { ticket = t; }

  // What: запомнить версии мира на момент решения (M-07).
  // Low-level: поля, без вербов хоста.
  // Cost: ноль.
  // Thread: игровой.
  void RememberVersions(uint32_t target_ver, uint32_t unit_ver) noexcept {
    target_version = target_ver;
    unit_version = unit_ver;
  }

  // What: оптимистическая проверка M-07: версии сошлись — true; цель/юнит
  // изменились — Failed(Stale) и false (каст в труп не уходит в движок).
  // Low-level: сравнение полей, без вербов хоста.
  // Cost: ноль.
  // Thread: игровой (между решением и отправкой).
  bool CheckFresh(uint32_t cur_target_ver, uint32_t cur_unit_ver) noexcept {
    if (cur_target_ver != target_version || cur_unit_ver != unit_version) {
      Fail("stale world version");
      return false;
    }
    return true;
  }
};

inline constexpr uint32_t kNoPlugin = 0xFFFFFFFFu;

// What: собрать контекст из спеки (тир/слот выводятся, жизнь — Intent).
// Low-level: TierOf/SlotOf + поля, без вербов хоста.
// Cost: копия спеки, без аллокаций.
// Thread: игровой.
inline OrderCtx MakeCtx(const OrderSpec &spec, uint32_t plugin, uint64_t tick,
                        OrderChain chain) noexcept {
  OrderCtx c{};
  c.spec = spec;
  c.slot = SlotOf(spec.kind);
  c.tier = TierOf(spec.priority);
  c.plugin = plugin;
  c.tick = tick;
  c.chain = chain;
  return c;
}

// Пробы мира для нормализации M-06: каждый null — пропуск соответствующей
// проверки (мир недоступен — звено не гадает, а пропускает).
struct NormProbes {
  bool (*is_walkable)(WorldPos pos) = nullptr;
  WorldPos (*clamp_to_walkable)(WorldPos pos, bool *ok) = nullptr;
  CEntity (*resolve_target)(CEntity t) = nullptr;
  bool (*is_ally)(CEntity a, CEntity b) = nullptr;
  bool (*is_attackable)(CEntity t) = nullptr;
};

// What: нормализация M-06: NaN-координаты — отказ; clamp к проходимой точке;
// цель — к актуальному handle; атака союзника — отказ (не уходит в движок).
// Low-level: таблица RequiredArgs + пробы, без вербов хоста.
// Cost: O(1), без аллокаций.
// Thread: игровой.
inline bool NormalizeOrder(OrderCtx &c, const NormProbes &p) noexcept {
  const uint8_t args = orders::RequiredArgs(c.spec.kind);
  if (args == 0xFFu) {
    c.Fail("unknown order");
    return false;
  }
  if (orders::detail_orders::PublishesPosition(args)) {
    if (!c.spec.pos.HasValue()) {
      c.Fail("ground position required");
      return false;
    }
    const WorldPos pos = *c.spec.pos;
    if (!(pos.x == pos.x && pos.y == pos.y && pos.z == pos.z)) {
      c.Fail("non-finite position");
      return false;
    }
    if (p.clamp_to_walkable != nullptr) {
      bool ok = false;
      const WorldPos fixed = p.clamp_to_walkable(pos, &ok);
      if (!ok) {
        c.Fail("no walkable point");
        return false;
      }
      c.spec.pos = fn::Option<WorldPos>{fixed};
    } else if (p.is_walkable != nullptr && !p.is_walkable(pos)) {
      c.Fail("unwalkable point");
      return false;
    }
  }
  if (orders::detail_orders::PublishesDirection(args) && c.spec.direction.HasValue()) {
    const WorldPos d = *c.spec.direction;
    if (!(d.x == d.x && d.y == d.y && d.z == d.z)) {
      c.Fail("non-finite direction");
      return false;
    }
  }
  if (orders::detail_orders::PublishesTarget(args)) {
    CEntity t = c.spec.target;
    if (p.resolve_target != nullptr)
      t = p.resolve_target(t);
    if (!t.IsValid()) {
      c.Fail("stale target handle");
      return false;
    }
    c.spec.target = t;
    if (c.spec.kind == Enum::UnitOrder::AttackTarget && p.is_ally != nullptr &&
        p.is_ally(c.spec.issuer, t)) {
      c.Fail("attack on ally refused");
      return false;
    }
    if (p.is_attackable != nullptr && !p.is_attackable(t)) {
      c.Fail("target not attackable");
      return false;
    }
  }
  if (orders::detail_orders::PublishesAbility(args) && !c.spec.ability.IsValid()) {
    c.Fail("ability required");
    return false;
  }
  c.Advance(OrderLife::Normalized);
  return true;
}

// What: ключ идемпотентности M-06 (юнит, вид, цель, параметры).
// Low-level: FNV-1a поверх полей спеки (позиция — по битам), без вербов.
// Cost: O(1), без аллокаций.
// Thread: любой поток.
inline uint64_t IdempotencyKey(const OrderSpec &s) noexcept {
  uint64_t h = 14695981039346656037ULL;
  auto mix = [&](uint64_t w) noexcept {
    for (int i = 0; i < 8; ++i) {
      h ^= static_cast<uint64_t>((w >> (i * 8)) & 0xFFULL);
      h *= 1099511628211ULL;
    }
  };
  mix(s.issuer.Id().raw);
  mix(static_cast<uint64_t>(s.kind));
  mix(s.target.Id().raw);
  mix(s.ability.Id().raw);
  mix(static_cast<uint64_t>(s.num));
  if (s.pos.HasValue()) {
    const WorldPos p = *s.pos;
    mix(static_cast<uint64_t>(std::bit_cast<uint32_t>(p.x)));
    mix(static_cast<uint64_t>(std::bit_cast<uint32_t>(p.y)));
  }
  if (s.direction.HasValue()) {
    const WorldPos d = *s.direction;
    mix(static_cast<uint64_t>(std::bit_cast<uint32_t>(d.x)));
    mix(static_cast<uint64_t>(std::bit_cast<uint32_t>(d.y)));
  }
  return h != 0u ? h : 1u;
}

// Окно дедупликации M-06: одинаковый ключ внутри окна — повтор, не отправка.
template <size_t Cap = 64> struct DedupeWindow {
  struct Entry {
    uint64_t key = 0;
    uint64_t tick = 0;
  };
  Entry entries_[Cap]{};
  uint32_t head_ = 0;
  uint32_t n_ = 0;

  // What: проверить ключ и запомнить (true — уже был в окне, дропнуть).
  // Low-level: линейный скан кольца, без вербов хоста.
  // Cost: O(Cap), без аллокаций.
  // Thread: игровой.
  bool SeenOrAdd(uint64_t key, uint64_t tick, uint64_t window_ticks) noexcept {
    for (uint32_t i = 0; i < n_; ++i) {
      const Entry &e = entries_[i];
      if (e.key == key && tick >= e.tick && tick - e.tick <= window_ticks)
        return true;
    }
    entries_[head_] = Entry{key, tick};
    head_ = (head_ + 1) % Cap;
    if (n_ < Cap)
      ++n_;
    return false;
  }

  // What: сбросить окно (граница матча/записи).
  // Low-level: счётчик, без вербов хоста.
  // Cost: O(1).
  // Thread: игровой.
  void Clear() noexcept {
    n_ = 0;
    head_ = 0;
  }

  // What: число запомненных ключей.
  // Low-level: поле, без вербов хоста.
  // Cost: O(1).
  // Thread: любой поток.
  uint32_t Size() const noexcept { return n_; }
};

// What: коалесценция движений M-06: приказы движения одного юнита за тик
// дают один, последний; остальные — Replaced("coalesced"); порядок прочих
// ордеров сохраняется. Уплотняет массив на месте, возвращает новую длину.
// Low-level: один проход с метками, без вербов хоста.
// Cost: O(n^2) при малых n, без аллокаций.
// Thread: игровой.
inline uint32_t CoalesceMoves(OrderCtx *ctxs, uint32_t n) noexcept {
  if (ctxs == nullptr)
    return 0;
  for (uint32_t i = 0; i < n; ++i) {
    if (ctxs[i].slot != OrderSlot::Move)
      continue;
    if (ctxs[i].life == OrderLife::Failed || ctxs[i].life == OrderLife::Replaced)
      continue;
    for (uint32_t j = i + 1; j < n; ++j) {
      if (ctxs[j].slot != OrderSlot::Move)
        continue;
      if (ctxs[j].spec.issuer.Id() == ctxs[i].spec.issuer.Id() &&
          ctxs[j].life != OrderLife::Failed &&
          ctxs[j].life != OrderLife::Replaced) {
        ctxs[i].NoteReplacedBy(ctxs[j].plugin, "coalesced");
        ctxs[i].coalesced = true;
        break;
      }
    }
  }
  // Replaced бывает и от арбитража (M-05) — уплотняем только коалесцированные.
  uint32_t w = 0;
  for (uint32_t i = 0; i < n; ++i) {
    if (ctxs[i].coalesced)
      continue;
    if (w != i)
      ctxs[w] = ctxs[i];
    ++w;
  }
  return w;
}

// Пользовательский фикс победителя для пары (M-05 п.3): настройка хоста
// «этот плагин главнее того на этом юните и слоте» — сильнее списка.
struct Pin {
  uint64_t unit_raw = 0;
  OrderSlot slot = OrderSlot::Other;
  uint32_t winner_plugin = 0;
};

// Запись журнала конфликтов M-05/M-21: каждое перебивание — сюда (и в Ticket
// через NoteReplacedBy). Это же — данные для панели (контракт для В4-7):
// тик, юнит, слот, оба плагина, тиры и причина.
struct Conflict {
  uint64_t tick = 0;
  uint64_t unit_raw = 0;
  OrderSlot slot = OrderSlot::Other;
  uint32_t winner = 0;
  uint32_t loser = 0;
  OrderTier winner_tier = OrderTier::Action;
  OrderTier loser_tier = OrderTier::Action;
  const char *why = nullptr; // статическая причина ("higher tier", ...)
};

// What: арбитраж M-05 по (юнит, слот): выше тир побеждает; при равном —
// уже Started; затем Pin пользователя; затем порядок списка плагинов
// (меньший ранг сильнее, новый плагин — в конце). Проигравшие — Replaced
// с победителем, каждый бой — запись в журнал. Детерминирован: равный вход
// даёт равный исход (порядок входа — последний тай-брейк).
// Low-level: O(n^2) сравнений + RingBuffer журнала, без вербов хоста.
// Cost: без аллокаций; журнал — кольцо (старые бои вытесняются).
// Thread: игровой поток, фаза Commit.
template <size_t Cap>
uint32_t Arbitrate(OrderCtx *ctxs, uint32_t n, const uint32_t *plugin_rank,
                   uint32_t n_ranks, const Pin *pins, uint32_t n_pins,
                   fn::RingBuffer<Conflict, Cap> &journal,
                   uint64_t tick) noexcept {
  if (ctxs == nullptr)
    return 0;
  uint32_t conflicts = 0;
  auto rank_of = [&](uint32_t plugin) noexcept -> uint32_t {
    if (plugin_rank != nullptr && plugin < n_ranks)
      return plugin_rank[plugin];
    return 0xFFFFFFFEu; // неизвестный плагин — в самый конец
  };
  for (uint32_t i = 0; i < n; ++i) {
    if (ctxs[i].life == OrderLife::Failed || ctxs[i].life == OrderLife::Replaced)
      continue;
    for (uint32_t j = i + 1; j < n; ++j) {
      if (ctxs[j].life == OrderLife::Failed ||
          ctxs[j].life == OrderLife::Replaced)
        continue;
      if (ctxs[j].spec.issuer.Id().raw != ctxs[i].spec.issuer.Id().raw ||
          ctxs[j].slot != ctxs[i].slot)
        continue;
      // Бой за (юнит, слот): выбираем победителя из пары детерминированно.
      const OrderCtx &a = ctxs[i];
      const OrderCtx &b = ctxs[j];
      uint32_t win = i;
      const char *why = "higher tier";
      if (b.tier != a.tier) {
        win = (static_cast<uint8_t>(b.tier) > static_cast<uint8_t>(a.tier))
                  ? j
                  : i;
      } else if (b.started != a.started) {
        win = b.started ? j : i;
        why = "incumbent started";
      } else {
        bool pinned = false;
        if (pins != nullptr) {
          for (uint32_t k = 0; k < n_pins; ++k) {
            if (pins[k].unit_raw == a.spec.issuer.Id().raw &&
                pins[k].slot == a.slot &&
                (pins[k].winner_plugin == a.plugin ||
                 pins[k].winner_plugin == b.plugin)) {
              win = (pins[k].winner_plugin == b.plugin) ? j : i;
              why = "user pin";
              pinned = true;
              break;
            }
          }
        }
        if (!pinned) {
          const uint32_t ra = rank_of(a.plugin);
          const uint32_t rb = rank_of(b.plugin);
          if (rb != ra) {
            win = (rb < ra) ? j : i;
            why = "plugin list order";
          } else {
            win = i; // полный паритет — стабильно первый по входу
            why = "input order";
          }
        }
      }
      const uint32_t lose = (win == i) ? j : i;
      ctxs[lose].NoteReplacedBy(ctxs[win].plugin, why);
      Conflict c{};
      c.tick = tick;
      c.unit_raw = ctxs[win].spec.issuer.Id().raw;
      c.slot = ctxs[win].slot;
      c.winner = ctxs[win].plugin;
      c.loser = ctxs[lose].plugin;
      c.winner_tier = ctxs[win].tier;
      c.loser_tier = ctxs[lose].tier;
      c.why = why;
      journal.Push(c);
      ++conflicts;
      if (ctxs[i].life == OrderLife::Replaced)
        break; // проигравший дальше не дерётся
    }
    if (ctxs[i].life != OrderLife::Failed &&
        ctxs[i].life != OrderLife::Replaced)
      ctxs[i].Advance(OrderLife::Arbitrated);
  }
  return conflicts;
}

// Шаг саги M-08: run — глагол (true = шаг прошёл), comp — компенсация.
// Оба — noexcept без захватов крупнее кадра: сага исполняется синхронно.
template <class RunFn, class CompFn> struct SagaStep {
  RunFn run;
  CompFn comp;
};

// Последовательность шагов M-08 с компенсацией: провал шага i запускает
// comp завершённых шагов в обратном порядке. Исполняется через обычные
// ордера конвейера; прогресс виден в инспекторе как один узел (жизнь
// контекстов caller продвигает сам).
template <class... Steps> class Saga {
public:
  // What: итог прогона (ok, индекс провала, число компенсаций).
  // Low-level: поле-структура, без вербов хоста.
  // Cost: ноль.
  // Thread: игровой.
  struct Result {
    bool ok = false;
    uint32_t failed_at = 0;
    uint32_t compensated = 0;
  };

  // What: собрать сагу из шагов (число шагов = sizeof...).
  // Low-level: tuple, без вербов хоста.
  // Cost: ноль.
  // Thread: любой поток.
  constexpr explicit Saga(Steps... steps) noexcept;

  // What: прогнать шаги; при провале — компенсации завершённых в обратном
  // порядке и Result{false, i, i}.
  // Low-level: развёртка tuple по индексу, без вербов сверх шагов.
  // Cost: O(число шагов), без аллокаций.
  // Thread: игровой.
  Result Run() noexcept {
    return RunAt<0>();
  }

private:
  std::tuple<Steps...> steps_;

  // What: рекурсивный прогон шагов начиная с I (внутреннее для Run).
  // Low-level: развёртка tuple, без вербов сверх шагов.
  // Cost: O(оставшиеся шаги), без аллокаций.
  // Thread: игровой.
  template <size_t I> Result RunAt() noexcept {
    if constexpr (I >= sizeof...(Steps)) {
      return Result{true, static_cast<uint32_t>(sizeof...(Steps)), 0};
    } else {
      if (!std::get<I>(steps_).run())
        return Result{false, static_cast<uint32_t>(I),
                      CompensateDown<I>()};
      return RunAt<I + 1>();
    }
  }

  // What: компенсации шагов [0, I) в обратном порядке (внутреннее для Run).
  // Low-level: развёртка tuple, без вербов сверх comp.
  // Cost: O(I), без аллокаций.
  // Thread: игровой.
  template <size_t I> uint32_t CompensateDown() noexcept {
    if constexpr (I == 0) {
      return 0;
    } else {
      std::get<I - 1>(steps_).comp();
      return 1 + CompensateDown<I - 1>();
    }
  }
};

// What: собрать сагу из шагов (определение конструктора).
// Low-level: tuple, без вербов хоста.
// Cost: ноль.
// Thread: любой поток.
template <class... Steps>
constexpr Saga<Steps...>::Saga(Steps... steps) noexcept
    : steps_(steps...) {}

// Область звена M-13: глобальное (хост и правообладатели), плагина (только
// свои ордера и события) и локальное для одного вызова (.With).
enum class LinkScope : uint8_t {
  Global = 0,
  Plugin = 1,
  Unit = 2,
};

// Операция звена M-12: наблюдение, фильтр/отмена, правка, замена, защита
// и лимит движка (только хост).
enum class LinkOp : uint8_t {
  Observe = 0,
  Filter = 1,
  Mutate = 2,
  Replace = 3,
  EngineGuard = 4,
};

// What: разрешена ли операция звену (M-12/M-13): наблюдение — всегда;
// защита движка и глобальная область — только хосту; чужие ордера —
// с kCapOverride по арбитражу; ордера игрока — с kCapUserOrders.
// Low-level: проверка битов caps, без вербов хоста.
// Cost: нет аллокаций, нет блокировок.
// Thread: любой поток, любая фаза тика.
inline bool LinkAllowed(uint64_t caps, LinkScope scope, LinkOp op, bool own,
                        bool user_order, bool is_host) noexcept {
  using fn::caps::kCapOverride;
  using fn::caps::kCapUserOrders;
  if (op == LinkOp::EngineGuard)
    return is_host;
  if (scope == LinkScope::Global && !is_host)
    return false;
  if (op == LinkOp::Observe)
    return true;
  if (user_order && (caps & kCapUserOrders) == 0u)
    return false;
  if (!own && !user_order && (caps & kCapOverride) == 0u)
    return false;
  return true;
}

} // namespace dota::order_pipe
