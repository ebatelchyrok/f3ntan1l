#pragma once

// dota/order_rules.hpp — антифейл как данные в стадии политик (plan_v3
// O-12/O-13/O-14, задача SAM-226). Работает внутри конвейера ордеров (В3-4):
// стадия Policy читает правила, пишет причину в журнал ордеров.
//
// Формат правила — данные, не код: условие → действие (отклонить, заменить,
// предупредить), версия, источник (владелец). Тот же набор — в JSON для
// пользователей без C++ (схема: {"version":1,"rules":[{id,cond,action,
// reason,version,source,enabled}]}). Имена cond/action проверяются при
// разборе: опечатка даёт ошибку с кодом, а не молча неработающее правило.
//
// Правила только фильтруют/заменяют собственные ордера плагина (принцип 13
// плана: никакого скрытия ввода и подмены пакетов): чужой ctx (own == false)
// и приказы игрока (user_order) правилом не судятся — ApplyPolicyRules
// возвращается мимо без журнала и мутаций (own-границы M-13). Порядок оценки
// — порядок списка плагинов пользователя: вызывающий конкатенирует массивы
// правил в этом порядке; при равном исходе побеждает первое правило. Слияние
// вердиктов по O-14: block > replace > warn; конфликт пишется в журнал всеми
// объяснениями, а не только победившим.
//
// Осознанное сужение против O-12/O-14 (зафиксировано здесь, а не умолчано):
// вердикта delay (отложить), окна настойчивости InsistWithin/повтора мимо
// UserGuard и счётчиков срабатываний/настойчивости в В5-3 нет; повторное
// нажатие правилом не пропускается, учёт — только журнал PolicyHit.
// Расширение — отдельной задачей с версионированием формата
// (kRulesJsonVersion).
//
// Всё header-only и чистое: ни одного верба хоста, ни одной аллокации, ноль
// макросов, только dota::/fn:: типы. Встроенные условия читают только снимок
// через пробы (RuleProbes, null — пропуск проверки, как NormProbes); поиск,
// ветви мира и ожидания внутри запрещены — дорогая проверка оформляется
// фоновым результатом, правило лишь читает его. Разбор JSON — на загрузке
// (Init), не в тике.

#include "dota/order_pipeline.hpp"
#include "fn/json.hpp"
#include "fn/strbuf.hpp"

#include <cstddef>
#include <cstdint>
#include <span>
#include <string_view>

namespace dota::rules {

// Действие правила O-12: отклонить (Failed в ctx + зеркало в Ticket),
// заменить (fix правит спеку, конвейер коммитит подмену) или предупредить
// (запись в журнал, ордер идёт дальше).
enum class RuleAction : uint8_t {
  Reject = 0,
  Replace = 1,
  Warn = 2,
};

// What: человекочитаемое имя действия (каноническое имя JSON-схемы).
// Low-level: чистый switch, без вербов хоста.
// Cost: нет аллокаций, нет блокировок.
// Thread: любой поток.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — нет аллокаций, нет блокировок.
// Source: —
// Since: —
constexpr const char *Describe(RuleAction a) noexcept {
  switch (a) {
  case RuleAction::Reject:
    return "reject";
  case RuleAction::Replace:
    return "replace";
  case RuleAction::Warn:
    return "warn";
  }
  return "unknown action";
}

// Условие правила как данные (O-13): семь встроенных каталога плюс Custom —
// произвольный предикат плагина через PolicyRule::match (в JSON не
// представим, см. ParseRulesJson).
enum class RuleCond : uint8_t {
  TargetImmune = 0,
  TargetInvisible = 1,
  TargetUnreachable = 2,
  CasterNoMana = 3,
  CasterOnCooldown = 4,
  TargetIllusion = 5,
  DeadlyZone = 6,
  Custom = 7,
};

// What: человекочитаемое имя условия (каноническое имя JSON-схемы).
// Low-level: чистый switch, без вербов хоста.
// Cost: нет аллокаций, нет блокировок.
// Thread: любой поток.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — нет аллокаций, нет блокировок.
// Source: —
// Since: —
constexpr const char *Describe(RuleCond c) noexcept {
  switch (c) {
  case RuleCond::TargetImmune:
    return "target_immune";
  case RuleCond::TargetInvisible:
    return "target_invisible";
  case RuleCond::TargetUnreachable:
    return "target_unreachable";
  case RuleCond::CasterNoMana:
    return "caster_no_mana";
  case RuleCond::CasterOnCooldown:
    return "caster_on_cooldown";
  case RuleCond::TargetIllusion:
    return "target_illusion";
  case RuleCond::DeadlyZone:
    return "deadly_zone";
  case RuleCond::Custom:
    return "custom";
  }
  return "unknown condition";
}

// What: разобрать имя действия JSON-схемы (пусто при опечатке).
// Low-level: сравнения строк, без вербов хоста.
// Cost: O(1), без аллокаций.
// Thread: любой поток.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — O(1), без аллокаций.
// Source: —
// Since: —
constexpr fn::Option<RuleAction> ParseAction(std::string_view s) noexcept {
  if (s == "reject")
    return fn::Option<RuleAction>{RuleAction::Reject};
  if (s == "replace")
    return fn::Option<RuleAction>{RuleAction::Replace};
  if (s == "warn")
    return fn::Option<RuleAction>{RuleAction::Warn};
  return fn::Option<RuleAction>{};
}

// What: разобрать имя условия JSON-схемы (пусто при опечатке).
// Low-level: сравнения строк, без вербов хоста.
// Cost: O(1), без аллокаций.
// Thread: любой поток.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — O(1), без аллокаций.
// Source: —
// Since: —
constexpr fn::Option<RuleCond> ParseCond(std::string_view s) noexcept {
  if (s == "target_immune")
    return fn::Option<RuleCond>{RuleCond::TargetImmune};
  if (s == "target_invisible")
    return fn::Option<RuleCond>{RuleCond::TargetInvisible};
  if (s == "target_unreachable")
    return fn::Option<RuleCond>{RuleCond::TargetUnreachable};
  if (s == "caster_no_mana")
    return fn::Option<RuleCond>{RuleCond::CasterNoMana};
  if (s == "caster_on_cooldown")
    return fn::Option<RuleCond>{RuleCond::CasterOnCooldown};
  if (s == "target_illusion")
    return fn::Option<RuleCond>{RuleCond::TargetIllusion};
  if (s == "deadly_zone")
    return fn::Option<RuleCond>{RuleCond::DeadlyZone};
  if (s == "custom")
    return fn::Option<RuleCond>{RuleCond::Custom};
  return fn::Option<RuleCond>{};
}

// Мир, видимый правилу (O-14: только снимок кадра). Каждый null — пропуск
// своей проверки (данных нет — правило молчит, а не гадает).
struct RuleProbes {
  bool (*is_immune)(CEntity target) = nullptr;
  bool (*is_invisible)(CEntity target) = nullptr;
  // true — цель доступна (ложь — недоступна: туман, неуязвимость движка).
  bool (*is_available)(CEntity target) = nullptr;
  // true — маны хватает на способность.
  bool (*has_mana)(CEntity issuer, CAbility ability) = nullptr;
  // true — способность готова (не на откате).
  bool (*is_ready)(CAbility ability) = nullptr;
  bool (*is_illusion)(CEntity target) = nullptr;
  // true — точка безопасна (ложь — смертельная зона).
  bool (*is_safe_pos)(WorldPos pos) = nullptr;
};

// Владелец-дикая карта: встроенные правила судят собственные ордера любого
// плагина (но всё равно только собственные для цепочки: чужой ctx и приказы
// игрока — мимо, см. ApplyPolicyRules).
inline constexpr uint32_t kAnyOwner = order_pipe::kNoPlugin;

// Правило как данные: условие → действие, версия, источник. Источник —
// индекс плагина в списке пользователя (kAnyOwner у встроенных); включённость
// — одним флагом (выключение возвращает прежнее поведение без пересборки).
// match — только для Custom; fix — только для Replace (правит ctx.spec,
// провал fix — fail-closed в Reject, см. ApplyPolicyRules). reason — всегда
// NUL-терминированная C-строка: у встроенных — статический текст, у
// разобранных — копия в буфере strs вызывающего (см. ParseRulesJson).
struct PolicyRule {
  Hash32 id = 0; // FNV-1a имени (dota::Hash("rule.no_cast_immune"))
  RuleCond cond = RuleCond::TargetImmune;
  RuleAction action = RuleAction::Reject;
  const char *reason = nullptr; // статический текст или копия в strs (ParseRulesJson)
  uint32_t version = 1;
  uint32_t owner = kAnyOwner;
  bool enabled = true;
  bool (*match)(const order_pipe::OrderCtx &,
                const RuleProbes &) = nullptr;
  bool (*fix)(order_pipe::OrderCtx &) = nullptr;
};

// Число встроенных правил каталога O-13.
inline constexpr uint32_t kBuiltinRuleCount = 7u;

// What: заполнить массив встроенными правилами каталога (порядок —
// канонический; вызывающий конкатенирует их с правилами плагинов в порядке
// списка плагинов). Пишет не больше cap, возвращает число записанных.
// Low-level: dota::Hash имён + статические причины, без вербов хоста.
// Cost: O(1), без аллокаций.
// Thread: любой (обычно загрузка плагина).
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — O(1), без аллокаций.
// Source: —
// Since: —
inline uint32_t BuiltinRules(PolicyRule *out, uint32_t cap) noexcept {
  if (out == nullptr || cap == 0)
    return 0;
  const PolicyRule table[kBuiltinRuleCount] = {
      {Hash("rule.no_cast_immune"), RuleCond::TargetImmune,
       RuleAction::Reject, "цель неуязвима", 1, kAnyOwner, true, nullptr,
       nullptr},
      {Hash("rule.no_cast_invisible"), RuleCond::TargetInvisible,
       RuleAction::Reject, "цель невидима", 1, kAnyOwner, true, nullptr,
       nullptr},
      {Hash("rule.no_cast_unreachable"), RuleCond::TargetUnreachable,
       RuleAction::Reject, "цель недоступна", 1, kAnyOwner, true, nullptr,
       nullptr},
      {Hash("rule.no_cast_no_mana"), RuleCond::CasterNoMana,
       RuleAction::Reject, "не хватает маны", 1, kAnyOwner, true, nullptr,
       nullptr},
      {Hash("rule.no_cast_on_cooldown"), RuleCond::CasterOnCooldown,
       RuleAction::Reject, "способность на откате", 1, kAnyOwner, true,
       nullptr, nullptr},
      {Hash("rule.no_hit_illusion"), RuleCond::TargetIllusion,
       RuleAction::Reject, "цель — иллюзия", 1, kAnyOwner, true, nullptr,
       nullptr},
      {Hash("rule.no_go_deadly"), RuleCond::DeadlyZone, RuleAction::Reject,
       "смертельная зона", 1, kAnyOwner, true, nullptr, nullptr},
  };
  uint32_t n = 0;
  for (; n < cap && n < kBuiltinRuleCount; ++n)
    out[n] = table[n];
  return n;
}

namespace detail_rules {

// What: триггер O-12 (какой приказ судит условие): цель/способность/точка —
// по битам дескриптора вида, неизвестный вид — ничьё (валидация его снимет).
// Low-level: RequiredArgs + биты, без вербов хоста.
// Cost: скан дескрипторов, без аллокаций.
// Thread: любой поток.
inline bool TriggerOk(const order_pipe::OrderCtx &ctx, RuleCond c) noexcept {
  const uint8_t args = orders::RequiredArgs(ctx.spec.kind);
  if (args == 0xFFu)
    return false;
  namespace d = orders::detail_orders;
  switch (c) {
  case RuleCond::TargetImmune:
  case RuleCond::TargetInvisible:
  case RuleCond::TargetUnreachable:
  case RuleCond::TargetIllusion:
    return d::PublishesTarget(args);
  case RuleCond::CasterNoMana:
  case RuleCond::CasterOnCooldown:
    return d::PublishesAbility(args);
  case RuleCond::DeadlyZone:
    return d::PublishesPosition(args);
  case RuleCond::Custom:
    return true;
  }
  return false;
}

// What: совпадение встроенного условия с миром через пробы (null-проба —
// пропуск, триггер мимо — несовпадение).
// Low-level: вызовы проб, без вербов хоста.
// Cost: O(1), без аллокаций.
// Thread: игровой поток, стадия Policy.
inline bool MatchBuiltin(const order_pipe::OrderCtx &ctx, RuleCond c,
                         const RuleProbes &p) noexcept {
  if (!TriggerOk(ctx, c))
    return false;
  switch (c) {
  case RuleCond::TargetImmune:
    return p.is_immune != nullptr && p.is_immune(ctx.spec.target);
  case RuleCond::TargetInvisible:
    return p.is_invisible != nullptr && p.is_invisible(ctx.spec.target);
  case RuleCond::TargetUnreachable:
    return p.is_available != nullptr && !p.is_available(ctx.spec.target);
  case RuleCond::CasterNoMana:
    return p.has_mana != nullptr &&
           !p.has_mana(ctx.spec.issuer, ctx.spec.ability);
  case RuleCond::CasterOnCooldown:
    return p.is_ready != nullptr && !p.is_ready(ctx.spec.ability);
  case RuleCond::TargetIllusion:
    return p.is_illusion != nullptr && p.is_illusion(ctx.spec.target);
  case RuleCond::DeadlyZone:
    return p.is_safe_pos != nullptr && ctx.spec.pos.HasValue() &&
           !p.is_safe_pos(*ctx.spec.pos);
  case RuleCond::Custom:
    return false;
  }
  return false;
}

// What: экранировать строку в JSON-кавычки (только `"`/`\`/управляющие;
// UTF-8 причин проходит как есть).
// Low-level: проход по срезу в StrBuf, без вербов хоста.
// Cost: O(n), без аллокаций.
// Thread: любой поток.
template <size_t N>
void EscapeJson(fn::StrBuf<N> &sb, std::string_view s) noexcept {
  const char *hex = "0123456789abcdef";
  for (char ch : s) {
    const auto u = static_cast<unsigned char>(ch);
    if (ch == '"' || ch == '\\') {
      sb.Append("\\");
      char c = ch;
      sb.Append(std::string_view(&c, 1));
    } else if (u < 0x20u) {
      char e[6] = {'\\', 'u', '0', '0', hex[(u >> 4) & 0xFu], hex[u & 0xFu]};
      sb.Append(std::string_view(e, 6));
    } else {
      sb.Append(std::string_view(&ch, 1));
    }
  }
}

} // namespace detail_rules

// Запись журнала политик: какое правило, что решило и почему (видно в
// инспекторе и в replay рядом с цепочкой ордера ctx.chain.order).
struct PolicyHit {
  uint64_t chain_order = 0;
  Hash32 rule = 0;
  RuleAction action = RuleAction::Reject;
  const char *reason = nullptr;
  uint32_t plugin = 0; // чей ордер судили (ctx.plugin)
};

// Итог стадии политик для одного ордера.
struct PolicyVerdict {
  bool hit = false;
  RuleAction action = RuleAction::Reject;
  Hash32 rule = 0;
  const char *reason = nullptr;
};

// What: стадия политик ордера (O-12/O-14): прогнать правила в порядке массива
// (вызывающий держит порядок списка плагинов), записать каждое срабатывание в
// журнал с причиной и применить сильнейший вердикт: Reject (ctx.Fail +
// зеркало в Ticket) > Replace (fix правит спеку + SyncSpec в Ticket; провал
// fix — fail-closed в Reject) > Warn (журнал, ордер идёт дальше). Чужие
// правила (owner != ctx.plugin) и выключенные пропускаются; чужой ctx
// (!own) и приказы игрока (user_order) не судятся вовсе — мимо без журнала
// и мутаций (M-13, принцип 13 плана). Терминальный ctx (Failed/Done/Replaced)
// тоже мимо: Fail — no-op и причина бы разошлась с вердиктом, fix спеку бы
// попортил. Жизнь при Warn/Reject-без-хита не трогается; успех Replace
// оставляет полный коммит вызывающему (нормализация и свежесть — как
// commit_replaced конвейера), сюда входит только перепроверка формы до
// зеркала в Ticket.
// Low-level: MatchBuiltin/match/fix + Fail/SyncSpec + ToBuilder, без вербов.
// Cost: O(n) + пробы; без аллокаций (журнал — кольцо, старые бои вытесняются).
// Thread: игровой поток, стадия Policy.
// Unit: —
// Thread level: Game
// Phase: —
// Price: Cheap — O(n) + пробы; без аллокаций (журнал — кольцо, старые бои вытесняются).
// Source: —
// Since: —
template <size_t Cap>
PolicyVerdict ApplyPolicyRules(order_pipe::OrderCtx &ctx,
                               const PolicyRule *rules, uint32_t n,
                               const RuleProbes &probes,
                               fn::RingBuffer<PolicyHit, Cap> &journal) noexcept {
  PolicyVerdict v{};
  if (ctx.life == order_pipe::OrderLife::Failed ||
      ctx.life == order_pipe::OrderLife::Replaced ||
      ctx.life == order_pipe::OrderLife::Done)
    return v;
  if (!ctx.own || ctx.user_order)
    return v;
  if (rules == nullptr || n == 0)
    return v;
  const PolicyRule *first_reject = nullptr;
  const PolicyRule *first_replace = nullptr;
  const PolicyRule *first_warn = nullptr;
  for (uint32_t i = 0; i < n; ++i) {
    const PolicyRule &r = rules[i];
    if (!r.enabled)
      continue;
    if (r.owner != kAnyOwner && r.owner != ctx.plugin)
      continue;
    const bool m = (r.cond == RuleCond::Custom)
                       ? (r.match != nullptr && r.match(ctx, probes))
                       : detail_rules::MatchBuiltin(ctx, r.cond, probes);
    if (!m)
      continue;
    const char *why = r.reason != nullptr ? r.reason : Describe(r.cond);
    journal.Push(PolicyHit{ctx.chain.order, r.id, r.action, why, ctx.plugin});
    if (r.action == RuleAction::Reject && first_reject == nullptr)
      first_reject = &r;
    else if (r.action == RuleAction::Replace && first_replace == nullptr)
      first_replace = &r;
    else if (r.action == RuleAction::Warn && first_warn == nullptr)
      first_warn = &r;
  }
  if (first_reject != nullptr) {
    const char *why = first_reject->reason != nullptr ? first_reject->reason
                                                      : Describe(first_reject->cond);
    ctx.Fail(why, orders::OrderError::Denied);
    v = PolicyVerdict{true, RuleAction::Reject, first_reject->id, why};
    return v;
  }
  if (first_replace != nullptr) {
    const char *why = first_replace->reason != nullptr ? first_replace->reason
                                                       : Describe(first_replace->cond);
    if (first_replace->fix != nullptr && first_replace->fix(ctx)) {
      // fix уже поправил спеку: форму перепроверяем ДО зеркала в Ticket
      // (как commit_replaced конвейера через ValidateOrder). Подмена,
      // сломавшая форму, — fail-closed в Reject, копия тикета остаётся
      // прежней и невалидная спека дальше не уезжает.
      if (!ctx.spec.ToBuilder().IsOk()) {
        ctx.Fail(why, orders::OrderError::Denied);
        v = PolicyVerdict{true, RuleAction::Reject, first_replace->id, why};
        return v;
      }
      if (ctx.ticket != nullptr)
        ctx.ticket->SyncSpec(ctx.spec);
      v = PolicyVerdict{true, RuleAction::Replace, first_replace->id, why};
      return v;
    }
    ctx.Fail(why, orders::OrderError::Denied);
    v = PolicyVerdict{true, RuleAction::Reject, first_replace->id, why};
    return v;
  }
  if (first_warn != nullptr) {
    const char *why = first_warn->reason != nullptr ? first_warn->reason
                                                    : Describe(first_warn->cond);
    v = PolicyVerdict{true, RuleAction::Warn, first_warn->id, why};
    return v;
  }
  return v;
}

// What: мост стадии Policy для звена плагина (M-02): прогнать правила через
// ApplyPolicyRules и отобразить вердикт в LinkFlow для RunOrderPipeline.
// Звено стадии Policy вызывает его со своими статическими правилами,
// пробами и журналом: мимо/Warn — дальше по цепочке (next), Reject и
// fail-closed — Stop (ctx уже Failed с типизированным кодом), Replace —
// Replace без next (конвейер перепроверит форму подмены через commit_replaced
// и скоммитит сам, как подмену звена). Права звена — его декларацией
// (дефолт scope Plugin + op Filter: свои ордера — всегда, приказы игрока —
// только с kCapUserOrders, проверяет RunPipeChecked до вызова).
// Low-level: ApplyPolicyRules + next.Invoke, без вербов хоста.
// Cost: O(n) + пробы; без аллокаций.
// Thread: игровой поток, стадия Policy.
// Unit: —
// Thread level: Game
// Phase: —
// Price: Cheap — O(n) + пробы; без аллокаций.
// Source: —
// Since: —
template <size_t Cap>
order_pipe::LinkFlow PolicyLinkStep(order_pipe::OrderCtx &ctx,
                                    order_pipe::Next<order_pipe::OrderCtx> next,
                                    const PolicyRule *rules, uint32_t n,
                                    const RuleProbes &probes,
                                    fn::RingBuffer<PolicyHit, Cap> &journal) noexcept {
  const PolicyVerdict v = ApplyPolicyRules(ctx, rules, n, probes, journal);
  if (!v.hit)
    return next.Invoke(ctx);
  if (v.action == RuleAction::Warn)
    return next.Invoke(ctx);
  if (v.action == RuleAction::Replace)
    return order_pipe::LinkFlow::Replace;
  return order_pipe::LinkFlow::Stop;
}

// Версия формата JSON правил (поле "version" документа).
inline constexpr uint32_t kRulesJsonVersion = 1u;

// Ошибки разбора JSON правил (текст — Describe, код — для матчинга без строк).
enum class RuleJsonError : uint8_t {
  BadJson = 0,    // не JSON или не объект {"version","rules"}
  BadVersion = 1, // version документа != kRulesJsonVersion
  TooMany = 2,    // правил больше, чем cap вызывающего
  MissingCond = 3,// у правила нет поля cond
  UnknownCond = 4,  // опечатка в cond (подсказка — Describe всех RuleCond)
  UnknownAction = 5,// опечатка в action (reject/replace/warn)
  CustomNotData = 6,// cond "custom" в JSON: код в данные не кладётся
};

// What: человекочитаемый текст ошибки разбора (статическая строка).
// Low-level: чистый switch, без вербов хоста.
// Cost: нет аллокаций, нет блокировок.
// Thread: любой поток.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — нет аллокаций, нет блокировок.
// Source: —
// Since: —
constexpr const char *Describe(RuleJsonError e) noexcept {
  switch (e) {
  case RuleJsonError::BadJson:
    return "not a rules document";
  case RuleJsonError::BadVersion:
    return "unsupported rules format version";
  case RuleJsonError::TooMany:
    return "more rules than storage";
  case RuleJsonError::MissingCond:
    return "rule without cond";
  case RuleJsonError::UnknownCond:
    return "unknown rule condition";
  case RuleJsonError::UnknownAction:
    return "unknown rule action";
  case RuleJsonError::CustomNotData:
    return "custom rules need code, not JSON";
  }
  return "unknown rules error";
}

// What: издать правила в JSON (схема O-12: id числом FNV-1a, cond/action —
// канонические имена, reason/version/source/enabled — как есть). Ложь при
// переполнении буфера (Truncated, дописано частично), а также когда правило
// не переживает обратный разбор без смены семантики: cond Custom (разбор
// даст CustomNotData) и action Replace (fix — код, в данные не кладётся:
// разбор даст fix=nullptr и применение — fail-closed Reject вместо замены).
// Текст при этом всё равно дописан — ложь лишь сигналит о потере, а не
// отменяет издание.
// Low-level: StrBuf + EscapeJson, без вербов хоста.
// Cost: O(n + байты), без аллокаций.
// Thread: любой поток.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — O(n + байты), без аллокаций.
// Source: —
// Since: —
template <size_t N>
bool EmitRulesJson(const PolicyRule *rules, uint32_t n,
                   fn::StrBuf<N> &sb) noexcept {
  if (rules == nullptr)
    return n == 0;
  bool lossy = false;
  sb.Append("{\"version\":");
  sb.AppendUInt(kRulesJsonVersion);
  sb.Append(",\"rules\":[");
  for (uint32_t i = 0; i < n; ++i) {
    const PolicyRule &r = rules[i];
    if (r.cond == RuleCond::Custom || r.action == RuleAction::Replace)
      lossy = true;
    if (i > 0)
      sb.Append(",");
    sb.Append("{\"id\":");
    sb.AppendUInt(r.id);
    sb.Append(",\"cond\":\"");
    sb.Append(Describe(r.cond));
    sb.Append("\",\"action\":\"");
    sb.Append(Describe(r.action));
    sb.Append("\",\"reason\":\"");
    if (r.reason != nullptr)
      detail_rules::EscapeJson(sb, r.reason);
    sb.Append("\",\"version\":");
    sb.AppendUInt(r.version);
    sb.Append(",\"source\":");
    sb.AppendUInt(r.owner);
    sb.Append(",\"enabled\":");
    sb.Append(r.enabled ? "true" : "false");
    sb.Append("}");
  }
  sb.Append("]}");
  return !sb.Truncated() && !lossy;
}

// What: разобрать JSON правил в массив вызывающего (данные, не код: cond —
// только известные имена, "custom" — ошибка CustomNotData; неизвестные поля —
// пропуск, как везде в fn::json). reason копируется C-строкой в strs
// вызывающего (арена строк Doc не NUL-терминирована): strs обязан жить, пока
// живут правила; размер — не меньше Chars документа (тогда переполнение
// недостижимо: причины — подмножество арены). Число — в Ok, иначе код.
// Low-level: fn::json::Doc вызывающего + виды полей, без вербов хоста.
// Cost: O(байты + правила); без аллокаций (переполнение арены — BadJson,
// тесно в out/strs — TooMany).
// Thread: owning thread (обычно загрузка, не тик).
// Unit: —
// Thread level: Any
// Phase: owning thread (обычно загрузка, не тик).
// Price: Cheap — O(байты + правила); без аллокаций (переполнение арены — BadJson, тесно в out/strs — TooMany).
// Source: —
// Since: —
template <size_t Nodes, size_t Chars>
fn::Result<uint32_t, RuleJsonError>
ParseRulesJson(std::string_view text, fn::json::Doc<Nodes, Chars> &doc,
               PolicyRule *out, uint32_t cap, std::span<char> strs) noexcept {
  using Err = RuleJsonError;
  if (out == nullptr || cap == 0)
    return fn::Result<uint32_t, Err>::MakeErr(Err::TooMany);
  if (doc.Parse(text).code != fn::json::Err::None)
    return fn::Result<uint32_t, Err>::MakeErr(Err::BadJson);
  const fn::json::Node *root = doc.At(doc.Root());
  if (root == nullptr || root->type != fn::json::Type::Object)
    return fn::Result<uint32_t, Err>::MakeErr(Err::BadJson);
  const auto vpos = doc.Find(doc.Root(), "version");
  if (vpos.HasValue()) {
    const fn::json::Node *v = doc.At(*vpos);
    if (v == nullptr || v->type != fn::json::Type::Int ||
        v->integer != static_cast<int64_t>(kRulesJsonVersion))
      return fn::Result<uint32_t, Err>::MakeErr(Err::BadVersion);
  }
  const auto rpos = doc.Find(doc.Root(), "rules");
  if (!rpos.HasValue())
    return fn::Result<uint32_t, Err>::MakeErr(Err::BadJson);
  const fn::json::Node *arr = doc.At(*rpos);
  if (arr == nullptr || arr->type != fn::json::Type::Array)
    return fn::Result<uint32_t, Err>::MakeErr(Err::BadJson);
  const uint32_t total = doc.Children(*rpos);
  if (total > cap)
    return fn::Result<uint32_t, Err>::MakeErr(Err::TooMany);
  uint32_t used = 0; // занято в strs (копии reason + NUL).
  for (uint32_t i = 0; i < total; ++i) {
    const uint32_t ci = doc.ChildAt(*rpos, i);
    const fn::json::Node *cn = doc.At(ci);
    if (cn == nullptr || cn->type != fn::json::Type::Object)
      return fn::Result<uint32_t, Err>::MakeErr(Err::BadJson);
    PolicyRule r{};
    // id: число — как есть; строка — FNV-1a имени (схема O-12).
    const auto ipos = doc.Find(ci, "id");
    if (ipos.HasValue()) {
      const fn::json::Node *in = doc.At(*ipos);
      if (in == nullptr)
        return fn::Result<uint32_t, Err>::MakeErr(Err::BadJson);
      if (in->type == fn::json::Type::Int)
        r.id = static_cast<Hash32>(in->integer);
      else if (in->type == fn::json::Type::String)
        r.id = Hash(in->str);
      else
        return fn::Result<uint32_t, Err>::MakeErr(Err::BadJson);
    }
    const auto cpos = doc.Find(ci, "cond");
    if (!cpos.HasValue())
      return fn::Result<uint32_t, Err>::MakeErr(Err::MissingCond);
    const fn::json::Node *cnd = doc.At(*cpos);
    if (cnd == nullptr || cnd->type != fn::json::Type::String)
      return fn::Result<uint32_t, Err>::MakeErr(Err::BadJson);
    const auto cond = ParseCond(cnd->str);
    if (!cond.HasValue())
      return fn::Result<uint32_t, Err>::MakeErr(Err::UnknownCond);
    if (*cond == RuleCond::Custom)
      return fn::Result<uint32_t, Err>::MakeErr(Err::CustomNotData);
    r.cond = *cond;
    const auto apos = doc.Find(ci, "action");
    if (apos.HasValue()) {
      const fn::json::Node *an = doc.At(*apos);
      if (an == nullptr || an->type != fn::json::Type::String)
        return fn::Result<uint32_t, Err>::MakeErr(Err::BadJson);
      const auto act = ParseAction(an->str);
      if (!act.HasValue())
        return fn::Result<uint32_t, Err>::MakeErr(Err::UnknownAction);
      r.action = *act;
    }
    const auto epos = doc.Find(ci, "reason");
    if (epos.HasValue()) {
      const fn::json::Node *en = doc.At(*epos);
      if (en == nullptr || en->type != fn::json::Type::String)
        return fn::Result<uint32_t, Err>::MakeErr(Err::BadJson);
      const uint32_t need = static_cast<uint32_t>(en->str.size()) + 1u;
      if (used + need > strs.size())
        return fn::Result<uint32_t, Err>::MakeErr(Err::TooMany);
      for (uint32_t k = 0; k + 1u < need; ++k)
        strs[used + k] = en->str[k];
      strs[used + need - 1u] = '\0';
      r.reason = strs.data() + used;
      used += need;
    } else {
      r.reason = Describe(r.cond);
    }
    const auto vopos = doc.Find(ci, "version");
    if (vopos.HasValue()) {
      const fn::json::Node *vn = doc.At(*vopos);
      if (vn == nullptr || vn->type != fn::json::Type::Int)
        return fn::Result<uint32_t, Err>::MakeErr(Err::BadJson);
      if (vn->integer < 0)
        return fn::Result<uint32_t, Err>::MakeErr(Err::BadJson);
      r.version = static_cast<uint32_t>(vn->integer);
    }
    const auto spos = doc.Find(ci, "source");
    if (spos.HasValue()) {
      const fn::json::Node *sn = doc.At(*spos);
      if (sn == nullptr || sn->type != fn::json::Type::Int)
        return fn::Result<uint32_t, Err>::MakeErr(Err::BadJson);
      // Отрицательный source не кастится в kAnyOwner (0xFFFFFFFF): молчаливый
      // wildcard в обход фильтра владельца запрещён — только явный source.
      if (sn->integer < 0)
        return fn::Result<uint32_t, Err>::MakeErr(Err::BadJson);
      r.owner = static_cast<uint32_t>(sn->integer);
    }
    const auto dpos = doc.Find(ci, "enabled");
    if (dpos.HasValue()) {
      const fn::json::Node *dn = doc.At(*dpos);
      if (dn == nullptr || dn->type != fn::json::Type::Bool)
        return fn::Result<uint32_t, Err>::MakeErr(Err::BadJson);
      r.enabled = dn->boolean;
    }
    out[i] = r;
  }
  return fn::Result<uint32_t, Err>::MakeOk(total);
}

} // namespace dota::rules
