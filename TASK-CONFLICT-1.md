# SAM-63: [8/8] Нативный DX без фасадов: слои low/core/high, контроль не кастрирован, эталонные скрипты любой сложности

## Разрешение конфликтов мерджа — попытка 1 из 3

Поллер попытался замержить PR этой задачи в `dev` — возникли конфликты с текущей `dev`.
В твоём worktree merge `origin/dev` уже начат поллером. Конфликтные файлы:
TASK-SURVEY-1.md
docs/plugin-authoring.md
plugins/industrial_showcase.cpp
plugins/sam63_farm_assist_low.cpp
plugins/sam63_lion_combo.cpp
plugins/sam63_lion_combo_low.cpp
plugins/sam63_map_aware.cpp
plugins/sam63_map_aware_low.cpp
plugins/sam63_threat_par.cpp
plugins/sam63_threat_par_low.cpp
sdk/include/dota/core_entities.hpp
sdk/include/dota/entities.hpp
sdk/include/dota/generated/items/items.gen.hpp
sdk/include/dota/low.hpp
sdk/include/dota/menu_and_callbacks.hpp
sdk/include/dota/script.hpp
sdk/include/dota/umbrella_parity.hpp
tools/check/canon_names.md
tools/check/parity_coverage.md
tools/codegen-rs/src/items.rs
tools/refgate/allowlist.txt

## Правила
- Разреши ВСЕ конфликты: убери маркеры `<<<<<<<`, `=======`, `>>>>>>>` и собери код так, чтобы сохранился смысл ОБЕИХ сторон — изменения этой задачи и то, что уже замержено в `dev` чужими задачами.
- Ничего не удаляй молча: код из `dev` — уже принятый труд, он должен остаться рабочим.
- Не ослабляй CI и проверки при разрешении.
- После разрешения выполни `git add -A` и заверши merge: `git commit --no-edit`.
- НЕ пушь — поллер запушит сам, CI прогонится заново, затем мердж повторится.
- Если конфликт семантический и однозначно не разрешается — оставь маркеры как есть и одной строкой напиши, где именно неоднозначность.

## Итог
Одной строкой: что с чем конфликтовало и как ты разрешил.
