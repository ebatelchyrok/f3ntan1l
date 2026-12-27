#pragma once

// SAM-212 (plan_v3 B3-17: Y-03/Y-04/Y-19…Y-24): стили записи и формы плагина.
//
// Десять форм из задачи — это тонкие объявления поверх существующих кирпичей,
// а не новые рантаймы: Think — свободная функция на тик, Script — владеющее
// поле dota::Script (scopes.hpp), On — подписка dota::On (on.hpp), Chart —
// fn::chart::Chart, Tree — fn::bt::Tree, Rx — dota::rx::Signal/Computed плюс
// forms::Effect, Systems — dota::sys, Elm — forms::Elm, Actor —
// forms::ActorTable, Rules — dota::mind::RuleSet. Все они уже держат
// fn::Node и пишут общую трассу (Y-23); здесь только таблица склейки:
// какой стиль где выполняется (Y-20), что во что вкладывается (Y-19),
// одна строка инспектора поверх чужих Node (Y-23), правила ветвей (Y-21)
// и перезагрузки (Y-22).
//
// Инварианты: header-only, без новых ABI-вербов (kCurrentApiVersion не
// тронута); без исключений и RTTI, без STL-контейнеров с дефолтным
// аллокатором, без пользовательских макросов; состояние — только POD в
// экземпляре (выгрузка уносит всё, HotState-совместимо).

#include "fn/bricks.hpp"

#include <cstddef>
#include <cstdint>
#include <type_traits>

namespace dota::styles {

// Десять форм объявления из SAM-212 (plan_v3 Y-03/Y-04).
// What: стиль записи логики плагина (порядок — как в тексте задачи).
// Low-level: индекс таблиц размещения и вложения ниже, без вербов.
// Cost: нет (compile time).
// Thread: любой.
enum class Style : uint8_t {
  Think = 0,   // одна функция на тик
  Script = 1,  // корутина-сценарий (владеющее поле dota::Script)
  On = 2,      // реакция на событие (подписка dota::On)
  Chart = 3,   // иерархический автомат (fn::chart::Chart)
  Tree = 4,    // дерево поведения (fn::bt::Tree)
  Rx = 5,      // сигналы и эффекты (dota::rx + forms::Effect)
  Systems = 6, // ECS-системы над столбцами (dota::sys)
  Elm = 7,     // чистое Update(State, Msg) -> (State, Cmds) (forms::Elm)
  Actor = 8,   // почтовый ящик на ключ (forms::ActorTable)
  Rules = 9,   // факты и правила с Rete-пересчётом (dota::mind::RuleSet)
};

// What: число форм (размер таблиц ниже).
// Low-level: константа, без вербов.
// Cost: нет.
// Thread: любой.
inline constexpr size_t kStyleCount = 10;

// Дорожка исполнения формы (plan_v3 Y-20: где выполняется каждая парадигма).
// What: поток/фаза, на которой форма делает свой шаг.
// Low-level: enum, без вербов.
// Cost: нет.
// Thread: любой.
enum class Lane : uint8_t {
  Game = 0,   // игровой поток, фаза тика (здесь разрешены приказы)
  Worker = 1, // пул хоста, только чтение снимка (приказы не компилируются)
  Draw = 2,   // фаза кадра, только чтение снимков
};

// What: имя стиля для инспектора и choose-style (статика, никогда null).
// Low-level: чистый switch, без вербов.
// Cost: нет аллокаций, constexpr.
// Thread: любой.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — нет аллокаций, constexpr.
// Source: —
// Since: —
constexpr const char *Describe(Style s) noexcept {
  switch (s) {
  case Style::Think: return "think";
  case Style::Script: return "script";
  case Style::On: return "on";
  case Style::Chart: return "chart";
  case Style::Tree: return "tree";
  case Style::Rx: return "rx";
  case Style::Systems: return "systems";
  case Style::Elm: return "elm";
  case Style::Actor: return "actor";
  case Style::Rules: return "rules";
  }
  return "unknown style";
}

// Размещение форм по дорожкам (plan_v3 Y-20). Ордера — только с игрового
// потока: Think/Script/On/Chart/Tree/Actor тикают на Game; чистые пересчёты
// (Rx/Systems без ордеров, Elm, Rules) хост вправе перенести на Worker.
// Некомпилируемость ордера на Worker — делом глаголов GameCtx (Q): они не
// принимают WorkerCtx; таблица ниже — размещение по умолчанию, а запрет —
// в типах контекста, не в строке таблицы.
// What: дорожка формы по умолчанию.
// Low-level: чтение таблицы, без вербов.
// Cost: нет.
// Thread: любой.
inline constexpr Lane kStyleLane[kStyleCount] = {
    Lane::Game,   // Think: решение и приказы в одном вызове
    Lane::Game,   // Script: dota::Script::Tick идёт из игрового тика
    Lane::Game,   // On: обработчик с приказами — фаза действий тика
    Lane::Game,   // Chart: переходы тикают там, где тикает владелец
    Lane::Game,   // Tree: листья тикают там, где тикает владелец
    Lane::Worker, // Rx: пересчёт грязных сигналов, чтения только
    Lane::Worker, // Systems: системы без ордеров — на воркерах планировщика
    Lane::Worker, // Elm: чистое обновление, та же запись — тот же результат
    Lane::Game,   // Actor: обработка сообщений по одному, возможен приказ
    Lane::Worker, // Rules: Poll переоценивает только грязные правила
};

// What: дорожка формы (индекс — underlying Style).
// Low-level: чтение таблицы, без вербов.
// Cost: нет.
// Thread: любой.
// Unit: —
// Thread level: Any
// Phase: —
// Price: нет.
// Source: —
// Since: —
constexpr Lane LaneOf(Style s) noexcept {
  return kStyleLane[static_cast<size_t>(s)];
}

// What: разрешены ли форме приказы (только игровая дорожка; Y-20).
// Low-level: сравнение дорожки, без вербов.
// Cost: нет.
// Thread: любой.
// Unit: —
// Thread level: Any
// Phase: —
// Price: нет.
// Source: —
// Since: —
constexpr bool CanIssueOrders(Lane lane) noexcept {
  return lane == Lane::Game;
}

// What: разрешены ли форме стиля приказы (свёртка LaneOf; Y-20).
// Low-level: чтение таблицы + сравнение, без вербов.
// Cost: нет.
// Thread: любой.
// Unit: —
// Thread level: Any
// Phase: —
// Price: нет.
// Source: —
// Since: —
constexpr bool StyleCanIssueOrders(Style s) noexcept {
  return CanIssueOrders(LaneOf(s));
}

// Вложение парадигм (plan_v3 Y-19): строка — внешняя форма, столбец —
// внутренняя. Порядок столбцов — порядок Style. Источник строк: состояние
// автомата держит дерево/корутину/актор; узел дерева ждёт корутину, правило
// или подавтомат; сигнал собирается из результата любой парадигмы (AsSignal
// из Task или поля — строка Rx полна по Y-19); правило берёт сигналы как
// факты; система оборачивает Think/правило на сущность; актор обрабатывает
// сообщение автоматом или Elm-обновлением; скрипт ждёт сигнал, почту или
// узел (co_await кирпичей, Y-06).
// What: можно ли структурно вложить inner в outer. Таблица — разрешение;
// гашение inner при отмене outer — обязанность владельца (не тикать inner
// вне активного outer, Defer-гард поверх), а не механизм матрицы.
// Low-level: чтение битовой матрицы, без вербов.
// Cost: нет.
// Thread: любой.
inline constexpr bool kCanNest[kStyleCount][kStyleCount] = {
    // Think: лист, вызывает глаголы напрямую, форм не держит.
    {false, false, false, false, false, false, false, false, false, false},
    // Script: ждёт сигналы (Rx), почту (Actor), узлы Chart/Tree.
    {false, false, false, true, true, true, false, false, true, false},
    // On: обработчик стартует Script, дёргает Rx, шлёт Actor, опрашивает Rules.
    {false, true, false, false, false, true, false, false, true, true},
    // Chart: состояние держит Tree, Script, Actor; guard — предикат Rules.
    {false, true, false, false, true, false, false, false, true, true},
    // Tree: узел ждёт Script, правило, подавтомат Chart.
    {false, true, false, true, false, false, false, false, false, true},
    // Rx: AsSignal из результата любой парадигмы (Y-19: Task, поле, узел).
    {true, true, true, true, true, true, true, true, true, true},
    // Systems: Think на сущность (AsSystem), правило на сущность.
    {true, false, false, false, false, false, false, false, false, true},
    // Elm: чистое обновление, форм не держит (лист для ветвей W).
    {false, false, false, false, false, false, false, false, false, false},
    // Actor: сообщение обрабатывает Chart или Elm-обновление.
    {false, false, false, true, false, false, false, true, false, false},
    // Rules: сигналы как факты (Signal<bool> становится фактом).
    {false, false, false, false, false, true, false, false, false, false},
};

// What: структурное вложение (отмена outer через Defer-гард гасит inner).
// Low-level: чтение kCanNest, без вербов.
// Cost: нет.
// Thread: любой.
// Unit: —
// Thread level: Any
// Phase: —
// Price: нет.
// Source: —
// Since: —
constexpr bool CanNest(Style outer, Style inner) noexcept {
  return kCanNest[static_cast<size_t>(outer)][static_cast<size_t>(inner)];
}

// Ветви мира W (plan_v3 Y-21): одно правило для всех парадигм — форма
// работает в ветви, если её код не делает побочных эффектов наружу.
// По построению чист только Elm (сигнатура Update не касается мира и почты);
// остальное — по дисциплине листьев (Updаte листьев Chart/Tree, fire
// правил, exec Elm-команд — только на игровом потоке вне ветви).
// What: чиста ли форма по построению (копируется в ветвь без условий).
// Low-level: сравнение, без вербов.
// Cost: нет.
// Thread: любой.
// Unit: —
// Thread level: Any
// Phase: —
// Price: нет.
// Source: —
// Since: —
constexpr bool PureByConstruction(Style s) noexcept {
  return s == Style::Elm;
}

// Горячая перезагрузка (plan_v3 Y-22): состояние формы — POD в экземпляре
// (trivially copyable, без указателей в text/rdata старого модуля),
// переживает K-перезагрузку через dota::HotState<T>; сигналы пересчитываются
// заново, несовместимый тип состояния стартует с начального с записью в
// журнал. Путь по формам: Chart::Save/Restore и Tree::Save/Restore
// (spec-checked: чужой снимок отвергается, рантайм стартует заново),
// RuleSet — memcpy тривиально копируемого состояния, Elm — копия State,
// Rx — пересчёт Computed/Effect заново, Actor — drain + replay почты на
// свежей таблице, Script — Stop + EnsureRunning с начального кадра,
// Think/On/Systems — состояния нет (подписки — RAII хоста).
// StyleNode ниже удовлетворяет этому сам: только скаляры.
// What: инвариант перезагрузки одной строкой для инспектора/документации.
// Low-level: статика, без вербов.
// Cost: нет.
// Thread: любой.
// Unit: —
// Thread level: Any
// Phase: —
// Price: нет.
// Source: —
// Since: —
constexpr const char *ReloadRule() noexcept {
  return "state is POD in the instance; signals recompute; "
         "incompatible state restarts logged";
}

// Одна строка общего инспектора (plan_v3 Y-23): узел, статус, вход, выход,
// время, причина — одинаково для всех парадигм. Снимок берётся из чужих
// fn::Node (каждая форма его уже держит), копируется тривиально и переживает
// перезагрузку.
// What: POD-строка инспектора поверх трассы формы.
// Low-level: только скаляры, без вербов.
// Cost: нет.
// Thread: owning thread формы.
struct StyleNode {
  uint64_t name = 0;
  Style style = Style::Think;
  fn::BrickStatus status = fn::BrickStatus::Idle;
  uint64_t input = 0;
  uint64_t output = 0;
  float time_sec = 0.0f;
  uint64_t reason = 0;
};
static_assert(std::is_trivially_copyable_v<StyleNode>,
              "dota::styles::StyleNode must stay trivially copyable");
static_assert(sizeof(StyleNode) == 48,
              "dota::styles::StyleNode layout drifted");

// What: строка инспектора из живой формы (последняя запись её Node).
// Low-level: чтение Name/Status/TraceAt(last), без вербов.
// Cost: O(1), без аллокаций.
// Thread: owning thread формы.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — O(1), без аллокаций.
// Source: —
// Since: —
inline StyleNode StyleNodeOf(uint64_t name, Style style,
                             const fn::Node &node) noexcept {
  StyleNode s{};
  s.name = name;
  s.style = style;
  s.status = node.Status();
  if (node.TraceSize() > 0) {
    const fn::NodeTrace &t =
        node.TraceAt(static_cast<uint8_t>(node.TraceSize() - 1));
    s.input = t.input;
    s.output = t.output;
    s.time_sec = t.time_sec;
    s.reason = t.reason;
  }
  return s;
}

} // namespace dota::styles
