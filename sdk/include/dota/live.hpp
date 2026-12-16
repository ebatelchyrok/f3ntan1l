#pragma once

// SAM-183 [plan v3 B1-14, Q-02, R-06, A-03]: Live<T> / Now<T> — единственные
// ручки сущностей. Live хранится где угодно (поле, воркер через Snap — позже),
// Now живёт только в пределах тика на игровом потоке и не хранится в полях:
// у Now нет конструктора по умолчанию и копирования, а RequireTickLocal и
// RegisterPlugin ловят его и внутри вложенных агрегатов (свои brace-зонды
// в requires без structured bindings, поэтому работает и для агрегатов без
// конструктора по умолчанию: AnyProbe затыкает остальные позиции, а
// NowOnly-зонд принимает только Now-содержащие типы и рекурсирует вглубь
// с лимитом глубины).
//
// Zero-Hardcode, Dual-Backend, COFF-чистота (AGENTS.md §2-3): только Handle,
// типизированные enum-ID, fn::Option; без исключений/RTTI/STL-аллокаторов,
// без статики, всё noexcept. Макросов нет (AGENTS.md §5).

#include "dota/types.hpp"
#include "fn/option.hpp"
#include "fn/reflect.hpp"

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
// CCourier и сгенерированные HeroOf/AbilityOf/ItemOf. Abi-снимки
// (CTree/CRune/CWard/CThinker/CPlayer) конструируются не из Handle и сюда
// не входят: они живут по значению и в проверке живости не нуждаются.
template <typename T>
concept HandleEntity =
    std::is_trivially_copyable_v<T> &&
    std::constructible_from<T, Handle> && requires(const T &t) {
      { t.Id() } -> std::same_as<Handle>;
      { static_cast<bool>(t) } -> std::convertible_to<bool>;
    };

template <typename T> class Now;

template <typename T> struct IsNowTick : std::false_type {};
template <typename T> struct IsNowTick<Now<T>> : std::true_type {};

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

template <std::size_t I, std::size_t Pos, std::size_t D>
using ProbeFor = std::conditional_t<I == Pos, NowOnlyProbe<D>, AnyProbe>;

template <class R, std::size_t D, std::size_t Pos, std::size_t... I>
constexpr bool ProbeWithNowAt(std::index_sequence<I...>) {
  return requires { R{ProbeFor<I, Pos, D>{}...}; };
}

template <class R, std::size_t D, std::size_t Pos, std::size_t N>
constexpr bool ProbeWithNowN() {
  return ProbeWithNowAt<R, D, Pos>(std::make_index_sequence<N>{});
}

template <class R, std::size_t D, std::size_t N, std::size_t... Ps>
constexpr bool SweepPosForN(std::index_sequence<Ps...>) {
  return (... || ProbeWithNowN<R, D, Ps, N>());
}

template <class R, std::size_t D, std::size_t N> constexpr bool SweepForN() {
  if constexpr (N == 0) {
    return false;
  } else {
    return SweepPosForN<R, D, N>(std::make_index_sequence<N>{});
  }
}

template <class R, std::size_t D, std::size_t... Ns>
constexpr bool SweepAllN(std::index_sequence<Ns...>) {
  return (... || SweepForN<R, D, Ns>());
}

template <class R, std::size_t D> constexpr bool SweepAll() {
  return SweepAllN<R, D>(std::make_index_sequence<kMaxFields + 1>{});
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
                  "сущностей (CHero, CNPC, CAbility, CItem, CModifier, ...): у "
                  "T должен быть конструктор из dota::Handle и проверка "
                  "IsLive. Abi-снимки (CTree, CRune, CWard, CThinker, CPlayer) "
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
    return ContainsNowTick<std::remove_extent_t<Raw>, D + 1>();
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

// Хранимая ручка сущности с поколением (Handle уже несёт serial: повторное
// использование индекса после смерти даёт пустой Now, а не чужую сущность).
// Тривиально копируема, 8 байт, без vtable (AGENTS.md §4). Чтение мира —
// только через Now(tick): прямого operator*/-> у Live нет специально.
template <typename T> class Live {
  static_assert(HandleEntity<T>,
                "[SAM183-E02] Live<T> работает только с ручками сущностей "
                "(CHero, CNPC, CAbility, CItem, CModifier, ...): у T должен "
                "быть конструктор из dota::Handle, Id() и operator bool. "
                "Abi-снимки (CTree, CRune, CWard, CThinker, CPlayer) живут по "
                "значению. См. docs/migration_live.md.");
  Handle h_{};

public:
  constexpr Live() noexcept = default;
  constexpr explicit Live(Handle h) noexcept : h_(h) {}
  constexpr explicit Live(const T &v) noexcept : h_(v.Id()) {}

  constexpr explicit operator bool() const noexcept { return h_.IsValid(); }
  constexpr bool operator==(const Live &) const noexcept = default;

  // What: открывает вид на сущность в текущем тике; пусто, если ручка пустая
  // или сущность умерла/исчезла (сериальная проверка хоста).
  // Low-level: IsLive сущности (снапшот/кэш действий по полному Handle).
  // Cost: одна проверка живости, без аллокаций и локов.
  // Thread: только игровой поток в фазе чтения тика (аргумент tick).
  fn::Option<::dota::Now<T>> Now(const ctx::GameCtx &tick) const noexcept {
    (void)tick;
    if (!h_.IsValid())
      return fn::Option<::dota::Now<T>>{};
    const T probe(h_);
    if (!detail_live::ProbeAlive(probe))
      return fn::Option<::dota::Now<T>>{};
    return fn::Option<::dota::Now<T>>(::dota::Now<T>(probe));
  }

  // What: возвращает хранимый Handle (сериал включён: индекс + поколение).
  // Low-level: поле handle, без обращения к хосту.
  // Cost: ноль; без аллокаций и локов.
  // Thread: любой поток.
  constexpr Handle Id() const noexcept { return h_; }
};

// Размер и тривиальная копируемость Live проверяются на сущностях в
// тестах (tests/fentanyl_sdk_tests.cpp, P8): сам Handle концепту HandleEntity
// не удовлетворяет (нет Id()), поэтому здесь их не static_assert'ить.

// Вид на живую сущность в пределах одного тика. Не хранится в полях: нет
// конструктора по умолчанию и копирования (только перемещение для возврата
// из Live::Now через fn::Option). Создаётся только Live::Now.
template <typename T> class Now {
  static_assert(HandleEntity<T>,
                "[SAM183-E02] Now<T> работает только с ручками сущностей "
                "(CHero, CNPC, CAbility, CItem, CModifier, ...). См. "
                "docs/migration_live.md.");
  T val_;
  constexpr explicit Now(const T &v) noexcept : val_(v) {}
  friend Live<T>;

public:
  Now(const Now &) = delete;
  Now &operator=(const Now &) = delete;
  constexpr Now(Now &&) noexcept = default;
  constexpr Now &operator=(Now &&) noexcept = default;

  constexpr T &operator*() & noexcept { return val_; }
  constexpr const T &operator*() const & noexcept { return val_; }
  constexpr T *operator->() noexcept { return &val_; }
  constexpr const T *operator->() const noexcept { return &val_; }

  // What: понижает вид обратно до хранимой ручки; успешно всегда.
  // Low-level: конструктор Live из Id вида, без обращения к хосту.
  // Cost: ноль; без аллокаций и локов.
  // Thread: игровой поток в пределах тика, где вид открыт.
  ::dota::Live<T> Live() const noexcept { return ::dota::Live<T>(val_); }
};

// What: запрет хранения Now<T> в долгоживущем состоянии (поле структуры,
// состояние плагина): вид протухает в конце тика.
// Low-level: ContainsNowTick (прямой Now, Now в массиве, Now в поле
// агрегата на любой глубине через brace-зонды; приватные поля и
// не-агрегаты проверяйте по полям отдельно, как у E17).
// Cost: только компиляция; рантайм-кода нет.
// Thread: любая; вычисляется константно.
template <typename T> constexpr void RequireTickLocal() noexcept {
  static_assert(!detail_live::ContainsNowTick<T>(),
                "[SAM183-E01] Now<T> нельзя хранить в полях: это вид на "
                "сущность в текущем тике, после смерти сущности он пустеет, а "
                "после тика протухает. Храните dota::Live<T> и открывайте вид "
                "в тике через live.Now(g). См. docs/migration_live.md.");
}

} // namespace dota
