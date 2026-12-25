#pragma once

// dota/order_pipeline.hpp — конвейер приказов (plan_v3 M-01/M-02/M-05…M-08,
// M-12/M-13/M-18/M-19, задача SAM-204).
//
// Единственный путь ордера в игру: батч тика идёт через ArbitrateBatch
// (коалесценция + арбитраж M-05/M-06), каждый ордер — через RunOrderPipeline
// (звенья Validate → validate → звенья Normalize → normalize → свежесть →
// звенья Dedupe → dedupe → звенья Policy/UserGuard/Arbitrate/Commit → commit);
// луковичные звенья (onion `Next`), проверка свежести мира, саги
// с компенсацией, права звеньев по caps и журнал конфликтов как контракт
// данных для панели.
//
// Всё header-only и чистое: ни одного верба хоста, ни одной аллокации,
// ноль макросов, только dota::/fn:: типы. Отправка остаётся за Ticket
// (EnsureSent); конвейер решает, Ticket везёт. Поэтому новых ABI-вербов нет
// и версия таблицы не бампится. Конвейер вызывает плагин в фазе Commit:
// хост тики ордеров не крутит, он лишь читает манифест при загрузке;
// привязанный тикет без прогона конвейера EnsureSent не отправляет
// (BindTicket/NoteBound/NotePipePassed), непривязанный идёт напрямую и
// стадий дедупа/звеньев/прав не проходит — это задокументировано в Ticket.
//
// Декларация звеньев — `constexpr LinkDecl<OrderCtx> kOrderLinks[]` рядом с
// `fn::kManifest` в файле плагина + сырой экспорт `const char
// DotaPluginOrderLinks[]` (`name[:scope[/op]][:stage=..][:prio=..]` +
// `[:before=..]/[:after=..]`, порядок объявления).
// Одноисточник: экспорт обязан повторять kManifest.order_links (static_assert
// через fn::ManifestOrderLinksMatch, как ManifestExportsMatch для
// имени/зависимостей); грамматика поля — fn::CheckManifest (BadOrderLinks).
// Хост читает экспорт без выполнения кода (PreRead + LoadInto): валидирует
// грамматику тем же кодом (dota::coff::ValidateManifestOrderLinks,
// dota::coff::kManifestOrderLinksSymbol), кладёт копию в env и при загрузке
// прогоняет CheckManifestLinks (разбор + AuthorizeOrderLinks против ВЫДАННЫХ
// хостом caps + ResolveOrder: дубликаты, неизвестные рёбра, циклы).
// Права звена по LinkAllowed: EngineGuard — только хост; Global не-хосту —
// только с выданным kCapIntercept; битый текст, звено без прав или цикл —
// BadManifest во всех трёх загрузчиках (COFF/DLL/manual-map). Порядок
// резолвит ResolveOrder (стадия → приоритет → ID плагина, before:/after:,
// циклы — ошибка). В тике звенья крутит только RunPipeChecked (и слайсы
// RunOrderPipeline поверх него) — он же проверяет права каждого звена,
// обход раннера обходит и caps-инвариант.
// Любой отказ типизирован (error + зеркало в привязанный Ticket); тикет после
// отказа терминален и EnsureSent его не отправляет.

#include "dota/detail/spaces_types.hpp"
#include "dota/orders.hpp"
#include "dota/ticket.hpp"
#include "dota/types.hpp"
#include "fn/crt.hpp"
#include "fn/estimate.hpp"
#include "fn/hash.hpp"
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
// Unit: —
// Thread level: Any
// Phase: любой поток, любая фаза тика.
// Price: Cheap — нет аллокаций, нет блокировок.
// Source: —
// Since: —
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
// Unit: —
// Thread level: Any
// Phase: любой поток, любая фаза тика.
// Price: Cheap — нет аллокаций, нет блокировок.
// Source: —
// Since: —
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
// Четыре доменных слота M-05 (движение/атака/каст/предмет) плюс Other для
// одиночных приказов без конкуренции (Buyback, Glyph, Taunt, Stop): бои в
// Other идут только между одинаковыми видами, неконкурирующие не дерутся.
enum class OrderSlot : uint8_t {
  Move = 0,
  Attack = 1,
  Cast = 2,
  Item = 3,
  Other = 4,
};

// What: слот арбитража по виду ордера (движение/атака/каст/предмет/прочее).
// Low-level: чистый switch по UnitOrder, без вербов хоста.
// Cost: нет аллокаций, нет блокировок.
// Thread: любой поток, любая фаза тика.
// Unit: —
// Thread level: Any
// Phase: любой поток, любая фаза тика.
// Price: Cheap — нет аллокаций, нет блокировок.
// Source: —
// Since: —
constexpr OrderSlot SlotOf(Enum::UnitOrder o) noexcept {
  using U = Enum::UnitOrder;
  switch (o) {
  case U::MoveToPosition:
  case U::MoveToTarget:
  case U::MoveToDirection:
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
  case U::CastToggleAlt:
  case U::CastRune:
  case U::CastRiverPaint:
  case U::VectorTargetPosition:
    return OrderSlot::Cast;
  case U::DropItem:
  case U::GiveItem:
  case U::PickupItem:
  case U::PickupRune:
  case U::PurchaseItem:
  case U::SellItem:
  case U::DisassembleItem:
  case U::MoveItem:
  case U::EjectItemFromStash:
  case U::DropItemAtFountain:
  case U::TakeItemFromNeutralItemStash:
  case U::MoveRelative:
  case U::SetItemCombineLock:
  case U::ConsumeItem:
  case U::SetItemMarkForSell:
  case U::PregameAdjustItemAssignment:
    return OrderSlot::Item;
  default:
    return OrderSlot::Other;
  }
}

// What: человекочитаемый текст слота (статическая строка, никогда null).
// Low-level: чистый switch, без вербов хоста.
// Cost: нет аллокаций, нет блокировок.
// Thread: любой поток, любая фаза тика.
// Unit: —
// Thread level: Any
// Phase: любой поток, любая фаза тика.
// Price: Cheap — нет аллокаций, нет блокировок.
// Source: —
// Since: —
constexpr const char *Describe(OrderSlot s) noexcept {
  switch (s) {
  case OrderSlot::Move:
    return "move";
  case OrderSlot::Attack:
    return "attack";
  case OrderSlot::Cast:
    return "cast";
  case OrderSlot::Item:
    return "item";
  case OrderSlot::Other:
    return "other";
  }
  return "unknown slot";
}

// Стадии конвейера M-02 (плагин-видимая часть; record/send — только хост):
// validate → normalize → dedupe → policy → user guard → arbitrate → commit.
// Арбитраж шагом раньше конвейера (M-02 п.3), дедуп — до звеньев политики.
enum class PipeStage : uint8_t {
  Validate = 0,
  Normalize = 1,
  Dedupe = 2,
  Policy = 3,
  UserGuard = 4,
  Arbitrate = 5,
  Commit = 6,
};

// What: человекочитаемый текст стадии (статическая строка, никогда null).
// Low-level: чистый switch, без вербов хоста.
// Cost: нет аллокаций, нет блокировок.
// Thread: любой поток, любая фаза тика.
// Unit: —
// Thread level: Any
// Phase: любой поток, любая фаза тика.
// Price: Cheap — нет аллокаций, нет блокировок.
// Source: —
// Since: —
constexpr const char *Describe(PipeStage s) noexcept {
  switch (s) {
  case PipeStage::Validate:
    return "validate";
  case PipeStage::Normalize:
    return "normalize";
  case PipeStage::Dedupe:
    return "dedupe";
  case PipeStage::Policy:
    return "policy";
  case PipeStage::UserGuard:
    return "user-guard";
  case PipeStage::Arbitrate:
    return "arbitrate";
  case PipeStage::Commit:
    return "commit";
  }
  return "unknown stage";
}

// Жизнь ордера M-02: Intent → Normalized → PolicyChecked → Arbitrated →
// Committed → Sent → Acked → Started → Done/Failed/Replaced. Терминалы
// (Done/Failed/Replaced) липкие: после них жизнь не двигается и причина
// (note + типизированный error) не перезаписывается.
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
// Unit: —
// Thread level: Any
// Phase: любой поток, любая фаза тика.
// Price: Cheap — нет аллокаций, нет блокировок.
// Source: —
// Since: —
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
// Unit: —
// Thread level: Any
// Phase: любой поток, любая фаза тика.
// Price: Cheap — нет аллокаций, нет блокировок.
// Source: —
// Since: —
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
// Unit: —
// Thread level: Any
// Phase: любой поток, любая фаза тика.
// Price: Cheap — нет аллокаций, нет блокировок.
// Source: —
// Since: —
constexpr uint64_t NextChainId(uint64_t base, uint64_t salt) noexcept {
  return detail_pipe::MixId(base, salt);
}

// Исход звена M-01: Continue — дальше по цепочке (звено вызвало next),
// Stop — обрыв (ордер не идёт дальше), Replace — звено подменило ордер
// (правит ctx.spec и возвращается БЕЗ next): остаток цепочки пропускается,
// конвейер коммитит подмену и возвращает Replace вызывающему.
enum class LinkFlow : uint8_t {
  Continue = 0,
  Stop = 1,
  Replace = 2,
};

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

// What: разрешена ли операция звену (M-12/M-13): наблюдение — всегда, даже
// глобальное не-хосту; защита движка — только хосту; глобальная область
// не-хосту — только с kCapIntercept (M-13: глобальное звено с правом видит
// все ордера, отдельный kCapOverride для чужих не нужен); вне глобальной
// области чужие ордера — с kCapOverride; ордера игрока — с kCapUserOrders.
// Low-level: проверка битов caps, без вербов хоста.
// Cost: нет аллокаций, нет блокировок.
// Thread: любой поток, любая фаза тика.
// Unit: —
// Thread level: Any
// Phase: любой поток, любая фаза тика.
// Price: Cheap — нет аллокаций, нет блокировок.
// Source: —
// Since: —
inline bool LinkAllowed(uint64_t caps, LinkScope scope, LinkOp op, bool own,
                        bool user_order, bool is_host) noexcept {
  using fn::caps::kCapIntercept;
  using fn::caps::kCapOverride;
  using fn::caps::kCapUserOrders;
  if (op == LinkOp::Observe)
    return true;
  if (op == LinkOp::EngineGuard)
    return is_host;
  if (scope == LinkScope::Global && !is_host &&
      (caps & kCapIntercept) == 0u)
    return false;
  if (user_order && (caps & kCapUserOrders) == 0u)
    return false;
  if (!own && !user_order && (caps & kCapOverride) == 0u) {
    // M-13: глобальное звено с kCapIntercept уже прошло проверку области
    // выше и видит чужие ордера без отдельного kCapOverride.
    if (scope == LinkScope::Global && (caps & kCapIntercept) != 0u)
      return true;
    return false;
  }
  return true;
}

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
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: O(1) на звено.
  // Source: —
  // Since: —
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
  // Права звена M-12/M-13 (видны до загрузки рядом с именем): область и
  // операция. Проверяет AuthorizeOrderLinks при загрузке (по выданным хостом
  // caps) и RunPipeChecked в каждом тике. Дефолт — звено плагина, фильтр
  // своих ордеров (свои — всегда можно, чужие — по caps, см. LinkAllowed).
  LinkScope scope = LinkScope::Plugin;
  LinkOp op = LinkOp::Filter;
};

// Права запуска цепочки: caps, выданные хостом владельцу цепочки, и флаг
// хоста. Звено несёт только статичное (scope/op из декларации), caps даёт
// хост здесь — плагин не может повысить себе права декларацией.
struct PipeAuth {
  uint64_t caps = 0;
  bool is_host = false;
};

// Исход проверки прав звеньев при загрузке.
enum class LinkAuthError : uint8_t {
  Ok = 0,
  NeedHost = 1, // EngineGuard/Global без хоста или kCapIntercept
};

// What: человекочитаемый текст исхода проверки прав (статическая строка).
// Low-level: чистый switch, без вербов хоста.
// Cost: нет аллокаций, нет блокировок.
// Thread: любой поток.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — нет аллокаций, нет блокировок.
// Source: —
// Since: —
constexpr const char *Describe(LinkAuthError e) noexcept {
  switch (e) {
  case LinkAuthError::Ok:
    return "ok";
  case LinkAuthError::NeedHost:
    return "link needs host or kCapIntercept";
  }
  return "unknown link auth error";
}

// Исход AuthorizeOrderLinks: первое звено без прав и его индекс.
template <class Ctx> struct LinkAuth {
  LinkAuthError error = LinkAuthError::Ok;
  uint32_t bad = 0;
};

// What: проверка прав звеньев при загрузке (M-12/M-13): каждое звено должно
// проходить LinkAllowed по выданным хостом caps (свои ордера, не игрок).
// EngineGuard и Global без хоста/kCapIntercept — NeedHost, а не тихий пропуск.
// Low-level: линейный скан, без вербов хоста.
// Cost: O(n), без аллокаций.
// Thread: любой поток (вызывается один раз при загрузке плагина).
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — O(n), без аллокаций.
// Source: —
// Since: —
template <class Ctx>
LinkAuth<Ctx> AuthorizeOrderLinks(const LinkDecl<Ctx> *decls, uint32_t n,
                                 uint64_t granted_caps,
                                 bool is_host) noexcept {
  LinkAuth<Ctx> out{};
  // Fail-closed: вызов хоста без массива при n > 0 — отказ, а не пропуск.
  if (decls == nullptr) {
    if (n > 0) {
      out.error = LinkAuthError::NeedHost;
      out.bad = 0;
    }
    return out;
  }
  for (uint32_t i = 0; i < n; ++i) {
    if (!LinkAllowed(granted_caps, decls[i].scope, decls[i].op,
                     /*own=*/true, /*user_order=*/false, is_host)) {
      out.error = LinkAuthError::NeedHost;
      out.bad = i;
      return out;
    }
  }
  return out;
}

// Источник ордера M-04 (поле OrderSpec::origin как Hash32): приказы игрока,
// плагина, намерения, плана и хоста различаются только меткой — транспорт V1
// её не везёт, конвейер и подписчики фильтруют по ней. Значения —
// compile-time FNV-1a, никаких строк в рантайме (инвариант Zero-Magic-Strings).
inline constexpr Hash32 kOriginUser = 0x60785EF2u; // == fn::Fnv1a32("user")
inline constexpr Hash32 kOriginHost = 0xAFFEA56Fu; // == fn::Fnv1a32("host")
inline constexpr Hash32 kOriginPluginSalt = 0x13BA397Au; // == Fnv1a32("plugin")
inline constexpr Hash32 kOriginIntentSalt = 0x0E27E4Bu; // == Fnv1a32("intent")
inline constexpr Hash32 kOriginPlanSalt = 0xB7CBC712u; // == fn::Fnv1a32("plan")
static_assert(kOriginUser == fn::Fnv1a32("user"), "kOriginUser digest drift");
static_assert(kOriginHost == fn::Fnv1a32("host"), "kOriginHost digest drift");
static_assert(kOriginPluginSalt == fn::Fnv1a32("plugin"),
              "kOriginPluginSalt digest drift");
static_assert(kOriginIntentSalt == fn::Fnv1a32("intent"),
              "kOriginIntentSalt digest drift");
static_assert(kOriginPlanSalt == fn::Fnv1a32("plan"), "kOriginPlanSalt drift");

// What: источник ордера — приказ игрока (M-04: проходит конвейер наравне с
// остальными, по умолчанию тир Override, правится только звеном с kCapUserOrders).
// Low-level: сравнение хэша, без вербов хоста.
// Cost: ноль.
// Thread: любой поток.
// Unit: —
// Thread level: Any
// Phase: —
// Price: ноль.
// Source: —
// Since: —
constexpr bool IsUserOrigin(Hash32 origin) noexcept {
  return origin == kOriginUser;
}

// What: метка ордера плагина по стабильному ID из списка пользователя.
// Low-level: FNV-соль + умножение, без вербов хоста.
// Cost: ноль.
// Thread: любой поток.
// Unit: —
// Thread level: Any
// Phase: —
// Price: ноль.
// Source: —
// Since: —
constexpr Hash32 PluginOrigin(uint32_t plugin) noexcept {
  return static_cast<Hash32>(kOriginPluginSalt ^
                             (static_cast<Hash32>(plugin) * 16777619u));
}

// What: метка ордера намерения/плана по id цепочки (M-02: событие →
// намерение → ордер; младшие 32 бита смешанного id достаточно уникальны для
// локальной метки диагностики).
// Low-level: FNV-микширование соли, без вербов хоста.
// Cost: ноль.
// Thread: любой поток.
// Unit: —
// Thread level: Any
// Phase: —
// Price: ноль.
// Source: —
// Since: —
constexpr Hash32 IntentOrigin(uint64_t intent_id) noexcept {
  return static_cast<Hash32>(detail_pipe::MixId(intent_id, kOriginIntentSalt) &
                             0xFFFFFFFFULL);
}

// What: метка ордера плана по id плана (см. IntentOrigin).
// Low-level: FNV-микширование соли, без вербов хоста.
// Cost: ноль.
// Thread: любой поток.
// Unit: —
// Thread level: Any
// Phase: —
// Price: ноль.
// Source: —
// Since: —
constexpr Hash32 PlanOrigin(uint64_t plan_id) noexcept {
  return static_cast<Hash32>(detail_pipe::MixId(plan_id, kOriginPlanSalt) &
                             0xFFFFFFFFULL);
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
  orders::OrderError error = orders::OrderError::Internal; // тип Failed
  bool own = true;         // ордер свой для владельца цепочки (M-12)
  bool user_order = false; // origin == User (M-04): только с kCapUserOrders
  Duration expected_ack{}; // ожидаемое время Sent→Acked (M-03): ставит
                           // ApplyExpectedAck из оценки задержки; дедуп держит
                           // повтор, пока оно не истекло (Ticket::Overdue)
  bool coalesced = false;      // Replaced коалесценцией (уплотнить), не боем
  uint32_t replaced_by = 0;    // победитель при Replaced (kNoPlugin = нет)
  Ticket *ticket = nullptr;    // опциональный borrow: исход зеркалится в него

  // What: монотонно двинуть жизнь вперёд (назад — no-op, терминал — липкий).
  // Low-level: сравнение рангов, без вербов хоста.
  // Cost: ноль.
  // Thread: игровой.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: ноль.
  // Source: —
  // Since: —
  void Advance(OrderLife l) noexcept {
    if (life == OrderLife::Failed || life == OrderLife::Replaced)
      return;
    if (detail_pipe::LifeRank(l) > detail_pipe::LifeRank(life))
      life = l;
  }

  // What: перевести в Failed с типизированной причиной M-07: строка — для
  // журнала, error — для потребителя (Ticket::Fail(), матчинг без парсинга
  // строк). Терминалы липкие: повторный Fail после Failed/Replaced/Done —
  // no-op, первая причина не затирается. Исход зеркалится в привязанный
  // Ticket через NoteFailed (контракт BindTicket).
  // Low-level: поля + Ticket::NoteFailed при bound-тикете, без вербов.
  // Cost: ноль.
  // Thread: игровой.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: ноль.
  // Source: —
  // Since: —
  void Fail(const char *why, orders::OrderError e) noexcept {
    if (life == OrderLife::Done || life == OrderLife::Failed ||
        life == OrderLife::Replaced)
      return;
    life = OrderLife::Failed;
    note = why;
    error = e;
    if (ticket != nullptr)
      ticket->NoteFailed(e);
  }

  // What: остановить звеном (M-01 Stop) со статической причиной.
  // Low-level: Fail с Vetoed (снят до движка), без вербов хоста.
  // Cost: ноль.
  // Thread: игровой.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: ноль.
  // Source: —
  // Since: —
  void Stop(const char *why,
            orders::OrderError e = orders::OrderError::Vetoed) noexcept {
    Fail(why, e);
  }

  // What: отметить перебитие победителем (M-05): жизнь Replaced, победитель
  // и причина — в контекст; зеркалится в привязанный Ticket (запись в общий
  // журнал конфликтов делает Arbitrate). Терминал липкий: повторное
  // перебитие или Fail после Replaced — no-op, первый победитель
  // сохраняется.
  // Low-level: поля + Ticket::NoteReplaced при bound-тикете, без вербов.
  // Cost: ноль.
  // Thread: игровой.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: ноль.
  // Source: —
  // Since: —
  void NoteReplacedBy(uint32_t winner, const char *why) noexcept {
    if (life == OrderLife::Done || life == OrderLife::Failed ||
        life == OrderLife::Replaced)
      return;
    life = OrderLife::Replaced;
    replaced_by = winner;
    note = why;
    if (ticket != nullptr)
      ticket->NoteReplaced();
  }

  // What: привязать Ticket для зеркалирования исхода (borrow, не владеет).
  // После привязки конвейер владеет приказом: NormalizeOrder и звенья правят
  // ctx.spec, а тикет получает копию через SyncSpec (успех — ещё и
  // NotePipePassed); отказ (Fail/Replaced) зеркалится в тикет и EnsureSent
  // уже не отправляет. Привязка ставит Ticket::NoteBound: EnsureSent
  // привязанного тикета без прогона RunOrderPipeline отказывает
  // Failed(Vetoed) — единственный путь ордера соблюдается и деструктором.
  // Low-level: указатель + флаг тикета, без вербов хоста.
  // Cost: ноль.
  // Thread: игровой.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: ноль.
  // Source: —
  // Since: —
  void BindTicket(Ticket *t) noexcept {
    ticket = t;
    if (t != nullptr)
      t->NoteBound();
  }

  // What: запомнить версии мира на момент решения (M-07).
  // Low-level: поля, без вербов хоста.
  // Cost: ноль.
  // Thread: игровой.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: ноль.
  // Source: —
  // Since: —
  void RememberVersions(uint32_t target_ver, uint32_t unit_ver) noexcept {
    target_version = target_ver;
    unit_version = unit_ver;
  }

  // What: оптимистическая проверка M-07: версии сошлись — true; цель/юнит
  // изменились — Failed со Stale (типизировано: error + зеркало в Ticket)
  // и false (каст в труп не уходит в движок).
  // Low-level: сравнение полей + Fail, без вербов хоста.
  // Cost: ноль.
  // Thread: игровой (между решением и отправкой).
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: ноль.
  // Source: —
  // Since: —
  bool CheckFresh(uint32_t cur_target_ver, uint32_t cur_unit_ver) noexcept {
    if (cur_target_ver != target_version || cur_unit_ver != unit_version) {
      Fail("stale world version", orders::OrderError::Stale);
      return false;
    }
    return true;
  }
};

// Лимит разбора DotaPluginOrderLinks для загрузчика (стековый массив decls
// при ParseOrderLinks + AuthorizeOrderLinks в LoadInto): больше записей —
// BadManifest, а не тихий срез.
inline constexpr uint32_t kMaxManifestOrderLinks = 32u;

// Итог разбора экспорта DotaPluginOrderLinks в декларации.
struct OrderLinksParse {
  const char *error = nullptr; // nullptr = ok, иначе статический текст
  uint32_t count = 0;          // сколько decls заполнено
  uint32_t bad = 0;            // индекс записи при ошибке
};

// What: стадия из текста атрибута stage= (имена — Describe(PipeStage)).
// Грамматику проверил вызывающий (IsOrderLinkStage); последний остаток —
// commit.
// Low-level: сравнение строк, без вербов хоста.
// Cost: ноль.
// Thread: любой поток.
// Unit: —
// Thread level: Any
// Phase: —
// Price: ноль.
// Source: —
// Since: —
constexpr PipeStage StageFromText(std::string_view s) noexcept {
  if (s == "validate")
    return PipeStage::Validate;
  if (s == "normalize")
    return PipeStage::Normalize;
  if (s == "dedupe")
    return PipeStage::Dedupe;
  if (s == "policy")
    return PipeStage::Policy;
  if (s == "user-guard")
    return PipeStage::UserGuard;
  if (s == "arbitrate")
    return PipeStage::Arbitrate;
  return PipeStage::Commit;
}

// What: приоритет из текста атрибута prio= (грамматику проверил вызывающий:
// `-?digits` в диапазоне int16, см. IsOrderLinkPrio).
// Low-level: целочисленная арифметика, без вербов хоста.
// Cost: ноль.
// Thread: любой поток.
// Unit: —
// Thread level: Any
// Phase: —
// Price: ноль.
// Source: —
// Since: —
constexpr int16_t PrioFromText(std::string_view s) noexcept {
  bool neg = false;
  size_t i = 0;
  if (!s.empty() && s[0] == '-') {
    neg = true;
    i = 1;
  }
  int v = 0;
  for (; i < s.size(); ++i)
    v = v * 10 + (s[i] - '0');
  return static_cast<int16_t>(neg ? -v : v);
}

// What: разобрать экспорт DotaPluginOrderLinks в массив деклараций для
// CheckManifestLinks при загрузке (порядок объявления — базовый порядок).
// Формат записи: `name[:scope[/op]][:stage=S][:prio=N][:before=X][:after=Y]`
// (дефолты scope/op/stage/prio — plugin/filter/validate/0, как в LinkDecl;
// plugin в экспорт не попадает: стабильный ID назначает хост списком, внутри
// модуля связи рвёт порядок объявления — одинаково в резолве хоста и плагина).
// Виды — string_view в text (хост держит копию в env). Пустые сегменты
// пропускаются (висячая запятая — не ошибка), дубли имён и циклы ловит
// ResolveOrder при загрузке.
// Low-level: один проход по строке, без вербов хоста.
// Cost: O(len), без аллокаций.
// Thread: любой (вызывается один раз при загрузке плагина).
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — O(len), без аллокаций.
// Source: —
// Since: —
inline OrderLinksParse ParseOrderLinks(std::string_view text,
                                       LinkDecl<OrderCtx> *out,
                                       uint32_t cap) noexcept {
  OrderLinksParse r{};
  if (text.empty())
    return r;
  if (out == nullptr || cap == 0) {
    r.error = "order links without storage";
    return r;
  }
  uint32_t idx = 0;
  size_t pos = 0;
  while (pos <= text.size()) {
    size_t comma = text.find(',', pos);
    if (comma == std::string_view::npos)
      comma = text.size();
    const std::string_view seg =
        fn::detail_manifest::Trim(text.substr(pos, comma - pos));
    if (!seg.empty()) {
      if (idx >= cap) {
        r.error = "too many order links";
        r.bad = idx;
        return r;
      }
      size_t apos = seg.find(':');
      const std::string_view name = (apos == std::string_view::npos)
                                        ? seg
                                        : seg.substr(0, apos);
      if (!fn::detail_manifest::IsOrderLinkName(name)) {
        r.error = "bad order link name";
        r.bad = idx;
        return r;
      }
      LinkScope scope = LinkScope::Plugin;
      LinkOp op = LinkOp::Filter;
      PipeStage stage = PipeStage::Validate;
      int16_t prio = 0;
      std::string_view before{};
      std::string_view after{};
      bool seen_scope = false, seen_stage = false, seen_prio = false,
           seen_before = false, seen_after = false;
      while (apos != std::string_view::npos) {
        const size_t beg = apos + 1;
        apos = seg.find(':', beg);
        const std::string_view attr = (apos == std::string_view::npos)
                                          ? seg.substr(beg)
                                          : seg.substr(beg, apos - beg);
        if (attr.empty()) {
          r.error = "empty order link attribute";
          r.bad = idx;
          return r;
        }
        const size_t eq = attr.find('=');
        if (eq == std::string_view::npos) {
          if (seen_scope) {
            r.error = "duplicate order link scope";
            r.bad = idx;
            return r;
          }
          seen_scope = true;
          const size_t slash = attr.find('/');
          const std::string_view scope_s =
              (slash == std::string_view::npos) ? attr : attr.substr(0, slash);
          if (scope_s == "global")
            scope = LinkScope::Global;
          else if (scope_s == "plugin")
            scope = LinkScope::Plugin;
          else if (scope_s == "unit")
            scope = LinkScope::Unit;
          else {
            r.error = "unknown order link scope (global/plugin/unit)";
            r.bad = idx;
            return r;
          }
          if (slash != std::string_view::npos) {
            const std::string_view op_s = attr.substr(slash + 1);
            if (op_s == "observe")
              op = LinkOp::Observe;
            else if (op_s == "filter")
              op = LinkOp::Filter;
            else if (op_s == "mutate")
              op = LinkOp::Mutate;
            else if (op_s == "replace")
              op = LinkOp::Replace;
            else if (op_s == "guard")
              op = LinkOp::EngineGuard;
            else {
              r.error = "unknown order link op "
                        "(observe/filter/mutate/replace/guard)";
              r.bad = idx;
              return r;
            }
          }
        } else {
          const std::string_view key = attr.substr(0, eq);
          const std::string_view val = attr.substr(eq + 1);
          if (key == "stage") {
            if (seen_stage || !fn::detail_manifest::IsOrderLinkStage(val)) {
              r.error = "bad order link stage";
              r.bad = idx;
              return r;
            }
            seen_stage = true;
            stage = StageFromText(val);
          } else if (key == "prio") {
            if (seen_prio || !fn::detail_manifest::IsOrderLinkPrio(val)) {
              r.error = "bad order link prio";
              r.bad = idx;
              return r;
            }
            seen_prio = true;
            prio = PrioFromText(val);
          } else if (key == "before") {
            if (seen_before || !fn::detail_manifest::IsOrderLinkName(val)) {
              r.error = "bad order link before";
              r.bad = idx;
              return r;
            }
            seen_before = true;
            before = val;
          } else if (key == "after") {
            if (seen_after || !fn::detail_manifest::IsOrderLinkName(val)) {
              r.error = "bad order link after";
              r.bad = idx;
              return r;
            }
            seen_after = true;
            after = val;
          } else {
            r.error = "unknown order link attribute";
            r.bad = idx;
            return r;
          }
        }
      }
      out[idx] = LinkDecl<OrderCtx>{};
      out[idx].name = name;
      out[idx].scope = scope;
      out[idx].op = op;
      out[idx].stage = stage;
      out[idx].prio = prio;
      out[idx].before = before;
      out[idx].after = after;
      ++idx;
    }
    if (comma == text.size())
      break;
    pos = comma + 1;
  }
  r.count = idx;
  return r;
}

// What: связать next с бегущей цепочкой (определение конструктора).
// Low-level: два поля, без вербов хоста.
// Cost: ноль.
// Thread: игровой.
// Unit: —
// Thread level: Game
// Phase: —
// Price: ноль.
// Source: —
// Since: —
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
// Unit: —
// Thread level: Game
// Phase: игровой поток, фаза Commit.
// Price: Cheap — O(число звеньев), без аллокаций.
// Source: —
// Since: —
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

// What: прогнать контекст через цепочку с проверкой прав каждого звена
// (M-12/M-13): caps берёт из PipeAuth хоста, own/user_order — из контекста.
// Первое звено без прав останавливает весь ордер (Failed(Denied), Stop) до
// любого вызова — частично выполненной луковицы не бывает. Единственный
// раннер продакшена; прямой RunPipe — только для тестов.
// Low-level: предскан цепочки + RunPipe, без вербов хоста.
// Cost: O(число звеньев), без аллокаций.
// Thread: игровой поток, фаза Commit.
// Unit: —
// Thread level: Game
// Phase: игровой поток, фаза Commit.
// Price: Cheap — O(число звеньев), без аллокаций.
// Source: —
// Since: —
template <class Ctx>
LinkFlow RunPipeChecked(PipeRunner<Ctx> &r, Ctx &ctx,
                       const PipeAuth &auth) noexcept {
  for (uint32_t k = 0; k < r.n; ++k) {
    const LinkDecl<Ctx> *d = (r.chain != nullptr) ? r.chain[k] : nullptr;
    if (d == nullptr || d->fn == nullptr ||
        !LinkAllowed(auth.caps, d->scope, d->op, ctx.own, ctx.user_order,
                     auth.is_host)) {
      ctx.Fail("link not allowed", orders::OrderError::Denied);
      return LinkFlow::Stop;
    }
  }
  return RunPipe(r, ctx);
}

// What: прогнать подцепочку одной стадии с проверкой прав (M-12/M-13) —
// внутреннее для RunOrderPipeline. Пустой слайс — Continue без вызовов.
// Low-level: временный PipeRunner поверх указателей вызывающего + RunPipeChecked.
// Cost: O(число звеньев слайса), без аллокаций.
// Thread: игровой поток, фаза Commit.
// Unit: —
// Thread level: Game
// Phase: игровой поток, фаза Commit.
// Price: Cheap — O(число звеньев слайса), без аллокаций.
// Source: —
// Since: —
inline LinkFlow RunStageSlice(const LinkDecl<OrderCtx> *const *chain,
                              uint32_t n, OrderCtx &ctx,
                              const PipeAuth &auth) noexcept {
  if (n == 0)
    return LinkFlow::Continue;
  PipeRunner<OrderCtx> r{};
  r.chain = chain;
  r.n = n;
  return RunPipeChecked(r, ctx, auth);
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
// Unit: —
// Thread level: Any
// Phase: любой поток, любая фаза тика.
// Price: Cheap — нет аллокаций, нет блокировок.
// Source: —
// Since: —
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
// check_fn=false — разбор манифеста хостом при загрузке: кода плагина ещё
// нет, fn не проверяется (дубликаты, неизвестные рёбра и циклы — проверяются).
// Low-level: сортировка вставками + Kahn на стековом массиве, без вербов.
// Cost: O(n^2), n <= Max, без аллокаций.
// Thread: любой поток (вызывается один раз при загрузке плагина).
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — O(n^2), n <= Max, без аллокаций.
// Source: —
// Since: —
template <class Ctx, size_t Max>
OrderResolution<Ctx, Max> ResolveOrder(const LinkDecl<Ctx> *decls, uint32_t n,
                                      bool check_fn = true) noexcept {
  OrderResolution<Ctx, Max> out{};
  // Fail-closed, как в AuthorizeOrderLinks: массива нет, а звенья есть.
  if (decls == nullptr) {
    if (n > 0) {
      out.error = ResolveError::NullFn;
      out.bad = 0;
    }
    return out;
  }
  if (n > Max) {
    out.error = ResolveError::TooMany;
    out.bad = n;
    return out;
  }
  for (uint32_t i = 0; i < n; ++i) {
    if (decls[i].name.empty() || (check_fn && decls[i].fn == nullptr)) {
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

// What: имя звена конвейера запрещено (M-09/Q: хуманайзера нет) —
// подстроки "humaniz"/"jitter" в любом регистре. Единственный лимит частоты —
// EngineLimit хоста; случайных задержек, имитации человека и маскировки
// ввода в конвейере нет, явный тест — CheckNoHumanizeLinks.
// Low-level: посимвольный скан, без вербов хоста.
// Cost: O(len), без аллокаций.
// Thread: любой.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — O(len), без аллокаций.
// Source: —
// Since: —
constexpr bool HasBannedPipelineLinkName(std::string_view name) noexcept {
  constexpr std::string_view kBanned[2] = {"humaniz", "jitter"};
  for (uint32_t b = 0; b < 2; ++b) {
    const std::string_view pat = kBanned[b];
    if (name.size() < pat.size())
      continue;
    for (uint32_t i = 0; i + pat.size() <= name.size(); ++i) {
      bool hit = true;
      for (uint32_t j = 0; j < pat.size(); ++j) {
        char c = name[i + j];
        if (c >= 'A' && c <= 'Z')
          c = static_cast<char>(c - 'A' + 'a');
        if (c != pat[j]) {
          hit = false;
          break;
        }
      }
      if (hit)
        return true;
    }
  }
  return false;
}

// Итог аудита звеньев конвейера на хуманайзер (M-09): ok — запрещённых имён
// нет; иначе bad — индекс первой запрещённой декларации. Определение рано:
// CheckManifestLinks (гейт загрузки) тоже им пользуется — запрещённое имя
// даёт BadManifest, а не проходит загрузку.
struct HumanizeAudit {
  bool ok = true;
  uint32_t bad = 0;
};

// What: явная проверка отсутствия хуманайзера в конвейере (M-09): ни одно
// звено из деклараций не несёт "humaniz"/"jitter" в имени (см.
// HasBannedPipelineLinkName). Пустой набор — ok; null при n > 0 — отказ.
// CheckManifestLinks зовёт её в гейте загрузки: запрещённое имя — BadManifest.
// Low-level: линейный скан, без вербов хоста.
// Cost: O(n * len), без аллокаций.
// Thread: любой (гейт загрузки и тесты).
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — O(n * len), без аллокаций.
// Source: —
// Since: —
template <class Ctx>
HumanizeAudit CheckNoHumanizeLinks(const LinkDecl<Ctx> *decls,
                                  uint32_t n) noexcept {
  HumanizeAudit out{};
  if (decls == nullptr) {
    if (n > 0) {
      out.ok = false;
      out.bad = 0;
    }
    return out;
  }
  for (uint32_t i = 0; i < n; ++i) {
    if (HasBannedPipelineLinkName(decls[i].name)) {
      out.ok = false;
      out.bad = i;
      return out;
    }
  }
  return out;
}

// Итог гейта загрузки звеньев M-18: разбор + права + резолв.
struct ManifestLinksVerdict {
  const char *error = nullptr; // nullptr = ok, иначе статический текст
  uint32_t bad = 0;            // индекс виновной записи/звена
};

// What: полный гейт загрузки звеньев M-18 для трёх загрузчиков хоста
// (COFF/DLL/manual-map, единый контракт): разбор экспорта (порядок объявления
// — базовый), права по ВЫДАННЫМ хостом caps (свои ордера — контекст загрузки;
// DLL/manual-map получают полную таблицу без фильтрации, поэтому их
// эффективный грант — все известные права, но EngineGuard всё равно только
// хосту) и резолв порядка без требования fn (код плагина ещё не исполняется:
// дубликаты, неизвестные рёбра и циклы ловятся здесь). Грамматику уже
// проверил вызывающий (ValidateManifestOrderLinks). Отказ — BadManifest.
// Low-level: ParseOrderLinks + CheckNoHumanizeLinks + AuthorizeOrderLinks +
// ResolveOrder(false).
// Cost: O(n^2), n <= kMaxManifestOrderLinks, без аллокаций.
// Thread: любой (вызывается один раз при загрузке плагина).
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — O(n^2), n <= kMaxManifestOrderLinks, без аллокаций.
// Source: —
// Since: —
template <class Ctx>
ManifestLinksVerdict CheckManifestLinks(std::string_view text,
                                       uint64_t granted_caps,
                                       bool is_host) noexcept {
  ManifestLinksVerdict out{};
  if (text.empty())
    return out;
  LinkDecl<Ctx> decls[kMaxManifestOrderLinks]{};
  const OrderLinksParse parsed =
      ParseOrderLinks(text, decls, kMaxManifestOrderLinks);
  if (parsed.error != nullptr) {
    out.error = parsed.error;
    out.bad = parsed.bad;
    return out;
  }
  const HumanizeAudit hz = CheckNoHumanizeLinks<Ctx>(decls, parsed.count);
  if (!hz.ok) {
    out.error = "banned pipeline link name (no humanize/jitter links)";
    out.bad = hz.bad;
    return out;
  }
  const LinkAuth<Ctx> auth =
      AuthorizeOrderLinks<Ctx>(decls, parsed.count, granted_caps, is_host);
  if (auth.error != LinkAuthError::Ok) {
    out.error = Describe(auth.error);
    out.bad = auth.bad;
    return out;
  }
  const OrderResolution<Ctx, kMaxManifestOrderLinks> res =
      ResolveOrder<Ctx, kMaxManifestOrderLinks>(decls, parsed.count, false);
  if (res.error != ResolveError::Ok) {
    out.error = Describe(res.error);
    out.bad = res.bad;
    return out;
  }
  return out;
}

inline constexpr uint32_t kNoPlugin = 0xFFFFFFFFu;

// What: собрать контекст из спеки (тир/слот выводятся, жизнь — Intent;
// нулевой origin — метка плагина PluginOrigin(plugin), чужие метки целы).
// Low-level: TierOf/SlotOf + поля, без вербов хоста.
// Cost: копия спеки, без аллокаций.
// Thread: игровой.
// Unit: —
// Thread level: Game
// Phase: —
// Price: Cheap — копия спеки, без аллокаций.
// Source: —
// Since: —
inline OrderCtx MakeCtx(const OrderSpec &spec, uint32_t plugin, uint64_t tick,
                        OrderChain chain) noexcept {
  OrderCtx c{};
  c.spec = spec;
  c.slot = SlotOf(spec.kind);
  c.tier = TierOf(spec.priority);
  c.plugin = plugin;
  c.tick = tick;
  c.chain = chain;
  if (c.spec.origin == 0)
    c.spec.origin = PluginOrigin(plugin); // метка не ставилась — ордер плагина
  c.user_order = IsUserOrigin(c.spec.origin);
  return c;
}

// What: собрать контекст приказа игрока (M-04): origin=User, тир Override
// по умолчанию (никем не перебивается). Явно выбранный автором приоритет
// не трогает: правит только дефолтный StandardCast → PanicInterrupt.
// Low-level: MakeCtx поверх помеченной спеки, без вербов хоста.
// Cost: копия спеки, без аллокаций.
// Thread: игровой.
// Unit: —
// Thread level: Game
// Phase: —
// Price: Cheap — копия спеки, без аллокаций.
// Source: —
// Since: —
inline OrderCtx MakeUserCtx(OrderSpec spec, uint32_t plugin, uint64_t tick,
                            OrderChain chain) noexcept {
  spec.origin = kOriginUser;
  if (spec.priority == Enum::OrderPriority::StandardCast)
    spec.priority = Enum::OrderPriority::PanicInterrupt;
  return MakeCtx(spec, plugin, tick, chain);
}

// What: проверка присутствия полей спеки (M-02 validate): тот же
// fail-closed набор, что у OrderSpec::ToBuilder, но без отправки — отказ
// типизирован (BadOrder/BadIssuer/...) и зеркалится в Ticket через Fail.
// Low-level: таблица дескрипторов, без вербов хоста.
// Cost: O(число дескрипторов), без аллокаций.
// Thread: игровой.
// Unit: —
// Thread level: Game
// Phase: —
// Price: Cheap — O(число дескрипторов), без аллокаций.
// Source: —
// Since: —
inline bool ValidateOrder(OrderCtx &c) noexcept {
  const auto built = c.spec.ToBuilder();
  if (built.IsOk())
    return true;
  const orders::OrderError e = *built.Err();
  const char *why = "invalid order";
  switch (e) {
  case orders::OrderError::BadOrder:
    why = "unknown order";
    break;
  case orders::OrderError::BadIssuer:
    why = "invalid issuer";
    break;
  case orders::OrderError::BadTarget:
    why = "target required";
    break;
  case orders::OrderError::BadAbility:
    why = "ability required";
    break;
  case orders::OrderError::BadPosition:
    why = "ground position required";
    break;
  case orders::OrderError::BadDirection:
    why = "direction required";
    break;
  default:
    break;
  }
  c.Fail(why, e);
  return false;
}

// Пробы мира для нормализации M-06 и свежести M-07: каждый null — пропуск
// соответствующей проверки (мир недоступен — звено не гадает, а пропускает).
struct NormProbes {
  bool (*is_walkable)(WorldPos pos) = nullptr;
  WorldPos (*clamp_to_walkable)(WorldPos pos, bool *ok) = nullptr;
  CEntity (*resolve_target)(CEntity t) = nullptr;
  bool (*is_ally)(CEntity a, CEntity b) = nullptr;
  bool (*is_attackable)(CEntity t) = nullptr;
  // Текущие версии мира M-07 (тик изменения цели/юнита): nullopt — пропуск
  // своей стороны, оба null — CheckFresh не вызывается. Задаёт хост из
  // кольца снимков (R); RunOrderPipeline сверяет с RememberVersions ордера.
  fn::Option<uint32_t> (*target_version)(CEntity t) = nullptr;
  fn::Option<uint32_t> (*unit_version)(CEntity u) = nullptr;
};

// What: нормализация M-06: NaN-координаты — отказ; clamp к проходимой точке;
// цель — к актуальному handle; атака союзника — отказ (не уходит в движок).
// Low-level: таблица RequiredArgs + пробы, без вербов хоста.
// Cost: O(1), без аллокаций.
// Thread: игровой.
// Unit: —
// Thread level: Game
// Phase: —
// Price: Cheap — O(1), без аллокаций.
// Source: —
// Since: —
inline bool NormalizeOrder(OrderCtx &c, const NormProbes &p) noexcept {
  using orders::OrderError;
  const uint8_t args = orders::RequiredArgs(c.spec.kind);
  if (args == 0xFFu) {
    c.Fail("unknown order", OrderError::BadOrder);
    return false;
  }
  if (orders::detail_orders::PublishesPosition(args)) {
    if (!c.spec.pos.HasValue()) {
      c.Fail("ground position required", OrderError::BadPosition);
      return false;
    }
    const WorldPos pos = *c.spec.pos;
    if (!orders::detail_orders::IsFinitePos(pos)) {
      c.Fail("non-finite position", OrderError::BadPosition);
      return false;
    }
    if (p.clamp_to_walkable != nullptr) {
      bool ok = false;
      const WorldPos fixed = p.clamp_to_walkable(pos, &ok);
      if (!ok) {
        c.Fail("no walkable point", OrderError::BadPosition);
        return false;
      }
      c.spec.pos = fn::Option<WorldPos>{fixed};
    } else if (p.is_walkable != nullptr && !p.is_walkable(pos)) {
      c.Fail("unwalkable point", OrderError::BadPosition);
      return false;
    }
  }
  if (orders::detail_orders::PublishesDirection(args)) {
    if (!c.spec.direction.HasValue()) {
      c.Fail("direction required", OrderError::BadDirection);
      return false;
    }
    const WorldPos d = *c.spec.direction;
    if (!orders::detail_orders::IsFinitePos(d)) {
      c.Fail("non-finite direction", OrderError::BadDirection);
      return false;
    }
  }
  if (orders::detail_orders::PublishesTarget(args)) {
    CEntity t = c.spec.target;
    if (p.resolve_target != nullptr)
      t = p.resolve_target(t);
    if (!t.IsValid()) {
      c.Fail("stale target handle", OrderError::BadTarget);
      return false;
    }
    c.spec.target = t;
    if (c.spec.kind == Enum::UnitOrder::AttackTarget && p.is_ally != nullptr &&
        p.is_ally(c.spec.issuer, t)) {
      c.Fail("attack on ally refused", OrderError::Denied);
      return false;
    }
    // Проба «цель можно атаковать» — только для атаки: у пробы нет kind/
    // issuer, и хост-реализация для атаки отклонила бы легитимный CastTarget
    // на союзника (хил) и MoveToTarget-follow.
    if (c.spec.kind == Enum::UnitOrder::AttackTarget &&
        p.is_attackable != nullptr && !p.is_attackable(t)) {
      c.Fail("target not attackable", OrderError::Denied);
      return false;
    }
  }
  if (orders::detail_orders::PublishesAbility(args) && !c.spec.ability.IsValid()) {
    c.Fail("ability required", OrderError::BadAbility);
    return false;
  }
  c.Advance(OrderLife::Normalized);
  // clamp/resolve_target выше правили ctx.spec; привязанный Ticket хранит
  // свою копию — синхронизировать, иначе EnsureSent уйдёт с исходной точкой.
  if (c.ticket != nullptr)
    c.ticket->SyncSpec(c.spec);
  return true;
}

// Порог дедупликации движений M-06: точки ближе 8 юнитов считаются одной
// (ключ квантуется к ячейкам этого размера от нуля карты).
inline constexpr float kMoveDedupeCell = 8.0f;

// What: ключ идемпотентности M-06 (юнит, вид, цель, параметры, очередь).
// Позиция движений квантуется к ячейкам kMoveDedupeCell (M-06: порог
// расстоянием вместо точных точек); направление — всегда целиком (x/y/z
// по битам): единичные векторы разных осей обязаны давать разные ключи,
// иначе второй разнонаправленный ордер ложно дедупится.
// Low-level: FNV-1a поверх полей спеки, без вербов.
// Cost: O(1), без аллокаций.
// Thread: любой поток.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — O(1), без аллокаций.
// Source: —
// Since: —
inline uint64_t IdempotencyKey(const OrderSpec &s) noexcept {
  uint64_t h = 14695981039346656037ULL;
  auto mix = [&](uint64_t w) noexcept {
    for (int i = 0; i < 8; ++i) {
      h ^= static_cast<uint64_t>((w >> (i * 8)) & 0xFFULL);
      h *= 1099511628211ULL;
    }
  };
  // Побайтовое микширование без квантования (направление и касты).
  auto mix_raw = [&](float v) noexcept {
    mix(static_cast<uint64_t>(std::bit_cast<uint32_t>(v)));
  };
  const bool grid = (SlotOf(s.kind) == OrderSlot::Move);
  // Ячейка floor-делением: trunc к нулю склеил бы −7 и +7 в ячейку 0 при
  // пороге 8 (ложная дедупликация на 14 юнитов). Ручной floor вместо
  // std::floor — заголовок CRT-free, <cmath> не тянем.
  auto mix_coord = [&](float v) noexcept {
    if (grid) {
      const float d = v / kMoveDedupeCell;
      // Range gate до int64-каста (та же идиома, что в dota::nav): NaN
      // проваливает сравнение, Inf/гигантское — границы; иначе каст — UB.
      // Сентинел детерминирован; такие точки всё равно режет NormalizeOrder,
      // а прямые вызовы ключа обязаны хотя бы не падать и не плыть.
      if (!(d > -1152921504606846976.0f && d < 1152921504606846976.0f)) {
        mix(0xC2B025FB5A7E4C3DULL);
        return;
      }
      int64_t q = static_cast<int64_t>(d);
      if (d < 0.0f && static_cast<float>(q) != d)
        --q;
      mix(static_cast<uint64_t>(q));
    } else {
      mix(static_cast<uint64_t>(std::bit_cast<uint32_t>(v)));
    }
  };
  mix(s.issuer.Id().raw);
  mix(static_cast<uint64_t>(s.kind));
  mix(s.target.Id().raw);
  mix(s.ability.Id().raw);
  mix(static_cast<uint64_t>(s.num));
  mix(s.queue ? 1u : 0u);
  if (s.pos.HasValue()) {
    const WorldPos p = *s.pos;
    mix_coord(p.x);
    mix_coord(p.y);
    mix_coord(p.z);
  }
  if (s.direction.HasValue()) {
    // Направление — параметр как есть, без grid-квантования позиции.
    const WorldPos d = *s.direction;
    mix_raw(d.x);
    mix_raw(d.y);
    mix_raw(d.z);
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
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: Cheap — O(Cap), без аллокаций.
  // Source: —
  // Since: —
  bool SeenOrAdd(uint64_t key, uint64_t tick, uint64_t window_ticks) noexcept {
    return SeenOrAddGrace(key, tick, window_ticks, window_ticks);
  }

  // What: проверить ключ с окном ожидаемого подтверждения (M-03): повтор
  // внутри max(window_ticks, expected_ticks) — дроп; просроченный ключ
  // обновляется и пропускается (намерение повторяют сверщики, Y-12).
  // Low-level: линейный скан кольца, без вербов хоста.
  // Cost: O(Cap), без аллокаций.
  // Thread: игровой.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: Cheap — O(Cap), без аллокаций.
  // Source: —
  // Since: —
  bool SeenOrAddGrace(uint64_t key, uint64_t tick, uint64_t window_ticks,
                      uint64_t expected_ticks) noexcept {
    const uint64_t hold =
        window_ticks > expected_ticks ? window_ticks : expected_ticks;
    for (uint32_t i = 0; i < n_; ++i) {
      const Entry &e = entries_[i];
      if (e.key == key && tick >= e.tick && tick - e.tick <= hold)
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
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: O(1).
  // Source: —
  // Since: —
  void Clear() noexcept {
    n_ = 0;
    head_ = 0;
  }

  // What: число запомненных ключей.
  // Low-level: поле, без вербов хоста.
  // Cost: O(1).
  // Thread: любой поток.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: O(1).
  // Source: —
  // Since: —
  uint32_t Size() const noexcept { return n_; }
};

// What: дедупликация M-06: одинаковый ключ внутри окна — повтор, ордер
// уходит в Failed(Denied) и не отправляется; новый ключ запоминается.
// Low-level: IdempotencyKey + DedupeWindow, без вербов хоста.
// Cost: O(Cap), без аллокаций.
// Thread: игровой.
// Unit: —
// Thread level: Game
// Phase: —
// Price: Cheap — O(Cap), без аллокаций.
// Source: —
// Since: —
template <size_t Cap>
bool DedupeOrder(OrderCtx &c, DedupeWindow<Cap> &w,
                 uint64_t window_ticks) noexcept {
  if (w.SeenOrAdd(IdempotencyKey(c.spec), c.tick, window_ticks)) {
    c.Fail("duplicate order", orders::OrderError::Denied);
    return false;
  }
  return true;
}

// What: дедупликация с окном ожидаемого подтверждения (M-03): повтор
// держится, пока не истёк max(window_ticks, expected_ack * фактор просрочки
// в тиках); просроченный ключ обновляется и пропускается. Без оценки
// (expected_ack == 0) — как обычная DedupeOrder.
// Low-level: IdempotencyKey + DedupeWindow::SeenOrAddGrace, без вербов.
// Cost: O(Cap), без аллокаций.
// Thread: игровой.
// Unit: —
// Thread level: Game
// Phase: —
// Price: Cheap — O(Cap), без аллокаций.
// Source: —
// Since: —
template <size_t Cap>
bool DedupeOrder(OrderCtx &c, DedupeWindow<Cap> &w, uint64_t window_ticks,
                 float tick_dt) noexcept {
  uint64_t expected_ticks = window_ticks;
  if (c.expected_ack.seconds > 0.0f && tick_dt > 0.0f) {
    const float t =
        (c.expected_ack.seconds * kNoAckOverdueFactor) / tick_dt;
    if (t > 0.0f && t < 9000000.0f)
      expected_ticks = static_cast<uint64_t>(t + 0.5f);
  }
  if (w.SeenOrAddGrace(IdempotencyKey(c.spec), c.tick, window_ticks,
                       expected_ticks)) {
    c.Fail("duplicate order", orders::OrderError::Denied);
    return false;
  }
  return true;
}

// What: коалесценция движений M-06: приказы движения одного юнита за один
// тик дают один, последний; остальные — Replaced("coalesced"); порядок прочих
// ордеров сохраняется. Движения разных тиков не смешиваются (поле tick),
// приказы игрока — с плагинными и чужие тиры между собой — тоже: их
// рассудит арбитраж (M-04/M-05), коалесценция их не давит.
// Уплотняет массив на месте, возвращает новую длину.
// Low-level: один проход с метками, без вербов хоста.
// Cost: O(n^2) при малых n, без аллокаций.
// Thread: игровой.
// Unit: —
// Thread level: Game
// Phase: —
// Price: Cheap — O(n^2) при малых n, без аллокаций.
// Source: —
// Since: —
inline uint32_t CoalesceMoves(OrderCtx *ctxs, uint32_t n) noexcept {
  if (ctxs == nullptr)
    return 0;
  auto is_out = [](OrderLife l) noexcept {
    return l == OrderLife::Failed || l == OrderLife::Replaced ||
           l == OrderLife::Done;
  };
  for (uint32_t i = 0; i < n; ++i) {
    if (ctxs[i].slot != OrderSlot::Move)
      continue;
    if (is_out(ctxs[i].life))
      continue;
    for (uint32_t j = i + 1; j < n; ++j) {
      if (ctxs[j].slot != OrderSlot::Move)
        continue;
      if (ctxs[j].tick != ctxs[i].tick)
        continue;
      if (ctxs[j].user_order != ctxs[i].user_order ||
          ctxs[j].tier != ctxs[i].tier)
        continue; // приказ игрока и чужой тир коалесценцией не давятся —
                  // их рассудит арбитраж (M-04/M-05), а не last-wins
      if (ctxs[j].spec.issuer.Id() == ctxs[i].spec.issuer.Id() &&
          !is_out(ctxs[j].life)) {
        ctxs[i].NoteReplacedBy(ctxs[j].plugin, "coalesced");
        // NoteReplacedBy — no-op поверх терминала: флаг только при реальном
        // переходе, иначе Done-ордер вылетел бы из батча без причины.
        if (ctxs[i].life == OrderLife::Replaced)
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

// Пользовательский фикс победителя для пары плагинов (M-05 п.3): настройка
// хоста «этот плагин главнее того на этом юните и слоте» — сильнее списка.
// Пина строго парная: срабатывает только когда бой идёт ровно между
// winner_plugin и loser_plugin; на третьего плагина не распространяется.
// loser_plugin == kNoPlugin — пина недооформлена и игнорируется (fail-closed).
struct Pin {
  uint64_t unit_raw = 0;
  OrderSlot slot = OrderSlot::Other;
  uint32_t winner_plugin = 0;
  uint32_t loser_plugin = kNoPlugin;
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
  Hash32 winner_origin = 0; // M-04: чьё намерение победило (User/Plugin/...)
  Hash32 loser_origin = 0;  // M-04: чьё намерение перебито
  const char *why = nullptr; // статическая причина ("higher tier", ...)
};

// What: арбитраж M-05 по (юнит, слот): выше тир побеждает; при равном тире
// приказ игрока бьёт не-игрок (M-04); затем уже Started; затем парный Pin
// пользователя (только для своей пары); затем порядок списка плагинов
// (меньший ранг сильнее, новый плагин — в конце). Other-ордера дерутся
// только внутри одного вида (Buyback не
// гасит Glyph). Проигравшие — Replaced с победителем, каждый бой — запись
// в журнал. Детерминирован: равный вход даёт равный исход (порядок входа —
// последний тай-брейк).
// Low-level: O(n^2) сравнений + RingBuffer журнала, без вербов хоста.
// Cost: без аллокаций; журнал — кольцо (старые бои вытесняются).
// Thread: игровой поток, фаза Commit.
// Unit: —
// Thread level: Game
// Phase: игровой поток, фаза Commit.
// Price: Cheap — без аллокаций; журнал — кольцо (старые бои вытесняются).
// Source: —
// Since: —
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
      if (ctxs[i].slot == OrderSlot::Other &&
          ctxs[j].spec.kind != ctxs[i].spec.kind)
        continue; // Buyback не гасит Glyph: Other дерутся внутри вида
      // Бой за (юнит, слот): выбираем победителя из пары детерминированно.
      const OrderCtx &a = ctxs[i];
      const OrderCtx &b = ctxs[j];
      uint32_t win = i;
      const char *why = "higher tier";
      if (b.tier != a.tier) {
        win = (static_cast<uint8_t>(b.tier) > static_cast<uint8_t>(a.tier))
                  ? j
                  : i;
      } else if (a.user_order != b.user_order) {
        win = a.user_order ? i : j;
        why = "user order"; // M-04: приказ игрока при равном тире не
                            // перебивается никем — раньше started/пин/списка
      } else if (b.started != a.started) {
        win = b.started ? j : i;
        why = "incumbent started";
      } else {
        bool pinned = false;
        if (pins != nullptr) {
          for (uint32_t k = 0; k < n_pins; ++k) {
            if (pins[k].unit_raw != a.spec.issuer.Id().raw ||
                pins[k].slot != a.slot ||
                pins[k].winner_plugin == kNoPlugin ||
                pins[k].loser_plugin == kNoPlugin)
              continue;
            const bool is_pair =
                (pins[k].winner_plugin == a.plugin &&
                 pins[k].loser_plugin == b.plugin) ||
                (pins[k].winner_plugin == b.plugin &&
                 pins[k].loser_plugin == a.plugin);
            if (is_pair) {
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
      c.winner_origin = ctxs[win].spec.origin;
      c.loser_origin = ctxs[lose].spec.origin;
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

// Итог батча тика: уплотнённая длина (валидны ctxs[0, kept)) и число боёв.
struct BatchResult {
  uint32_t kept = 0;
  uint32_t conflicts = 0;
};

// What: батч тика M-02 п.3 + M-06: сначала коалесценция движений за тик,
// затем арбитраж по (юнит, слот).
// Low-level: CoalesceMoves + Arbitrate, без вербов хоста.
// Cost: без аллокаций; журнал — кольцо (старые бои вытесняются).
// Thread: игровой поток, фаза Commit.
// Unit: —
// Thread level: Game
// Phase: игровой поток, фаза Commit.
// Price: Cheap — без аллокаций; журнал — кольцо (старые бои вытесняются).
// Source: —
// Since: —
template <size_t Cap>
BatchResult ArbitrateBatch(OrderCtx *ctxs, uint32_t n,
                           const uint32_t *plugin_rank, uint32_t n_ranks,
                           const Pin *pins, uint32_t n_pins,
                           fn::RingBuffer<Conflict, Cap> &journal,
                           uint64_t tick) noexcept {
  if (ctxs == nullptr)
    return BatchResult{};
  const uint32_t kept = CoalesceMoves(ctxs, n);
  const uint32_t conflicts = Arbitrate<Cap>(ctxs, kept, plugin_rank, n_ranks,
                                            pins, n_pins, journal, tick);
  return BatchResult{kept, conflicts};
}

// What: единственный путь ордера в игру (M-02 п.2–4): стадии Validate →
// Normalize → Dedupe → Policy/UserGuard/Arbitrate/Commit. Звенья своей стадии
// бегут ДО встроенного шага стадии (кастомная логика участвует в стадии, а
// не догоняет её: Dedupe-звено видит ордер раньше builtin-дедупа), встроенный
// шаг — после (инвариант enforced). Replace от звена (подмена ctx.spec без
// next) — успех после повторных Validate/Normalize подмены: подмена
// коммитится и возвращается вызывающему (ордер не теряется). Любой другой
// отказ типизирован (error + зеркало в Ticket), звено без прав останавливает
// ордер до вызова. Оптимистическая проверка M-07 — внутри (пробы версий из
// NormProbes; без проб — пропуск, мир недоступен). Строгий контракт: пробы
// стоят — ордер обязан помнить версии (RememberVersions теми же пробами),
// иначе несовпадение с миром — Stale, а не пропуск. Вызывает плагин в фазе
// Commit; арбитраж батча — раньше через ArbitrateBatch, отправка — позже
// через Ticket (привязанный тикет без прогона EnsureSent не отправляет).
// Low-level: слайсы RunStageSlice + ValidateOrder + NormalizeOrder +
// CheckFresh + DedupeOrder.
// Cost: O(звенья + окно дедупа), без аллокаций.
// Thread: игровой поток, фаза Commit.
// Unit: —
// Thread level: Game
// Phase: игровой поток, фаза Commit.
// Price: Cheap — O(звенья + окно дедупа), без аллокаций.
// Source: —
// Since: —
template <size_t Cap>
LinkFlow RunOrderPipeline(OrderCtx &ctx, PipeRunner<OrderCtx> &links,
                         const PipeAuth &auth, const NormProbes &probes,
                         DedupeWindow<Cap> *dedupe,
                         uint64_t dedupe_window_ticks,
                         float tick_dt = 1.0f / 30.0f) noexcept {
  // Слайсы стадий на стеке тика: сохраняют резолвленный порядок внутри
  // стадии. Манифест — единственный источник звеньев продакшена
  // (kMaxManifestOrderLinks — предел и здесь: больше — отказ, не тихий срез).
  // Рёбра before:/after: между разными стадиями влияют на проверку загрузки
  // (циклы ловит ResolveOrder), но исполнение группирует по стадиям: стадия
  // доминирует над ребром (M-18: «стадия, затем приоритет, затем ID»).
  static constexpr uint32_t kValidate = 0, kNormalize = 1, kDedupe = 2,
                            kRest = 3;
  const LinkDecl<OrderCtx> *slices[4][kMaxManifestOrderLinks]{};
  uint32_t counts[4]{};
  if (links.n > 0) {
    if (links.chain == nullptr) {
      ctx.Fail("link chain without storage", orders::OrderError::Internal);
      return LinkFlow::Stop;
    }
    if (links.n > kMaxManifestOrderLinks) {
      ctx.Fail("too many links", orders::OrderError::Internal);
      return LinkFlow::Stop;
    }
    for (uint32_t k = 0; k < links.n; ++k) {
      const LinkDecl<OrderCtx> *d = links.chain[k];
      if (d == nullptr || d->fn == nullptr) {
        ctx.Fail("link without function", orders::OrderError::Internal);
        return LinkFlow::Stop;
      }
      uint32_t s = kRest;
      if (d->stage == PipeStage::Validate)
        s = kValidate;
      else if (d->stage == PipeStage::Normalize)
        s = kNormalize;
      else if (d->stage == PipeStage::Dedupe)
        s = kDedupe;
      slices[s][counts[s]++] = d;
    }
  }
  // Хвост подмены (Replace): звено подменило спеку без next — остаток
  // пропускается. Подмена коммитится только после повторных Validate/
  // Normalize: звено могло подставить невалидную спеку, и ловить её лишь
  // ToBuilder при отправке — поздно. Отказ перепроверки — Stop.
  auto commit_replaced = [&]() noexcept -> LinkFlow {
    if (ctx.life == OrderLife::Failed || ctx.life == OrderLife::Replaced ||
        ctx.life == OrderLife::Done)
      return LinkFlow::Stop; // решение звена уже учтено, коммитить нечего
    if (!ValidateOrder(ctx) || !NormalizeOrder(ctx, probes))
      return LinkFlow::Stop;
    if (ctx.ticket != nullptr) {
      ctx.ticket->SyncSpec(ctx.spec);
      ctx.ticket->NotePipePassed();
    }
    ctx.Advance(OrderLife::PolicyChecked);
    ctx.Advance(OrderLife::Committed);
    return LinkFlow::Replace;
  };
  // Fail-closed: звено вернуло Stop, но ctx в терминал не перевело — снятый
  // ордер не должен уйти: типизированный отказ зеркалится в Ticket через Fail.
  auto stop_undecided = [&]() noexcept -> LinkFlow {
    if (ctx.life != OrderLife::Failed && ctx.life != OrderLife::Replaced &&
        ctx.life != OrderLife::Done)
      ctx.Fail("link stopped order", orders::OrderError::Vetoed);
    return LinkFlow::Stop;
  };
  LinkFlow f = RunStageSlice(slices[kValidate], counts[kValidate], ctx, auth);
  if (f == LinkFlow::Replace)
    return commit_replaced();
  if (f != LinkFlow::Continue)
    return stop_undecided();
  if (!ValidateOrder(ctx))
    return LinkFlow::Stop;
  f = RunStageSlice(slices[kNormalize], counts[kNormalize], ctx, auth);
  if (f == LinkFlow::Replace)
    return commit_replaced();
  if (f != LinkFlow::Continue)
    return stop_undecided();
  if (!NormalizeOrder(ctx, probes))
    return LinkFlow::Stop;
  // Оптимистическая проверка M-07: версии сошлись — дальше; цель/юнит
  // изменились — Failed(Stale), мёртвая цель в отправку не уходит.
  {
    uint32_t cur_target = ctx.target_version;
    uint32_t cur_unit = ctx.unit_version;
    bool have = false;
    if (probes.target_version != nullptr) {
      const fn::Option<uint32_t> v =
          probes.target_version(ctx.spec.target);
      if (v.HasValue()) {
        cur_target = *v;
        have = true;
      }
    }
    if (probes.unit_version != nullptr) {
      const fn::Option<uint32_t> v = probes.unit_version(ctx.spec.issuer);
      if (v.HasValue()) {
        cur_unit = *v;
        have = true;
      }
    }
    if (have && !ctx.CheckFresh(cur_target, cur_unit))
      return LinkFlow::Stop;
  }
  f = RunStageSlice(slices[kDedupe], counts[kDedupe], ctx, auth);
  if (f == LinkFlow::Replace)
    return commit_replaced();
  if (f != LinkFlow::Continue)
    return stop_undecided();
  // Дедуп с окном ожидаемого подтверждения (M-03): повтор внутри
  // max(window_ticks, expected_ack * фактор просрочки) — дроп; просроченный
  // ключ обновляется и пропускается. Без оценки — обычное окно.
  if (dedupe != nullptr &&
      !DedupeOrder(ctx, *dedupe, dedupe_window_ticks, tick_dt))
    return LinkFlow::Stop;
  f = RunStageSlice(slices[kRest], counts[kRest], ctx, auth);
  if (f == LinkFlow::Replace)
    return commit_replaced();
  if (f != LinkFlow::Continue)
    return stop_undecided();
  if (ctx.life == OrderLife::Failed || ctx.life == OrderLife::Replaced)
    return LinkFlow::Stop;
  // Звенья могли править спеку (Mutate): конвейер владеет приказом, тикет
  // везёт копию — синхронизировать перед отправкой. Успех latch'ится.
  if (ctx.ticket != nullptr) {
    ctx.ticket->SyncSpec(ctx.spec);
    ctx.ticket->NotePipePassed();
  }
  ctx.Advance(OrderLife::PolicyChecked);
  ctx.Advance(OrderLife::Committed);
  return LinkFlow::Continue;
}

// Шаг саги M-08: run — глагол (true = шаг прошёл), comp — компенсация.
// Оба — noexcept без захватов крупнее кадра: сага исполняется синхронно.
// status — итог шага после Saga::Run (Intent до прогона, Done/Failed после);
// ордерные шаги должны возвращать Ticket.Ok() (или жизнь == Done): true
// означает «шаг выполнен», и компенсация считает выполненными ровно их.
template <class RunFn, class CompFn> struct SagaStep {
  RunFn run;
  CompFn comp;
  OrderLife status = OrderLife::Intent;
};

// Узел саги для инспектора M-08/M-21: один узел на всю последовательность
// (total шагов, done выполненных, индекс провала, итог).
struct SagaNode {
  uint32_t total = 0;
  uint32_t done = 0;
  uint32_t failed_at = 0;
  bool ok = false;
};

// Последовательность шагов M-08 с компенсацией: провал шага i запускает
// comp завершённых шагов в обратном порядке. Исполняется через обычные
// ордера конвейера; прогресс виден в инспекторе как один узел (см. Node).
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
  // порядке и Result{false, i, i}. Статусы шагов и узел обновляются.
  // Low-level: развёртка tuple по индексу, без вербов сверх шагов.
  // Cost: O(число шагов), без аллокаций.
  // Thread: игровой.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: Cheap — O(число шагов), без аллокаций.
  // Source: —
  // Since: —
  Result Run() noexcept {
    ResetSteps<0>();
    const Result r = RunAt<0>();
    last_ = r;
    return r;
  }

  // What: узел саги для инспектора (M-08: «один узел»): сколько шагов всего
  // и выполнено, где провал, итог. До первого Run — total с ok=false.
  // Low-level: поля, без вербов хоста.
  // Cost: ноль.
  // Thread: игровой.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: ноль.
  // Source: —
  // Since: —
  SagaNode Node() const noexcept {
    const uint32_t total = static_cast<uint32_t>(sizeof...(Steps));
    const uint32_t done = last_.ok ? total : last_.failed_at;
    return SagaNode{total, done, last_.failed_at, last_.ok};
  }

  // What: статус шага I после Run (Intent/Done/Failed) — точечный readout
  // узла для инспектора.
  // Low-level: поле tuple, без вербов хоста.
  // Cost: ноль.
  // Thread: игровой.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: ноль.
  // Source: —
  // Since: —
  template <size_t I> OrderLife StatusAt() const noexcept {
    static_assert(I < sizeof...(Steps), "Saga step index out of range");
    return std::get<I>(steps_).status;
  }

private:
  std::tuple<Steps...> steps_;
  Result last_{false, 0, 0};

  // What: сброс статусов шагов в Intent перед прогоном (внутреннее для Run).
  // Low-level: развёртка tuple, без вербов.
  // Cost: O(число шагов).
  // Thread: игровой.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: O(число шагов).
  // Source: —
  // Since: —
  template <size_t I> void ResetSteps() noexcept {
    if constexpr (I < sizeof...(Steps)) {
      std::get<I>(steps_).status = OrderLife::Intent;
      ResetSteps<I + 1>();
    }
  }

  // What: рекурсивный прогон шагов начиная с I (внутреннее для Run).
  // Low-level: развёртка tuple, без вербов сверх шагов.
  // Cost: O(оставшиеся шаги), без аллокаций.
  // Thread: игровой.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: Cheap — O(оставшиеся шаги), без аллокаций.
  // Source: —
  // Since: —
  template <size_t I> Result RunAt() noexcept {
    if constexpr (I >= sizeof...(Steps)) {
      return Result{true, static_cast<uint32_t>(sizeof...(Steps)), 0};
    } else {
      if (!std::get<I>(steps_).run()) {
        std::get<I>(steps_).status = OrderLife::Failed;
        return Result{false, static_cast<uint32_t>(I),
                      CompensateDown<I>()};
      }
      std::get<I>(steps_).status = OrderLife::Done;
      return RunAt<I + 1>();
    }
  }

  // What: компенсации шагов [0, I) в обратном порядке (внутреннее для Run).
  // Low-level: развёртка tuple, без вербов сверх comp.
  // Cost: O(I), без аллокаций.
  // Thread: игровой.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: Cheap — O(I), без аллокаций.
  // Source: —
  // Since: —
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
// Unit: —
// Thread level: Any
// Phase: —
// Price: ноль.
// Source: —
// Since: —
template <class... Steps>
constexpr Saga<Steps...>::Saga(Steps... steps) noexcept
    : steps_(steps...) {}

// Оценка задержки Sent→Acked по виду ордера (M-03/O-22): скользящие медиана
// и квантиль по последним подтверждениям. Хост ведёт такую оценку на каждый
// вид и отдаёт как g.Net().OrderLatency(); прогноз (A-11), антифейл (O) и
// планировщики (I) считают по ней, «когда действие реально начнётся».

// What: скользящая оценка задержки одного вида ордера: кольцо последних Cap
// выборок, медиана и квантиль — в Estimate с доверием по заполненности.
// Тикрейт учитывается квантованием медианы вверх до целого тика.
// Low-level: fn::Distribution поверх Duration, без вербов хоста.
// Cost: O(Cap^2) на чтение (сортировка вставками), O(1) на Observe.
// Thread: любой (владелец синхронизирует сам).
template <size_t Cap = 16> struct LatencyEstimator {
  static_assert(Cap > 0, "LatencyEstimator needs Cap > 0");

  // What: положить замер Sent→Acked (неположительный — игнор, не выборка).
  // Low-level: одна копия в кольцо, без вербов хоста.
  // Cost: O(1), без аллокаций.
  // Thread: любой (владелец синхронизирует сам).
  void Observe(Duration sample) noexcept {
    if (sample.seconds > 0.0f)
      samples_.Push(sample);
  }

  // What: число хранимых выборок (0..Cap).
  // Low-level: поле кольца, без вербов хоста.
  // Cost: O(1).
  // Thread: любой.
  uint32_t Size() const noexcept { return samples_.Size(); }

  // What: медиана задержки (пусто — None).
  // Low-level: квантиль 0.5 кольца, без вербов хоста.
  // Cost: O(Cap^2), без аллокаций.
  // Thread: любой.
  fn::Option<Duration> Median() const noexcept {
    return samples_.Quantile(0.5f);
  }

  // What: квантиль задержки q в [0, 1] (пусто — None).
  // Low-level: квантиль кольца, без вербов хоста.
  // Cost: O(Cap^2), без аллокаций.
  // Thread: любой.
  fn::Option<Duration> Tail(float q) const noexcept {
    return samples_.Quantile(q);
  }

  // What: сбросить выборки (граница матча/записи).
  // Low-level: присваивание пустого кольца, без вербов хоста.
  // Cost: O(Cap).
  // Thread: любой.
  void Clear() noexcept { samples_ = fn::Distribution<Duration, Cap>{}; }

  // What: оценка задержки как Estimate (M-03/O-22): значение — медиана,
  // квантованная вверх до целого тика; доверие — заполненность кольца;
  // пусто — нулевое значение с доверием 0. Модель — FNV("order-ack-latency").
  // Low-level: медиана + целочисленная арифметика, без вербов хоста.
  // Cost: O(Cap^2), без аллокаций.
  // Thread: любой.
  fn::Estimate<Duration> Estimate(float tick_hz = 30.0f) const noexcept {
    constexpr uint32_t kModel = fn::Fnv1a32("order-ack-latency");
    const fn::Option<Duration> med = Median();
    if (!med.HasValue())
      return fn::Estimate<Duration>{Duration{0.0f}, 0.0f, kModel};
    float seconds = (*med).seconds;
    if (tick_hz > 0.0f) {
      const float tick_dt = 1.0f / tick_hz;
      const float t = seconds / tick_dt;
      if (t > 0.0f && t < 9000000.0f) {
        int32_t q = static_cast<int32_t>(t);
        if (static_cast<float>(q) < t)
          ++q;
        seconds = static_cast<float>(q) * tick_dt;
      }
    }
    const float confidence =
        static_cast<float>(samples_.Size()) / static_cast<float>(Cap);
    return fn::Estimate<Duration>{
        Duration{seconds}, confidence > 1.0f ? 1.0f : confidence, kModel};
  }

  fn::Distribution<Duration, Cap> samples_{};
};

// What: оценка задержки по видам ордера (M-03: хост ведёт её для каждого
// вида): до Kinds слотов с вытеснением самого редкого; неизвестный вид —
// пустая оценка с доверием 0, а не тихое значение чужого вида.
// Low-level: линейный скан слотов, без вербов хоста.
// Cost: O(Kinds) на обращение, без аллокаций.
// Thread: любой (владелец синхронизирует сам).
template <size_t Kinds = 8, size_t Cap = 16> struct LatencyTable {
  static_assert(Kinds > 0, "LatencyTable needs Kinds > 0");
  struct Slot {
    Enum::UnitOrder kind = Enum::UnitOrder::None;
    LatencyEstimator<Cap> est{};
    uint32_t uses = 0;
  };
  Slot slots_[Kinds]{};

  // What: положить замер Sent→Acked для вида ордера (см. Observe).
  // Low-level: скан слотов + Observe, без вербов хоста.
  // Cost: O(Kinds), без аллокаций.
  // Thread: любой (владелец синхронизирует сам).
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(Kinds), без аллокаций.
  // Source: —
  // Since: —
  void Observe(Enum::UnitOrder kind, Duration sample) noexcept {
    if (kind == Enum::UnitOrder::None || !(sample.seconds > 0.0f))
      return; // пустой вид и неположительный замер — не выборки: слот не
              // занимается и полезная оценка не вытесняется
    Slot *hit = nullptr;
    Slot *free = nullptr;
    Slot *rare = &slots_[0];
    for (uint32_t i = 0; i < Kinds; ++i) {
      if (slots_[i].kind == kind) {
        hit = &slots_[i];
        break;
      }
      if (free == nullptr && slots_[i].kind == Enum::UnitOrder::None)
        free = &slots_[i];
      if (slots_[i].uses < rare->uses)
        rare = &slots_[i];
    }
    if (hit == nullptr) {
      hit = (free != nullptr) ? free : rare;
      hit->kind = kind;
      hit->est.Clear();
      hit->uses = 0;
    }
    ++hit->uses;
    hit->est.Observe(sample);
  }

  // What: оценка задержки вида ордера (неизвестный вид — доверие 0).
  // Low-level: скан слотов + LatencyEstimator::Estimate, без вербов.
  // Cost: O(Kinds + Cap^2), без аллокаций.
  // Thread: любой.
  // Unit: Duration (тип возврата)
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(Kinds + Cap^2), без аллокаций.
  // Source: —
  // Since: —
  fn::Estimate<Duration> EstimateFor(Enum::UnitOrder kind,
                                     float tick_hz = 30.0f) const noexcept {
    for (uint32_t i = 0; i < Kinds; ++i) {
      if (slots_[i].kind == kind)
        return slots_[i].est.Estimate(tick_hz);
    }
    return fn::Estimate<Duration>{
        Duration{0.0f}, 0.0f, fn::Fnv1a32("order-ack-latency")};
  }
};

// What: поставить ордеру ожидаемое время подтверждения (M-03) из оценки
// задержки вида: медиана оценки — в ctx.expected_ack и в привязанный тикет
// (ExpectAck); пустая оценка (доверие 0) — no-op, старый срок не затирается.
// Low-level: LatencyEstimator::Estimate + поля, без вербов хоста.
// Cost: O(Cap^2), без аллокаций.
// Thread: игровой.
// Unit: —
// Thread level: Game
// Phase: —
// Price: Cheap — O(Cap^2), без аллокаций.
// Source: —
// Since: —
template <size_t Cap>
void ApplyExpectedAck(OrderCtx &ctx, const LatencyEstimator<Cap> &est,
                      float tick_hz = 30.0f) noexcept {
  const fn::Estimate<Duration> e = est.Estimate(tick_hz);
  if (e.Confidence() <= 0.0f)
    return;
  ctx.expected_ack = e.Raw();
  if (ctx.ticket != nullptr)
    ctx.ticket->ExpectAck(e.Raw());
}

// Исход звена UserGuard по приказу игрока (M-04): каждое вмешательство
// (отмена или правка — блинк в пустоту, каст в неуязвимого) пишется сюда и
// в привязанный тикет; это же — данные инспектора и уведомления на экране.
enum class UserGuardVerdict : uint8_t {
  Allowed = 0,  // звено пропустило приказ игрока без изменений
  Cancelled = 1, // звено сняло приказ (ctx.Stop, зеркало в тикет)
  Fixed = 2,     // звено поправило аргументы, приказ идёт дальше
};

// Запись журнала UserGuard M-04/M-21 (контракт данных для панели и инспектора:
// тик, юнит, плагин звена, решение, статическая причина, имя звена).
struct UserGuardDecision {
  uint64_t tick = 0;
  uint64_t unit_raw = 0;
  uint32_t plugin = 0; // плагин звена UserGuard (панель винит его, не автора)
  UserGuardVerdict verdict = UserGuardVerdict::Allowed;
  const char *note = nullptr; // статическая причина решения
  const char *link = nullptr; // имя звена из декларации (статика, не автор)
};

// What: зафиксировать решение UserGuard по приказу игрока (M-04): запись в
// журнал (для панели и инспектора) + зеркало в тикет; Cancelled дополнительно
// снимает ордер через Stop(Vetoed). Вызывается звеном UserGuard-стадии
// (право kCapUserOrders уже проверено раннером) после его решения; guard_plugin
// и link_name — свои из декларации звена, а не автор ордера из ctx.
// Low-level: поля + Ticket::NoteFailed при отмене, без вербов хоста.
// Cost: O(1) + Push в кольцо, без аллокаций.
// Thread: игровой поток, фаза Commit.
// Unit: —
// Thread level: Game
// Phase: игровой поток, фаза Commit.
// Price: Cheap — O(1) + Push в кольцо, без аллокаций.
// Source: —
// Since: —
template <size_t Cap>
void NoteUserGuard(OrderCtx &ctx,
                   fn::RingBuffer<UserGuardDecision, Cap> &journal,
                   UserGuardVerdict verdict, const char *note,
                   uint32_t guard_plugin,
                   const char *link_name = nullptr) noexcept {
  UserGuardDecision d{};
  d.tick = ctx.tick;
  d.unit_raw = ctx.spec.issuer.Id().raw;
  d.plugin = guard_plugin;
  d.verdict = verdict;
  d.note = note;
  d.link = link_name;
  journal.Push(d);
  if (verdict == UserGuardVerdict::Cancelled)
    ctx.Stop(note != nullptr ? note : "user order cancelled");
}

// Повторное нажатие мимо UserGuard (M-04): игрок нажал ту же команду снова —
// звено пропускает её без отмены/правки. Окно задаёт хост (настройка).
// Звено сверяет IdempotencyKey спеки: совпал в окне — next без вмешательства.
struct UserGuardRepeat {
  uint64_t key = 0;
  uint64_t tick = 0;
  bool armed = false;

  // What: запомнить обработанное нажатие (звать после пропуска/решения).
  // Low-level: три поля, без вербов хоста.
  // Cost: ноль.
  // Thread: игровой.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: ноль.
  // Source: —
  // Since: —
  void Remember(uint64_t pressed_key, uint64_t pressed_tick) noexcept {
    key = pressed_key;
    tick = pressed_tick;
    armed = true;
  }

  // What: та же команда в окне — пропустить мимо UserGuard (true); чужая
  // команда или окно вышло — обычная проверка (false).
  // Low-level: сравнение ключа и тиков, без вербов хоста.
  // Cost: ноль.
  // Thread: игровой.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: ноль.
  // Source: —
  // Since: —
  bool ShouldBypass(uint64_t pressed_key, uint64_t now_tick,
                    uint64_t window_ticks) const noexcept {
    return armed && pressed_key == key && now_tick >= tick &&
           now_tick - tick <= window_ticks;
  }
};

// Звено EngineLimit (M-09): единственное ограничение частоты ордеров — то,
// что требует сам клиент. Стоит последним перед record/send (стадия Commit,
// максимальный приоритет), снять его не может ни один плагин: декларация
// ниже — каноническая форма хоста (scope Global + op EngineGuard), в тике
// её пропускает только PipeAuth хоста (см. LinkAllowed).
inline constexpr std::string_view kEngineLimitLinkName = "engine-limit";

// What: каноническая декларация звена лимита движка (M-09): хост кладёт её с
// собственной fn последним в стадию Commit; не-хосту AuthorizeOrderLinks и
// RunPipeChecked отказывают (NeedHost/Denied), снять звено нельзя.
// Low-level: заполнение полей LinkDecl, без вербов хоста.
// Cost: ноль.
// Thread: любой (вызывается один раз при загрузке хоста).
// Unit: —
// Thread level: Any
// Phase: —
// Price: ноль.
// Source: —
// Since: —
inline LinkDecl<OrderCtx> EngineLimitDecl(
    LinkFlow (*fn)(OrderCtx &ctx, Next<OrderCtx> next) noexcept) noexcept {
  LinkDecl<OrderCtx> d{};
  d.name = kEngineLimitLinkName;
  d.stage = PipeStage::Commit;
  d.prio = 32767;
  d.scope = LinkScope::Global;
  d.op = LinkOp::EngineGuard;
  d.fn = fn;
  return d;
}

// Окно частоты EngineLimit (M-09): сколько ордеров уходит за window_ticks;
// окно вышло — счётчик с нуля. Хост осушает ждущих по тиру (высокий первым),
// затем Admit по очереди; Override (паника) окно не держит. Ждущий ордер
// звено помечает через ctx.ticket->NoteLimitWait — ожидание видно в тикете.
struct EngineLimitWindow {
  uint32_t budget_per_window = 0;
  uint64_t window_ticks = 1;
  uint64_t window_start = 0;
  uint32_t used = 0;

  // What: влезет ли ордер тира в текущее окно (да — счётчик растёт).
  // Low-level: сравнение тиков и счётчика, без вербов хоста.
  // Cost: ноль.
  // Thread: игровой.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: ноль.
  // Source: —
  // Since: —
  bool Admit(OrderTier tier, uint64_t tick) noexcept {
    if (window_ticks == 0)
      return true; // окно не настроено — открыто
    if (tick < window_start || tick - window_start >= window_ticks) {
      window_start = tick;
      used = 0;
    }
    if (used < budget_per_window) {
      ++used;
      return true;
    }
    return tier == OrderTier::Override;
  }
};

} // namespace dota::order_pipe
