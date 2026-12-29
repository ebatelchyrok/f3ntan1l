# Как устроен интеллект после волны 6 (SAM-155, план v3 Z-02)

Волна 6 закрывает ветви мира (`Sim<T>`) и ядро решений. Признак готовности
из плана: бэктест плана на записях матчей и объяснение каждого решения через
`g.Rec().Decision`.

- **Ветви мира.** `dota/sim.hpp` — `Fork()` копирует таблицу ссылок на куски
  колонок (4–16 КБ копируются при первой записи), уровни `Coarse/Normal/Fine`,
  случайность через `Fork` генератора. Модель из данных, `Enemy::Passive/
  Likely/Worst/Sampled/Profile`, проверка точности на записи
  (`sim::CheckAccuracy`, Suite 234) и инспектор ветвей (`sim::InspectSearch`).
- **Язык решений.** `dota/decide.hpp` — доска знаний, слои, восприятие,
  `PerceiveCtx`/`Flush`; `dota/utility.hpp` — кривые, веса, гистерезис,
  GOAP/HTN; `dota/thinking.hpp`, `tree_search.hpp`, `belief.hpp`, `voigame.hpp`
  — anytime-мышление, MCTS/minimax, убеждения под туманом, POMDP/игры/VOI.
- **Объяснение и записи.** `dota/ai_review.hpp`: `ExplainUtil`/`ExplainEnsemble`
  собирают `DecisionReason` (все факторы, варианты, margin, «почему не X»),
  `FormatReason` — одна строка для журнала/оверлея; `ReplayLog` +
  `EvaluateReplay` (Бриер, ECE, эталоны, смерти при «безопасно»),
  `ReplayReproducible`, `CompareAb`, `ShadowStep`, `ReviewAfterEvent`.
- **Связка с рекордером.** Каждое решение примера `plugins/sam243_full_ai.cpp`
  проходит через `g.Rec().Decision<"sam243.decide">` в своей цепочке; ордер
  того же решения — `g.Rec().Order("sam243.order", ..., chain)`. Причина
  остаётся структурой и строкой в журнале, а не разбирается из текста.

## Приёмка волны 6

`Suite SAM-155` в `tests/fentanyl_sdk_tests.cpp` (идёт в `just test` и
`just wave0-accept` на Windows CI):

1. Запись матча (`FDRP`, §11–12) кодируется и читается обратно; по её тикам
   (ордер = действие плана) строятся окна `ReplayLog`; GOAP-план
   (`PlanGoap`) повторяет действия записи; `EvaluateReplay` даёт точность 1.0
   и Бриер 0.04, `ReplayReproducible` подтверждает повтор, `CompareAb` —
   победу над слепой версией, `ShadowStep` — ноль расхождений.
2. Эталонный плагин на `MockWorld` считает решение и объясняет его;
   `g.Rec().Decision` пишет запись в цепочку рекордера (`ChainInto`),
   `g.Rec().Order` замыкает её ордером, `FormatReason` содержит все факторы,
   варианты и действие.

Живой прогон с игрой и калибровка на реальных матчах — `[owner-check]`.
