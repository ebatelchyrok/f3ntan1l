# SAM-114: аудит «публичный шаблон → концепт» (файл → концепт → код ошибки)

Привязка — static_assert на входе шаблона (без requires-клауз: разрешение
перегрузок не меняется, валидный код компилируется без правок).

## Навешено на шаблоны SDK

| Шаблон | Концепт | Код |
|---|---|---|
| `dota::config::PriorityList<Id, N>` (config.hpp) | `DomainId` | E19 |
| `dota::config::Slider<U>` (config.hpp) | `SliderUnit` | E20 |
| `dota::config::Choice<E>` (config.hpp) | `std::is_enum` (поле — `config::IsConfigField`) | E18 |
| `dota::config::ToHandle<F>` (config.hpp) | `config::IsEntityHandle` | E11 |
| `dota::config::BuildFields<Cfg>` (config.hpp, ветка fallback) | `config::IsConfigField` | E18 |
| `dota::config::RestoreLeaf` (config.hpp, assert на Snap) | тривиальная копируемость | E17 |
| `dota::RegisterPlugin<T>` (plugin.hpp) | `PluginState` | E16 |
| `dota::script::CastIfReady<Spell, Target>` (script.hpp) | `OrderTarget` | E11 |

`dota/human_errors.hpp` включён из `dota/script.hpp` (парадная дверь плагина)
и `dota/plugin.hpp`: гарды видны реальному автору плагина. `dota/query.hpp`
его не подключает (там больше нет assert'ов на входе шаблона).

E13 удалён: ограничение «`UnitStream` — только сущности» было ложным —
валидный код использует `UnitStream<int, 64>` для параллельных выборок
(tests/fentanyl_sdk_tests.cpp, `.par()`-цепочки над числами).

## Переиспользованные канонические концепты

| Алиас SAM-114 | Канон |
|---|---|
| `OrderTarget` | `config::IsEntityHandle` (dota/config.hpp) |
| `GameThreadScheduler` | `fn::exec::detail::CanEmitOrders` (fn/exec_core.hpp) |
| `ConfigField` | `config::IsConfigField` (dota/config.hpp) |
| `VecMemPolicy` | `fn::QuotaPolicy` / `fn::ScratchPolicy` (политики `fn::Vec`) |

## Только точки вызова (без шаблона-хозяина в SDK — осознанно)

* E01–E08, E21, E22 — принимающие API уже конкретно типизированы
  (`Distance`, `AbilityId`, … с explicit-конструкторами): неявного приведения
  из голого числа/строки нет, гард — страховка автора.
* E03, E05, E10 — сравнение двух значений, а не вход одного шаблона.
* E12 — эмиссию приказов гейтит `fn::exec::RequireCanEmitOrders`
  (SAM-60, phased verbs, phase.hpp §5); `GameThreadScheduler` — его алиас.
* E14 — у `fn::Vec` политика по умолчанию (`QuotaPolicy`); гард документирует
  выбор, сообщение это оговаривает.
* E15 — хранение вида зависит от времени жизни у автора; статического
  шаблона-хранилища видов в SDK нет.
* E16/E17 — проверка по самому типу; поля-виды/указатели внутри struct
  концептом не увидеть без рефлексии (C++20) и макросов (запрещены AGENTS.md
  §5) — сообщения E16/E17 это оговаривают, негативы e16/e17 фиксируют границу.
