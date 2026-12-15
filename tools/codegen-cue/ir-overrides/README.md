# ir-overrides — ручные правки IR (D-26)

Когда автоматическое обогащение ошибается (единица, уровень потока,
диапазон), правка пишется сюда, а не в сгенерированный код. Кодоген
применяет поправки отдельным звеном:

```
python3 tools/ir/ir.py apply-overrides <ir.json> \
  --overrides-dir tools/codegen-cue/ir-overrides \
  --out <patched.json> --report <report.json>
```

Формат файла (`*.json`, схема: `tools/ir/ir-overrides.schema.json`):

```json
{"overrides": [
  {"class": "C_DOTA_Unit", "field": "m_flMana",
   "patch": {"unit": "Mana"},
   "reason": "KV AbilityValues помечает как ману, эвристика дала float",
   "review_by": "7.39"}
]}
```

Правила:

- `patch` правит только поля обогащения (`unit`, `range`,
  `thread_level`, `networked`, ...), никогда `name`/`type`/`offset`/`size`.
- Каждая поправка обязана иметь непустые `reason` и `review_by`
  (патч перепроверки); без них звено отказывается работать.
- Поправка, не нашедшая поля в новом патче, попадает в отчёт как
  `unused` (предупреждение в stderr, exit 0) — файл поправок не растёт
  бесконечно. Устаревшую поправку удаляют следующим PR.
