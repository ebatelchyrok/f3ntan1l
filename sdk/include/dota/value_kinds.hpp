#pragma once

// SAM-190 [plan v3 R-06, A-03, Q-37]: пять видов значений мира.
//
// Live<T>/Now<T> живут в dota/live.hpp. Здесь остальные три вида и правила,
// где каждый вид читается (нарушение — ошибка компиляции):
//   Now<T>   — вид этого тика; приобретение только из GameCtx, чтение только
//              через Now::Value(GameCtx), хранение запрещено
//              (см. RequireTickLocal в live.hpp).
//   Live<T>  — хранимая ручка с поколением; вид открывается только из GameCtx.
//   Snap<T>  — пин эпохи кольца версий (В0-2): копия значения + замороженные
//              поля колонок SoA на момент захвата (FrozenRow). Publish
//              следующего тика её не меняет: Frozen() — поля тика N, доступен
//              без контекста из GameCtx/WorkerCtx/DrawCtx (свои байты, вербов
//              нет); Value() — только GameCtx и только пин идентификатора
//              (геттеры через T читают живой мир, как в Now, — воркеру/кадру
//              он недоступен, иначе верб ушёл бы вне игрового потока).
//              Строится только через CaptureSnap (ctor закрыт).
//   Sim<T>   — значение внутри ветви мира; читается только через Branch
//              (токен своей живой ветви): и Value(branch), и Frozen(branch),
//              ветвь выдаётся из WorkerCtx (полноценные ветви — волна 6).
//   Ghost<T> — последнее известное + предсказание с уверенностью
//              (fn::Estimate); читается везде; замороженные поля — через
//              Frozen(), Last() отдаёт пин идентификатора.
// Преобразования только явные: CaptureSnap(v), live.Now(g), now.Value(g),
// now.Live(), snap.Value(g), snap.Live(), snap.Frozen(), ghost.Last()/Now(g),
// branch.Of(live), sim.Value(b), sim.Frozen(b).
// Полная таблица — docs/value_kinds.md.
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

// What: текущая эпоха кольца версий (тик хоста). 0 — часов хоста нет
// (верб недоступен): пина нет, такой тик неотличим от непривязанного.
// Low-level: GameRules_GetTick через detail::g_Api, вербов не меняет.
// Cost: один вызов верба, без аллокаций и локов.
// Thread: любой; вызывающий должен держать эпоху закреплённой (см. Snap).
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — один вызов верба, без аллокаций и локов.
// Source: —
// Since: —
inline uint32_t CurrentEpoch() noexcept {
  if (!detail::g_Api || !detail::g_Api->GameRules_GetTick)
    return 0u;
  return detail::g_Api->GameRules_GetTick();
}

// What: есть ли у хоста часы тика (можно ли закрепить эпоху пином).
// Low-level: проверка таблицы вербов, без вызова.
// Cost: ноль; без аллокаций и локов.
// Thread: любой.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — ноль; без аллокаций и локов.
// Source: —
// Since: —
inline bool HasTickClock() noexcept {
  return detail::g_Api && detail::g_Api->GameRules_GetTick;
}

// Замороженная строка колонок SoA на момент захвата: ВЛАДЕЕМАЯ копия полей,
// а не заимствование (в отличие от dota::SnapRow из par_query.hpp, который
// смотрит в память хоста и протухает через тик+1). Формы геттеров повторяют
// SnapRow (Hp/MaxHp/Mana/Pos/Team/Id/Flags/Alive/IsHero); отсутствие строки
// (сущности не было в колонках при захвате) — нули и HasRow() == false.
// Тривиально копируема, без vtable (AGENTS.md §4).
struct FrozenRow {
  Handle id{};
  Vec3 pos{};
  float hp = 0.0f;
  float max_hp = 0.0f;
  float mana = 0.0f;
  uint8_t team = 0u;
  uint32_t flags = 0u;
  bool has_row = false;

  // What: есть ли замороженная строка (сущность была в колонках при захвате).
  // Low-level: чтение флага, ни во что не lowers.
  // Cost: ноль; без аллокаций и локов.
  // Thread: any.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — ноль; без аллокаций и локов.
  // Source: —
  // Since: —
  constexpr bool HasRow() const noexcept { return has_row; }
  // What: идентификатор замороженной строки (сериал включён).
  // Low-level: чтение поля, ни во что не lowers.
  // Cost: ноль; без аллокаций и локов.
  // Thread: any.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — ноль; без аллокаций и локов.
  // Source: —
  // Since: —
  constexpr Handle Id() const noexcept { return id; }
  // What: замороженная позиция тика N (нули, если строки нет).
  // Low-level: чтение поля, ни во что не lowers.
  // Cost: ноль; без аллокаций и локов.
  // Thread: any.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — ноль; без аллокаций и локов.
  // Source: —
  // Since: —
  constexpr Vec3 Pos() const noexcept { return pos; }
  // What: замороженное здоровье тика N (0, если строки нет).
  // Low-level: чтение поля, ни во что не lowers.
  // Cost: ноль; без аллокаций и локов.
  // Thread: any.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — ноль; без аллокаций и локов.
  // Source: —
  // Since: —
  constexpr float Hp() const noexcept { return hp; }
  // What: замороженный максимум здоровья тика N (0, если строки нет).
  // Low-level: чтение поля, ни во что не lowers.
  // Cost: ноль; без аллокаций и локов.
  // Thread: any.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — ноль; без аллокаций и локов.
  // Source: —
  // Since: —
  constexpr float MaxHp() const noexcept { return max_hp; }
  // What: замороженная мана тика N (0, если строки нет).
  // Low-level: чтение поля, ни во что не lowers.
  // Cost: ноль; без аллокаций и локов.
  // Thread: any.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — ноль; без аллокаций и локов.
  // Source: —
  // Since: —
  constexpr float Mana() const noexcept { return mana; }
  // What: замороженная команда тика N (сырой байт колонки, 0 — нет строки).
  // Low-level: чтение поля, ни во что не lowers.
  // Cost: ноль; без аллокаций и локов.
  // Thread: any.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — ноль; без аллокаций и локов.
  // Source: —
  // Since: —
  constexpr uint8_t Team() const noexcept { return team; }
  // What: замороженные флаги тика N (0, если строки нет).
  // Low-level: чтение поля, ни во что не lowers.
  // Cost: ноль; без аллокаций и локов.
  // Thread: any.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — ноль; без аллокаций и локов.
  // Source: —
  // Since: —
  constexpr uint32_t Flags() const noexcept { return flags; }
  // What: был ли жив на момент захвата (бит kFlagAlive замороженных флагов).
  // Low-level: битовая проверка поля, ни во что не lowers.
  // Cost: ноль; без аллокаций и локов.
  // Thread: any.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — ноль; без аллокаций и локов.
  // Source: —
  // Since: —
  constexpr bool Alive() const noexcept {
    return (flags & SoAEntityView::kFlagAlive) != 0u;
  }
  // What: был ли героем на момент захвата (бит kFlagHero).
  // Low-level: битовая проверка поля, ни во что не lowers.
  // Cost: ноль; без аллокаций и локов.
  // Thread: any.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — ноль; без аллокаций и локов.
  // Source: —
  // Since: —
  constexpr bool IsHero() const noexcept {
    return (flags & SoAEntityView::kFlagHero) != 0u;
  }
};

// What: копирует строку колонок SoA для ручки в момент вызова (заморозка).
// Low-level: World_GetSoAView + линейный скан окна по полному Handle
// (сериал включён; тот же приём, что LiveStoreLookup::Find); вербов мира нет.
// Cost: один скан окна в холодном пути, без аллокаций и локов.
// Thread: игровой поток в фазе чтения тика; с воркера — только пока жив
// снимок (заимствованная память колонок валидна, пока хост её не переписал).
// Unit: —
// Thread level: Game
// Phase: игровой поток в фазе чтения тика; с воркера — только пока жив снимок (заимствованная память колонок валидна, пока хост её не переписал).
// Price: Cheap — один скан окна в холодном пути, без аллокаций и локов.
// Source: —
// Since: —
inline FrozenRow FreezeRow(Handle id) noexcept {
  FrozenRow r;
  if (!id.IsValid() || !detail::g_Api || !detail::g_Api->World_GetSoAView)
    return r;
  const SoAEntityView v = detail::g_Api->World_GetSoAView();
  if (v.count == 0 || !v.handles)
    return r;
  for (size_t i = 0; i < v.count; ++i) {
    if (!(v.handles[i] == id))
      continue;
    r.id = id;
    if (v.positions)
      r.pos = v.positions[i];
    if (v.healths)
      r.hp = v.healths[i];
    if (v.max_healths)
      r.max_hp = v.max_healths[i];
    if (v.manas)
      r.mana = v.manas[i];
    if (v.teams)
      r.team = v.teams[i];
    if (v.flags)
      r.flags = v.flags[i];
    r.has_row = true;
    return r;
  }
  return r;
}

// What: copies one SoA row by index (the fused query path already knows the
// row: no world rescan, no race with host publication).
// Low-level: lane copies from the same view the pass ran over, no verbs.
// Cost: O(1); no allocation.
// Thread: any thread holding the view (game thread for live views, any live
// snapshot/branch view on a worker).
// Unit: —
// Thread level: Game
// Phase: —
// Price: Cheap — O(1); no allocation.
// Source: —
// Since: —
inline FrozenRow FreezeRowAt(const SoAEntityView &v, size_t row,
                             Handle id) noexcept {
  FrozenRow r;
  if (!id.IsValid() || row >= v.count)
    return r;
  r.id = id;
  if (v.positions)
    r.pos = v.positions[row];
  if (v.healths)
    r.hp = v.healths[row];
  if (v.max_healths)
    r.max_hp = v.max_healths[row];
  if (v.manas)
    r.mana = v.manas[row];
  if (v.teams)
    r.team = v.teams[row];
  if (v.flags)
    r.flags = v.flags[row];
  r.has_row = true;
  return r;
}

// What: запрет чтения Snap<T> вне Game/Worker/Draw (снимок закреплённой эпохи).
// Low-level: только компиляция; рантайм-кода нет.
// Cost: только компиляция; рантайм-кода нет.
// Thread: любая; вычисляется константно.
// Unit: —
// Thread level: Any
// Phase: —
// Price: только компиляция; рантайм-кода нет.
// Source: —
// Since: —
template <typename Ctx> constexpr void RequireSnapIn() noexcept {
  static_assert(std::is_same_v<Ctx, ctx::GameCtx> ||
                    std::is_same_v<Ctx, ctx::WorkerCtx> ||
                    std::is_same_v<Ctx, ctx::DrawCtx>,
                "[SAM190-E13] Snap<T> читается только из dota::GameCtx, "
                "dota::WorkerCtx или dota::DrawCtx (Frame): снимок закрепляет "
                "эпоху кольца, вне кадра/задачи её нет. Хук/инит/ожидание — "
                "через Live/Ghost. См. docs/value_kinds.md.");
}

// Сущность внутри ветви (объявлена ниже; здесь — для Branch::Of и IsSimTick).
template <typename T> class Sim;

// What: метка «тип содержит Sim<T>» (для запрета хранения в состоянии).
// Low-level: только компиляция; рантайм-кода нет.
// Cost: только компиляция; рантайм-кода нет.
// Thread: любая; вычисляется константно.
template <typename T> struct IsSimTick : std::false_type {};
// What: прямой Sim<T> — Sim-содержащий тип (см. выше).
// Low-level: только компиляция; рантайм-кода нет.
// Cost: только компиляция; рантайм-кода нет.
// Thread: любая; вычисляется константно.
template <typename T> struct IsSimTick<Sim<T>> : std::true_type {};

namespace detail_simkind {

// Приём — тот же, что у detail_live::ContainsNowTick: позиционный перебор
// brace-инициализаторами с лимитом глубины; SimOnlyProbe принимает только
// Sim-содержащие типы. Ограничение то же: не-агрегаты и приватные поля зонду
// не видны — такие поля проверяйте попольно через RequireSimLocal.
using detail_live::AggregateArity;
using detail_live::AnyProbe;
using detail_live::kMaxDepth;

template <class R, std::size_t D = 0> constexpr bool ContainsSim();

template <std::size_t D> struct SimOnlyProbe {
  template <class U>
    requires (ContainsSim<std::remove_cvref_t<U>, D + 1>())
  operator U &&() const noexcept;
};

template <std::size_t I, std::size_t Pos, std::size_t D>
using SimProbeFor = std::conditional_t<I == Pos, SimOnlyProbe<D>, AnyProbe>;

template <class R, std::size_t D, std::size_t Pos, std::size_t... I>
constexpr bool SimProbeWithAt(std::index_sequence<I...>) {
  return requires { R{SimProbeFor<I, Pos, D>{}...}; };
}

template <class R, std::size_t D, std::size_t N, std::size_t... Ps>
constexpr bool SimProbeExactN(std::index_sequence<Ps...>) {
  return (... || SimProbeWithAt<R, D, Ps>(std::make_index_sequence<N>{}));
}

template <class R, std::size_t D> constexpr bool SimSweepAll() {
  constexpr std::size_t N = AggregateArity<R>();
  return SimProbeExactN<R, D, N>(std::make_index_sequence<N>{});
}

template <class R, std::size_t D> constexpr bool ContainsSim() {
  using Raw = std::remove_cvref_t<R>;
  if constexpr (::dota::IsSimTick<Raw>::value) {
    return true;
  } else if constexpr (::dota::OptionInner<Raw>::contains) {
    return ContainsSim<typename ::dota::OptionInner<Raw>::type, D + 1>();
  } else if constexpr (D > kMaxDepth) {
    return false;
  } else if constexpr (std::is_array_v<Raw>) {
    return ContainsSim<std::remove_extent_t<Raw>, D + 1>();
  } else if constexpr (::dota::detail_live::IsStdArray<Raw>::value) {
    return ContainsSim<typename ::dota::detail_live::StdArrayElem<Raw>::type,
                       D + 1>();
  } else if constexpr (!std::is_class_v<Raw> || std::is_union_v<Raw> ||
                       !std::is_aggregate_v<Raw>) {
    return false;
  } else {
    return SimSweepAll<Raw, D>();
  }
}

} // namespace detail_simkind

// Ветвь мира (токен своей живой ветви; дешёвая ветвь со счётчиком —
// dota/sim.hpp, SAM-228). Выдаётся только из
// WorkerCtx, поэтому Sim<T> транзитивно доступен только на воркере. Токен —
// адрес выдавшего контекста, он же заимствование: ветвь не живёт дольше него
// (как string_view не живёт дольше строки — висячая ветвь ловится только
// этой конвенцией, IsLive видит лишь ненулевой указатель); две ветви из
// одного контекста делят ветвь (общий токен), мёртвая ветвь — Branch{} по
// умолчанию. Токен приватный: сверка только внутри Sim<T>, наружу не отдаётся.
struct Branch {
  template <typename T> friend class Sim;

  constexpr Branch() noexcept = default;

  // What: открывает ветвь на воркерском контексте (токен — его адрес).
  // Low-level: чтение адреса, ни во что не lowers.
  // Cost: ноль; без аллокаций и локов.
  // Thread: worker pool; вызывать на живом WorkerCtx, ветвь не дольше него.
  explicit Branch(const ctx::WorkerCtx &w) noexcept : tok_(&w) {}

  // What: жива ли ветвь (не Branch{} по умолчанию; висячую не ловит).
  // Low-level: сравнение указателя, ни во что не lowers.
  // Cost: ноль; без аллокаций и локов.
  // Thread: any.
  constexpr bool IsLive() const noexcept { return tok_ != nullptr; }

  // What: вводит ручку в ветвь (сущности нет в ветви — пусто).
  // Low-level: копия значения + заморозка строки колонок на входе в ветвь;
  // типы-данные из сторов (CTree/CRune/CWard) подтягиваются из живого стора
  // тем же окном, что Live::Now (голый probe(h) несёт только id).
  // Проверка живости внутри ветви — волна 6; сейчас пусто только при
  // мёртвой ручке/ветви.
  // Cost: копия T + скан окна стора/колонок, без аллокаций и локов.
  // Thread: worker pool, внутри ветви.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — копия T + скан окна стора/колонок, без аллокаций и локов.
  // Source: —
  // Since: —
  template <typename T> fn::Option<Sim<T>> Of(const Live<T> &live) const noexcept;

  // What: вводит ручку в ветвь с уже замороженной строкой (fused путь знает
  // индекс: рескана живого мира нет, тик не уплывает).
  // Low-level: копия значения + готовая строка колонок, без вербов.
  // Cost: копия T, без аллокаций и локов.
  // Thread: worker pool, внутри ветви.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — копия T, без аллокаций и локов.
  // Source: —
  // Since: —
  template <typename T>
  fn::Option<Sim<T>> OfFrozen(const Live<T> &live, FrozenRow row) const noexcept;

private:
  const void *tok_ = nullptr;

  // What: токен ветви для сверки внутри Sim<T> (только friend-доступ).
  // Low-level: чтение поля, ни во что не lowers.
  // Cost: ноль; без аллокаций и локов.
  // Thread: any.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — ноль; без аллокаций и локов.
  // Source: —
  // Since: —
  constexpr const void *Token() const noexcept { return tok_; }
};

// Неизменяемое значение закреплённой эпохи кольца версий (В0-2).
// Тривиально копируемо, без vtable (AGENTS.md §4). Состав пина:
//   - val_: копия значения (для типов-данных из сторов — CTree/CRune/CWard —
//     копия несёт данные целиком; для ручек-сущностей — CHero/CNPC/... —
//     копия фиксирует идентификатор и эпоху, а геттеры через T читают живой
//     мир, как в Now, — поэтому Value() отдан только GameCtx);
//   - frozen_: замороженная строка колонок SoA на момент захвата — поля тика
//     N (Hp/MaxHp/Mana/Pos/Team/...), Publish следующего тика её не меняет;
//     читается без контекста (воркер/кадр — только так);
//   - epoch_/pinned_: тик захвата и факт привязки к часам хоста.
// Строится только через CaptureSnap (ctor закрыт), сеттеров нет специально.
// Снимок владеет своими байтами: память кольца он не заимствует, поэтому
// безопасен дольше grace-периода SnapshotView (тик + 1).
template <typename T> class Snap {
  static_assert(HandleEntity<T>,
                "[SAM190-E10] Snap<T> работает только с ручками сущностей "
                "(CHero, CNPC, CAbility, CItem, CModifier, CTree, CRune, "
                "CWard, CProjectile, ...): у T должен быть конструктор из "
                "dota::Handle, Id() и проверка IsLive. См. "
                "docs/value_kinds.md.");
  T val_{};
  uint32_t epoch_ = 0;
  bool pinned_ = false;
  FrozenRow frozen_{};

public:
  constexpr Snap() noexcept = default;

  // What: эпоха закрепления (тик кольца В0-2).
  // Low-level: чтение поля, ни во что не lowers.
  // Cost: ноль; без аллокаций и локов.
  // Thread: any.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — ноль; без аллокаций и локов.
  // Source: —
  // Since: —
  constexpr uint32_t Epoch() const noexcept { return epoch_; }

  // What: привязан ли снимок к часам хоста (ложь — эпоха неизвестна).
  // Low-level: чтение флага, ни во что не lowers.
  // Cost: ноль; без аллокаций и локов.
  // Thread: any.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — ноль; без аллокаций и локов.
  // Source: —
  // Since: —
  constexpr bool IsPinned() const noexcept { return pinned_; }

  // What: замороженные поля тика N (Publish следующих тиков их не меняет).
  // Low-level: ссылка на поле, вербов не вызывает.
  // Cost: ноль; без аллокаций и локов.
  // Thread: any.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — ноль; без аллокаций и локов.
  // Source: —
  // Since: —
  const FrozenRow &Frozen() const noexcept { return frozen_; }

  // What: пин идентификатора из GameCtx (геттеры через T читают живой мир,
  // как в Now, — легально только на игровом потоке).
  // Low-level: ссылка на поле, ни во что не lowers.
  // Cost: ноль; без аллокаций и локов.
  // Thread: game thread only.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: Cheap — ноль; без аллокаций и локов.
  // Source: —
  // Since: —
  const T &Value(const ctx::GameCtx &) const noexcept { return val_; }

  // What: запрет пина вне GameCtx (см. RequireSnapIn): воркер/кадр читают
  // снимок только через Frozen() (свои байты тика N, без вербов).
  // Low-level: только компиляция; рантайм-кода нет.
  // Cost: только компиляция; рантайм-кода нет.
  // Thread: любая (отвергается везде, кроме GameCtx).
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: только компиляция; рантайм-кода нет.
  // Source: —
  // Since: —
  template <typename Ctx> const T &Value(const Ctx &) const noexcept {
    static_assert(std::is_same_v<Ctx, ctx::GameCtx>,
                  "[SAM190-E13] Snap<T>::Value — только dota::GameCtx (пин "
                  "идентификатора; геттеры через T читают живой мир, как в "
                  "Now). На воркере/кадре снимок читается через Frozen() "
                  "(поля тика N без контекста и без вербов). Хук/инит/ожидание "
                  "— через Live/Ghost. См. docs/value_kinds.md.");
    return val_;
  }

  // What: понижает снимок до хранимой ручки; успешно всегда.
  // Low-level: конструктор Live из Id вида, без обращения к хосту.
  // Cost: ноль; без аллокаций и локов.
  // Thread: any (вид открывается позже через live.Now(g)).
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — ноль; без аллокаций и локов.
  // Source: —
  // Since: —
  ::dota::Live<T> Live() const noexcept { return ::dota::Live<T>(val_); }

private:
  // What: единственный путь сборки — CaptureSnap (эпоха только с часов хоста).
  // Low-level: копия T + тик + FreezeRow(Id()) в момент вызова.
  // Cost: копия T + скан окна колонок, без аллокаций и локов.
  // Thread: game thread в фазе чтения тика (колонки — снимок этого тика).
  explicit Snap(const T &v, uint32_t epoch, bool pinned) noexcept
      : val_(v), epoch_(epoch), pinned_(pinned), frozen_(FreezeRow(v.Id())) {}

  // What: pins with an already-frozen row (fused query path over a bound
  // view: no world rescan).
  // Low-level: field copies, no verbs.
  // Cost: one copy; no allocation.
  // Thread: any thread holding the view.
  explicit Snap(const T &v, uint32_t epoch, bool pinned, FrozenRow row) noexcept
      : val_(v), epoch_(epoch), pinned_(pinned), frozen_(row) {}

  template <typename U> friend Snap<U> CaptureSnap(const U &) noexcept;
  // What: pins with an already-frozen row (see the PinSnapRow factory below).
  // Low-level: Snap ctor with the given row, epoch and pin flag.
  // Cost: one copy; no allocation.
  // Thread: any thread holding the view.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — one copy; no allocation.
  // Source: —
  // Since: —
  template <typename U>
  friend Snap<U> PinSnapRow(const U &, FrozenRow, uint32_t, bool) noexcept;
};

// What: закрепляет копию вида за текущей эпохой хоста и морозит поля.
// Low-level: CurrentEpoch() + конструктор Snap (копия T + FreezeRow).
// Cost: копия T + скан окна колонок, без аллокаций и локов.
// Thread: game thread в фазе чтения тика.
// shortcut: эпоха — тик GameRules; пер-колоночные тики изменений (SAM-118)
// и COW-куски кольца (В0-2) ведёт хост, здесь только метка для сверки.
// Пин материальный (свои байты), а не заимствование кольца: держать можно
// дольше grace-периода SnapshotView; счётчик SnapshotAcquire не трогаем —
// заимствованной памяти у снимка нет.
// Unit: —
// Thread level: Game
// Phase: game thread в фазе чтения тика.
// Price: Cheap — копия T + скан окна колонок, без аллокаций и локов.
// Source: —
// Since: —
template <typename T> Snap<T> CaptureSnap(const T &v) noexcept {
  return Snap<T>(v, CurrentEpoch(), HasTickClock());
}

// What: pins a value with an already-frozen row (the row comes from the same
// view the fused pass ran over: no world rescan, no race with publication).
// Low-level: Snap ctor with the given row, epoch and pin flag.
// Cost: one copy; no allocation.
// Thread: any thread holding the view.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — one copy; no allocation.
// Source: —
// Since: —
template <typename T>
Snap<T> PinSnapRow(const T &v, FrozenRow row, uint32_t epoch,
                   bool pinned) noexcept {
  return Snap<T>(v, epoch, pinned, row);
}

// Последнее известное значение под туманом + предсказание с уверенностью.
// Тривиально копируемо, без vtable (AGENTS.md §4). Состав:
//   - live_: хранимая ручка (повторное открытие вида через Now(g));
//   - last_: копия последнего виденного значения (пин идентификатора; геттеры
//     через T читают живой мир, как в Now);
//   - frozen_: замороженная строка колонок на момент ухода в туман — поля
//     последнего наблюдения (Publish следующих тиков их не меняет);
//   - confidence_/seen_tick_: уверенность шкалы fn::Estimate [0,1] (NaN
//     хранится как 0) и тик последнего наблюдения (эпоха кольца).
// Ведёт хост при уходе сущности в туман (FromSeen); предсказание — через
// Estimate().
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
  FrozenRow frozen_{};

public:
  constexpr Ghost() noexcept = default;

  // What: строит призрак из живой ручки и последнего виденного значения.
  // Low-level: копии ручки и значения + FreezeRow(Id()) в момент вызова.
  // Cost: две копии + скан окна колонок, без аллокаций и локов.
  // Thread: game thread (вызывает хост при уходе сущности в туман).
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: Cheap — две копии + скан окна колонок, без аллокаций и локов.
  // Source: —
  // Since: —
  static Ghost FromSeen(const Live<T> &h, const T &v, float confidence,
                        uint32_t tick) noexcept {
    FN_ASSERT(h.Id() == v.Id(),
              "Ghost::FromSeen needs matching handle and value ids");
    Ghost g;
    g.live_ = h;
    g.last_ = v;
    g.confidence_ = (confidence >= 0.0f && confidence <= 1.0f) ? confidence : 0.0f;
    g.seen_tick_ = tick;
    g.frozen_ = FreezeRow(h.Id());
    return g;
  }

  // What: пин последнего известного значения (везде, без контекста).
  // Low-level: ссылка на поле, ни во что не lowers.
  // Cost: ноль; без аллокаций и локов.
  // Thread: any.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — ноль; без аллокаций и локов.
  // Source: —
  // Since: —
  const T &Last() const noexcept { return last_; }

  // What: замороженные поля последнего наблюдения (туман их не меняет).
  // Low-level: ссылка на поле, вербов не вызывает.
  // Cost: ноль; без аллокаций и локов.
  // Thread: any.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — ноль; без аллокаций и локов.
  // Source: —
  // Since: —
  const FrozenRow &Frozen() const noexcept { return frozen_; }

  // What: уверенность в значении, шкала fn::Estimate [0,1].
  // Low-level: чтение поля, ни во что не lowers.
  // Cost: ноль; без аллокаций и локов.
  // Thread: any.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — ноль; без аллокаций и локов.
  // Source: —
  // Since: —
  float Confidence() const noexcept { return confidence_; }

  // What: тик последнего наблюдения (эпоха кольца).
  // Low-level: чтение поля, ни во что не lowers.
  // Cost: ноль; без аллокаций и локов.
  // Thread: any.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — ноль; без аллокаций и локов.
  // Source: —
  // Since: —
  uint32_t SeenTick() const noexcept { return seen_tick_; }

  // What: тиков с момента наблюдения (насыщение: тик из будущего — 0).
  // Low-level: вычитание тиков, вербов не вызывает.
  // Cost: ноль; без аллокаций и локов.
  // Thread: any.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — ноль; без аллокаций и локов.
  // Source: —
  // Since: —
  uint32_t Since(uint32_t now_tick) const noexcept {
    return now_tick >= seen_tick_ ? now_tick - seen_tick_ : 0u;
  }

  // What: значение как оценка с уверенностью (предсказание для I/решений).
  // Low-level: сборка fn::Estimate из полей, вербов не вызывает.
  // Cost: одна копия T, без аллокаций и локов.
  // Thread: any.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — одна копия T, без аллокаций и локов.
  // Source: —
  // Since: —
  fn::Estimate<T> Estimate() const noexcept {
    return fn::Estimate<T>(last_, confidence_, 0u);
  }

  // What: пробует открыть живой вид (сущность вышла из тумана); пусто, если
  // не видна сейчас. Явный переход Ghost → Now.
  // Low-level: Live::Now(g) по хранимой ручке (сериальная проверка хоста).
  // Cost: как Live::Now; без аллокаций и локов.
  // Thread: игровой поток в фазе чтения тика.
  // Unit: —
  // Thread level: Game
  // Phase: игровой поток в фазе чтения тика.
  // Price: Cheap — как Live::Now; без аллокаций и локов.
  // Source: —
  // Since: —
  fn::Option<::dota::Now<T>> Now(const ctx::GameCtx &g) const noexcept {
    return live_.Now(g);
  }
};

// Сущность внутри ветви мира (дешёвая симулируемая ветвь — dota/sim.hpp).
// Тривиально копируема, без vtable (AGENTS.md §4). Состав: пин ручки +
// замороженная строка колонок на входе в ветвь (Frozen()). Без токена своей
// живой ветви доступа нет: Value(branch) и Frozen(branch) сверяют токен в
// рантайме (токен — рантайм-значение, ошибкой компиляции это быть не может),
// а чтение через любой контекст отвергается компилятором (см. ниже).
// Геттеры через T в заготовке читают живой мир, как в Now, — веточного стора
// ещё нет (волна 6); замороженные поля входа в ветвь — через Frozen(branch).
template <typename T> class Sim {
  static_assert(HandleEntity<T>,
                "[SAM190-E10] Sim<T> работает только с ручками сущностей "
                "(CHero, CNPC, CAbility, CItem, CModifier, CTree, CRune, "
                "CWard, CProjectile, ...): у T должен быть конструктор из "
                "dota::Handle, Id() и проверка IsLive. См. "
                "docs/value_kinds.md.");
  T val_{};
  const void *branch_ = nullptr;
  FrozenRow frozen_{};
  constexpr explicit Sim(const T &v, const void *b, FrozenRow r) noexcept
      : val_(v), branch_(b), frozen_(r) {}
  friend struct Branch;

public:
  constexpr Sim() noexcept = default;

  // What: замороженные поля на входе в ветвь (только с токеном своей ветви).
  // Low-level: сверка токена + ссылка на поле, вербов не вызывает.
  // Cost: ноль; без аллокаций и локов.
  // Thread: worker pool, внутри ветви.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — ноль; без аллокаций и локов.
  // Source: —
  // Since: —
  const FrozenRow &Frozen(const Branch &b) const noexcept {
    if (!(b.IsLive() && b.Token() == branch_))
      FN_ASSERT(false, "Sim<T>::Frozen needs its own live Branch");
    return frozen_;
  }

  // What: запрет чтения полей ветви как обычного контекста (см. ниже).
  // Low-level: только компиляция; рантайм-кода нет (см. RequireTickLocal
  // и docs/value_kinds.md: Sim<T> читается только через Branch).
  // Cost: только компиляция; рантайм-кода нет.
  // Thread: любая (отвергается везде, включая WorkerCtx: контекст — не ветвь).
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: только компиляция; рантайм-кода нет.
  // Source: —
  // Since: —
  template <typename Ctx> const FrozenRow &Frozen(const Ctx &) const noexcept {
    static_assert(!sizeof(Ctx),
                  "[SAM190-E14] Sim<T> через контекст не читается вообще — "
                  "только Frozen(branch) с токеном своей живой ветви (ветвь "
                  "выдаётся из dota::WorkerCtx; полноценные ветви — волна 6). "
                  "См. docs/value_kinds.md.");
    return frozen_;
  }

  // What: значение внутри ветви (только с токеном своей живой ветви).
  // Low-level: сверка токена + ссылка на поле, вербов не вызывает.
  // Cost: ноль; без аллокаций и локов.
  // Thread: worker pool, внутри ветви.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — ноль; без аллокаций и локов.
  // Source: —
  // Since: —
  const T &Value(const Branch &b) const noexcept {
    if (!(b.IsLive() && b.Token() == branch_))
      FN_ASSERT(false, "Sim<T>::Value needs its own live Branch");
    return val_;
  }

  // What: изменяемое значение внутри ветви (симулированные приказы ветви).
  // Low-level: сверка токена + ссылка на поле, вербов не вызывает.
  // Cost: ноль; без аллокаций и локов.
  // Thread: worker pool, внутри ветви.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — ноль; без аллокаций и локов.
  // Source: —
  // Since: —
  T &Value(const Branch &b) noexcept {
    if (!(b.IsLive() && b.Token() == branch_))
      FN_ASSERT(false, "Sim<T>::Value needs its own live Branch");
    return val_;
  }

  // What: запрет чтения ветви как обычного контекста (см. ниже).
  // Low-level: только компиляция; рантайм-кода нет (см. RequireTickLocal
  // и docs/value_kinds.md: Sim<T> читается только через Branch).
  // Cost: только компиляция; рантайм-кода нет.
  // Thread: любая (отвергается везде, включая WorkerCtx: нужен Branch).
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: только компиляция; рантайм-кода нет.
  // Source: —
  // Since: —
  template <typename Ctx> const T &Value(const Ctx &) const noexcept {
    static_assert(!sizeof(Ctx),
                  "[SAM190-E14] Sim<T> через контекст не читается вообще — "
                  "только Value(branch) с токеном своей живой ветви (ветвь "
                  "выдаётся из dota::WorkerCtx; полноценные ветви — волна 6). "
                  "См. docs/value_kinds.md.");
    return val_;
  }
};

// What: вводит ручку в ветвь (сущности нет в ветви — пусто).
// Low-level: копия Handle-обёртки + заморозка строки колонок на входе в
// ветвь, без обращения к хосту.
// Cost: копия T + скан окна колонок, без аллокаций и локов.
// Thread: worker pool, внутри ветви.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — копия T + скан окна колонок, без аллокаций и локов.
// Source: —
// Since: —
template <typename T> fn::Option<Sim<T>> Branch::Of(const Live<T> &live) const noexcept {
  if (!IsLive() || !live)
    return fn::Option<Sim<T>>{};
  // Типы-данные из сторов (CTree/CRune/CWard): голый probe(h) несёт только
  // id — полный вид подтягиваем из живого стора тем же окном, что Live::Now,
  // иначе Value().TreeId() и подобные вернут нули. Мимо стора — честный
  // probe, как раньше.
  if constexpr (LiveStoreLookup<T>::kHasStore) {
    if (auto full = LiveStoreLookup<T>::Find(live.Id()); full.HasValue())
      return fn::Option<Sim<T>>(Sim<T>(*full, tok_, FreezeRow(live.Id())));
  }
  return fn::Option<Sim<T>>(Sim<T>(T(live.Id()), tok_, FreezeRow(live.Id())));
}

// What: вводит ручку в ветвь с уже замороженной строкой (см. Branch::OfFrozen:
// один проход fused пути, без рескана окна колонок на каждый элемент).
// Low-level: копия T + готовая строка; стор-типы подтягиваются из живого
// стора тем же окном, что Live::Now.
// Cost: копия T, без аллокаций и локов.
// Thread: worker pool, внутри ветви.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — копия T, без аллокаций и локов.
// Source: —
// Since: —
template <typename T>
fn::Option<Sim<T>> Branch::OfFrozen(const Live<T> &live,
                                     FrozenRow row) const noexcept {
  if (!IsLive() || !live)
    return fn::Option<Sim<T>>{};
  if constexpr (LiveStoreLookup<T>::kHasStore) {
    if (auto full = LiveStoreLookup<T>::Find(live.Id()); full.HasValue())
      return fn::Option<Sim<T>>(Sim<T>(*full, tok_, row));
  }
  return fn::Option<Sim<T>>(Sim<T>(T(live.Id()), tok_, row));
}

// What: метка «Option<Sim<T>> тоже Sim-содержит» (для запрета в состоянии).
// Low-level: только компиляция; рантайм-кода нет.
// Cost: только компиляция; рантайм-кода нет.
// Thread: любая; вычисляется константно.
template <typename U>
struct IsSimTick<fn::Option<U>>
    : std::bool_constant<detail_simkind::ContainsSim<U>()> {};

// What: запрет хранения Sim<T> в долгоживущем состоянии (поле структуры,
// состояние плагина): значение живёт только внутри ветви, ветвь — не дольше
// выдавшего WorkerCtx.
// Low-level: ContainsSim (прямой Sim, Option<Sim>, Sim в поле агрегата на
// любой глубине через brace-зонды; C-массивы-члены, приватные поля и
// не-агрегаты проверяйте по полям отдельно, как у E17).
// Cost: только компиляция; рантайм-кода нет.
// Thread: любая; вычисляется константно.
// Unit: —
// Thread level: Any
// Phase: —
// Price: только компиляция; рантайм-кода нет.
// Source: —
// Since: —
template <typename T> constexpr void RequireSimLocal() noexcept {
  static_assert(!detail_simkind::ContainsSim<T>(),
                "[SAM190-E15] Sim<T> нельзя хранить в полях: значение живёт "
                "только внутри ветви (ветвь — не дольше выдавшего WorkerCtx). "
                "Храните dota::Live<T> или dota::Snap<T> и вводите ручку в "
                "ветвь через branch.Of(live). См. docs/value_kinds.md.");
}

} // namespace dota
