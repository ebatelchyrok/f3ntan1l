#pragma once

// SAM-126 [D2]: плагин как одна структура.
//
// Форма §3.1 из docs/sdk_v4_runtime_and_dx.md: хост находит колбэки по
// сигнатурам через концепты, фаза тика и affinity выражены типом
// Tick<TickPhase::X>, подписки живут ровно столько, сколько экземпляр.
//
//   struct LionCombo {
//     void Think(Tick<TickPhase::Think> t, WorldView& w) { ... }
//     void Orders(Tick<TickPhase::Orders> o, WorldView& w) { ... }
//     void Draw(Tick<TickPhase::Draw> d, WorldView& w) { ... }
//     void OnEvent(const EntityHurtEvent& ev) { ... }
//     bool OnLoad() { ... }
//     void OnUnload() { ... }
//   };
//   inline constexpr auto kPlugin = Plugin<LionCombo>{.name = "Lion combo"};
//
// Всё опционально; второй параметр (WorldView&) тоже: Think/Draw/Orders
// можно объявлять с одним Tick. Опечатка в узнаваемом имени (Think/Draw/
// Orders с неверной сигнатурой) — static_assert с ожидаемой сигнатурой,
// а не тихое игнорирование.
//
// SAM-198 (plan_v3 B3-2): контекстная форма вместо Tick/WorldView —
// `void Think(GameCtx&)`, `void Orders(GameCtx&)`, `bool OnLoad(InitCtx&)`,
// `void OnUnload(InitCtx&)`; владеющие поля (Script, Every, Watch, HookSub)
// шагает/гасит хост через fn::reflect, ручных Step()/Cancel() нет. Обе формы
// сразу запрещены. Подробности и таблица миграции: docs/api_migration.md.
//
// Low-level эквивалент: ручной DotaPluginEntry + AutoWireCallbacks +
// SubscribeTrackedHook (см. menu_and_callbacks.hpp); этот заголовок лишь
// сворачивает их в форму выше. Фазы — dota/phase.hpp (переиспользован:
// PhaseBeacon/PhaseGate/PhaseScheduler), классические On* — AutoWire
// (переиспользован, старые плагины не тронуты).
//
// Инварианты AGENTS.md: без макросов, исключений, RTTI; только fn:: и
// dota:: value-типы, без std-контейнеров и аллокаций на горячем пути;
// точка входа — однострочный DotaPluginEntry поверх инстанцирования
// PluginEntry<T> (видят оба бэкенда: Direct DLL и COFF-аудит externals
// в CI). Think стреляет только при маяке Think (гейт, как у Orders);
// Spawn(task) — корутина §3.1 с шагом на игровом тике.

#include "dota/config.hpp"
#include "dota/context.hpp"
#include "dota/human_errors.hpp"
#include "dota/menu_and_callbacks.hpp"
#include "dota/phase.hpp"
#include "dota/query.hpp"
#include "dota/reload.hpp"
#include "dota/scopes.hpp"

#include <type_traits>
#include <utility>

namespace dota {

// Вид на мир для новых колбэков. Имя World занято namespace World (запросы
// World::Heroes() и т.д.), поэтому параметр §3.1 `World&` здесь — тонкий
// value-тип без состояния: те же запросы, ноль цены, ноль нового состояния.
struct WorldView {
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  CHero LocalHero() const noexcept { return ::dota::Heroes::GetLocal(); }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  auto Heroes() const noexcept { return ::dota::Entities::Heroes(); }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  auto Creeps() const noexcept { return ::dota::Entities::Creeps(); }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  float Time() const noexcept { return GameRules::GetDOTATime(false, true); }
};

namespace detail_plugin {

// Распознавание корутины dota::Task для перегрузки Spawn(task) §3.1:
// шаблонный Spawn(Fn&&) её не забирает (иначе static_assert про nothrow
// void() ударил бы по корутине вместо выбора перегрузки под Task).
template <typename T> struct IsTask : std::false_type {};
template <typename T> struct IsTask<Task<T>> : std::true_type {};

// Defined below; declared here so Phase<P>::Spawn can name them.
template <typename Fn> void EnqueueOwned(Fn &&fn) noexcept;
inline void EnqueueCoroOwned(Task<void> &&task) noexcept;

} // namespace detail_plugin

// Контекст фазы тика. Возможности — по фазе, проверяет компилятор:
//   Orders() — только у Tick<TickPhase::Orders> (из Draw/Think вызвать
//     нельзя: члена нет, код не собирается);
//   Spawn()  — продолжение на игровом тике в scope плагина (отмена при
//     выгрузке через Jobs_CancelByOwner + sweep трекера); нет у Draw —
//     там только отрисовка. Перегрузка Spawn(Task<void>&&) — корутина §3.1:
//     t.Spawn(Combo(me, target)), шаг на игровом тике до готовности.
// Low-level эквивалент: PhaseBeacon::Current() + PhaseGate::SubmitPhased /
// PhaseScheduler<P>::Enqueue + Jobs_EnqueueMainTick с owner-токеном.
template <TickPhase P> struct Tick {
  static constexpr TickPhase kPhase = P;
  static constexpr bool kIsOrders = (P == TickPhase::Orders);
  static constexpr bool kIsDraw = (P == TickPhase::Draw);

  // Эмиттер ордеров: существует только в фазе Orders. Вызов идёт напрямую
  // в Order_Submit — маяк уже Orders, откладывать нечего. Вне Orders фазы
  // ордера копятся через PhaseGate::SubmitPhased и уходят во FlushPhased
  // из Orders-колбэка (см. эталон plugins/sam126_lion_combo.cpp).
  struct OrderEmitter {
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    bool Submit(const OrderEvent &ev, int32_t priority = 0,
                uint32_t ttl_ms = 500) const noexcept {
      // Пояс поверх типа: Tick<Orders>, собранный вручную вне фазы Orders,
      // физически не выдаёт — ордер дропается с диагностикой, а не уходит
      // не в той фазе (см. PhaseGate::SubmitPhased для накопления).
      if (PhaseBeacon::Current() != TickPhase::Orders) {
        FN_ASSERT(false, "Tick<Orders>::Submit outside Orders phase: order "
                         "dropped, emit from the Orders callback");
        return false;
      }
      if (::dota::detail::g_Api && ::dota::detail::g_Api->Order_Submit) {
        ::dota::detail::g_Api->Order_Submit(ev, priority, ttl_ms);
        return true;
      }
      return false;
    }
  };

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  OrderEmitter Orders() const noexcept
    requires(P == TickPhase::Orders)
  {
    return {};
  }

  // Продолжение на игровом тике, принадлежащее экземпляру плагина: висящие
  // Spawn при выгрузке отменяются (Jobs_CancelByOwner + sweep трекера в
  // OnUnload-пути RegisterPluginImpl). Без квоты или без верба — честный
  // дроп через FN_ASSERT, как PhaseScheduler<P>::Enqueue; молча не теряем.
  // Корутина §3.1 — перегрузкой ниже: t.Spawn(Combo(me, target)), кадр
  // шагается на игровом тике до готовности, отмена при выгрузке.
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  template <typename Fn>
  void Spawn(Fn &&fn) const noexcept
    requires(P != TickPhase::Draw &&
             !detail_plugin::IsTask<std::decay_t<Fn>>::value)
  {
    detail_plugin::EnqueueOwned(static_cast<Fn &&>(fn));
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void Spawn(Task<void> &&task) const noexcept
    requires(P != TickPhase::Draw)
  {
    detail_plugin::EnqueueCoroOwned(std::move(task));
  }
};

namespace detail_plugin {

// Владение Spawn-продолжением: quota-копия вызываемого объекта + thunk на
// главный тик с owner-токеном плагина. Освобождение — сразу перед вызовом
// (реентрантный Spawn изнутри продолжения корректен). Трекер
// (detail::TrackSpawn/UntrackSpawn/CancelOwnedSpawns, см.
// menu_and_callbacks.hpp): Jobs_CancelByOwner при выгрузке дропает очередь
// без вызова Thunk — висящий op освобождается sweep'ом в OnUnload-пути,
// а не течёт вместе с квотой и деструктором Fn.
template <typename Fn> struct SpawnOp {
  Fn fn;
  static void DestroyFree(void *raw) noexcept {
    auto *self = static_cast<SpawnOp *>(raw);
    self->~SpawnOp();
    if (::dota::detail::g_Api && ::dota::detail::g_Api->Crt_QuotaFree)
      ::dota::detail::g_Api->Crt_QuotaFree(self, sizeof(SpawnOp),
                                          alignof(SpawnOp));
  }
  static void Thunk(void *raw) noexcept {
    ::dota::detail::UntrackSpawn(raw);
    auto *self = static_cast<SpawnOp *>(raw);
    Fn f(static_cast<Fn &&>(self->fn));
    DestroyFree(self);
    f();
  }
};

template <typename Fn> void EnqueueOwned(Fn &&fn) noexcept {
  using Decayed = std::decay_t<Fn>;
  static_assert(std::is_nothrow_invocable_v<Decayed &>,
                "dota::Tick::Spawn needs a nothrow void() callable");
  static_assert(std::is_nothrow_move_constructible_v<Decayed> &&
                    std::is_nothrow_destructible_v<Decayed>,
                "dota::Tick::Spawn needs a nothrow move-constructible and "
                "nothrow destructible callable (quota-owned, no exceptions)");
  if (!::dota::detail::g_Api || !::dota::detail::g_Api->Crt_QuotaAlloc ||
      !::dota::detail::g_Api->Jobs_EnqueueMainTick) {
    FN_ASSERT(false, "Tick::Spawn: quota or main-tick verb missing");
    return;
  }
  void *raw = ::dota::detail::g_Api->Crt_QuotaAlloc(sizeof(SpawnOp<Decayed>),
                                                   alignof(SpawnOp<Decayed>));
  if (!raw) {
    FN_ASSERT(false, "Tick::Spawn: quota exhausted, continuation dropped");
    return;
  }
  auto *op = ::new (raw) SpawnOp<Decayed>{static_cast<Fn &&>(fn)};
  if (!::dota::detail::TrackSpawn(::dota::detail::g_PluginOwnerToken, op,
                                  &SpawnOp<Decayed>::DestroyFree)) {
    FN_ASSERT(false,
              "Tick::Spawn: spawn tracker full, continuation dropped");
    SpawnOp<Decayed>::DestroyFree(op);
    return;
  }
  ::dota::detail::g_Api->Jobs_EnqueueMainTick(
      &SpawnOp<Decayed>::Thunk, op, ::dota::detail::g_PluginOwnerToken);
}

// Владение корутиной §3.1: кадр Task<void> в квоте, шагается на игровом
// тике (перепостановка Thunk, пока Step() жив), отмена при выгрузке — тем
// же sweep'ом трекера (деструктор Task бросает кадр: пользовательский код
// приостановленной корутины при destroy не исполняется).
struct SpawnCoro {
  Task<void> task;
  static void DestroyFree(void *raw) noexcept {
    auto *self = static_cast<SpawnCoro *>(raw);
    self->~SpawnCoro();
    if (::dota::detail::g_Api && ::dota::detail::g_Api->Crt_QuotaFree)
      ::dota::detail::g_Api->Crt_QuotaFree(self, sizeof(SpawnCoro),
                                          alignof(SpawnCoro));
  }
  static void Thunk(void *raw) noexcept {
    auto *self = static_cast<SpawnCoro *>(raw);
    if (!self->task.Step()) {
      ::dota::detail::UntrackSpawn(raw);
      DestroyFree(self);
      return;
    }
    if (!::dota::detail::g_Api ||
        !::dota::detail::g_Api->Jobs_EnqueueMainTick) {
      FN_ASSERT(false, "Tick::Spawn: main-tick verb lost, coroutine dropped");
      ::dota::detail::UntrackSpawn(raw);
      DestroyFree(self);
      return;
    }
    ::dota::detail::g_Api->Jobs_EnqueueMainTick(
        &SpawnCoro::Thunk, self, ::dota::detail::g_PluginOwnerToken);
  }
};

inline void EnqueueCoroOwned(Task<void> &&task) noexcept {
  static_assert(std::is_nothrow_move_constructible_v<Task<void>> &&
                    std::is_nothrow_destructible_v<Task<void>>,
                "dota::Tick::Spawn needs a nothrow move-constructible and "
                "nothrow destructible coroutine (quota-owned, no exceptions)");
  if (!::dota::detail::g_Api || !::dota::detail::g_Api->Crt_QuotaAlloc ||
      !::dota::detail::g_Api->Jobs_EnqueueMainTick) {
    FN_ASSERT(false, "Tick::Spawn: quota or main-tick verb missing");
    return;
  }
  void *raw = ::dota::detail::g_Api->Crt_QuotaAlloc(sizeof(SpawnCoro),
                                                   alignof(SpawnCoro));
  if (!raw) {
    FN_ASSERT(false, "Tick::Spawn: quota exhausted, coroutine dropped");
    return;
  }
  auto *op = ::new (raw) SpawnCoro{std::move(task)};
  if (!::dota::detail::TrackSpawn(::dota::detail::g_PluginOwnerToken, op,
                                  &SpawnCoro::DestroyFree)) {
    FN_ASSERT(false,
              "Tick::Spawn: spawn tracker full, coroutine dropped");
    SpawnCoro::DestroyFree(op);
    return;
  }
  ::dota::detail::g_Api->Jobs_EnqueueMainTick(
      &SpawnCoro::Thunk, op, ::dota::detail::g_PluginOwnerToken);
}

} // namespace detail_plugin

// ---- Обнаружение колбэков концептами ----

template <typename T>
concept ThinkWithWorld =
    requires(T *t, Tick<TickPhase::Think> k, WorldView &w) { t->Think(k, w); };
template <typename T>
concept ThinkBare = requires(T *t, Tick<TickPhase::Think> k) { t->Think(k); };
template <typename T>
concept HasThink = ThinkWithWorld<T> || ThinkBare<T>;

template <typename T>
concept DrawWithWorld =
    requires(T *t, Tick<TickPhase::Draw> k, WorldView &w) { t->Draw(k, w); };
template <typename T>
concept DrawBare = requires(T *t, Tick<TickPhase::Draw> k) { t->Draw(k); };
template <typename T>
concept HasDraw = DrawWithWorld<T> || DrawBare<T>;

template <typename T>
concept OrdersWithWorld = requires(T *t, Tick<TickPhase::Orders> k,
                                   WorldView &w) { t->Orders(k, w); };
template <typename T>
concept OrdersBare =
    requires(T *t, Tick<TickPhase::Orders> k) { t->Orders(k); };
template <typename T>
concept HasOrders = OrdersWithWorld<T> || OrdersBare<T>;

// Типизированное событие: OnEvent(const E&) для E из каталога ниже.
// Член-шаблон тоже подходит: requires видит его инстанцирование под E.
template <typename T, typename E>
concept HasOnEvent = requires(T *t, const E &e) { t->OnEvent(e); };

// Узнаваемое имя с неверной сигнатурой — подсказка, а не молчание.
// (&T::Think на перегруженном имени не скомпилируется: методы колбэков —
// одиночные, как в классическом AutoWire.)
template <typename T>
constexpr bool kHasThinkName = requires { &T::Think; };
template <typename T>
constexpr bool kHasDrawName = requires { &T::Draw; };
template <typename T>
constexpr bool kHasOrdersName = requires { &T::Orders; };

// Одиночный (не шаблонный, не перегруженный) OnEvent: адрес берётся —
// значит, имя узнаваемо, и молчать нельзя. Перегрузки и член-шаблон адрес
// не дают: они wire'ятся по каждому совпавшему E каталога выше.
template <typename T>
constexpr bool kHasOnEventName = requires { &T::OnEvent; };

// Любое совпадение с каталогом: полный список — в сообщении static_assert
// в RegisterPlugin (это же условие — позитивная ветка для тестов).
template <typename T>
constexpr bool HasAnyOnEvent =
    HasOnEvent<T, EntityHurtEvent> || HasOnEvent<T, EntityKilledEvent> ||
    HasOnEvent<T, ParticleCreateEvent> || HasOnEvent<T, KeyEvent> ||
    HasOnEvent<T, ChatLineEvent> || HasOnEvent<T, EntityHurtEventAbi> ||
    HasOnEvent<T, EntityKilledEventAbi> || HasOnEvent<T, KeyEventAbi> ||
    HasOnEvent<T, OverheadEvent> || HasOnEvent<T, TextInputEvent> ||
    HasOnEvent<T, PingEventAbi> || HasOnEvent<T, SoundEventAbi> ||
    HasOnEvent<T, GameEventAbi> ||
    HasOnEvent<T, events::GameEventView> ||
    HasOnEvent<T, events::EntityHurt> || HasOnEvent<T, events::LastHit> ||
    HasOnEvent<T, events::DotaItemPurchased> ||
    HasOnEvent<T, GameEventExAbi>;

namespace detail_plugin {

// Каталог OnEvent: (топик → тип события → та же конверсия, что в AutoWire).
// Расширяется построчно тем же thunk-шаблоном; классические On* при этом не
// дублируются — их по-прежнему вяжет AutoWireCallbacks. Покрыты все
// одноаргументные const-ref события AutoWire: EntityHurt/EntityKilled (+Abi),
// ParticleCreate, Key (+Abi), ChatLine, Overhead, TextInput, GameSound(Abi),
// GameEvent(Abi), GameEventEx (доменный View + Abi). Многопараметровые и
// потребляющие (Prepare/Intercept/Teleport/...) в форму OnEvent(const E&)
// не ложатся — их вяжет классический AutoWire по именам On*; одиночный
// OnEvent с типом вне каталога падает в RegisterPlugin на static_assert
// ниже, а не игнорируется молча.
template <typename T> void WireOnEvents(T *inst, int32_t prio) noexcept {
  if constexpr (HasOnEvent<T, EntityHurtEvent>) {
    detail::SubscribeTrackedHook(
        Topic::OnEntityHurt,
        [](void *p, const void *payload, size_t sz) -> Enum::Flow {
          if (payload && sz >= sizeof(EntityHurtEventAbi)) {
            const auto *raw = static_cast<const EntityHurtEventAbi *>(payload);
            const EntityHurtEvent ev{CEntity(raw->source), CEntity(raw->target),
                                     CAbility(raw->ability), raw->damage,
                                     raw->game_time};
            static_cast<T *>(p)->OnEvent(ev);
          }
          return Enum::Flow::Continue;
        },
        inst, prio);
  }
  if constexpr (HasOnEvent<T, EntityKilledEvent>) {
    detail::SubscribeTrackedHook(
        Topic::OnEntityKilled,
        [](void *p, const void *payload, size_t sz) -> Enum::Flow {
          if (payload && sz >= sizeof(EntityKilledEventAbi)) {
            const auto *raw =
                static_cast<const EntityKilledEventAbi *>(payload);
            const EntityKilledEvent ev{CEntity(raw->source),
                                       CEntity(raw->target),
                                       CAbility(raw->ability), raw->game_time};
            static_cast<T *>(p)->OnEvent(ev);
          }
          return Enum::Flow::Continue;
        },
        inst, prio);
  }
  if constexpr (HasOnEvent<T, ParticleCreateEvent>) {
    detail::SubscribeTrackedHook(
        Topic::OnParticleCreate,
        [](void *p, const void *payload, size_t sz) -> Enum::Flow {
          if (payload && sz >= sizeof(ParticleCreateEvent))
            static_cast<T *>(p)->OnEvent(
                *static_cast<const ParticleCreateEvent *>(payload));
          return Enum::Flow::Continue;
        },
        inst, prio);
  }
  if constexpr (HasOnEvent<T, KeyEvent>) {
    detail::SubscribeTrackedHook(
        Topic::OnKeyEvent,
        [](void *p, const void *payload, size_t sz) -> Enum::Flow {
          if (payload && sz >= sizeof(KeyEventAbi)) {
            const auto *raw = static_cast<const KeyEventAbi *>(payload);
            const KeyEvent kev{raw->key, raw->event};
            static_cast<T *>(p)->OnEvent(kev);
          }
          return Enum::Flow::Continue;
        },
        inst, prio);
  }
  if constexpr (HasOnEvent<T, ChatLineEvent>) {
    detail::SubscribeTrackedHook(
        Topic::OnChat,
        [](void *p, const void *payload, size_t sz) -> Enum::Flow {
          if (payload && sz >= sizeof(ChatLineEvent))
            static_cast<T *>(p)->OnEvent(
                *static_cast<const ChatLineEvent *>(payload));
          return Enum::Flow::Continue;
        },
        inst, prio);
  }
  if constexpr (HasOnEvent<T, OverheadEvent>) {
    detail::SubscribeTrackedHook(
        Topic::OnOverhead,
        [](void *p, const void *payload, size_t sz) -> Enum::Flow {
          if (payload && sz >= sizeof(OverheadEvent))
            static_cast<T *>(p)->OnEvent(
                *static_cast<const OverheadEvent *>(payload));
          return Enum::Flow::Continue;
        },
        inst, prio);
  }
  if constexpr (HasOnEvent<T, TextInputEvent>) {
    detail::SubscribeTrackedHook(
        Topic::OnTextInput,
        [](void *p, const void *payload, size_t sz) -> Enum::Flow {
          if (payload && sz >= sizeof(TextInputEvent))
            static_cast<T *>(p)->OnEvent(
                *static_cast<const TextInputEvent *>(payload));
          return Enum::Flow::Continue;
        },
        inst, prio);
  }
  if constexpr (HasOnEvent<T, PingEventAbi>) {
    detail::SubscribeTrackedHook(
        Topic::OnPing,
        [](void *p, const void *payload, size_t sz) -> Enum::Flow {
          if (payload && sz >= sizeof(PingEventAbi))
            static_cast<T *>(p)->OnEvent(
                *static_cast<const PingEventAbi *>(payload));
          return Enum::Flow::Continue;
        },
        inst, prio);
  }
  if constexpr (HasOnEvent<T, SoundEventAbi>) {
    detail::SubscribeTrackedHook(
        Topic::OnGameSound,
        [](void *p, const void *payload, size_t sz) -> Enum::Flow {
          if (payload && sz >= sizeof(SoundEventAbi))
            static_cast<T *>(p)->OnEvent(
                *static_cast<const SoundEventAbi *>(payload));
          return Enum::Flow::Continue;
        },
        inst, prio);
  }
  if constexpr (HasOnEvent<T, GameEventAbi>) {
    detail::SubscribeTrackedHook(
        Topic::OnGameEvent,
        [](void *p, const void *payload, size_t sz) -> Enum::Flow {
          if (payload && sz >= sizeof(GameEventAbi))
            static_cast<T *>(p)->OnEvent(
                *static_cast<const GameEventAbi *>(payload));
          return Enum::Flow::Continue;
        },
        inst, prio);
  }
  if constexpr (HasOnEvent<T, events::GameEventView>) {
    detail::SubscribeTrackedHook(
        Topic::OnGameEventEx,
        [](void *p, const void *payload, size_t sz) -> Enum::Flow {
          if (payload && sz >= sizeof(GameEventExAbi)) {
            const events::GameEventView v(
                static_cast<const GameEventExAbi *>(payload));
            static_cast<T *>(p)->OnEvent(v);
          }
          return Enum::Flow::Continue;
        },
        inst, prio);
  }
  // SAM-139: thin typed events (RAII via SubscribeTrackedHook, same unload
  // sweep as above; id-filtered so one subscriber never sees another event).
  if constexpr (HasOnEvent<T, events::EntityHurt>) {
    detail::SubscribeTrackedHook(
        Topic::OnGameEventEx,
        [](void *p, const void *payload, size_t sz) -> Enum::Flow {
          if (payload && sz >= sizeof(GameEventExAbi)) {
            const auto e = events::EntityHurt::From(
                static_cast<const GameEventExAbi *>(payload));
            if (e.Valid())
              static_cast<T *>(p)->OnEvent(e);
          }
          return Enum::Flow::Continue;
        },
        inst, prio);
  }
  if constexpr (HasOnEvent<T, events::LastHit>) {
    detail::SubscribeTrackedHook(
        Topic::OnGameEventEx,
        [](void *p, const void *payload, size_t sz) -> Enum::Flow {
          if (payload && sz >= sizeof(GameEventExAbi)) {
            const auto e = events::LastHit::From(
                static_cast<const GameEventExAbi *>(payload));
            if (e.Valid())
              static_cast<T *>(p)->OnEvent(e);
          }
          return Enum::Flow::Continue;
        },
        inst, prio);
  }
  if constexpr (HasOnEvent<T, events::DotaItemPurchased>) {
    detail::SubscribeTrackedHook(
        Topic::OnGameEventEx,
        [](void *p, const void *payload, size_t sz) -> Enum::Flow {
          if (payload && sz >= sizeof(GameEventExAbi)) {
            const auto e = events::DotaItemPurchased::From(
                static_cast<const GameEventExAbi *>(payload));
            if (e.Valid())
              static_cast<T *>(p)->OnEvent(e);
          }
          return Enum::Flow::Continue;
        },
        inst, prio);
  }
  // Legacy Abi passthrough (как в AutoWire: старый код продолжает работать,
  // новые подписчики берут доменную ветку выше).
  if constexpr (HasOnEvent<T, EntityHurtEventAbi>) {
    detail::SubscribeTrackedHook(
        Topic::OnEntityHurt,
        [](void *p, const void *payload, size_t sz) -> Enum::Flow {
          if (payload && sz >= sizeof(EntityHurtEventAbi))
            static_cast<T *>(p)->OnEvent(
                *static_cast<const EntityHurtEventAbi *>(payload));
          return Enum::Flow::Continue;
        },
        inst, prio);
  }
  if constexpr (HasOnEvent<T, EntityKilledEventAbi>) {
    detail::SubscribeTrackedHook(
        Topic::OnEntityKilled,
        [](void *p, const void *payload, size_t sz) -> Enum::Flow {
          if (payload && sz >= sizeof(EntityKilledEventAbi))
            static_cast<T *>(p)->OnEvent(
                *static_cast<const EntityKilledEventAbi *>(payload));
          return Enum::Flow::Continue;
        },
        inst, prio);
  }
  if constexpr (HasOnEvent<T, KeyEventAbi>) {
    detail::SubscribeTrackedHook(
        Topic::OnKeyEvent,
        [](void *p, const void *payload, size_t sz) -> Enum::Flow {
          if (payload && sz >= sizeof(KeyEventAbi))
            static_cast<T *>(p)->OnEvent(
                *static_cast<const KeyEventAbi *>(payload));
          return Enum::Flow::Continue;
        },
        inst, prio);
  }
}

template <typename T> void WireNewCallbacks(T *inst, int32_t prio) noexcept {
  // SAM-198 (A-01/A-02): контекстный Think(GameCtx&): хост шагает владеющие
  // поля через fn::reflect (ручных Step()/Cancel() у автора нет) и отдаёт мир
  // через контекст вместо статиков World::/Clocks::. Старый Think(Tick) —
  // ветка ниже; обе сигнатуры сразу запрещены (молчаливый игнор хуже шума).
  if constexpr (detail::HasThinkCtx<T>) {
    static_assert(!HasThink<T>, "dota::Plugin: define Think(Tick<TickPhase::Think>...) "
                                "or Think(GameCtx&), not both");
    detail::SubscribeTrackedHook(
        Topic::OnUpdate,
        [](void *p, const void *, size_t) -> Enum::Flow {
          if (PhaseBeacon::Current() != TickPhase::Think)
            return Enum::Flow::Continue;
          if constexpr (::fn::Reflectable<T>)
            TickFields(*static_cast<T *>(p));
          ctx::GameCtx g{};
          static_cast<T *>(p)->Think(g);
          return Enum::Flow::Continue;
        },
        inst, prio);
  } else if constexpr (HasThink<T>) {
    // Отдельного топика фаз у хоста пока нет: Think-колбэк срабатывает на
    // том же OnUpdate, но только пока маяк — Think, иначе тихое Continue.
    // Без гейта Think стрелял бы и в фазе Orders — а PhaseGate::SubmitPhased
    // из Think при маяке Orders эмитит сразу, а не копит в pending_.
    detail::SubscribeTrackedHook(
        Topic::OnUpdate,
        [](void *p, const void *, size_t) -> Enum::Flow {
          if (PhaseBeacon::Current() != TickPhase::Think)
            return Enum::Flow::Continue;
          if constexpr (ThinkWithWorld<T>) {
            WorldView w{};
            static_cast<T *>(p)->Think(Tick<TickPhase::Think>{}, w);
          } else {
            static_cast<T *>(p)->Think(Tick<TickPhase::Think>{});
          }
          return Enum::Flow::Continue;
        },
        inst, prio);
  }
  // SAM-198: контекстный Orders(GameCtx&) — приказы через контекст. Шаг
  // владеющих полей — здесь, если его не сделал ctx-Think выше: пара
  // Think+Orders шагает один раз за тик (в Think), Orders-only шагает здесь
  // (иначе Script/Every/Watch молча стояли бы до выгрузки — A-01).
  if constexpr (detail::HasOrdersCtx<T>) {
    static_assert(!HasOrders<T>, "dota::Plugin: define Orders(Tick<TickPhase::Orders>...) "
                                 "or Orders(GameCtx&), not both");
    detail::SubscribeTrackedHook(
        Topic::OnUpdate,
        [](void *p, const void *, size_t) -> Enum::Flow {
          if (PhaseBeacon::Current() != TickPhase::Orders)
            return Enum::Flow::Continue;
          if constexpr (::fn::Reflectable<T> && !detail::HasThinkCtx<T>)
            TickFields(*static_cast<T *>(p));
          ctx::GameCtx g{};
          static_cast<T *>(p)->Orders(g);
          return Enum::Flow::Continue;
        },
        inst, prio);
  } else if constexpr (HasOrders<T>) {
    // Отдельного топика фаз у хоста пока нет (нужна выставка маяка и
    // публикация тика в фазе Orders на живой игре); до тех пор Orders-колбэк
    // срабатывает на том же OnUpdate, но только пока маяк — Orders, иначе
    // тихое Continue без вызова.
    detail::SubscribeTrackedHook(
        Topic::OnUpdate,
        [](void *p, const void *, size_t) -> Enum::Flow {
          if (PhaseBeacon::Current() != TickPhase::Orders)
            return Enum::Flow::Continue;
          if constexpr (OrdersWithWorld<T>) {
            WorldView w{};
            static_cast<T *>(p)->Orders(Tick<TickPhase::Orders>{}, w);
          } else {
            static_cast<T *>(p)->Orders(Tick<TickPhase::Orders>{});
          }
          return Enum::Flow::Continue;
        },
        inst, prio);
  }
  if constexpr (HasDraw<T>) {
    detail::SubscribeTrackedHook(
        Topic::OnDraw,
        [](void *p, const void *, size_t) -> Enum::Flow {
          if constexpr (DrawWithWorld<T>) {
            WorldView w{};
            static_cast<T *>(p)->Draw(Tick<TickPhase::Draw>{}, w);
          } else {
            static_cast<T *>(p)->Draw(Tick<TickPhase::Draw>{});
          }
          return Enum::Flow::Continue;
        },
        inst, prio);
  }
  WireOnEvents(inst, prio);
}

} // namespace detail_plugin

// ---- Plugin<T>: дескриптор и точка входа без макросов ----
//
//   inline constexpr auto kPlugin = Plugin<LionCombo>{
//       .name = "Lion combo", .lane_weight = 1};
//   DOTA_EXPORT_ATTR bool DotaPluginEntry(const detail::CoreApiTable *api,
//                                         PluginCallbacks *out_cb) {
//     return kPlugin.Register(api, out_cb);
//   }
//
// Register порождает DotaPluginEntry инстанцированием функции (не макросом:
// DOTA_SCRIPT/DOTA_DECLARE_PLUGIN для новой формы не нужны, старый путь ими
// продолжает работать). Подписки принадлежат экземпляру: идут через
// SubscribeTrackedHook (учёт в g_PluginSubscriptions + Jobs_CancelByOwner),
// OnUnload-путь RegisterPluginImpl снимает их гарантированно (AGENTS.md §3).
template <typename T> struct Plugin {
  const char *name = "plugin";
  int32_t priority = 500;
  // Вес полосы планировщика (§2.5 дизайна): хранится в дескрипторе рядом с
  // именем; потребляется хостом, когда DRR-кванты станут настраиваемыми.
  int lane_weight = 1;

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool Register(const detail::CoreApiTable *api,
                PluginCallbacks *out_cb) const noexcept {
    return RegisterPlugin(api, out_cb, *this);
  }
};

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <typename T>
bool RegisterPlugin(const detail::CoreApiTable *api, PluginCallbacks *out_cb,
                    const Plugin<T> &desc) noexcept {
  // SAM-114 E16: состояние плагина живёт между тиками — класс по значению,
  // без видов на чужое хранение. new ScriptClass() ниже уже требует
  // default-конструктор, новое здесь только !ShortView.
  static_assert(PluginState<T>,
                "[SAM114-E16] Состояние плагина живёт между тиками: класс по "
                "значению, без видов на чужое хранение (fn::Span, FrameSpan). "
                "Проверка — по самому типу: поля-виды внутри struct отдельно "
                "проверьте через RequireOwnedStorage. См. "
                "docs/sdk_v4_runtime_and_dx.md, раздел 2.7.");
  // SAM-183 E01 для нового пути — в detail::RegisterPluginImpl (общий для
  // старого DOTA_SCRIPT и нового dota::Plugin): Now<T> в состоянии запрещён.
  static_assert(!kHasThinkName<T> || HasThink<T> || detail::HasThinkCtx<T>,
                "dota::Plugin: T::Think has an unrecognized signature "
                "(ignored would be silent). Expected one of:\n"
                "  void Think(Tick<TickPhase::Think>)\n"
                "  void Think(Tick<TickPhase::Think>, WorldView&)\n"
                "  void Think(GameCtx&)  // SAM-198: context form, no Tick");
  static_assert(!kHasDrawName<T> || HasDraw<T>,
                "dota::Plugin: T::Draw has an unrecognized signature "
                "(ignored would be silent). Expected one of:\n"
                "  void Draw(Tick<TickPhase::Draw>)\n"
                "  void Draw(Tick<TickPhase::Draw>, WorldView&)");
  static_assert(!kHasOrdersName<T> || HasOrders<T> || detail::HasOrdersCtx<T>,
                "dota::Plugin: T::Orders has an unrecognized signature "
                "(ignored would be silent). Expected one of:\n"
                "  void Orders(Tick<TickPhase::Orders>)\n"
                "  void Orders(Tick<TickPhase::Orders>, WorldView&)\n"
                "  void Orders(GameCtx&)  // SAM-198: context form, no Tick");
  static_assert(!kHasOnEventName<T> || HasAnyOnEvent<T>,
                "dota::Plugin: T::OnEvent has an unrecognized signature "
                "(ignored would be silent). Expected one of:\n"
                "  void OnEvent(const EntityHurtEvent&)\n"
                "  void OnEvent(const EntityKilledEvent&)\n"
                "  void OnEvent(const ParticleCreateEvent&)\n"
                "  void OnEvent(const KeyEvent&)\n"
                "  void OnEvent(const ChatLineEvent&)\n"
                "  void OnEvent(const OverheadEvent&)\n"
                "  void OnEvent(const TextInputEvent&)\n"
                "  void OnEvent(const PingEventAbi&)\n"
                "  void OnEvent(const SoundEventAbi&)\n"
                "  void OnEvent(const GameEventAbi&)\n"
                "  void OnEvent(const events::GameEventView&)\n"
                "  void OnEvent(const GameEventExAbi&)\n"
                "  ... or the matching *Abi passthrough above");
  static_assert(!requires(T *t) { t->cfg; } || config::HasCfg<T>,
                "dota::Plugin: T::cfg must be a reflectable aggregate of "
                "config field types (Toggle, Slider<Unit>, Key, "
                "Choice<Enum>, PriorityList<Id> or nested aggregates, no "
                "bases/bitfields/references — see fn/reflect.hpp)");
  return detail::RegisterPluginImpl<T>(
      api, out_cb, desc.name, desc.priority, [&](T *inst, int32_t prio) {
        // Классические On* — тем же AutoWire: старые плагины и смешанная
        // форма (Think + OnEntityHurt) работают без правок.
        detail::AutoWireCallbacks(inst, prio);
        detail_plugin::WireNewCallbacks(inst, prio);
        // SAM-129: меню из cfg + restore (stash свежее — иначе persist).
        // SAM-196: версионированный load-путь (миграция, перенос ветвей,
        // OnReload) — для немигрируемых состояний совпадает с WirePluginConfig.
        // Несовместимое состояние (kNoRoute/kFieldMismatch) отказывает entry:
        // хост перезагружает старое поколение вместо старта с нулей.
        return ::dota::reload::ReloadEntryMayProceed(
            ::dota::reload::WireReloadedState(*inst, desc.name).status);
      });
}

// Генератор точки входа инстанцированием функции (не макросом): в плагине
// остаётся однострочник с фиксированным экспортным именем DotaPluginEntry
// (extern "C" шаблоном не породить — имя обязано быть ровно таким), а вся
// проводка — инстанцирование PluginEntry<T> поверх дескриптора:
//
//   inline constexpr auto kPlugin = Plugin<LionCombo>{.name = "Lion combo"};
//   DOTA_EXPORT_ATTR bool DotaPluginEntry(const detail::CoreApiTable *api,
//                                         PluginCallbacks *out_cb) {
//     return PluginEntry(api, out_cb, kPlugin);
//   }
//
// Low-level путь — ручной DotaPluginEntry — остаётся первоклассным.
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <typename T>
bool PluginEntry(const detail::CoreApiTable *api, PluginCallbacks *out_cb,
                 const Plugin<T> &desc) noexcept {
  return desc.Register(api, out_cb);
}

} // namespace dota
