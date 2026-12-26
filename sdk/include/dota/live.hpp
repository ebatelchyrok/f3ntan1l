#pragma once

// SAM-183 [plan v3 B1-14, Q-02, R-06, A-03]: Live<T> / Now<T> — единственные
// ручки сущностей. Live хранится где угодно (поле, воркер через Snap — позже),
// Now живёт только в пределах тика на игровом потоке и не хранится в полях:
// у Now нет конструктора по умолчанию и копирования, а RequireTickLocal и
// RegisterPlugin ловят его и внутри вложенных агрегатов (свои brace-зонды
// в requires без structured bindings, поэтому работает и для агрегатов без
// конструктора по умолчанию: AnyProbe затыкает остальные позиции, а
// NowOnly-зонд принимает только Now-содержащие типы и рекурсирует вглубь
// с лимитом глубины; Option<Now> ловится отдельной строкой IsNowTick).
// Сырые ручки без поколения (CHero/... и Option<...>) в полях запрещены
// отдельным гардом RequireLiveStorage [SAM183-E03].
// shortcut: brace-зонды не видят приватные поля не-агрегатов (таковы все
// канонические DOTA_SCRIPT-классы) — whole-class гарды для них no-op;
// такие поля проверяйте попольно через RequireTickLocal/RequireLiveStorage,
// а до кодмода держите класс в plugins/.migrate-pending
// (гейт just migrate-pending-check). То же ограничение, что у E17.
//
// Zero-Hardcode, Dual-Backend, COFF-чистота (AGENTS.md §2-3): только Handle,
// типизированные enum-ID, fn::Option; без исключений/RTTI/STL-аллокаторов,
// без статики, всё noexcept. Макросов нет (AGENTS.md §5).

#include "dota/types.hpp"
#include "fn/option.hpp"

#include <array>
#include <cstddef>
#include <type_traits>
#include <utility>

namespace dota {

namespace ctx {
struct GameCtx;
} // namespace ctx

// Ручка сущности: обёртка над Handle с проверкой живости (сами сущности —
// CObject-наследники с module scope, поэтому шире 8 байт; 8-байтным
// остаётся только Live<T>).
// Выполняют: CEntity/CNPC/CHero/CAbility/CItem/CModifier/CPlayerController,
// CCourier, CTree/CRune/CWard/CProjectile и сгенерированные
// HeroOf/AbilityOf/ItemOf. Снимки без entity-Handle
// (CThinker/CPlayer/CPhysicalItem/TrackingProjectile/LinearProjectile)
// конструируются не из Handle и сюда не входят: они живут по значению
// и в проверке живости не нуждаются.
template <typename T> class Live;

// Order verbs (plan_v3 A-04) return dota::Ticket; bodies live in
// dota/ticket.hpp, one line over the OrderDraft builder each.
class Ticket;

template <typename T>
concept HandleEntity =
    !std::is_same_v<std::remove_cvref_t<T>, Live<std::remove_cvref_t<T>>> &&
    std::is_trivially_copyable_v<T> &&
    std::constructible_from<T, Handle> && requires(const T &t) {
      { t.Id() } -> std::same_as<Handle>;
      { static_cast<bool>(t) } -> std::convertible_to<bool>;
    };

template <typename T> class Now;

// What: запрет чтения Now<T> вне GameCtx (вид приобретается только через
// Live::Now(GameCtx) и читается только через Now::Value(GameCtx); хранение
// запрещено отдельно через RequireTickLocal).
// Low-level: только компиляция; рантайм-кода нет.
// Cost: только компиляция; рантайм-кода нет.
// Thread: любая; вычисляется константно.
// Unit: —
// Thread level: Any
// Phase: —
// Price: только компиляция; рантайм-кода нет.
// Source: —
// Since: —
template <typename Ctx> constexpr void RequireNowIn() noexcept {
  static_assert(std::is_same_v<Ctx, ctx::GameCtx>,
                "[SAM190-E11] Now<T> читается только из dota::GameCtx: вид "
                "приобретается через live.Now(g), а читается через "
                "now.Value(g); хранить Now в полях нельзя "
                "(см. RequireTickLocal). См. docs/value_kinds.md.");
}

template <typename T> struct IsNowTick : std::false_type {};
template <typename T> struct IsNowTick<Now<T>> : std::true_type {};

// SAM-183: снимки-по-значению (CTree/CRune/CWard) хранят данные в Abi-сторе,
// а не читают мир по Handle: голый probe(h) даёт нулевые поля. Специализации
// ниже (world_objects.hpp) подтягивают полный снапшот по id тем же окном,
// что читает World::Trees/Runes/Wards. Остальным типам probe(h) достаточен —
// мир читается по Handle вживую (CEntity::Snapshot и кэши действий).
template <typename T> struct LiveStoreLookup {
  static constexpr bool kHasStore = false;
};

namespace detail_live {

inline constexpr std::size_t kMaxFields = 64;
inline constexpr std::size_t kMaxDepth = 8;

template <class R, std::size_t D = 0> constexpr bool ContainsNowTick();

// Зонд, принимающий что угодно (rvalue: дружит с move-only Now и его
// агрегатами-носителями). Нужен для остальных позиций перебора.
struct AnyProbe {
  template <class U> operator U &&() const noexcept;
};

// Зонд, принимающий ТОЛЬКО Now-содержащие типы. Позиционный перебор
// R{..., NowOnly, ...} успешен ровно тогда, когда поле/элемент в этой
// позиции сам содержит Now (прямо, в массиве или во вложенном агрегате):
// остальные поля честно затыкаются AnyProbe, а подмена целого вложенного
// агрегата через AnyProbe здесь невозможна — на проверяемой позиции стоит
// только NowOnly. Рекурсия идёт через constraint с наращиванием глубины.
template <std::size_t D> struct NowOnlyProbe {
  template <class U>
    requires (::dota::detail_live::ContainsNowTick<std::remove_cvref_t<U>,
                                                   D + 1>())
  operator U &&() const noexcept;
};

// shortcut: точная арность агрегата вместо перебора всех N на каждой глубине:
// старый SweepAll раскрывал ~N² brace-зондов с рекурсией и вешал MSVC (C1060)
// на каждом плагине через RegisterPluginImpl; теперь ~2N дешёвых проверок.
template <class T> struct IsStdArray : std::false_type {};
template <class U, std::size_t N>
struct IsStdArray<std::array<U, N>> : std::true_type {};
template <class T> struct StdArrayElem;
template <class U, std::size_t N> struct StdArrayElem<std::array<U, N>> {
  using type = U;
};

template <std::size_t I, std::size_t Pos, std::size_t D>
using ProbeFor = std::conditional_t<I == Pos, NowOnlyProbe<D>, AnyProbe>;

template <class R, std::size_t D, std::size_t Pos, std::size_t... I>
constexpr bool ProbeWithNowAt(std::index_sequence<I...>) {
  return requires { R{ProbeFor<I, Pos, D>{}...}; };
}

template <class R, std::size_t... I>
constexpr bool AggInitWithN(std::index_sequence<I...>) {
  return requires { R{(static_cast<void>(I), AnyProbe{})...}; };
}

template <class R, std::size_t... Ns>
constexpr std::size_t AggregateArityImpl(std::index_sequence<Ns...>) {
  std::size_t best = 0;
  ((AggInitWithN<R>(std::make_index_sequence<Ns>{}) ? (void)(best = Ns)
                                                    : (void)0),
   ...);
  return best;
}

template <class R> constexpr std::size_t AggregateArity() {
  return AggregateArityImpl<R>(std::make_index_sequence<kMaxFields + 1>{});
}

template <class R, std::size_t D, std::size_t N, std::size_t... Ps>
constexpr bool ProbeExactN(std::index_sequence<Ps...>) {
  return (... || ProbeWithNowAt<R, D, Ps>(std::make_index_sequence<N>{}));
}

template <class R, std::size_t D> constexpr bool SweepAll() {
  constexpr std::size_t N = AggregateArity<R>();
  return ProbeExactN<R, D, N>(std::make_index_sequence<N>{});
}

// Живость без знания конкретного типа: сначала собственный IsLive, иначе
// IsLive базовой способности (миксины CAbilityBase), иначе — ошибка с кодом.
template <typename T> constexpr bool ProbeAlive(const T &probe) noexcept {
  if constexpr (requires {
                  { probe.IsLive() } -> std::convertible_to<bool>;
                }) {
    return probe.IsLive();
  } else if constexpr (requires { probe.RawAbility(); }) {
    return ProbeAlive(probe.RawAbility());
  } else {
    static_assert(!sizeof(T),
                  "[SAM183-E02] Live<T>/Now<T> работают только с ручками "
                  "сущностей (CHero, CNPC, CAbility, CItem, CModifier, CTree, "
                  "CRune, CWard, CProjectile, ...): у T должен быть "
                  "конструктор из dota::Handle, Id() и проверка IsLive. "
                  "Снимки без entity-Handle (CThinker, CPlayer, "
                  "CPhysicalItem, TrackingProjectile, LinearProjectile) "
                  "живут по значению и в Live не нуждаются. См. "
                  "docs/migration_live.md.");
    return false;
  }
}

template <class R, std::size_t D> constexpr bool ContainsNowTick() {
  using Raw = std::remove_cvref_t<R>;
  if constexpr (IsNowTick<Raw>::value) {
    return true;
  } else if constexpr (D > kMaxDepth) {
    return false;
  } else if constexpr (std::is_array_v<Raw>) {
    // Прямой массив (Now<T>[N] как тип): виден. C-массив — ЧЛЕНОМ агрегата
    // brace-зондом не ловится (зонд не конвертируется в C-массив): такие поля
    // держите в std::array (разворачивается ниже) или проверяйте поэлементно.
    return ContainsNowTick<std::remove_extent_t<Raw>, D + 1>();
  } else if constexpr (IsStdArray<Raw>::value) {
    // std::array — агрегат с C-массивом внутри: brace-зонд туда не проходит,
    // поэтому разворачиваем в элемент напрямую (ловит Now в члене-std::array).
    return ContainsNowTick<typename StdArrayElem<Raw>::type, D + 1>();
  } else if constexpr (!std::is_class_v<Raw> || std::is_union_v<Raw> ||
                       !std::is_aggregate_v<Raw>) {
    // Не агрегат (приватные поля, пользовательские конструкторы), union
    // или ссылка/указатель на Now: поля снаружи не видны — проверяйте
    // каждое поле отдельно через RequireTickLocal (то же ограничение,
    // что у E17 для указателей).
    return false;
  } else {
    return SweepAll<Raw, D>();
  }
}

} // namespace detail_live

// fn::Option<U> содержит Now ровно тогда, когда его содержит U: Option —
// не агрегат (приватное хранилище), поэтому рекурсия идёт здесь отдельной
// строкой, а не через brace-зонд. Хранение Option<Now<T>> в поле — то же
// нарушение [SAM183-E01]: вид протухает в конце тика.
template <typename U>
struct IsNowTick<fn::Option<U>>
    : std::bool_constant<detail_live::ContainsNowTick<U>()> {};

// Хранимая ручка сущности с поколением (Handle уже несёт serial: повторное
// использование индекса после смерти даёт пустой Now, а не чужую сущность).
// Тривиально копируема, 8 байт, без vtable (AGENTS.md §4). Чтение мира —
// только через Now(tick): прямого operator*/-> у Live нет специально.
template <typename T> class Live {
  static_assert(HandleEntity<T>,
                "[SAM183-E02] Live<T> работает только с ручками сущностей "
                "(CHero, CNPC, CAbility, CItem, CModifier, CTree, CRune, "
                "CWard, CProjectile, ...): у T должен быть конструктор из "
                "dota::Handle, Id() и проверка IsLive. Снимки без "
                "entity-Handle (CThinker, CPlayer, CPhysicalItem, "
                "TrackingProjectile, LinearProjectile) живут по значению. "
                "См. docs/migration_live.md.");
  Handle h_{};

public:
  constexpr Live() noexcept = default;
  constexpr explicit Live(Handle h) noexcept : h_(h) {}
  constexpr explicit Live(const T &v) noexcept : h_(v.Id()) {}

  constexpr explicit operator bool() const noexcept { return h_.IsValid(); }
  constexpr bool operator==(const Live &) const noexcept = default;

  // What: открывает вид на сущность в текущем тике; пусто, если ручка пустая
  // или сущность умерла/исчезла (сериальная проверка хоста). Виды
  // CTree/CRune/CWard несут полные данные стора, а не нулевой probe(h).
  // Low-level: store-хит по полному Handle (присутствие в живом сторе и есть
  // проверка), иначе IsLive сущности (снапшот/кэш действий по полному Handle).
  // Cost: один-два скана окна стора в холодном пути, без аллокаций и локов.
  // Thread: только игровой поток в фазе чтения тика (аргумент tick).
  // Unit: —
  // Thread level: Game
  // Phase: только игровой поток в фазе чтения тика (аргумент tick).
  // Price: Cheap — один-два скана окна стора в холодном пути, без аллокаций и локов.
  // Source: —
  // Since: —
  fn::Option<::dota::Now<T>> Now(const ctx::GameCtx &tick) const noexcept {
    (void)tick;
    if (!h_.IsValid())
      return fn::Option<::dota::Now<T>>{};
    if constexpr (LiveStoreLookup<T>::kHasStore) {
      if (auto full = LiveStoreLookup<T>::Find(h_); full.HasValue())
        return fn::Option<::dota::Now<T>>(::dota::Now<T>(*full));
      // Мимо стора (окно капа): entity-путь ниже. Данные probe тогда могут
      // быть нулевыми — окно вида не шире окна World::Trees/Runes/Wards.
    }
    const T probe(h_);
    if (!detail_live::ProbeAlive(probe))
      return fn::Option<::dota::Now<T>>{};
    return fn::Option<::dota::Now<T>>(::dota::Now<T>(probe));
  }

  // What: запрет открытия вида вне GameCtx (чтение мира — игровой поток).
  // Low-level: только компиляция; рантайм-кода нет (см. RequireTickLocal
  // и docs/value_kinds.md: Now/Live читаются только из GameCtx).
  // Cost: только компиляция; рантайм-кода нет.
  // Thread: любая (отвергается везде, кроме GameCtx).
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: только компиляция; рантайм-кода нет.
  // Source: —
  // Since: —
  template <typename Ctx> fn::Option<::dota::Now<T>> Now(const Ctx &) const noexcept {
    static_assert(!sizeof(Ctx),
                  "[SAM190-E12] Live<T> открывается в вид только из "
                  "dota::GameCtx (live.Now(g)); сама ручка хранится где "
                  "угодно. См. docs/value_kinds.md.");
    return fn::Option<::dota::Now<T>>{};
  }

  // What: возвращает хранимый Handle (сериал включён: индекс + поколение).
  // Low-level: поле handle, без обращения к хосту.
  // Cost: ноль; без аллокаций и локов.
  // Thread: любой поток.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — ноль; без аллокаций и локов.
  // Source: —
  // Since: —
  constexpr Handle Id() const noexcept { return h_; }

  // What: приказ движения (одна строка поверх OrderDraft, см. ticket.hpp).
  // Low-level: OrderSpec + Send, без вербов сверх Orders_SubmitTagged.
  // Cost: один ордер; без аллокаций и локов.
  // Thread: только игровой поток.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: Cheap — один ордер; без аллокаций и локов.
  // Source: —
  // Since: —
  template <typename P> Ticket MoveTo(const P &pos) const noexcept;
  // What: приказ атаки цели (одна строка поверх OrderDraft, см. ticket.hpp).
  // Low-level: OrderSpec + Send, без вербов сверх Orders_SubmitTagged.
  // Cost: один ордер; без аллокаций и локов.
  // Thread: только игровой поток.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: Cheap — один ордер; без аллокаций и локов.
  // Source: —
  // Since: —
  template <typename U> Ticket Attack(const U &target) const noexcept;
  // What: приказ остановки (одна строка поверх OrderDraft, см. ticket.hpp).
  // Low-level: OrderSpec + Send, без вербов сверх Orders_SubmitTagged.
  // Cost: один ордер; без аллокаций и локов.
  // Thread: только игровой поток.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: Cheap — один ордер; без аллокаций и локов.
  // Source: —
  // Since: —
  Ticket Stop() const noexcept;
  // What: приказ удержания позиции (одна строка поверх OrderDraft).
  // Low-level: OrderSpec + Send, без вербов сверх Orders_SubmitTagged.
  // Cost: один ордер; без аллокаций и локов.
  // Thread: только игровой поток.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: Cheap — один ордер; без аллокаций и локов.
  // Source: —
  // Since: —
  Ticket Hold() const noexcept;
  // What: каст способности типа A без цели (только NoTarget/Toggle/Channel).
  // Low-level: OrderDraft<A> + Ticket, вид цели проверен при компиляции.
  // Cost: один ордер; без аллокаций и локов.
  // Thread: только игровой поток.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: Cheap — один ордер; без аллокаций и локов.
  // Source: —
  // Since: —
  template <typename A> Ticket Cast() const noexcept;
  // What: каст способности типа A в цель (вид цели проверен при компиляции).
  // Low-level: OrderDraft<A> + Ticket, без вербов сверх Orders_SubmitTagged.
  // Cost: один ордер; без аллокаций и локов.
  // Thread: только игровой поток.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: Cheap — один ордер; без аллокаций и локов.
  // Source: —
  // Since: —
  template <typename A, typename U> Ticket Cast(const U &target) const noexcept;
  // What: применение предмета типа I без цели (только NoTarget).
  // Low-level: OrderDraft<I> + Ticket, вид цели проверен при компиляции.
  // Cost: один ордер; без аллокаций и локов.
  // Thread: только игровой поток.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: Cheap — один ордер; без аллокаций и локов.
  // Source: —
  // Since: —
  template <typename I> Ticket Use() const noexcept;
  // What: применение предмета типа I в цель (вид цели проверен при компиляции).
  // Low-level: OrderDraft<I> + Ticket, без вербов сверх Orders_SubmitTagged.
  // Cost: один ордер; без аллокаций и локов.
  // Thread: только игровой поток.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: Cheap — один ордер; без аллокаций и локов.
  // Source: —
  // Since: —
  template <typename I, typename U> Ticket Use(const U &target) const noexcept;
};

// Размер и тривиальная копируемость Live проверяются на сущностях в
// тестах (tests/fentanyl_sdk_tests.cpp, P8): сам Handle концепту HandleEntity
// не удовлетворяет (нет Id()), поэтому здесь их не static_assert'ить.

// Вид на живую сущность в пределах одного тика. Не хранится в полях: нет
// конструктора по умолчанию и копирования (только перемещение для возврата
// из Live::Now через fn::Option). Создаётся только Live::Now. Чтение —
// только через Value(GameCtx): оператор*/-> удалены специально (SAM-190):
// голое разыменование не привязано к контексту, вид уносился на воркер и
// там читался. Контекст в сигнатуре закрывает это на этапе компиляции.
template <typename T> class Now {
  static_assert(HandleEntity<T>,
                "[SAM183-E02] Now<T> работает только с ручками сущностей "
                "(CHero, CNPC, CAbility, CItem, CModifier, CTree, CRune, "
                "CWard, CProjectile, ...). См. docs/migration_live.md.");
  T val_;
  constexpr explicit Now(const T &v) noexcept : val_(v) {}
  // Квалифицированный friend не вводит имя Live в область Now, поэтому
  // метод Live() ниже не «меняет значение» имени (GCC -Wchanges-meaning
  // в шаблонах — ошибка; MSVC/Clang молчали). Дружба та же: Live<T>.
  friend ::dota::Live<T>;

public:
  Now(const Now &) = delete;
  Now &operator=(const Now &) = delete;
  constexpr Now(Now &&) noexcept = default;
  constexpr Now &operator=(Now &&) noexcept = default;

  // What: чтение вида в текущем тике (единственный путь чтения Now).
  // Low-level: ссылка на поле, ни во что не lowers.
  // Cost: ноль; без аллокаций и локов.
  // Thread: игровой поток в пределах тика, где вид открыт (аргумент — токен GameCtx).
  // Unit: —
  // Thread level: Game
  // Phase: игровой поток в пределах тика, где вид открыт (аргумент — токен GameCtx).
  // Price: Cheap — ноль; без аллокаций и локов.
  // Source: —
  // Since: —
  constexpr T &Value(const ctx::GameCtx &) & noexcept { return val_; }
  // What: чтение вида в текущем тике из константного вида (см. выше).
  // Low-level: ссылка на поле, ни во что не lowers.
  // Cost: ноль; без аллокаций и локов.
  // Thread: игровой поток в пределах тика, где вид открыт (аргумент — токен GameCtx).
  // Unit: —
  // Thread level: Game
  // Phase: игровой поток в пределах тика, где вид открыт (аргумент — токен GameCtx).
  // Price: Cheap — ноль; без аллокаций и локов.
  // Source: —
  // Since: —
  constexpr const T &Value(const ctx::GameCtx &) const & noexcept { return val_; }
  // What: запрет чтения вида вне GameCtx (см. RequireNowIn выше).
  // Low-level: только компиляция; рантайм-кода нет.
  // Cost: только компиляция; рантайм-кода нет.
  // Thread: любая (отвергается везде, кроме GameCtx).
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: только компиляция; рантайм-кода нет.
  // Source: —
  // Since: —
  template <typename Ctx> T &Value(const Ctx &) & noexcept {
    RequireNowIn<Ctx>();
    return val_;
  }
  // What: запрет чтения константного вида вне GameCtx (см. выше).
  // Low-level: только компиляция; рантайм-кода нет.
  // Cost: только компиляция; рантайм-кода нет.
  // Thread: любая (отвергается везде, кроме GameCtx).
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: только компиляция; рантайм-кода нет.
  // Source: —
  // Since: —
  template <typename Ctx> const T &Value(const Ctx &) const & noexcept {
    RequireNowIn<Ctx>();
    return val_;
  }

  // What: понижает вид обратно до хранимой ручки; успешно всегда.
  // Low-level: конструктор Live из Id вида, без обращения к хосту.
  // Cost: ноль; без аллокаций и локов.
  // Thread: игровой поток в пределах тика, где вид открыт.
  // Unit: —
  // Thread level: Game
  // Phase: игровой поток в пределах тика, где вид открыт.
  // Price: Cheap — ноль; без аллокаций и локов.
  // Source: —
  // Since: —
  ::dota::Live<T> Live() const noexcept { return ::dota::Live<T>(val_); }
};

// Live<T> — уже поколенческая ручка, а не протухающая: в E03 не считается.
template <typename T> struct IsLiveHandle : std::false_type {};
template <typename T> struct IsLiveHandle<Live<T>> : std::true_type {};

// Распаковка fn::Option для рекурсии E03 (Option — не агрегат).
template <typename T> struct OptionInner {
  static constexpr bool contains = false;
};
template <typename U> struct OptionInner<fn::Option<U>> {
  static constexpr bool contains = true;
  using type = U;
};

namespace detail_live_stale {

using detail_live::AnyProbe;
using detail_live::kMaxDepth;

template <class R, std::size_t D = 0> constexpr bool ContainsStaleHandle();

// Зонд, принимающий ТОЛЬКО протухающие ручки (прямо, в Option, в массиве
// или во вложенном агрегате). Остальные поля затыкаются AnyProbe.
template <std::size_t D> struct StaleOnlyProbe {
  template <class U>
    requires (::dota::detail_live_stale::ContainsStaleHandle<
              std::remove_cvref_t<U>, D + 1>())
  operator U &&() const noexcept;
};

template <std::size_t I, std::size_t Pos, std::size_t D>
using StaleProbeFor =
    std::conditional_t<I == Pos, StaleOnlyProbe<D>, AnyProbe>;

template <class R, std::size_t D, std::size_t Pos, std::size_t... I>
constexpr bool StaleProbeWithAt(std::index_sequence<I...>) {
  return requires { R{StaleProbeFor<I, Pos, D>{}...}; };
}

// Та же shortcut-арность, что на Now-стороне: точное N вместо ~N² зондов.
template <class R, std::size_t D, std::size_t N, std::size_t... Ps>
constexpr bool StaleProbeExactN(std::index_sequence<Ps...>) {
  return (... ||
          StaleProbeWithAt<R, D, Ps>(std::make_index_sequence<N>{}));
}

template <class R, std::size_t D> constexpr bool StaleSweepAll() {
  constexpr std::size_t N = ::dota::detail_live::AggregateArity<R>();
  return StaleProbeExactN<R, D, N>(std::make_index_sequence<N>{});
}

template <class R, std::size_t D> constexpr bool ContainsStaleHandle() {
  using Raw = std::remove_cvref_t<R>;
  if constexpr (::dota::IsLiveHandle<Raw>::value ||
                ::dota::IsNowTick<Raw>::value) {
    return false;
  } else if constexpr (HandleEntity<Raw>) {
    return true;
  } else if constexpr (::dota::OptionInner<Raw>::contains) {
    return ContainsStaleHandle<typename ::dota::OptionInner<Raw>::type,
                               D + 1>();
  } else if constexpr (D > kMaxDepth) {
    return false;
  } else if constexpr (std::is_array_v<Raw>) {
    return ContainsStaleHandle<std::remove_extent_t<Raw>, D + 1>();
  } else if constexpr (::dota::detail_live::IsStdArray<Raw>::value) {
    return ContainsStaleHandle<
        typename ::dota::detail_live::StdArrayElem<Raw>::type, D + 1>();
  } else if constexpr (!std::is_class_v<Raw> || std::is_union_v<Raw> ||
                       !std::is_aggregate_v<Raw>) {
    return false;
  } else {
    return StaleSweepAll<Raw, D>();
  }
}

} // namespace detail_live_stale

// What: запрет хранения протухающих ручек (сырых CHero/CNPC/... и их
// fn::Option) в долгоживущем состоянии: без поколения они молча алиасят
// чужую сущность после переиспользования индекса.
// Low-level: ContainsStaleHandle (прямая ручка, Option<ручка>, ручка в поле
// агрегата на любой глубине через brace-зонды; приватные поля и не-агрегаты
// проверяйте по полям отдельно, как у E17; Live<T>/Now<T> не считаются).
// Cost: только компиляция; рантайм-кода нет.
// Thread: любая; вычисляется константно.
// Unit: —
// Thread level: Any
// Phase: —
// Price: только компиляция; рантайм-кода нет.
// Source: —
// Since: —
template <typename T> constexpr void RequireLiveStorage() noexcept {
  static_assert(!detail_live_stale::ContainsStaleHandle<T>(),
                "[SAM183-E03] Сырую ручку сущности (CHero/CNPC/... или "
                "fn::Option<...> на ней) нельзя хранить в полях: без поколения "
                "она протухает молча. Храните dota::Live<T> и открывайте вид "
                "в тике через live.Now(g). См. docs/migration_live.md.");
}

// What: запрет хранения Now<T> в долгоживущем состоянии (поле структуры,
// состояние плагина): вид протухает в конце тика.
// Low-level: ContainsNowTick (прямой Now, Option<Now>, Now в std::array и в
// поле агрегата на любой глубине через brace-зонды; C-массивы-члены,
// приватные поля и не-агрегаты проверяйте по полям отдельно, как у E17).
// Cost: только компиляция; рантайм-кода нет.
// Thread: любая; вычисляется константно.
// Unit: —
// Thread level: Any
// Phase: —
// Price: только компиляция; рантайм-кода нет.
// Source: —
// Since: —
template <typename T> constexpr void RequireTickLocal() noexcept {
  static_assert(!detail_live::ContainsNowTick<T>(),
                "[SAM183-E01] Now<T> нельзя хранить в полях: это вид на "
                "сущность в текущем тике, после смерти сущности он пустеет, а "
                "после тика протухает. Храните dota::Live<T> и открывайте вид "
                "в тике через live.Now(g). См. docs/migration_live.md.");
}

} // namespace dota
