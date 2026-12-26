#pragma once

// SAM-229 (plan_v3 I-01 "единый язык решений", I-02 "слои мышления",
// I-03 "доска знаний", I-04 "восприятие и признаки", I-32 "под капотом").
//
// Четыре стадии одного тика идут строго по порядку и изолированы типами:
// восприятие (PerceiveCtx: мир -> факты, ордеров нет) -> знание (Board) ->
// решение (DecideCtx: факты -> заявки, мира и вербов нет) -> ордера
// (OrderBuf + Flush: единственный выход к вербам через колбэк вызывателя).
// Весь интеллект — явные правила и поиск поверх этих типов (I-25: без ML).
//
// CRT-free: только фиксированные массивы, без исключений и RTTI, без
// пользовательских макросов, без новых ABI-вербов (kCurrentApiVersion
// не тронута): мир читается существующими запросами Entities/Ability,
// ордера уходят существующим low::EmitOrder — но только из стадии ордеров.

#include "dota/query.hpp"
#include "dota/types.hpp"
#include "fn/crt.hpp"
#include "fn/option.hpp"

#include <cstddef>
#include <cstdint>
#include <type_traits>
#include <utility>

namespace dota::decide {

// Источник факта: кто записал (I-03: время, источник, уверенность).
enum class Source : uint8_t {
  Perceive = 0,
  Decide = 1,
  Strategy = 2,
  External = 3,
};

namespace detail {

// Слот одного факта: значение + метаданные записи. Хранится в Board
// наследованием (по слоту на тип факта), чтения — прямым приведением.
template <typename F> struct Slot {
  bool has = false;
  typename F::Value value{};
  float updated = 0.0f;
  uint8_t source = 0;
  float conf = 0.0f;
  float ttl = 0.0f;
};

// Линейное устаревание уверенности: conf в момент публикации, 0 в ttl.
// ttl <= 0 — статическое знание (не устаревает); возраст < 0 (сброс
// времени мира) считается свежим. Только арифметика, без libm.
inline float DecayConf(float conf, float age, float ttl) noexcept {
  if (age <= 0.0f)
    return conf;
  if (ttl <= 0.0f)
    return conf;
  if (age >= ttl)
    return 0.0f;
  return conf * (1.0f - age / ttl);
}

// N-й тип пакета фактов (для детерминированного перечисления слотов).
template <size_t I, typename... Ts> struct Nth;
template <typename T, typename... Ts> struct Nth<0, T, Ts...> {
  using Type = T;
};
template <size_t I, typename T, typename... Ts>
struct Nth<I, T, Ts...> {
  using Type = typename Nth<I - 1, Ts...>::Type;
};

// Все ли типы пакета фактов различны (дубль дал бы неоднозначный Slot<F>).
template <typename... Ts> struct AreUnique;
template <> struct AreUnique<> : std::true_type {};
template <typename T, typename... Rest>
struct AreUnique<T, Rest...>
    : std::bool_constant<((!std::is_same_v<T, Rest>) && ...) &&
                         AreUnique<Rest...>::value> {};

} // namespace detail

// Порог уверенности: ниже — факт считается протухшим (Get пуст).
inline constexpr float kMinConf = 0.05f;

// Причины пустого выбора (I-09 Require): вариантов не было вообще
// либо ни один не прошёл порог — слой решает, что делать дальше.
inline constexpr uint64_t kReasonEmpty = 1;
inline constexpr uint64_t kReasonBlocked = 2;

// What: типизированная доска знаний (I-03): факты со временем записи,
// What: источником и уверенностью; чтение видит целую эпоху тика.
// Low-level: только память экземпляра, вербов хоста нет.
// Cost: Publish/Get O(1) без аллокаций; MetaAt O(N) по числу фактов.
// Thread: владеющий поток тика; между слоями — по значению эпохи.
template <typename... Fs> class Board : private detail::Slot<Fs>... {
  static_assert(sizeof...(Fs) > 0,
                "decide::Board needs at least one fact type");
  static_assert(detail::AreUnique<Fs...>::value,
                "decide::Board fact types must be unique "
                "(a duplicate would make the Slot<F> base ambiguous)");

public:
  // What: параметры одной публикации факта (время, источник, уверенность,
  // What: время жизни в секундах; ttl <= 0 — не устаревает).
  // Low-level: чисто данные, вербов нет.
  // Cost: нет.
  // Thread: любая (передаётся в Publish того же тика).
  struct Pub {
    float now = 0.0f;
    Source source = Source::Perceive;
    float conf = 1.0f;
    float ttl = 5.0f;
  };

  // What: записать факт типа F (необъявленный тип не соберётся).
  // Low-level: запись слота, вербов нет.
  // Cost: O(1), без аллокаций.
  // Thread: только стадия восприятия/решения своего тика.
  // Unit: —
  // Thread level: Any
  // Phase: только стадия восприятия/решения своего тика.
  // Price: Cheap — O(1), без аллокаций.
  // Source: —
  // Since: —
  template <typename F>
  void Publish(const typename F::Value &v, Pub p) noexcept {
    detail::Slot<F> &s = *this;
    s.has = true;
    s.value = v;
    s.updated = p.now;
    s.source = static_cast<uint8_t>(p.source);
    s.conf = p.conf < 0.0f ? 0.0f : (p.conf > 1.0f ? 1.0f : p.conf);
    s.ttl = p.ttl;
  }

  // What: живое значение факта (пусто, если не писали или протух).
  // Low-level: чтение слота + DecayConf, вербов нет.
  // Cost: O(1), копия значения в Option.
  // Thread: стадия решения своего тика.
  // Unit: —
  // Thread level: Any
  // Phase: стадия решения своего тика.
  // Price: O(1), копия значения в Option.
  // Source: —
  // Since: —
  template <typename F>
  fn::Option<typename F::Value> Get(float now) const noexcept {
    const detail::Slot<F> &s = *this;
    if (!s.has)
      return {};
    if (detail::DecayConf(s.conf, now - s.updated, s.ttl) <= kMinConf)
      return {};
    return fn::Option<typename F::Value>{s.value};
  }

  // What: текущая уверенность факта с учётом устаревания (0 — нет/протух).
  // Low-level: чтение слота + DecayConf, вербов нет.
  // Cost: O(1).
  // Thread: стадия решения своего тика.
  // Unit: —
  // Thread level: Any
  // Phase: стадия решения своего тика.
  // Price: O(1).
  // Source: —
  // Since: —
  template <typename F> float Confidence(float now) const noexcept {
    const detail::Slot<F> &s = *this;
    if (!s.has)
      return 0.0f;
    return detail::DecayConf(s.conf, now - s.updated, s.ttl);
  }

  // What: протух ли факт (не писали либо уверенность не выше kMinConf).
  // Low-level: чтение слота + DecayConf, вербов нет.
  // Cost: O(1).
  // Thread: любая стадия своего тика.
  // Unit: —
  // Thread level: Any
  // Phase: любая стадия своего тика.
  // Price: O(1).
  // Source: —
  // Since: —
  template <typename F> bool Expired(float now) const noexcept {
    const detail::Slot<F> &s = *this;
    if (!s.has)
      return true;
    return detail::DecayConf(s.conf, now - s.updated, s.ttl) <= kMinConf;
  }

  // What: кем записан факт (источник последней публикации; валиден
  // What: только если факт жив — см. has у MetaAt/MetaOf, иначе мусор).
  // Low-level: чтение слота, вербов нет.
  // Cost: O(1).
  // Thread: любая стадия своего тика.
  // Unit: —
  // Thread level: Any
  // Phase: любая стадия своего тика.
  // Price: O(1).
  // Source: —
  // Since: —
  template <typename F> Source SourceOf() const noexcept {
    const detail::Slot<F> &s = *this;
    return static_cast<Source>(s.source);
  }

  // What: время последней публикации факта (валидно только для живого
  // What: факта; фильтр «что изменилось после T» — поверх MetaAt).
  // Low-level: чтение слота, вербов нет.
  // Cost: O(1).
  // Thread: любая стадия своего тика.
  // Unit: —
  // Thread level: Any
  // Phase: любая стадия своего тика.
  // Price: O(1).
  // Source: —
  // Since: —
  template <typename F> float UpdatedAt() const noexcept {
    const detail::Slot<F> &s = *this;
    return s.updated;
  }

  // What: число фактов доски (порядок объявления — порядок обхода).
  // Low-level: sizeof...(Fs), вербов нет.
  // Cost: нет (константа сборки).
  // Thread: любая.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: нет (константа сборки).
  // Source: —
  // Since: —
  size_t FactCount() const noexcept { return sizeof...(Fs); }

  // What: метаданные одного факта (индекс в порядке объявления):
  // What: has согласован с Get (протухший — false), плюс источник,
  // What: время записи и живая уверенность для запросов по доске.
  // Low-level: чисто данные, вербов нет.
  // Cost: нет.
  // Thread: любая.
  struct FactMeta {
    size_t index = 0;
    bool has = false;
    float conf = 0.0f;
    Source source = Source::Perceive;
    float updated = 0.0f;
  };

  // What: метаданные i-го факта (порядок объявления; детерминировано;
  // What: вне диапазона — has=false с эхом запрошенного индекса).
  // Low-level: чтение слота, вербов нет.
  // Cost: O(N) по числу фактов.
  // Thread: любая стадия своего тика.
  // Unit: —
  // Thread level: Any
  // Phase: любая стадия своего тика.
  // Price: O(N) по числу фактов.
  // Source: —
  // Since: —
  FactMeta MetaAt(size_t i, float now) const noexcept {
    return MetaAtImpl(i, now, std::index_sequence_for<Fs...>{});
  }

  // What: метаданные одного факта по типу (для перечисления MetaAt).
  // Low-level: чтение слота + DecayConf, вербов нет.
  // Cost: O(1).
  // Thread: любая стадия своего тика.
  // Unit: —
  // Thread level: Any
  // Phase: любая стадия своего тика.
  // Price: O(1).
  // Source: —
  // Since: —
private:
  template <typename F> FactMeta MetaOf(float now) const noexcept {
    const detail::Slot<F> &s = *this;
    const float live =
        s.has ? detail::DecayConf(s.conf, now - s.updated, s.ttl) : 0.0f;
    FactMeta m{};
    m.has = live > kMinConf;
    m.conf = live;
    m.source = static_cast<Source>(s.source);
    m.updated = s.updated;
    return m;
  }

  // What: развернуть пакет фактов и взять i-й (первое совпадение индекса).
  // Low-level: fold по пакету, вербов нет.
  // Cost: O(N) по числу фактов.
  // Thread: любая стадия своего тика.
  // Unit: —
  // Thread level: Any
  // Phase: любая стадия своего тика.
  // Price: O(N) по числу фактов.
  // Source: —
  // Since: —
  template <size_t... Is>
  FactMeta MetaAtImpl(size_t i, float now,
                      std::index_sequence<Is...>) const noexcept {
    FactMeta out{};
    out.index = i;
    ([&] {
      if (Is == i) {
        out = MetaOf<typename detail::Nth<Is, Fs...>::Type>(now);
        out.index = Is;
      }
    }(),
     ...);
    return out;
  }
};

// What: оценка варианта (I-09/I-18): число и уверенность в нём;
// What: Choose сравнивает только value, confidence — для гейтов автора
// What: поверх выбора (порог/взвешивание — в коде вызывателя, не здесь).
// Low-level: чисто данные, вербов нет.
// Cost: нет.
// Thread: любая.
struct Score {
  float value = 0.0f;
  float confidence = 1.0f;
};

// What: вариант решения с оценкой (действие — id автора, обычно enum).
// Low-level: чисто данные, вербов нет.
// Cost: нет.
// Thread: любая.
struct Scored {
  uint64_t action = 0;
  Score score{};
};

// What: настройка выбора: порог-Require, текущий вариант и гистерезис
// What: (current_score — legacy: Choose берёт живой скор текущего
// What: варианта из opts этого тика и поле игнорирует).
// Low-level: чисто данные, вербов нет.
// Cost: нет.
// Thread: любая.
struct ChooseCfg {
  float min_score = 0.0f;
  uint64_t current = 0;
  float current_score = 0.0f;
  float hysteresis = 0.0f;
};

// What: итог выбора: вариант и его оценка либо пусто с причиной.
// Low-level: чисто данные, вербов нет.
// Cost: нет.
// Thread: любая.
struct Pick {
  bool has = false;
  uint64_t action = 0;
  float score = 0.0f;
  uint64_t reason = 0;
};

// What: выбор варианта (I-09): максимум оценки не ниже min_score;
// What: равенство — первому по порядку; гистерезис держит текущий,
// What: чей живой скор взят из opts этого тика (нет в opts либо ниже
// What: порога — удержать нечего, побеждает лучший; stale current_score
// What: из cfg игнорируется, иначе держится уже мёртвый вариант).
// Low-level: два линейных прохода по массиву автора, вербов нет.
// Cost: O(N) без аллокаций.
// Thread: стадия решения своего тика.
// Unit: —
// Thread level: Any
// Phase: стадия решения своего тика.
// Price: Cheap — O(N) без аллокаций.
// Source: —
// Since: —
inline Pick Choose(const Scored *first, const Scored *last,
                   ChooseCfg cfg) noexcept {
  bool found = false;
  Scored best{0, Score{0.0f, 0.0f}};
  for (const Scored *it = first; it != last; ++it) {
    if (it->score.value < cfg.min_score)
      continue;
    if (!found || it->score.value > best.score.value) {
      best = *it;
      found = true;
    }
  }
  if (!found)
    return Pick{false, 0, 0.0f,
                first == last ? kReasonEmpty : kReasonBlocked};
  bool has_cur = false;
  float cur_fresh = 0.0f;
  for (const Scored *it = first; it != last; ++it) {
    if (it->action == cfg.current && it->score.value >= cfg.min_score &&
        (!has_cur || it->score.value > cur_fresh)) {
      has_cur = true;
      cur_fresh = it->score.value;
    }
  }
  if (has_cur && best.action != cfg.current &&
      best.score.value < cur_fresh + cfg.hysteresis)
    return Pick{true, cfg.current, cur_fresh, 0};
  return Pick{true, best.action, best.score.value, 0};
}

// What: приказ стадии решения: движение/атака/каст с целью и точкой.
// Low-level: чисто данные; в верб превращается только во Flush.
// Cost: нет.
// Thread: собирается в стадии решения, читается в стадии ордеров.
struct Order {
  enum class Kind : uint8_t { None = 0, Move = 1, Attack = 2, Cast = 3 };
  Kind kind = Kind::None;
  Handle target{};
  Handle ability{};
  Vector point{};
  uint64_t reason = 0;
};

// What: очередь заявок решения (владелец — плагин, живёт между стадиями).
// Low-level: фиксированный массив, вербов нет.
// Cost: Push/At O(1); переполнение — отказ Push (заявка теряется явно).
// Thread: owning thread тика (решение пишет, Flush читает и чистит).
class OrderBuf {
public:
  // What: ёмкость очереди заявок (константа сборки).
  // Low-level: константа, вербов нет.
  // Cost: нет.
  // Thread: любая.
  static constexpr size_t kCap = 8;

  // What: добавить заявку (false — очередь полна).
  // Low-level: запись в массив, вербов нет.
  // Cost: O(1).
  // Thread: стадия решения своего тика.
  // Unit: —
  // Thread level: Any
  // Phase: стадия решения своего тика.
  // Price: O(1).
  // Source: —
  // Since: —
  bool Push(const Order &o) noexcept {
    if (n_ >= kCap)
      return false;
    buf_[n_++] = o;
    return true;
  }

  // What: число заявок в очереди.
  // Low-level: чтение счётчика, вербов нет.
  // Cost: нет.
  // Thread: любая стадия своего тика.
  // Unit: —
  // Thread level: Any
  // Phase: любая стадия своего тика.
  // Price: нет.
  // Source: —
  // Since: —
  size_t Size() const noexcept { return n_; }

  // What: i-я заявка (порядок предложений решения).
  // Low-level: индекс в массив, вербов нет.
  // Cost: O(1).
  // Thread: стадия ордеров своего тика.
  // Unit: —
  // Thread level: Any
  // Phase: стадия ордеров своего тика.
  // Price: O(1).
  // Source: —
  // Since: —
  const Order &At(size_t i) const noexcept {
    FN_ASSERT(i < n_, "decide::OrderBuf::At out of range");
    return buf_[i];
  }

  // What: очистить очередь (после Flush или отмены плана).
  // Low-level: сброс счётчика, вербов нет.
  // Cost: нет.
  // Thread: owning thread тика.
  // Unit: —
  // Thread level: Any
  // Phase: owning thread тика.
  // Price: нет.
  // Source: —
  // Since: —
  void Clear() noexcept { n_ = 0; }

private:
  Order buf_[kCap];
  size_t n_ = 0;
};

// What: контекст восприятия (I-04): только публикация фактов и время;
// What: доступа к ордерам и вербам нет по построению типа.
// Low-level: запись в Board, вербов хоста нет.
// Cost: Publish O(1).
// Thread: стадия восприятия своего тика.
template <typename B> class PerceiveCtx {
public:
  // What: контекст над доской и временем тика (ордеров нет по типу).
  // Low-level: указатель на доску вызывателя, вербов нет.
  // Cost: нет.
  // Thread: стадия восприятия своего тика.
  PerceiveCtx(B &b, float now) noexcept : board_(&b), now_(now) {
  }

  // What: опубликовать факт (источник по умолчанию — восприятие).
  // Low-level: Board::Publish, вербов нет.
  // Cost: O(1).
  // Thread: стадия восприятия своего тика.
  // Unit: —
  // Thread level: Any
  // Phase: стадия восприятия своего тика.
  // Price: O(1).
  // Source: —
  // Since: —
  template <typename F>
  void Publish(const typename F::Value &v, float conf, float ttl,
               Source s = Source::Perceive) noexcept {
    board_->template Publish<F>(v, typename B::Pub{now_, s, conf, ttl});
  }

  // What: время тика, для которого собираются факты.
  // Low-level: чтение поля, вербов нет.
  // Cost: нет.
  // Thread: стадия восприятия своего тика.
  // Unit: —
  // Thread level: Any
  // Phase: стадия восприятия своего тика.
  // Price: нет.
  // Source: —
  // Since: —
  float Now() const noexcept { return now_; }

private:
  B *board_ = nullptr;
  float now_ = 0.0f;
};

// What: контекст решения: только чтение доски и заявки в очередь;
// What: мира и вербов нет по построению типа.
// Low-level: чтение Board + OrderBuf::Push, вербов хоста нет.
// Cost: Get O(1).
// Thread: стадия решения своего тика.
template <typename B> class DecideCtx {
public:
  // What: контекст над доской, временем и очередью заявок.
  // Low-level: указатели вызывателя, вербов нет.
  // Cost: нет.
  // Thread: стадия решения своего тика.
  DecideCtx(const B &b, float now, OrderBuf &out) noexcept
      : board_(&b), now_(now), out_(&out) {
  }

  // What: живое значение факта (пусто — нет или протух).
  // Low-level: Board::Get, вербов нет.
  // Cost: O(1).
  // Thread: стадия решения своего тика.
  // Unit: —
  // Thread level: Any
  // Phase: стадия решения своего тика.
  // Price: O(1).
  // Source: —
  // Since: —
  template <typename F>
  fn::Option<typename F::Value> Get() const noexcept {
    return board_->template Get<F>(now_);
  }

  // What: уверенность факта с учётом устаревания.
  // Low-level: Board::Confidence, вербов нет.
  // Cost: O(1).
  // Thread: стадия решения своего тика.
  // Unit: —
  // Thread level: Any
  // Phase: стадия решения своего тика.
  // Price: O(1).
  // Source: —
  // Since: —
  template <typename F> float Confidence() const noexcept {
    return board_->template Confidence<F>(now_);
  }

  // What: кем записан факт (запрос по источнику — поверх MetaAt доски).
  // Low-level: Board::SourceOf, вербов нет.
  // Cost: O(1).
  // Thread: стадия решения своего тика.
  // Unit: —
  // Thread level: Any
  // Phase: стадия решения своего тика.
  // Price: O(1).
  // Source: —
  // Since: —
  template <typename F> Source SourceOf() const noexcept {
    return board_->template SourceOf<F>();
  }

  // What: время последней публикации факта.
  // Low-level: Board::UpdatedAt, вербов нет.
  // Cost: O(1).
  // Thread: стадия решения своего тика.
  // Unit: —
  // Thread level: Any
  // Phase: стадия решения своего тика.
  // Price: O(1).
  // Source: —
  // Since: —
  template <typename F> float UpdatedAt() const noexcept {
    return board_->template UpdatedAt<F>();
  }

  // What: время тика, для которого принимается решение.
  // Low-level: чтение поля, вербов нет.
  // Cost: нет.
  // Thread: стадия решения своего тика.
  // Unit: —
  // Thread level: Any
  // Phase: стадия решения своего тика.
  // Price: нет.
  // Source: —
  // Since: —
  float Now() const noexcept { return now_; }

  // What: предложить приказ (единственный выход стадии решения).
  // Low-level: OrderBuf::Push, вербов хоста нет.
  // Cost: O(1).
  // Thread: стадия решения своего тика.
  // Unit: —
  // Thread level: Any
  // Phase: стадия решения своего тика.
  // Price: O(1).
  // Source: —
  // Since: —
  bool Propose(const Order &o) noexcept { return out_->Push(o); }

private:
  const B *board_ = nullptr;
  float now_ = 0.0f;
  OrderBuf *out_ = nullptr;
};

// What: слить очередь заявок в вербы через колбэк вызывателя (единственная
// What: точка выхода в игру; очередь чистится всегда, даже при пустой).
// Low-level: вызовы emit по порядку + Clear; сами вербы — в emit.
// Cost: O(N) вызовов emit, без аллокаций.
// Thread: стадия ордеров игрового тика (эмиттер обязан быть noexcept).
// Unit: —
// Thread level: Game
// Phase: стадия ордеров игрового тика (эмиттер обязан быть noexcept).
// Price: Costly — O(N) вызовов emit, без аллокаций.
// Source: —
// Since: —
template <typename Emit> void Flush(OrderBuf &buf, Emit emit) noexcept {
  for (size_t i = 0; i < buf.Size(); ++i)
    emit(buf.At(i));
  buf.Clear();
}

// Снимок врага для факта: хэндл, позиция, доля HP, дистанция до нас.
struct FoeSight {
  Handle foe{};
  Vector pos{};
  float hp_frac = 1.0f;
  float dist = 0.0f;
};

// Факты восприятия: ближайший видимый враг, их число и оценка угрозы,
// плюс собственное состояние (доля HP и позиция — решение читает факты,
// а не мир напрямую).
struct NearestFoe {
  using Value = FoeSight;
};
struct FoeCount {
  using Value = uint32_t;
};
struct Threat {
  using Value = float;
};
struct SelfHp {
  using Value = float;
};
struct SelfPos {
  using Value = Vector;
};
struct SelfMana {
  using Value = float;
};
// Готовая к касту способность (нет публикации — нечего кастовать).
struct CanCast {
  using Value = CAbility;
};

// What: восприятие (I-04): видимые враги -> факты; невидимые протухают
// What: сами по ttl (последнее известное + падающая уверенность = оценка);
// What: без состоявшегося восприятия (битый me) ничего не публикуется.
// Low-level: Entities::Heroes + DistanceTo/HealthPct/Pos (схема, не RVA).
// Cost: O(H) по числу героев, без аллокаций.
// Thread: стадия восприятия игрового тика (чтение мира).
// Unit: —
// Thread level: Game
// Phase: стадия восприятия игрового тика (чтение мира).
// Price: Cheap — O(H) по числу героев, без аллокаций.
// Source: —
// Since: —
template <typename B>
void ObserveFoes(PerceiveCtx<B> &ctx, CHero me, Distance max_dist,
                 float ttl_secs = 2.0f) noexcept {
  static_assert(std::is_base_of<detail::Slot<NearestFoe>, B>::value &&
                    std::is_base_of<detail::Slot<FoeCount>, B>::value &&
                    std::is_base_of<detail::Slot<Threat>, B>::value,
                "ObserveFoes: Board must declare NearestFoe, FoeCount "
                "and Threat facts");
  if (!me || max_dist.units <= 0.0f)
    return;
  uint32_t n = 0;
  FoeSight best{};
  bool found = false;
  for (const CHero &foe : ::dota::Entities::Heroes()
                               .EnemiesOf(me)
                               .Alive()
                               .NotDormant()) {
    const float d = me.DistanceTo(foe).units;
    if (d > max_dist.units)
      continue;
    ++n;
    if (!found || d < best.dist) {
      best.foe = foe.Id();
      best.pos = foe.Pos().ValueOr(Vector{});
      best.hp_frac = foe.HealthPct();
      best.dist = d;
      found = true;
    }
  }
  if (found) {
    ctx.template Publish<NearestFoe>(best, 1.0f, ttl_secs);
    float threat = (1.0f - best.dist / max_dist.units) * best.hp_frac;
    threat = threat < 0.0f ? 0.0f : (threat > 1.0f ? 1.0f : threat);
    ctx.template Publish<Threat>(threat, 1.0f, ttl_secs);
  }
  ctx.template Publish<FoeCount>(n, 1.0f, ttl_secs);
}

} // namespace dota::decide
