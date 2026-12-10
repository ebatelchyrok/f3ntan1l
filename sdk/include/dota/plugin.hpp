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
// Low-level эквивалент: ручной DotaPluginEntry + AutoWireCallbacks +
// SubscribeTrackedHook (см. menu_and_callbacks.hpp); этот заголовок лишь
// сворачивает их в форму выше. Фазы — dota/phase.hpp (переиспользован:
// PhaseBeacon/PhaseGate/PhaseScheduler), классические On* — AutoWire
// (переиспользован, старые плагины не тронуты).
//
// Инварианты AGENTS.md: без макросов, исключений, RTTI; только fn:: и
// dota:: value-типы, без std-контейнеров и аллокаций на горячем пути;
// точка входа — пользовательский DotaPluginEntry поверх Plugin::Register
// (видят оба бэкенда: Direct DLL и COFF-аудит externals в CI).

#include "dota/menu_and_callbacks.hpp"
#include "dota/phase.hpp"
#include "dota/query.hpp"

#include <type_traits>
#include <utility>

namespace dota {

// Вид на мир для новых колбэков. Имя World занято namespace World (запросы
// World::Heroes() и т.д.), поэтому параметр §3.1 `World&` здесь — тонкий
// value-тип без состояния: те же запросы, ноль цены, ноль нового состояния.
struct WorldView {
  CHero LocalHero() const noexcept { return World::LocalHero(); }
  auto Heroes() const noexcept { return World::Heroes(); }
  auto Creeps() const noexcept { return World::Creeps(); }
  float Time() const noexcept { return GameRules::GetDOTATime(false, true); }
};

// Контекст фазы тика. Возможности — по фазе, проверяет компилятор:
//   Orders() — только у Tick<TickPhase::Orders> (из Draw/Think вызвать
//     нельзя: члена нет, код не собирается);
//   Spawn()  — продолжение на игровом тике в scope плагина (отмена при
//     выгрузке через Jobs_CancelByOwner); нет у Draw — там только отрисовка.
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
    bool Submit(const OrderEvent &ev, int32_t priority = 0,
                uint32_t ttl_ms = 500) const noexcept {
      if (::dota::detail::g_Api && ::dota::detail::g_Api->Order_Submit) {
        ::dota::detail::g_Api->Order_Submit(ev, priority, ttl_ms);
        return true;
      }
      return false;
    }
  };

  OrderEmitter Orders() const noexcept
    requires(P == TickPhase::Orders)
  {
    return {};
  }

  // Продолжение на игровом тике, принадлежащее экземпляру плагина: висящие
  // Spawn при выгрузке отменяются (Jobs_CancelByOwner в OnUnload-пути
  // RegisterPluginImpl). Без квоты или без верба — честный дроп через
  // FN_ASSERT, как PhaseScheduler<P>::Enqueue; молча не теряем.
  template <typename Fn>
  void Spawn(Fn &&fn) const noexcept
    requires(P != TickPhase::Draw)
  {
    detail_plugin::EnqueueOwned(static_cast<Fn &&>(fn));
  }
};

namespace detail_plugin {

// Владение Spawn-продолжением: quota-копия вызываемого объекта + thunk на
// главный тик с owner-токеном плагина. Освобождение — сразу перед вызовом
// (реентрантный Spawn изнутри продолжения корректен).
template <typename Fn> struct SpawnOp {
  Fn fn;
  static void Thunk(void *raw) noexcept {
    auto *self = static_cast<SpawnOp *>(raw);
    Fn f(static_cast<Fn &&>(self->fn));
    self->~SpawnOp();
    if (::dota::detail::g_Api && ::dota::detail::g_Api->Crt_QuotaFree)
      ::dota::detail::g_Api->Crt_QuotaFree(self, sizeof(SpawnOp),
                                          alignof(SpawnOp));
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
  ::dota::detail::g_Api->Jobs_EnqueueMainTick(
      &SpawnOp<Decayed>::Thunk, op, ::dota::detail::g_PluginOwnerToken);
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

namespace detail_plugin {

// Каталог OnEvent: (топик → тип события → та же конверсия, что в AutoWire).
// Расширяется построчно тем же thunk-шаблоном; классические On* при этом не
// дублируются — их по-прежнему вяжет AutoWireCallbacks.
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
  if constexpr (HasThink<T>) {
    detail::SubscribeTrackedHook(
        Topic::OnUpdate,
        [](void *p, const void *, size_t) -> Enum::Flow {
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
  if constexpr (HasOrders<T>) {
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

  bool Register(const detail::CoreApiTable *api,
                PluginCallbacks *out_cb) const noexcept {
    return RegisterPlugin(api, out_cb, *this);
  }
};

template <typename T>
bool RegisterPlugin(const detail::CoreApiTable *api, PluginCallbacks *out_cb,
                    const Plugin<T> &desc) noexcept {
  static_assert(!kHasThinkName<T> || HasThink<T>,
                "dota::Plugin: T::Think has an unrecognized signature "
                "(ignored would be silent). Expected one of:\n"
                "  void Think(Tick<TickPhase::Think>)\n"
                "  void Think(Tick<TickPhase::Think>, WorldView&)");
  static_assert(!kHasDrawName<T> || HasDraw<T>,
                "dota::Plugin: T::Draw has an unrecognized signature "
                "(ignored would be silent). Expected one of:\n"
                "  void Draw(Tick<TickPhase::Draw>)\n"
                "  void Draw(Tick<TickPhase::Draw>, WorldView&)");
  static_assert(!kHasOrdersName<T> || HasOrders<T>,
                "dota::Plugin: T::Orders has an unrecognized signature "
                "(ignored would be silent). Expected one of:\n"
                "  void Orders(Tick<TickPhase::Orders>)\n"
                "  void Orders(Tick<TickPhase::Orders>, WorldView&)");
  return detail::RegisterPluginImpl<T>(
      api, out_cb, desc.name, desc.priority, [](T *inst, int32_t prio) {
        // Классические On* — тем же AutoWire: старые плагины и смешанная
        // форма (Think + OnEntityHurt) работают без правок.
        detail::AutoWireCallbacks(inst, prio);
        detail_plugin::WireNewCallbacks(inst, prio);
      });
}

} // namespace dota
