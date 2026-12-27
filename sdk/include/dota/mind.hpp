#pragma once

// SAM-211 (plan_v3 B3-16: Y-11 правила, Y-12 намерения, Y-17 ограничения,
// Y-18 журнал): четыре формы плагина поверх общих кирпичей.
//
// Rules (Y-11): факты (именованные bool-условия; числовые пороги плагин
// заранее сводит к bool — сигнал как факт, Y-19) + правила-конъюнкции с
// инкрементальным пересчётом в стиле Rete: Poll переоценивает только
// правила, чьи факты изменились (счётчик вычислений на правило для тестов
// и профайлера). Правило срабатывает один раз — когда условие впервые стало
// истинным (фронт false→true); приоритеты задают порядок срабатывания,
// exclusive-группа оставляет одно (победитель — высший приоритет).
// Та же форма — из JSON для пользователей без C++ (O-12): схема валидируется
// по именам (факты — по объявленным в C++, триггеры on — по таблице дампа),
// опечатка даёт ошибку с подсказкой ближайшего имени, а не молча мёртвое
// правило. Выражения вида me.has(X) в JSON нет: сложное условие считается
// в C++ и публикуется как факт.
//
// Intentions (Y-12): плагин заявляет желаемое (id, приоритет, want), сверщик
// в фазе действий сравнивает с миром (read) и выдаёт минимальные ордера
// (emit) с origin=Intent(id) — см. IntentOrigin для Ticket::Origin. Повтор
// не плодит дубли: пока want не менялся и мир нарушен так же, ордер один;
// сброс — явным MarkStale (ордер перебили/NoAck) или сменой want. Доска
// перечислима (Count/At) — арбитр M и другие плагины видят заявленное.
//
// Solver (Y-17): переменные с малыми доменами + жёсткие предикаты + целевая
// функция; anytime-решатель с лимитом оценок (бюджет): детерминированный
// лексикографический обход от сохранённого курсора, лучшее найденное —
// fn::Estimate (уверенность = доля просмотренного пространства). Пример:
// распределение вардов, назначение «кто кого контролит».
//
// Journal (Y-18): входы (события, снимки) и выходы (ордера, Ticket) — в
// рекордер FlightRecorder (цепочки chain_id, A-19) плюс локальное кольцо
// для headless-тестов и бэктеста (основа воспроизведения).
//
// Всё — через общие кирпичи (fn::Node: статус + трасса Y-23 в каждой форме),
// без новых ABI-вербов (kCurrentApiVersion не тронута): колбэки — параметры
// вызовов, состояние — POD в экземпляре (trivially copyable,
// HotState-совместимо: dota::HotState<RuleSet<...>> cell("plugin.rules", {})).
// CRT-free: фиксированные массивы, без STL-контейнеров с дефолтным
// аллокатором, без исключений и RTTI, без пользовательских макросов.

#include "dota/reliability.hpp"
#include "dota/types.hpp"
#include "fn/bricks.hpp"
#include "fn/crt.hpp"
#include "fn/estimate.hpp"
#include "fn/hash.hpp"
#include "fn/json.hpp"
#include "fn/option.hpp"
#include "fn/strbuf.hpp"

#include <cstddef>
#include <cstdint>
#include <span>
#include <string_view>
#include <type_traits>

namespace dota::mind {

// Внутренние помощники (имён нет в инспекторе и документации API).
namespace detail_mind {

// What: длина NUL-терминированного имени в фиксированном слоте.
// Low-level: линейный проход до NUL или капа, без вербов.
// Cost: O(cap), без аллокаций.
// Thread: any.
inline size_t NameLen(const char *s, size_t cap) noexcept {
  size_t n = 0;
  while (n < cap && s[n] != '\0')
    ++n;
  return n;
}

// What: равны ли слот-имя и срез.
// Low-level: сравнение длин и побайтово, без вербов.
// Cost: O(len), без аллокаций.
// Thread: any.
inline bool NameEq(const char *slot, size_t cap,
                   std::string_view want) noexcept {
  if (NameLen(slot, cap) != want.size())
    return false;
  for (size_t i = 0; i < want.size(); ++i) {
    if (slot[i] != want[i])
      return false;
  }
  return true;
}

// What: скопировать имя в слот с NUL (длинное молча режется до капа).
// Low-level: копия до cap-1 + NUL, без вербов.
// Cost: O(cap), без аллокаций.
// Thread: owning thread.
inline void CopyName(char *dst, size_t cap, std::string_view src) noexcept {
  size_t n = src.size() < cap - 1 ? src.size() : cap - 1;
  for (size_t i = 0; i < n; ++i)
    dst[i] = src[i];
  dst[n] = '\0';
  for (size_t i = n + 1; i < cap; ++i)
    dst[i] = '\0';
}

// What: расстояние Левенштейна, входы режутся до 48 символов.
// Low-level: две строки uint8 (расстояние влезает: кап 48), без вербов.
// Cost: O(48*48) времени, O(48) стека; без аллокаций.
// Thread: any.
inline size_t EditDistance(std::string_view a, std::string_view b) noexcept {
  if (a.size() > 48)
    a = a.substr(0, 48);
  if (b.size() > 48)
    b = b.substr(0, 48);
  uint8_t prev[49]{};
  uint8_t cur[49]{};
  for (size_t j = 0; j <= b.size(); ++j)
    prev[j] = static_cast<uint8_t>(j);
  for (size_t i = 1; i <= a.size(); ++i) {
    cur[0] = static_cast<uint8_t>(i);
    for (size_t j = 1; j <= b.size(); ++j) {
      const uint8_t cost = (a[i - 1] == b[j - 1]) ? 0u : 1u;
      const uint8_t del = static_cast<uint8_t>(prev[j] + 1u);
      const uint8_t ins = static_cast<uint8_t>(cur[j - 1] + 1u);
      const uint8_t sub = static_cast<uint8_t>(prev[j - 1] + cost);
      const uint8_t m = del < ins ? del : ins;
      cur[j] = m < sub ? m : sub;
    }
    for (size_t j = 0; j <= b.size(); ++j)
      prev[j] = cur[j];
  }
  return prev[b.size()];
}

} // namespace detail_mind

// What: ближайший кандидат из таблицы (подсказка при опечатке, O-12):
// пусто, когда таблица пуста; иначе лучший по EditDistance (ничья — первый).
// Low-level: проход по таблице с EditDistance, без вербов.
// Cost: O(таблица * 48 * 48), без аллокаций.
// Thread: any.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Costly — O(таблица * 48 * 48), без аллокаций.
// Source: —
// Since: —
inline std::string_view
NearestName(std::string_view want,
            std::span<const std::string_view> table) noexcept {
  std::string_view best{};
  size_t best_d = 0;
  for (size_t i = 0; i < table.size(); ++i) {
    const size_t d = detail_mind::EditDistance(want, table[i]);
    if (best.empty() || d < best_d) {
      best = table[i];
      best_d = d;
    }
  }
  return best;
}

// Условие правила (plan_v3 Y-11): факт по хэшу имени + ожидаемое значение.
// What: одно условие-конъюнкт (факт + want).
// Low-level: POD-агрегат, без вербов.
// Cost: нет.
// Thread: any.
struct RuleCond {
  uint64_t fact = 0;
  bool want = true;
};

// What: построить условие (факт должен быть/не быть истинным).
// Low-level: агрегат, без вербов.
// Cost: нет.
// Thread: any.
// Unit: —
// Thread level: Any
// Phase: —
// Price: нет.
// Source: —
// Since: —
constexpr RuleCond When(uint64_t fact, bool want = true) noexcept {
  return RuleCond{fact, want};
}

// Набор фактов и правил с инкрементальным пересчётом (plan_v3 Y-11, Rete):
// Poll переоценивает только правила с грязными фактами, срабатывание —
// по фронту false→true, порядок — приоритет (ничья — порядок добавления),
// exclusive-группа пропускает одно правило (высший приоритет). Колбэк огня
// fire(rule_id, priority) — параметр Poll (класс POD, без хранимых лямбд).
// What: Rete-набор фактов и правил поверх кирпича Node.
// Low-level: фиксированные массивы + Node, без вербов.
// Cost: Poll — O(грязных * условий) + O(правил^2) на арбитраж; без аллокаций.
// Thread: owning thread (обычно игровой тик, фаза действий).
template <size_t kMaxFacts = 32, size_t kMaxRules = 16, size_t kMaxConds = 4>
class RuleSet {
public:
  static_assert(kMaxFacts > 0 && kMaxFacts <= 64,
                "mind::RuleSet: keep 1..64 facts (uint8 index, dirty table)");
  static_assert(kMaxRules > 0 && kMaxRules <= 64,
                "mind::RuleSet: keep 1..64 rules (firing order on stack)");
  static_assert(kMaxConds > 0 && kMaxConds <= 8,
                "mind::RuleSet: keep 1..8 conditions per rule");

  // What: капы для загрузчика JSON и инспектора (числа слотов).
  // Low-level: константы.
  // Cost: нет.
  // Thread: any.
  static constexpr size_t kFactsCap = kMaxFacts;
  // What: число слотов правил (загрузчик JSON режет переполнение в ошибку).
  // Low-level: константа.
  // Cost: нет.
  // Thread: any.
  static constexpr size_t kRulesCap = kMaxRules;
  // What: число условий на правило (больше — ошибка загрузки, не срез).
  // Low-level: константа.
  // Cost: нет.
  // Thread: any.
  static constexpr size_t kCondsCap = kMaxConds;

  // What: набор с именем-хэшем для трассы (стартовый статус Idle).
  // Low-level: поля + Node, без вербов.
  // Cost: ноль-выполнение массивов; без аллокаций.
  // Thread: owning thread.
  explicit RuleSet(uint64_t name = 0) noexcept : node_(name) {}

  // What: объявить факт (имя хранится для подсказок и инспектора).
  // Low-level: линейный поиск + слот, без вербов.
  // Cost: O(фактов); без аллокаций.
  // Thread: owning thread.
  bool DeclareFact(std::string_view name) noexcept {
    if (name.empty())
      return false;
    return DeclareImpl(Hash(name), name);
  }

  // What: объявить факт по хэшу (имя неизвестно — подсказок по нему нет).
  // Low-level: линейный поиск + слот, без вербов.
  // Cost: O(фактов); без аллокаций.
  // Thread: owning thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(фактов); без аллокаций.
  // Source: —
  // Since: —
  bool DeclareFact(uint64_t hash) noexcept { return DeclareImpl(hash, {}); }

  // What: найти факт по имени (пусто — не объявлен).
  // Low-level: линейный проход с NameEq, без вербов.
  // Cost: O(фактов).
  // Thread: owning thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: O(фактов).
  // Source: —
  // Since: —
  fn::Option<uint8_t> FindFact(std::string_view name) const noexcept {
    for (uint8_t i = 0; i < nfacts_; ++i) {
      if (detail_mind::NameEq(facts_[i].name, kFactName, name))
        return fn::Option<uint8_t>{i};
    }
    return fn::Option<uint8_t>{};
  }

  // What: найти факт по хэшу (пусто — не объявлен).
  // Low-level: линейный проход, без вербов.
  // Cost: O(фактов).
  // Thread: owning thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: O(фактов).
  // Source: —
  // Since: —
  fn::Option<uint8_t> FindFact(uint64_t hash) const noexcept {
    for (uint8_t i = 0; i < nfacts_; ++i) {
      if (facts_[i].hash == hash)
        return fn::Option<uint8_t>{i};
    }
    return fn::Option<uint8_t>{};
  }

  // What: выставить факт (первая установка и смена — грязные правила).
  // Low-level: поиск + пометка подписчиков, без вербов.
  // Cost: O(фактов + правил * условий); без аллокаций.
  // Thread: owning thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(фактов + правил * условий); без аллокаций.
  // Source: —
  // Since: —
  bool SetFact(std::string_view name, bool value) noexcept {
    const fn::Option<uint8_t> f = FindFact(name);
    if (!f.HasValue())
      return false;
    return SetFactAt(f.Value(), value);
  }

  // What: выставить факт по хэшу (false — не объявлен).
  // Low-level: поиск + пометка подписчиков, без вербов.
  // Cost: O(фактов + правил * условий); без аллокаций.
  // Thread: owning thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(фактов + правил * условий); без аллокаций.
  // Source: —
  // Since: —
  bool SetFact(uint64_t hash, bool value) noexcept {
    const fn::Option<uint8_t> f = FindFact(hash);
    if (!f.HasValue())
      return false;
    return SetFactAt(f.Value(), value);
  }

  // What: отозвать факт (условия на него — ложь; подписчики грязные).
  // Low-level: сброс флага + пометка подписчиков, без вербов.
  // Cost: O(правил * условий); без аллокаций.
  // Thread: owning thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(правил * условий); без аллокаций.
  // Source: —
  // Since: —
  bool RemoveFact(std::string_view name) noexcept {
    const fn::Option<uint8_t> f = FindFact(name);
    if (!f.HasValue())
      return false;
    facts_[f.Value()].present = false;
    MarkSubsDirty(f.Value());
    return true;
  }

  // What: отозвать факт по хэшу (false — не объявлен).
  // Low-level: сброс флага + пометка подписчиков, без вербов.
  // Cost: O(правил * условий); без аллокаций.
  // Thread: owning thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(правил * условий); без аллокаций.
  // Source: —
  // Since: —
  bool RemoveFact(uint64_t hash) noexcept {
    const fn::Option<uint8_t> f = FindFact(hash);
    if (!f.HasValue())
      return false;
    facts_[f.Value()].present = false;
    MarkSubsDirty(f.Value());
    return true;
  }

  // What: добавить правило (условия — по хэшам объявленных фактов).
  // Low-level: резолв фактов в индексы + слот, без вербов.
  // Cost: O(условий * фактов); без аллокаций.
  // Thread: owning thread.
  bool AddRule(uint64_t id, std::span<const RuleCond> conds,
               int32_t priority = 0, uint64_t exclusive = 0,
               uint64_t trigger = 0, std::string_view explain = {},
               uint32_t insist_ms = 0) noexcept {
    if (id == 0 || conds.empty() || conds.size() > kMaxConds)
      return false;
    if (nrules_ >= kMaxRules || HasRule(id))
      return false;
    RuleSlot &r = rules_[nrules_];
    r = RuleSlot{};
    r.id = id;
    for (size_t c = 0; c < conds.size(); ++c) {
      const fn::Option<uint8_t> f = FindFact(conds[c].fact);
      if (!f.HasValue())
        return false;
      r.cond_fact[c] = f.Value();
      r.cond_want[c] = conds[c].want;
    }
    r.nconds = static_cast<uint8_t>(conds.size());
    r.priority = priority;
    r.exclusive = exclusive;
    r.trigger = trigger;
    detail_mind::CopyName(r.explain, kExplain, explain);
    r.insist_ms = insist_ms;
    dirty_[nrules_] = true;
    ++nrules_;
    return true;
  }

  // What: добавить правило с текстовым id (хэш + имя для инспектора).
  // Low-level: AddRule по хэшу + копия имени, без вербов.
  // Cost: как AddRule; без аллокаций.
  // Thread: owning thread.
  bool AddRule(std::string_view id, std::span<const RuleCond> conds,
               int32_t priority = 0, uint64_t exclusive = 0,
               uint64_t trigger = 0, std::string_view explain = {},
               uint32_t insist_ms = 0) noexcept {
    if (id.empty())
      return false;
    if (!AddRule(Hash(id), conds, priority, exclusive, trigger, explain,
                 insist_ms))
      return false;
    detail_mind::CopyName(rules_[nrules_ - 1].name, kRuleName, id);
    return true;
  }

  // What: оценить грязные правила и выстрелить фронтом false→true
  // (порядок — приоритет; exclusive — только победитель). fire(rule_id,
  // priority); SetFact из fire виден следующему Poll (реентрантность —
  // занято, возврат 0, как в Elm::Execute).
  // Low-level: переоценка подписок + арбитраж проходом, без вербов.
  // Cost: O(грязных * условий + правил^2); без аллокаций.
  // Thread: owning thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(грязных * условий + правил^2); без аллокаций.
  // Source: —
  // Since: —
  template <typename Fire> size_t Poll(Fire &&fire) {
    if (busy_)
      return 0;
    busy_ = true;
    uint64_t evaluated = 0;
    for (uint8_t i = 0; i < nrules_; ++i) {
      if (!dirty_[i])
        continue;
      dirty_[i] = false;
      ++evaluated;
      bool v = true;
      for (uint8_t c = 0; c < rules_[i].nconds; ++c) {
        const uint8_t f = rules_[i].cond_fact[c];
        const bool fv =
            (f < nfacts_ && facts_[f].present) ? facts_[f].value : false;
        if (fv != rules_[i].cond_want[c]) {
          v = false;
          break;
        }
      }
      ++rules_[i].evals;
      rules_[i].cur = v;
    }
    uint8_t order[kMaxRules]{};
    for (uint8_t i = 0; i < nrules_; ++i)
      order[i] = i;
    for (uint8_t i = 1; i < nrules_; ++i) {
      const uint8_t k = order[i];
      uint8_t j = i;
      while (j > 0 && rules_[k].priority > rules_[order[j - 1]].priority) {
        order[j] = order[j - 1];
        --j;
      }
      order[j] = k;
    }
    bool fired[kMaxRules]{};
    size_t nfire = 0;
    for (uint8_t t = 0; t < nrules_; ++t) {
      const uint8_t i = order[t];
      if (!rules_[i].cur || rules_[i].was)
        continue;
      if (rules_[i].exclusive != 0 && !WinsGroup(i))
        continue;
      fire(rules_[i].id, rules_[i].priority);
      fired[i] = true;
      ++nfire;
    }
    for (uint8_t i = 0; i < nrules_; ++i) {
      if (!rules_[i].cur)
        rules_[i].was = false;
      else if (fired[i])
        rules_[i].was = true;
    }
    node_.SetStatus(fn::BrickStatus::Success, evaluated,
                    static_cast<uint64_t>(nfire), 0.0f, 0);
    busy_ = false;
    return nfire;
  }

  // What: правило сейчас истинно (для стадии политики M по триггеру).
  // Low-level: поиск + чтение флага, без вербов.
  // Cost: O(правил).
  // Thread: owning thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: O(правил).
  // Source: —
  // Since: —
  bool IsTrue(uint64_t id) const noexcept {
    const RuleSlot *r = FindSlot(id);
    return r != nullptr && r->cur;
  }

  // What: есть ли правило с id.
  // Low-level: линейный поиск, без вербов.
  // Cost: O(правил).
  // Thread: owning thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: O(правил).
  // Source: —
  // Since: —
  bool HasRule(uint64_t id) const noexcept { return FindSlot(id) != nullptr; }

  // What: сколько раз правило переоценивалось (инкрементальность, QA).
  // Low-level: поиск + чтение счётчика, без вербов.
  // Cost: O(правил).
  // Thread: owning thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: O(правил).
  // Source: —
  // Since: —
  uint32_t Evals(uint64_t id) const noexcept {
    const RuleSlot *r = FindSlot(id);
    return r != nullptr ? r->evals : 0u;
  }

  // What: триггер on правила (0 — любое событие/без триггера).
  // Low-level: поиск + чтение хэша, без вербов.
  // Cost: O(правил).
  // Thread: owning thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: O(правил).
  // Source: —
  // Since: —
  uint64_t TriggerOf(uint64_t id) const noexcept {
    const RuleSlot *r = FindSlot(id);
    return r != nullptr ? r->trigger : 0u;
  }

  // What: окно настойчивости правила, мс (исполняет стадия политики M).
  // Low-level: поиск + чтение поля, без вербов.
  // Cost: O(правил).
  // Thread: owning thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: O(правил).
  // Source: —
  // Since: —
  uint32_t InsistMs(uint64_t id) const noexcept {
    const RuleSlot *r = FindSlot(id);
    return r != nullptr ? r->insist_ms : 0u;
  }

  // What: объяснение правила для инспектора («почему сработало», Y-23).
  // Low-level: поиск + срез имени, без вербов.
  // Cost: O(правил).
  // Thread: owning thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: O(правил).
  // Source: —
  // Since: —
  std::string_view ExplainOf(uint64_t id) const noexcept {
    const RuleSlot *r = FindSlot(id);
    if (r == nullptr)
      return {};
    return std::string_view(r->explain,
                            detail_mind::NameLen(r->explain, kExplain));
  }

  // What: число объявленных фактов.
  // Low-level: чтение счётчика, без вербов.
  // Cost: нет.
  // Thread: owning thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: нет.
  // Source: —
  // Since: —
  uint8_t FactCount() const noexcept { return nfacts_; }

  // What: число правил.
  // Low-level: чтение счётчика, без вербов.
  // Cost: нет.
  // Thread: owning thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: нет.
  // Source: —
  // Since: —
  uint8_t RuleCount() const noexcept { return nrules_; }

  // What: имя i-го факта (таблица для подсказок загрузчика JSON).
  // Low-level: срез слота, без вербов.
  // Cost: нет.
  // Thread: owning thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: нет.
  // Source: —
  // Since: —
  std::string_view FactNameAt(uint8_t i) const noexcept {
    if (i >= nfacts_)
      return {};
    return std::string_view(facts_[i].name,
                            detail_mind::NameLen(facts_[i].name, kFactName));
  }

  // What: сбросить факты, правила и грязь (узел и имя сохраняются).
  // Low-level: счётчики в ноль, без вербов.
  // Cost: O(слотов).
  // Thread: owning thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: O(слотов).
  // Source: —
  // Since: —
  void Clear() noexcept {
    nfacts_ = 0;
    nrules_ = 0;
    busy_ = false;
    for (size_t i = 0; i < kMaxRules; ++i)
      dirty_[i] = false;
  }

  // What: число записей в кольце трассы узла (не больше kTraceCap).
  // Low-level: чтение счётчика узла, без вербов.
  // Cost: нет.
  // Thread: owning thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: нет.
  // Source: —
  // Since: —
  uint8_t TraceSize() const noexcept { return node_.TraceSize(); }

  // What: всего записей за жизнь узла (кольцо хранит последние).
  // Low-level: чтение счётчика узла, без вербов.
  // Cost: нет.
  // Thread: owning thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: нет.
  // Source: —
  // Since: —
  uint32_t TraceTotal() const noexcept { return node_.TraceTotal(); }

  // What: трасса узла (общий формат Y-23; общий инспектор styles::StyleNodeOf
  // читает её без знания рантайма правил).
  // Low-level: доступ к Node, без вербов.
  // Cost: нет.
  // Thread: owning thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: нет.
  // Source: —
  // Since: —
  const fn::Node &Trace() const noexcept { return node_; }

private:
  static constexpr size_t kFactName = 48;
  static constexpr size_t kRuleName = 48;
  static constexpr size_t kExplain = 64;

  struct FactSlot {
    char name[kFactName]{};
    uint64_t hash = 0;
    bool value = false;
    bool present = false;
  };

  struct RuleSlot {
    char name[kRuleName]{};
    uint64_t id = 0;
    uint8_t cond_fact[kMaxConds]{};
    bool cond_want[kMaxConds]{};
    uint8_t nconds = 0;
    int32_t priority = 0;
    uint64_t exclusive = 0;
    uint64_t trigger = 0;
    char explain[kExplain]{};
    uint32_t insist_ms = 0;
    bool cur = false;
    bool was = false;
    uint32_t evals = 0;
  };

  // What: объявить слот факта (общее тело двух DeclareFact).
  // Low-level: поиск дубликата + слот, без вербов.
  // Cost: O(фактов); без аллокаций.
  // Thread: owning thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(фактов); без аллокаций.
  // Source: —
  // Since: —
  bool DeclareImpl(uint64_t hash, std::string_view name) noexcept {
    if (FindFact(hash).HasValue())
      return true;
    if (nfacts_ >= kMaxFacts)
      return false;
    FactSlot &f = facts_[nfacts_++];
    f = FactSlot{};
    f.hash = hash;
    detail_mind::CopyName(f.name, kFactName, name);
    return true;
  }

  // What: выставить слот факта по индексу (общее тело двух SetFact).
  // Low-level: смена + пометка подписчиков, без вербов.
  // Cost: O(правил * условий); без аллокаций.
  // Thread: owning thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(правил * условий); без аллокаций.
  // Source: —
  // Since: —
  bool SetFactAt(uint8_t f, bool value) noexcept {
    if (f >= nfacts_)
      return false;
    if (facts_[f].present && facts_[f].value == value)
      return false;
    facts_[f].present = true;
    facts_[f].value = value;
    MarkSubsDirty(f);
    return true;
  }

  // What: пометить правила, читающие факт f.
  // Low-level: проход по условиям, без вербов.
  // Cost: O(правил * условий).
  // Thread: owning thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: O(правил * условий).
  // Source: —
  // Since: —
  void MarkSubsDirty(uint8_t f) noexcept {
    for (uint8_t i = 0; i < nrules_; ++i) {
      for (uint8_t c = 0; c < rules_[i].nconds; ++c) {
        if (rules_[i].cond_fact[c] == f) {
          dirty_[i] = true;
          break;
        }
      }
    }
  }

  // What: правило — победитель своей exclusive-группы.
  // Low-level: проход по группе (выше приоритет, ничья — меньший индекс),
  // без вербов.
  // Cost: O(правил).
  // Thread: owning thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: O(правил).
  // Source: —
  // Since: —
  bool WinsGroup(uint8_t i) const noexcept {
    for (uint8_t j = 0; j < nrules_; ++j) {
      if (j == i || rules_[j].exclusive != rules_[i].exclusive)
        continue;
      if (!rules_[j].cur)
        continue;
      if (rules_[j].priority > rules_[i].priority)
        return false;
      if (rules_[j].priority == rules_[i].priority && j < i)
        return false;
    }
    return true;
  }

  // What: слот правила по id (null — нет).
  // Low-level: линейный поиск, без вербов.
  // Cost: O(правил).
  // Thread: owning thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: O(правил).
  // Source: —
  // Since: —
  const RuleSlot *FindSlot(uint64_t id) const noexcept {
    for (uint8_t i = 0; i < nrules_; ++i) {
      if (rules_[i].id == id)
        return &rules_[i];
    }
    return nullptr;
  }

  FactSlot facts_[kMaxFacts]{};
  RuleSlot rules_[kMaxRules]{};
  bool dirty_[kMaxRules]{};
  uint8_t nfacts_ = 0;
  uint8_t nrules_ = 0;
  bool busy_ = false;
  fn::Node node_;
};

// What: RuleSet по умолчанию HotState-совместим (POD-состояние в экземпляре).
// Low-level: проверка на этапе компиляции, ни во что не lowers.
// Cost: нет.
// Thread: n/a.
static_assert(std::is_trivially_copyable_v<RuleSet<>>,
              "mind::RuleSet must stay trivially copyable for HotState");

// Ошибка загрузки JSON-правил (fail-closed: текст в StrBuf вызывающего).
// What: код ошибки JSON-формы правил.
// Low-level: перечисление, без вербов.
// Cost: нет.
// Thread: any.
enum class RulesJsonErr : uint8_t {
  None = 0,
  BadJson = 1,
  NotObject = 2,
  NoRules = 3,
  NotArray = 4,
  BadRule = 5,
  NoId = 6,
  DupId = 7,
  UnknownFact = 8,
  UnknownTrigger = 9,
  BadPriority = 10,
  BadInsist = 11,
  Overflow = 12,
};

// What: человекочитаемый текст кода ошибки загрузки.
// Low-level: чистый switch, без вербов.
// Cost: нет, constexpr.
// Thread: any.
// Unit: —
// Thread level: Any
// Phase: —
// Price: нет, constexpr.
// Source: —
// Since: —
constexpr const char *Describe(RulesJsonErr e) noexcept {
  switch (e) {
  case RulesJsonErr::None: return "ok";
  case RulesJsonErr::BadJson: return "bad json";
  case RulesJsonErr::NotObject: return "root must be an object";
  case RulesJsonErr::NoRules: return "no 'rules' array";
  case RulesJsonErr::NotArray: return "'rules' must be an array";
  case RulesJsonErr::BadRule: return "bad rule entry";
  case RulesJsonErr::NoId: return "rule without 'id'";
  case RulesJsonErr::DupId: return "duplicate rule id";
  case RulesJsonErr::UnknownFact: return "unknown fact";
  case RulesJsonErr::UnknownTrigger: return "unknown trigger";
  case RulesJsonErr::BadPriority: return "bad 'priority'";
  case RulesJsonErr::BadInsist: return "bad 'insist_ms'";
  case RulesJsonErr::Overflow: return "capacity overflow";
  }
  return "unknown RulesJsonErr";
}

// JSON-форма правил (plan_v3 O-12/Y-04 «Данные»): та же модель, что C++.
// Факты — только объявленные в C++ (DeclareFact): необъявленное имя —
// ошибка с подсказкой ближайшего (опечатка не даёт молча мёртвое правило).
// Триггеры on — по таблице дампа known_triggers (пустая таблица — проверка
// выключена, только для headless-тестов). Поддерживаются оба ключа массива:
// "rules" и O-12 "rule"; when/block — требуемые факты, unless — исключения
// (want=false), on — триггер, priority/exclusive/explain/insist_ms — как в
// C++. Переполнение капов — ошибка, не срез.
// What: разобрать JSON-правила в набор (false — текст ошибки в err).
// Low-level: fn::json::Doc на стеке + резолв имён, без вербов.
// Cost: O(текст + правил * условий * фактов); арена Doc<64,1024> на стеке.
// Thread: owning thread (обычно OnLoad/конфиг).
// Unit: —
// Thread level: Any
// Phase: —
// Price: O(текст + правил * условий * фактов); арена Doc<64,1024> на стеке.
// Source: —
// Since: —
template <typename Rules, size_t kErrCap>
bool LoadRulesJson(std::string_view text, Rules &rules,
                   std::span<const std::string_view> known_triggers,
                   fn::StrBuf<kErrCap> &err) {
  fn::json::Doc<64, 1024> doc;
  const fn::json::Error perr = doc.Parse(text);
  if (perr.code != fn::json::Err::None) {
    err << "rules: bad json (" << fn::json::Describe(perr.code) << ") at "
        << perr.line << ":" << perr.col;
    return false;
  }
  const uint32_t root = doc.Root();
  const fn::json::Node *rn = doc.At(root);
  if (rn == nullptr || rn->type != fn::json::Type::Object) {
    err << "rules: " << Describe(RulesJsonErr::NotObject);
    return false;
  }
  fn::Option<uint32_t> arr = doc.Find(root, "rules");
  if (!arr.HasValue())
    arr = doc.Find(root, "rule");
  if (!arr.HasValue()) {
    err << "rules: " << Describe(RulesJsonErr::NoRules);
    return false;
  }
  const fn::json::Node *an = doc.At(arr.Value());
  if (an == nullptr || an->type != fn::json::Type::Array) {
    err << "rules: " << Describe(RulesJsonErr::NotArray);
    return false;
  }
  std::string_view fact_names[Rules::kFactsCap]{};
  for (uint8_t i = 0; i < rules.FactCount(); ++i)
    fact_names[i] = rules.FactNameAt(i);
  const std::span<const std::string_view> fact_table(
      fact_names, rules.FactCount());
  const uint32_t n = doc.Children(arr.Value());
  for (uint32_t r = 0; r < n; ++r) {
    const uint32_t idx = doc.ChildAt(arr.Value(), r);
    const fn::json::Node *e = doc.At(idx);
    if (e == nullptr || e->type != fn::json::Type::Object) {
      err << "rules[" << r << "]: " << Describe(RulesJsonErr::BadRule);
      return false;
    }
    const fn::Option<uint32_t> idn = doc.Find(idx, "id");
    const std::string_view id =
        idn.HasValue() ? doc.AsStr(idn.Value()) : std::string_view{};
    if (id.empty()) {
      err << "rules[" << r << "]: " << Describe(RulesJsonErr::NoId);
      return false;
    }
    if (rules.HasRule(Hash(id))) {
      err << "rules[" << r << "]: " << Describe(RulesJsonErr::DupId) << " '"
          << id << "'";
      return false;
    }
    RuleCond conds[Rules::kCondsCap]{};
    uint8_t nc = 0;
    RulesJsonErr bad = RulesJsonErr::None;
    std::string_view bad_name{};
    const auto take_names = [&](const char *key, bool want) -> bool {
      const fn::Option<uint32_t> kn = doc.Find(idx, key);
      if (!kn.HasValue())
        return true;
      const fn::json::Node *kv = doc.At(kn.Value());
      if (kv == nullptr)
        return false;
      if (kv->type == fn::json::Type::String) {
        if (nc >= Rules::kCondsCap)
          return false;
        const fn::Option<uint8_t> f = rules.FindFact(Hash(kv->str));
        if (!f.HasValue()) {
          bad = RulesJsonErr::UnknownFact;
          bad_name = kv->str;
          return false;
        }
        conds[nc++] = RuleCond{Hash(kv->str), want};
        return true;
      }
      if (kv->type != fn::json::Type::Array)
        return false;
      const uint32_t m = doc.Children(kn.Value());
      for (uint32_t k = 0; k < m; ++k) {
        const fn::json::Node *cn = doc.At(doc.ChildAt(kn.Value(), k));
        if (cn == nullptr || cn->type != fn::json::Type::String)
          return false;
        if (nc >= Rules::kCondsCap)
          return false;
        const fn::Option<uint8_t> f = rules.FindFact(Hash(cn->str));
        if (!f.HasValue()) {
          bad = RulesJsonErr::UnknownFact;
          bad_name = cn->str;
          return false;
        }
        conds[nc++] = RuleCond{Hash(cn->str), want};
      }
      return true;
    };
    if (!take_names("when", true) || !take_names("block", true) ||
        !take_names("unless", false)) {
      err << "rules[" << r << "] '" << id << "': ";
      if (bad == RulesJsonErr::UnknownFact) {
        err << Describe(bad) << " '" << bad_name << "'";
        const std::string_view hint = NearestName(bad_name, fact_table);
        if (!hint.empty())
          err << ", did you mean '" << hint << "'?";
      } else {
        err << Describe(RulesJsonErr::Overflow) << " (too many conditions)";
      }
      return false;
    }
    if (nc == 0) {
      err << "rules[" << r << "] '" << id
          << "': no conditions (need when/block/unless)";
      return false;
    }
    int32_t priority = 0;
    const fn::Option<uint32_t> pn = doc.Find(idx, "priority");
    if (pn.HasValue()) {
      const fn::json::Node *pv = doc.At(pn.Value());
      if (pv == nullptr || pv->type != fn::json::Type::Int ||
          pv->integer > INT32_MAX || pv->integer < INT32_MIN) {
        err << "rules[" << r << "] '" << id
            << "': " << Describe(RulesJsonErr::BadPriority);
        return false;
      }
      priority = static_cast<int32_t>(pv->integer);
    }
    uint64_t exclusive = 0;
    const fn::Option<uint32_t> xn = doc.Find(idx, "exclusive");
    if (xn.HasValue()) {
      const std::string_view xs = doc.AsStr(xn.Value());
      if (doc.At(xn.Value()) == nullptr ||
          doc.At(xn.Value())->type != fn::json::Type::String ||
          xs.empty()) {
        err << "rules[" << r << "] '" << id << "': bad 'exclusive'";
        return false;
      }
      exclusive = Hash(xs);
    }
    uint64_t trigger = 0;
    const fn::Option<uint32_t> on = doc.Find(idx, "on");
    if (on.HasValue()) {
      const fn::json::Node *ov = doc.At(on.Value());
      if (ov == nullptr || ov->type != fn::json::Type::String ||
          ov->str.empty()) {
        err << "rules[" << r << "] '" << id << "': bad 'on'";
        return false;
      }
      if (!known_triggers.empty()) {
        bool known = false;
        for (size_t t = 0; t < known_triggers.size(); ++t) {
          if (known_triggers[t] == ov->str) {
            known = true;
            break;
          }
        }
        if (!known) {
          err << "rules[" << r << "] '" << id
              << "': " << Describe(RulesJsonErr::UnknownTrigger) << " '"
              << ov->str << "'";
          const std::string_view hint = NearestName(ov->str, known_triggers);
          if (!hint.empty())
            err << ", did you mean '" << hint << "'?";
          return false;
        }
      }
      trigger = Hash(ov->str);
    }
    std::string_view explain{};
    const fn::Option<uint32_t> en = doc.Find(idx, "explain");
    if (en.HasValue()) {
      if (doc.At(en.Value()) == nullptr ||
          doc.At(en.Value())->type != fn::json::Type::String) {
        err << "rules[" << r << "] '" << id << "': bad 'explain'";
        return false;
      }
      explain = doc.AsStr(en.Value());
    }
    uint32_t insist_ms = 0;
    const fn::Option<uint32_t> in = doc.Find(idx, "insist_ms");
    if (in.HasValue()) {
      const fn::json::Node *iv = doc.At(in.Value());
      if (iv == nullptr || iv->type != fn::json::Type::Int ||
          iv->integer < 0 || iv->integer > UINT32_MAX) {
        err << "rules[" << r << "] '" << id
            << "': " << Describe(RulesJsonErr::BadInsist);
        return false;
      }
      insist_ms = static_cast<uint32_t>(iv->integer);
    }
    if (!rules.AddRule(Hash(id),
                       std::span<const RuleCond>(conds, nc), priority,
                       exclusive, trigger, explain, insist_ms)) {
      err << "rules[" << r << "] '" << id
          << "': " << Describe(RulesJsonErr::Overflow);
      return false;
    }
  }
  return true;
}

// What: origin-хэш намерения для Ticket::Origin (Y-12: ордер виден арбитру M
// как Intent(id), а не как анонимный приказ плагина).
// Low-level: FNV-1a соли + свёртка id, без вербов.
// Cost: нет, constexpr.
// Thread: any.
// Unit: —
// Thread level: Any
// Phase: —
// Price: нет, constexpr.
// Source: —
// Since: —
constexpr Hash32 IntentOrigin(uint64_t id) noexcept {
  return Hash("fentanyl.intent:") ^
         static_cast<Hash32>(id ^ (id >> 32u));
}

// Доска намерений и сверщик (plan_v3 Y-12): желаемое состояние want на id;
// Reconcile в фазе действий сравнивает с миром (read) и приводит мир к
// желаемому ордерами (emit) с origin=Intent(id). Дедуп: пока want тот же и
// нарушение то же — ордер один; MarkStale (ордер перебили/NoAck) и смена
// want разрешают повтор. Доска перечислима для арбитра M (Count/At).
// What: заявленные намерения + сверка мира к ним поверх кирпича Node.
// Low-level: фиксированный массив + Node, без вербов.
// Cost: Reconcile — O(намерений^2) на порядок + по одному read/emit;
// без аллокаций.
// Thread: owning thread (Reconcile — игровой тик, фаза действий: emit шлёт
// ордера только отсюда).
template <size_t kMaxIntents = 16> class Intentions {
public:
  static_assert(kMaxIntents > 0 && kMaxIntents <= 64,
                "mind::Intentions: keep 1..64 intents (order on stack)");

  // What: заявленное намерение (видимая часть доски).
  // Low-level: POD-агрегат, без вербов.
  // Cost: нет.
  // Thread: any.
  struct Intent {
    uint64_t id = 0;
    int32_t priority = 0;
    uint64_t want = 0;
  };

  // What: доска с именем-хэшем для трассы (стартовый статус Idle).
  // Low-level: поля + Node, без вербов.
  // Cost: ноль-выполнение массива; без аллокаций.
  // Thread: owning thread.
  explicit Intentions(uint64_t name = 0) noexcept : node_(name) {}

  // What: заявить намерение (повтор — обновить приоритет/want; смена want —
  // новая эпоха: следующий Reconcile ордерует заново).
  // Low-level: поиск + слот, без вербов.
  // Cost: O(намерений); без аллокаций.
  // Thread: owning thread.
  bool Declare(uint64_t id, int32_t priority, uint64_t want) noexcept {
    if (id == 0)
      return false;
    for (uint8_t i = 0; i < n_; ++i) {
      if (slots_[i].intent.id == id) {
        slots_[i].intent.priority = priority;
        if (slots_[i].intent.want != want) {
          slots_[i].intent.want = want;
          slots_[i].emitted = false;
          slots_[i].stale = false;
        }
        return true;
      }
    }
    if (n_ >= kMaxIntents)
      return false;
    Slot &s = slots_[n_++];
    s = Slot{};
    s.intent.id = id;
    s.intent.priority = priority;
    s.intent.want = want;
    return true;
  }

  // What: сменить желаемое (новая эпоха; false — нет такого).
  // Low-level: поиск + поле, без вербов.
  // Cost: O(намерений).
  // Thread: owning thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: O(намерений).
  // Source: —
  // Since: —
  bool SetWant(uint64_t id, uint64_t want) noexcept {
    for (uint8_t i = 0; i < n_; ++i) {
      if (slots_[i].intent.id == id) {
        if (slots_[i].intent.want != want) {
          slots_[i].intent.want = want;
          slots_[i].emitted = false;
          slots_[i].stale = false;
        }
        return true;
      }
    }
    return false;
  }

  // What: снять намерение (false — нет такого).
  // Low-level: swap-remove, без вербов.
  // Cost: O(намерений).
  // Thread: owning thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: O(намерений).
  // Source: —
  // Since: —
  bool Drop(uint64_t id) noexcept {
    for (uint8_t i = 0; i < n_; ++i) {
      if (slots_[i].intent.id == id) {
        slots_[i] = slots_[--n_];
        slots_[n_] = Slot{};
        return true;
      }
    }
    return false;
  }

  // What: разрешить один повтор при том же want (ордер перебили или NoAck:
  // мир нарушен, но дедуп держит тишину; M-02 сам повторяет только
  // неподтверждённые Ticket, перебитые — за сверщиком).
  // Low-level: поиск + флаг, без вербов.
  // Cost: O(намерений).
  // Thread: owning thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: O(намерений).
  // Source: —
  // Since: —
  bool MarkStale(uint64_t id) noexcept {
    for (uint8_t i = 0; i < n_; ++i) {
      if (slots_[i].intent.id == id) {
        slots_[i].stale = true;
        return true;
      }
    }
    return false;
  }

  // What: сверить доску с миром: нарушенное — ордером через emit(id, want,
  // seq) (порядок — приоритет; emit false — без пометки, повтор на тике).
  // Совпавший с want сбрасывает пометку (нарушение заново — новый ордер).
  // Реентрантность — занято, возврат 0.
  // Low-level: порядок на стеке + по одному read/emit, без вербов.
  // Cost: O(намерений^2 + read + emit); без аллокаций.
  // Thread: игровой тик, фаза действий.
  // Unit: —
  // Thread level: Game
  // Phase: игровой тик, фаза действий.
  // Price: Cheap — O(намерений^2 + read + emit); без аллокаций.
  // Source: —
  // Since: —
  template <typename Read, typename Emit>
  size_t Reconcile(Read &&read, Emit &&emit) {
    if (busy_)
      return 0;
    busy_ = true;
    uint8_t order[kMaxIntents]{};
    for (uint8_t i = 0; i < n_; ++i)
      order[i] = i;
    for (uint8_t i = 1; i < n_; ++i) {
      const uint8_t k = order[i];
      uint8_t j = i;
      while (j > 0 && slots_[k].intent.priority >
                          slots_[order[j - 1]].intent.priority) {
        order[j] = order[j - 1];
        --j;
      }
      order[j] = k;
    }
    size_t n = 0;
    for (uint8_t t = 0; t < n_; ++t) {
      Slot &s = slots_[order[t]];
      const uint64_t cur = read(s.intent.id);
      if (cur == s.intent.want) {
        s.emitted = false;
        s.stale = false;
        continue;
      }
      if (s.emitted && !s.stale && s.last_emitted == s.intent.want)
        continue;
      if (emit(s.intent.id, s.intent.want, seq_)) {
        s.emitted = true;
        s.last_emitted = s.intent.want;
        s.stale = false;
        ++seq_;
        ++n;
      }
    }
    node_.SetStatus(fn::BrickStatus::Success, static_cast<uint64_t>(n_),
                    static_cast<uint64_t>(n), 0.0f, 0);
    busy_ = false;
    return n;
  }

  // What: число заявленных намерений (видимость доски для арбитра M).
  // Low-level: чтение счётчика, без вербов.
  // Cost: нет.
  // Thread: owning thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: нет.
  // Source: —
  // Since: —
  uint8_t Count() const noexcept { return n_; }

  // What: i-е намерение доски (null вне диапазона).
  // Low-level: границы + указатель, без вербов.
  // Cost: нет.
  // Thread: owning thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: нет.
  // Source: —
  // Since: —
  const Intent *At(uint8_t i) const noexcept {
    return i < n_ ? &slots_[i].intent : nullptr;
  }

  // What: порядковый номер последнего ордера сверщика (монотонный).
  // Low-level: чтение счётчика, без вербов.
  // Cost: нет.
  // Thread: owning thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: нет.
  // Source: —
  // Since: —
  uint32_t Seq() const noexcept { return seq_; }

  // What: число записей в кольце трассы узла (не больше kTraceCap).
  // Low-level: чтение счётчика узла, без вербов.
  // Cost: нет.
  // Thread: owning thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: нет.
  // Source: —
  // Since: —
  uint8_t TraceSize() const noexcept { return node_.TraceSize(); }

  // What: всего записей за жизнь узла (кольцо хранит последние).
  // Low-level: чтение счётчика узла, без вербов.
  // Cost: нет.
  // Thread: owning thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: нет.
  // Source: —
  // Since: —
  uint32_t TraceTotal() const noexcept { return node_.TraceTotal(); }

private:
  struct Slot {
    Intent intent{};
    uint64_t last_emitted = 0;
    bool emitted = false;
    bool stale = false;
  };

  Slot slots_[kMaxIntents]{};
  uint8_t n_ = 0;
  uint32_t seq_ = 0;
  bool busy_ = false;
  fn::Node node_;
};

// What: Intentions по умолчанию HotState-совместимы (POD в экземпляре).
// Low-level: проверка на этапе компиляции, ни во что не lowers.
// Cost: нет.
// Thread: n/a.
static_assert(std::is_trivially_copyable_v<Intentions<>>,
              "mind::Intentions must stay trivially copyable for HotState");

// Anytime-решатель ограничений (plan_v3 Y-17): переменные с малыми доменами
// (значения 0..домен-1; домен 1..64 — перечисление остаётся обозримым),
// жёсткие предикаты hard(assign, n) и цель score(assign, n). Solve идёт
// детерминированным лексикографическим обходом от сохранённого курсора не
// больше budget оценок и держит лучшее допустимое; вызовы копят покрытие —
// решатель anytime и между тиками. Ответ — fn::Estimate: значение лучшего,
// уверенность — доля просмотренного пространства (1 — полный перебор).
// Пример: варды по точкам (домены — точки), «кто кого контролит» (домены —
// цели); жёсткое — «не две задачи одному», цель — сумма покрытий.
// What: переменные, ограничения и anytime-поиск поверх кирпича Node.
// Low-level: одометр на стеке + курсор в экземпляре, без вербов.
// Cost: Solve — O(budget * (hard + score)); без аллокаций.
// Thread: owning thread (воркер/Idle: чтение мира — только через снимок;
// ордеров не шлёт — отдаёт назначение).
template <size_t kMaxVars = 8> class Solver {
public:
  static_assert(kMaxVars > 0 && kMaxVars <= 16,
                "mind::Solver: keep 1..16 vars (assignment on stack)");

  // What: решатель с именем-хэшем для трассы (стартовый статус Idle).
  // Low-level: поля + Node, без вербов.
  // Cost: ноль-выполнение массивов; без аллокаций.
  // Thread: owning thread.
  explicit Solver(uint64_t name = 0) noexcept : node_(name) {}

  // What: задать переменные (домены 1..64; сброс курсора и лучшего).
  // Low-level: копия доменов + счёт пространства, без вербов.
  // Cost: O(переменных); без аллокаций.
  // Thread: owning thread.
  bool Configure(uint8_t nvars, std::span<const uint8_t> domains) noexcept {
    if (nvars == 0 || nvars > kMaxVars || domains.size() < nvars)
      return false;
    for (uint8_t i = 0; i < nvars; ++i) {
      if (domains[i] == 0 || domains[i] > 64)
        return false;
    }
    nvars_ = nvars;
    double space = 1.0;
    for (uint8_t i = 0; i < nvars_; ++i) {
      dom_[i] = domains[i];
      cur_[i] = 0;
      best_[i] = 0;
      space *= static_cast<double>(domains[i]);
    }
    space_ = space;
    best_score_ = 0;
    has_ = false;
    done_ = false;
    evals_ = 0;
    return true;
  }

  // What: искать не больше budget оценок от курсора; вернуть лучшее
  // найденное (нет допустимого — INT32_MIN с уверенностью 0).
  // Low-level: лексикографический одометр + hard/score, без вербов.
  // Cost: O(budget * (hard + score)); без аллокаций.
  // Thread: owning thread (hard/score — чистые, без ордеров и вербов).
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(budget * (hard + score)); без аллокаций.
  // Source: —
  // Since: —
  template <typename Hard, typename Score>
  fn::Estimate<int32_t> Solve(Hard &&hard, Score &&score, uint32_t budget) {
    uint32_t used = 0;
    while (used < budget && !done_ && nvars_ > 0) {
      uint8_t assign[kMaxVars]{};
      for (uint8_t i = 0; i < nvars_; ++i)
        assign[i] = cur_[i];
      ++evals_;
      ++used;
      if (hard(assign, nvars_)) {
        const int32_t s = score(assign, nvars_);
        if (!has_ || s > best_score_) {
          best_score_ = s;
          has_ = true;
          for (uint8_t i = 0; i < nvars_; ++i)
            best_[i] = assign[i];
        }
      }
      uint8_t j = 0;
      while (j < nvars_) {
        if (++cur_[j] < dom_[j])
          break;
        cur_[j] = 0;
        ++j;
      }
      if (j == nvars_)
        done_ = true;
    }
    node_.SetStatus(fn::BrickStatus::Success, static_cast<uint64_t>(used),
                    has_ ? 1u : 0u, 0.0f, 0);
    return fn::Estimate<int32_t>(has_ ? best_score_ : INT32_MIN,
                                 has_ ? Coverage() : 0.0f, 0u);
  }

  // What: есть ли допустимое назначение.
  // Low-level: чтение флага, без вербов.
  // Cost: нет.
  // Thread: owning thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: нет.
  // Source: —
  // Since: —
  bool HasSolution() const noexcept { return has_; }

  // What: лучший счёт (0 без решения).
  // Low-level: чтение поля, без вербов.
  // Cost: нет.
  // Thread: owning thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: нет.
  // Source: —
  // Since: —
  int32_t BestScore() const noexcept { return best_score_; }

  // What: значение i-й переменной лучшего назначения (0 вне диапазона).
  // Low-level: границы + чтение, без вербов.
  // Cost: нет.
  // Thread: owning thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: нет.
  // Source: —
  // Since: —
  uint8_t Best(uint8_t i) const noexcept {
    return (has_ && i < nvars_) ? best_[i] : 0u;
  }

  // What: скопировать лучшее назначение (возврат — сколько записано).
  // Low-level: копия префикса, без вербов.
  // Cost: O(out.size()).
  // Thread: owning thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: O(out.size()).
  // Source: —
  // Since: —
  size_t BestInto(std::span<uint8_t> out) const noexcept {
    const size_t n =
        out.size() < nvars_ ? out.size() : static_cast<size_t>(nvars_);
    for (size_t i = 0; i < n; ++i)
      out[i] = best_[i];
    return n;
  }

  // What: число переменных.
  // Low-level: чтение поля, без вербов.
  // Cost: нет.
  // Thread: owning thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: нет.
  // Source: —
  // Since: —
  uint8_t VarCount() const noexcept { return nvars_; }

  // What: всего выполнено оценок (сквозь вызовы Solve).
  // Low-level: чтение счётчика, без вербов.
  // Cost: нет.
  // Thread: owning thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: нет.
  // Source: —
  // Since: —
  uint32_t EvalsUsed() const noexcept { return evals_; }

  // What: доля просмотренного пространства (1 — полный перебор).
  // Low-level: отношение счётчиков, без вербов.
  // Cost: нет.
  // Thread: owning thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: нет.
  // Source: —
  // Since: —
  float Coverage() const noexcept {
    if (space_ <= 0.0 || nvars_ == 0)
      return 0.0f;
    const double e = static_cast<double>(evals_);
    if (e >= space_)
      return 1.0f;
    return static_cast<float>(e / space_);
  }

  // What: пространство исчерпано (дальнейший Solve — холостой).
  // Low-level: чтение флага, без вербов.
  // Cost: нет.
  // Thread: owning thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: нет.
  // Source: —
  // Since: —
  bool Done() const noexcept { return done_; }

  // What: число записей в кольце трассы узла (не больше kTraceCap).
  // Low-level: чтение счётчика узла, без вербов.
  // Cost: нет.
  // Thread: owning thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: нет.
  // Source: —
  // Since: —
  uint8_t TraceSize() const noexcept { return node_.TraceSize(); }

  // What: всего записей за жизнь узла (кольцо хранит последние).
  // Low-level: чтение счётчика узла, без вербов.
  // Cost: нет.
  // Thread: owning thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: нет.
  // Source: —
  // Since: —
  uint32_t TraceTotal() const noexcept { return node_.TraceTotal(); }

private:
  uint8_t dom_[kMaxVars]{};
  uint8_t cur_[kMaxVars]{};
  uint8_t best_[kMaxVars]{};
  uint8_t nvars_ = 0;
  int32_t best_score_ = 0;
  bool has_ = false;
  bool done_ = false;
  uint32_t evals_ = 0;
  double space_ = 0.0;
  fn::Node node_;
};

// What: Solver по умолчанию HotState-совместим (POD в экземпляре).
// Low-level: проверка на этапе компиляции, ни во что не lowers.
// Cost: нет.
// Thread: n/a.
static_assert(std::is_trivially_copyable_v<Solver<>>,
              "mind::Solver must stay trivially copyable for HotState");

// What: вид записи журнала (вход плагина или его выход).
// Low-level: перечисление, без вербов.
// Cost: нет.
// Thread: any.
enum class JournalKind : uint8_t {
  Input = 0,
  Output = 1,
};

// Запись журнала (plan_v3 Y-18): компактный след для воспроизведения и
// бэктеста; тик/время — в записи хоста (FlightRecorder), здесь — порядок.
// What: POD-запись журнала; агрегат, копируется тривиально.
// Low-level: только скаляры, без вербов.
// Cost: нет.
// Thread: owning thread журнала.
struct JournalRecord {
  uint32_t seq = 0;
  JournalKind kind = JournalKind::Input;
  uint8_t ticket = 0;
  uint32_t tag = 0;
  uint64_t chain = 0;
  uint16_t priority = 0;
};

// Журнал событий (plan_v3 Y-18): входы (события, снимки) и выходы (ордера,
// Ticket) — в рекордер FlightRecorder с chain_id (A-19) плюс локальное
// кольцо для headless-тестов и бэктеста. Основа воспроизведения: полный
// снимок журнал не хранит (снимки — по тику через снапшот-вербы).
// What: входы/выходы плагина в рекордер и локальное кольцо поверх Node.
// Low-level: FlightRecorder-статики + кольцо в экземпляре, без новых вербов.
// Cost: запись — O(1) + верб Recorder_Log; без аллокаций.
// Thread: игровой тик (запись рядом с решением/ордером).
template <size_t kCap = 64> class Journal {
public:
  static_assert(kCap > 0 && kCap <= 255,
                "mind::Journal: keep 1..255 records (uint8 ring index)");

  // What: журнал с именем-хэшем для трассы (стартовый статус Idle).
  // Low-level: поля + Node, без вербов.
  // Cost: ноль-выполнение кольца; без аллокаций.
  // Thread: owning thread.
  explicit Journal(uint64_t name = 0) noexcept : node_(name) {}

  // What: записать вход (событие/снимок) в цепочке chain.
  // Low-level: FlightRecorder::RecordEvent + кольцо, без новых вербов.
  // Cost: O(1) + верб Recorder_Log; без аллокаций.
  // Thread: игровой тик.
  void RecordInput(std::string_view tag, const CNPC &actor, WorldPos pos,
                   uint64_t chain) noexcept {
    FlightRecorder::RecordEvent(tag, actor, pos, chain);
    Push(JournalKind::Input, Hash(tag), chain, 0, 0);
  }

  // What: записать выход (ордер + состояние его Ticket) в цепочке chain.
  // Low-level: FlightRecorder::RecordOrder + кольцо, без новых вербов.
  // Cost: O(1) + верб Recorder_Log; без аллокаций.
  // Thread: игровой тик (сразу после отправки ордера).
  // Unit: —
  // Thread level: Game
  // Phase: игровой тик (сразу после отправки ордера).
  // Price: Cheap — O(1) + верб Recorder_Log; без аллокаций.
  // Source: —
  // Since: —
  void RecordOutput(std::string_view tag, const CNPC &actor, WorldPos pos,
                    uint16_t priority, uint64_t chain,
                    uint8_t ticket_state = 0) noexcept {
    FlightRecorder::RecordOrder(tag, actor, pos, chain, priority);
    Push(JournalKind::Output, Hash(tag), chain, priority, ticket_state);
  }

  // What: число записей в кольце (не больше kCap).
  // Low-level: чтение счётчика, без вербов.
  // Cost: нет.
  // Thread: owning thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: нет.
  // Source: —
  // Since: —
  size_t Size() const noexcept { return count_; }

  // What: монотонный порядок (seq последней записи; пусто — 0).
  // Low-level: чтение счётчика, без вербов.
  // Cost: нет.
  // Thread: owning thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: нет.
  // Source: —
  // Since: —
  uint32_t Seq() const noexcept { return seq_; }

  // What: скопировать кольцо хронологически (старая → новая; возврат —
  // сколько записано; основа бэктеста Y-18).
  // Low-level: проход по кольцу в буфер вызывающего, без вербов.
  // Cost: O(out.size()).
  // Thread: owning thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: O(out.size()).
  // Source: —
  // Since: —
  size_t CopyTo(std::span<JournalRecord> out) const noexcept {
    size_t n = count_ < out.size() ? count_ : out.size();
    for (size_t i = 0; i < n; ++i) {
      const size_t at =
          (static_cast<size_t>(head_) + kCap - count_ + i) % kCap;
      out[i] = ring_[at];
    }
    return n;
  }

  // What: очистить кольцо (счётчик seq сохраняется — порядок сквозной).
  // Low-level: счётчик в ноль, без вербов.
  // Cost: нет.
  // Thread: owning thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: нет.
  // Source: —
  // Since: —
  void Clear() noexcept {
    head_ = 0;
    count_ = 0;
  }

  // What: число записей в кольце трассы узла (не больше kTraceCap).
  // Low-level: чтение счётчика узла, без вербов.
  // Cost: нет.
  // Thread: owning thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: нет.
  // Source: —
  // Since: —
  uint8_t TraceSize() const noexcept { return node_.TraceSize(); }

  // What: всего записей за жизнь узла (кольцо хранит последние).
  // Low-level: чтение счётчика узла, без вербов.
  // Cost: нет.
  // Thread: owning thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: нет.
  // Source: —
  // Since: —
  uint32_t TraceTotal() const noexcept { return node_.TraceTotal(); }

private:
  JournalRecord ring_[kCap]{};
  uint8_t head_ = 0;
  uint8_t count_ = 0;
  uint32_t seq_ = 0;
  fn::Node node_;

  // What: положить запись в кольцо (старая вытесняется).
  // Low-level: слот по head_, без вербов.
  // Cost: O(1).
  // Thread: owning thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: O(1).
  // Source: —
  // Since: —
  void Push(JournalKind kind, uint32_t tag, uint64_t chain, uint16_t priority,
            uint8_t ticket) noexcept {
    JournalRecord r{};
    r.seq = ++seq_;
    r.kind = kind;
    r.ticket = ticket;
    r.tag = tag;
    r.chain = chain;
    r.priority = priority;
    ring_[head_] = r;
    head_ = static_cast<uint8_t>((head_ + 1) % kCap);
    if (count_ < kCap)
      ++count_;
    node_.SetStatus(fn::BrickStatus::Success, static_cast<uint64_t>(seq_),
                    static_cast<uint64_t>(count_), 0.0f, 0);
  }
};

// What: Journal по умолчанию HotState-совместим (POD в экземпляре).
// Low-level: проверка на этапе компиляции, ни во что не lowers.
// Cost: нет.
// Thread: n/a.
static_assert(std::is_trivially_copyable_v<Journal<>>,
              "mind::Journal must stay trivially copyable for HotState");

} // namespace dota::mind
