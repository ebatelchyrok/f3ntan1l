#pragma once

// SAM-190 [plan v3 R-06, A-03, Q-37]: пять видов значений мира.
//
// Live<T>/Now<T> живут в dota/live.hpp. Здесь остальные три вида и правила,
// где каждый вид читается (нарушение — ошибка компиляции):
//   Now<T>   — вид этого тика; приобретение только из GameCtx, хранение
//              запрещено (см. RequireTickLocal в live.hpp).
//   Live<T>  — хранимая ручка с поколением; вид открывается только из GameCtx.
//   Snap<T>  — неизменяемая копия значения из закреплённой эпохи кольца
//              версий (В0-2); читается из GameCtx/WorkerCtx/DrawCtx.
//   Sim<T>   — значение внутри ветви мира; читается только через Branch,
//              ветвь выдаётся из WorkerCtx (полноценные ветви — волна 6).
//   Ghost<T> — последнее известное + предсказание с уверенностью
//              (fn::Estimate); читается везде.
// Преобразования только явные: live.Now(g), now.Live(), snap.Live(),
// ghost.Last()/Now(g), branch.Of(live). Полная таблица — docs/value_kinds.md.
//
// Zero-Hardcode, Dual-Backend, COFF-чистота (AGENTS.md §2-3): только Handle,
// типизированные enum-ID, fn::Option/fn::Estimate; без исключений/RTTI/STL,
// без статики, всё noexcept. Макросов нет (AGENTS.md §5).

#include "dota/detail/abi_autogen.hpp"
#include "dota/live.hpp"
#include "dota/types.hpp"
#include "fn/crt.hpp"
#include "fn/estimate.hpp"
#include "fn/option.hpp"

#include <cstdint>
#include <type_traits>

namespace dota {

// Контексты — только объявления в одну строку (полный тип здесь не нужен,
// лишь ссылки), поэтому цикла с dota/context.hpp нет. Одной строкой
// специально: tools/api_docs.py не выталкивает многострочный namespace-блок
// из стека (тот же приём, что в dota/context.hpp у fn::-тегов).
// [decision] Frame из задачи (Snap: Worker/Frame/Game) — это DrawCtx
// (кадр: OnFrame/OnDraw). Отдельного FrameCtx в коде нет.
namespace ctx { struct GameCtx; struct HookCtx; struct DrawCtx; struct WorkerCtx; struct IdleCtx; struct InitCtx; }

// What: текущая эпоха кольца версий (тик хоста). 0 без часов хоста.
// Low-level: GameRules_GetTick через detail::g_Api, вербов не меняет.
// Cost: один вызов верба, без аллокаций и локов.
// Thread: любой; вызывающий должен держать эпоху закреплённой (см. Snap).
inline uint32_t CurrentEpoch() noexcept {
  if (!detail::g_Api || !detail::g_Api->GameRules_GetTick)
    return 0u;
  return detail::g_Api->GameRules_GetTick();
}

// What: запрет чтения Now<T> вне GameCtx (вид приобретается только через
// Live::Now(GameCtx); хранение запрещено отдельно через RequireTickLocal).
// Low-level: только компиляция; рантайм-кода нет.
// Cost: только компиляция; рантайм-кода нет.
// Thread: любая; вычисляется константно.
template <typename Ctx> constexpr void RequireNowIn() noexcept {
  static_assert(std::is_same_v<Ctx, ctx::GameCtx>,
                "[SAM190-E11] Now<T> читается только из dota::GameCtx: вид "
                "приобретается через live.Now(g); хранить Now в полях нельзя "
                "(см. RequireTickLocal). См. docs/value_kinds.md.");
}

// What: запрет чтения Snap<T> вне Game/Worker/Draw (снимок закреплённой эпохи).
// Low-level: только компиляция; рантайм-кода нет.
// Cost: только компиляция; рантайм-кода нет.
// Thread: любая; вычисляется константно.
template <typename Ctx> constexpr void RequireSnapIn() noexcept {
  static_assert(std::is_same_v<Ctx, ctx::GameCtx> ||
                    std::is_same_v<Ctx, ctx::WorkerCtx> ||
                    std::is_same_v<Ctx, ctx::DrawCtx>,
                "[SAM190-E13] Snap<T> читается только из dota::GameCtx, "
                "dota::WorkerCtx или dota::DrawCtx (Frame): снимок закрепляет "
                "эпоху кольца, вне кадра/задачи её нет. Хук/инит/ожидание — "
                "через Live/Ghost. См. docs/value_kinds.md.");
}

// What: запрет чтения Sim<T> вне Worker (значение живёт только внутри ветви).
// Low-level: только компиляция; рантайм-кода нет.
// Cost: только компиляция; рантайм-кода нет.
// Thread: любая; вычисляется константно.
template <typename Ctx> constexpr void RequireSimIn() noexcept {
  static_assert(std::is_same_v<Ctx, ctx::WorkerCtx>,
                "[SAM190-E14] Sim<T> читается только из dota::WorkerCtx и "
                "только через Branch (значение ветви): вне ветви сущности нет, "
                "полноценные ветви — волна 6. См. docs/value_kinds.md.");
}

// Сущность внутри ветви (объявлена ниже; здесь — для Branch::Of).
template <typename T> class Sim;

// Ветвь мира (заготовка; полноценные ветви — волна 6). Выдаётся только из
// WorkerCtx, поэтому Sim<T> транзитивно читается только на воркере. Id ветви —
// адрес владеющего контекста (без статики): две ветви не алиасятся, мёртвая
// ветвь — Branch{} по умолчанию.
struct Branch {
  const void *tok_ = nullptr;

  constexpr Branch() noexcept = default;

  // What: открывает ветвь на воркерском контексте (токен — его адрес).
  // Low-level: чтение адреса, ни во что не lowers.
  // Cost: ноль; без аллокаций и локов.
  // Thread: worker pool; вызывать на живом WorkerCtx.
  explicit Branch(const ctx::WorkerCtx &w) noexcept : tok_(&w) {}

  // What: жива ли ветвь (не Branch{} по умолчанию).
  // Low-level: сравнение указателя, ни во что не lowers.
  // Cost: ноль; без аллокаций и локов.
  // Thread: any.
  constexpr bool IsLive() const noexcept { return tok_ != nullptr; }

  // What: токен ветви для сверки внутри Sim<T>::Value.
  // Low-level: чтение поля, ни во что не lowers.
  // Cost: ноль; без аллокаций и локов.
  // Thread: any.
  constexpr const void *Token() const noexcept { return tok_; }

  // What: вводит ручку в ветвь (сущности нет в ветви — пусто).
  // Low-level: копия Handle-обёртки, без обращения к хосту (проверка живости
  // внутри ветви — волна 6; сейчас пусто только при мёртвой ручке/ветви).
  // Cost: одна копия T, без аллокаций и локов.
  // Thread: worker pool, внутри ветви.
  template <typename T> fn::Option<Sim<T>> Of(const Live<T> &live) const noexcept;
};

// Неизменяемое значение из закреплённой эпохи кольца версий (В0-2).
// Тривиально копируемо, без vtable (AGENTS.md §4): epoch_ — тик хоста на
// момент закрепления; содержимое — побайтовая копия вида, Publish следующего
// тика её не меняет. Сеттеров нет специально.
template <typename T> class Snap {
  static_assert(HandleEntity<T>,
                "[SAM190-E10] Snap<T> работает только с ручками сущностей "
                "(CHero, CNPC, CAbility, CItem, CModifier, CTree, CRune, "
                "CWard, CProjectile, ...): у T должен быть конструктор из "
                "dota::Handle, Id() и проверка IsLive. См. "
                "docs/value_kinds.md.");
  T val_{};
  uint32_t epoch_ = 0;

public:
  constexpr Snap() noexcept = default;

  // What: закрепляет копию вида за эпохой (обычно CurrentEpoch()).
  // Low-level: копия T + тик, без обращения к хосту.
  // Cost: одна копия T, без аллокаций и локов.
  // Thread: game thread в фазе чтения тика.
  constexpr explicit Snap(const T &v, uint32_t epoch) noexcept : val_(v), epoch_(epoch) {}

  // What: эпоха закрепления (тик кольца В0-2).
  // Low-level: чтение поля, ни во что не lowers.
  // Cost: ноль; без аллокаций и локов.
  // Thread: any.
  constexpr uint32_t Epoch() const noexcept { return epoch_; }

  // What: неизменяемое значение снимка (только Game/Worker/Draw).
  // Low-level: ссылка на поле, ни во что не lowers.
  // Cost: ноль; без аллокаций и локов.
  // Thread: game thread, worker pool или кадр (по типу контекста).
  const T &Value(const ctx::GameCtx &) const noexcept { return val_; }

  // What: неизменяемое значение снимка на воркере (см. GameCtx-перегрузку).
  // Low-level: ссылка на поле, ни во что не lowers.
  // Cost: ноль; без аллокаций и локов.
  // Thread: worker pool only.
  const T &Value(const ctx::WorkerCtx &) const noexcept { return val_; }

  // What: неизменяемое значение снимка в кадре (см. GameCtx-перегрузку).
  // Low-level: ссылка на поле, ни во что не lowers.
  // Cost: ноль; без аллокаций и локов.
  // Thread: кадр (OnFrame/OnDraw) only.
  const T &Value(const ctx::DrawCtx &) const noexcept { return val_; }

  // What: запрет чтения снимка из остальных контекстов (см. RequireSnapIn).
  // Low-level: только компиляция; рантайм-кода нет.
  // Cost: только компиляция; рантайм-кода нет.
  // Thread: любая (отвергается везде, кроме Game/Worker/Draw).
  template <typename Ctx> const T &Value(const Ctx &) const noexcept {
    RequireSnapIn<Ctx>();
    return val_;
  }

  // What: понижает снимок до хранимой ручки; успешно всегда.
  // Low-level: конструктор Live из Id вида, без обращения к хосту.
  // Cost: ноль; без аллокаций и локов.
  // Thread: any (вид открывается позже через live.Now(g)).
  ::dota::Live<T> Live() const noexcept { return ::dota::Live<T>(val_); }
};

// What: закрепляет копию вида за текущей эпохой хоста.
// Low-level: CurrentEpoch() + конструктор Snap, без обращения к миру.
// Cost: одна копия T, без аллокаций и локов.
// Thread: game thread в фазе чтения тика.
// shortcut: эпоха — тик GameRules; пер-колоночные тики изменений (SAM-118)
// и COW-куски кольца (В0-2) ведёт хост, здесь только метка для сверки.
template <typename T> Snap<T> CaptureSnap(const T &v) noexcept {
  return Snap<T>(v, CurrentEpoch());
}

// Последнее известное значение под туманом + предсказание с уверенностью.
// Тривиально копируемо, без vtable (AGENTS.md §4). Уверенность — та же шкала
// [0,1], что у fn::Estimate (NaN хранится как 0). Ведёт хост при уходе
// сущности в туман (FromSeen); предсказание — через Estimate().
template <typename T> class Ghost {
  static_assert(HandleEntity<T>,
                "[SAM190-E10] Ghost<T> работает только с ручками сущностей "
                "(CHero, CNPC, CAbility, CItem, CModifier, CTree, CRune, "
                "CWard, CProjectile, ...): у T должен быть конструктор из "
                "dota::Handle, Id() и проверка IsLive. См. "
                "docs/value_kinds.md.");
  Live<T> live_{};
  T last_{};
  float confidence_ = 0.0f;
  uint32_t seen_tick_ = 0;

public:
  constexpr Ghost() noexcept = default;

  // What: строит призрак из живой ручки и последнего виденного значения.
  // Low-level: копии ручки и значения + метки, без обращения к хосту.
  // Cost: две копии, без аллокаций и локов.
  // Thread: game thread (вызывает хост при уходе сущности в туман).
  static Ghost FromSeen(const Live<T> &h, const T &v, float confidence,
                        uint32_t tick) noexcept {
    Ghost g;
    g.live_ = h;
    g.last_ = v;
    g.confidence_ = (confidence >= 0.0f && confidence <= 1.0f) ? confidence : 0.0f;
    g.seen_tick_ = tick;
    return g;
  }

  // What: последнее известное значение (везде, без контекста).
  // Low-level: ссылка на поле, ни во что не lowers.
  // Cost: ноль; без аллокаций и локов.
  // Thread: any.
  const T &Last() const noexcept { return last_; }

  // What: уверенность в значении, шкала fn::Estimate [0,1].
  // Low-level: чтение поля, ни во что не lowers.
  // Cost: ноль; без аллокаций и локов.
  // Thread: any.
  float Confidence() const noexcept { return confidence_; }

  // What: тик последнего наблюдения (эпоха кольца).
  // Low-level: чтение поля, ни во что не lowers.
  // Cost: ноль; без аллокаций и локов.
  // Thread: any.
  uint32_t SeenTick() const noexcept { return seen_tick_; }

  // What: тиков с момента наблюдения (беззнаково — переживает wraparound).
  // Low-level: вычитание тиков, вербов не вызывает.
  // Cost: ноль; без аллокаций и локов.
  // Thread: any.
  uint32_t Since(uint32_t now_tick) const noexcept { return now_tick - seen_tick_; }

  // What: значение как оценка с уверенностью (предсказание для I/решений).
  // Low-level: сборка fn::Estimate из полей, вербов не вызывает.
  // Cost: одна копия T, без аллокаций и локов.
  // Thread: any.
  fn::Estimate<T> Estimate() const noexcept {
    return fn::Estimate<T>(last_, confidence_, 0u);
  }

  // What: пробует открыть живой вид (сущность вышла из тумана); пусто, если
  // не видна сейчас. Явный переход Ghost → Now.
  // Low-level: Live::Now(g) по хранимой ручке (сериальная проверка хоста).
  // Cost: как Live::Now; без аллокаций и локов.
  // Thread: игровой поток в фазе чтения тика.
  fn::Option<::dota::Now<T>> Now(const ctx::GameCtx &g) const noexcept {
    return live_.Now(g);
  }
};

// Сущность внутри ветви мира (заготовка; полноценные ветви — волна 6).
// Тривиально копируема, без vtable (AGENTS.md §4). Чтение — только через
// Value(branch): без токена ветви значение недоступно, ошибиться и прочитать
// реальный мир из ветви нельзя по типу. Ни один глагол X-table Sim не
// принимает (см. docs/value_kinds.md).
template <typename T> class Sim {
  static_assert(HandleEntity<T>,
                "[SAM190-E10] Sim<T> работает только с ручками сущностей "
                "(CHero, CNPC, CAbility, CItem, CModifier, CTree, CRune, "
                "CWard, CProjectile, ...): у T должен быть конструктор из "
                "dota::Handle, Id() и проверка IsLive. См. "
                "docs/value_kinds.md.");
  T val_{};
  const void *branch_ = nullptr;
  constexpr explicit Sim(const T &v, const void *b) noexcept : val_(v), branch_(b) {}
  friend struct Branch;

public:
  constexpr Sim() noexcept = default;

  // What: значение внутри ветви (только с её токеном; чужая/мёртвая ветвь —
  // assert в dev, в release читается как есть).
  // Low-level: сверка токена + ссылка на поле, вербов не вызывает.
  // Cost: ноль; без аллокаций и локов.
  // Thread: worker pool, внутри ветви.
  const T &Value(const Branch &b) const noexcept {
    if (!(b.IsLive() && b.Token() == branch_))
      FN_ASSERT(false, "Sim<T>::Value needs its own live Branch");
    return val_;
  }

  // What: изменяемое значение внутри ветви (симулированные приказы ветви).
  // Low-level: сверка токена + ссылка на поле, вербов не вызывает.
  // Cost: ноль; без аллокаций и локов.
  // Thread: worker pool, внутри ветви.
  T &Value(const Branch &b) noexcept {
    if (!(b.IsLive() && b.Token() == branch_))
      FN_ASSERT(false, "Sim<T>::Value needs its own live Branch");
    return val_;
  }

  // What: запрет чтения ветви как обычного контекста (см. RequireSimIn).
  // Low-level: только компиляция; рантайм-кода нет.
  // Cost: только компиляция; рантайм-кода нет.
  // Thread: любая (отвергается везде: нужен Branch, а не контекст).
  template <typename Ctx> const T &Value(const Ctx &) const noexcept {
    RequireSimIn<Ctx>();
    return val_;
  }
};

// What: вводит ручку в ветвь (сущности нет в ветви — пусто).
// Low-level: копия Handle-обёртки, без обращения к хосту.
// Cost: одна копия T, без аллокаций и локов.
// Thread: worker pool, внутри ветви.
template <typename T> fn::Option<Sim<T>> Branch::Of(const Live<T> &live) const noexcept {
  if (!IsLive() || !live)
    return fn::Option<Sim<T>>{};
  return fn::Option<Sim<T>>(Sim<T>(T(live.Id()), tok_));
}

} // namespace dota
