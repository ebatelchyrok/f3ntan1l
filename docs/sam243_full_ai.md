# SAM-243: объяснение решений, проверка на записях, разбор после события, ансамбли, пресеты

Реализация пунктов плана v3 I-26…I-29, I-31, I-33…I-35 поверх готовых
кирпичей SDK (`utility.hpp`, `sim_accuracy.hpp`, `sim_search.hpp`).
Новых ABI-вербов нет, всё header-only и CRT-free.

## Что где

| Файл | Что даёт |
| --- | --- |
| `sdk/include/dota/ai_review.hpp` | `dota::ai`: структурированная причина решения и её строка, проверка решений на записях, разбор после события, ансамбль решателей, пресеты ролей и санация параметров |
| `sdk/include/dota/omni.hpp` | включает `ai_review.hpp` в общий зонтик |
| `plugins/sam243_full_ai.cpp` | эталонный плагин «ИИ целиком»: пресет роли, utility-выбор, ансамбль двух мозгов, причина в журнал и оверлей |
| `tests/fentanyl_sdk_tests.cpp` | Suite SAM-243: факторы объяснения, метрики записи, воспроизводимость, A/B, режим тени, ансамбль, пресеты, разбор после события, сценарий MockWorld для плагина |

## Объяснение решения (I-27)

`ai::ExplainUtil(pick, scorer, factor_names, scored_first, scored_last)`
собирает `DecisionReason`: победитель, второй, `margin`, все слагаемые
`Scorer` (имя, вес, вклад из `UtilPick::parts`) и таблицу вариантов с
отставанием от лучшего (`DeficitVsWinner` = «почему не X»).
`ai::ExplainEnsemble(result)` делает то же для голосов ансамбля.

`ai::FormatReason(reason, buf, cap)` пишет одну строку для `Log::Info`/оверлея;
структура остаётся доступной инспектору без разбора текста. Пример плагина
пишет строку в журнал в `OnUpdate`, след решения — через
`g.Rec().Decision<"sam243.decide">` в своей цепочке (ордер той же цепочки),
и рисует строку в `OnDraw`.

## Проверка на записях (I-28)

- `ReplayLog` — окна решений фиксированной ёмкости (`situation`, `chosen`,
  `expected`, `confidence`, `outcome`, `safe_claim`, `died`, `used`).
- `EvaluateReplay(log)` — оценка Бриера, калибровочная ошибка ECE через
  `sim::CalibrationBatch`, доля использованных окон, точность по эталонам и
  смерти там, где мозг говорил «безопасно». Сцены с ожидаемым ответом —
  окна с ненулевым `expected`.
- `ReplayReproducible(log, fn, ctx)` — повторный прогон мозга по отпечаткам
  ситуаций даёт те же выборы.
- `CompareAb(log, a, ca, b, cb)` — A/B двух версий на одних окнах.
- `ShadowStep(state, primary, shadow)` — режим тени: считает расхождения,
  приказов не отдаёт по построению.

## Разбор после события (I-29)

`ReviewAfterEvent(base, chosen, chosen_id, alternatives, n, cfg, params)`
прогоняет выбранный план и альтернативы в форках `sim::World` с теми же
моделью врага, горизонтом и `ScoreCard`, и возвращает `AfterEventReview`:
лучшую альтернативу, выигрыш по среднему/шане и id для отчёта автору или
подсказки в оверлее.

## Ансамбли и пресеты (I-26, I-31, I-34)

- `EnsembleVote` — взвешенное голосование мозгов; вес голоса
  `VoterWeight` = базовый вес × (1 − ECE на похожих ситуациях), для
  голосующего без наблюдений берётся приор `kUnknownCalibrationEce`.
  `VoterFromCalibration` строит голосующего из `sim::CalibrationBatch`.
- `kRolePresets` — готовые пресеты ролей `Carry/Mid/Offlane/Support/HardSupport`,
  `PresetTuning(role)` — параметры роли, `SanitizeTuning` — защита от
  NaN/отрицательных значений. Коэффициенты задаёт автор, хост их не меняет.

## Эталонный плагин

`plugins/sam243_full_ai.cpp` — три стадии (восприятие → решение → ордера),
параметры из `PresetTuning(Role::Mid)`, utility-выбор `Retreat/Cast/Attack`,
ансамбль двух пресетов (Mid и Support) с весами по калибровке, причина в
`Log::Info` и `ui::Text`. `Evaluate(me, now)` — чистая точка входа для
сценария MockWorld (Suite SAM-243); `OnUpdate` переводит решение в приказ
только через `decide::Flush`/`low::EmitOrder`.
