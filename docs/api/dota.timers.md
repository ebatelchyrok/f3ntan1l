# API: `sdk/include/dota/timers.hpp`

## `dota::timers::Timers::Next`

```cpp
template <typename Tag> Duration Next() const noexcept {
```

- **What:** What: обратный отсчёт до события матча по тегу (руна, ночь, Рошан, ...).
- **Low-level:** Low-level: GameRules::Next*In / TimeOfDay / monitors::GetRoshanStatus.
- **Cost:** до двух вербов; без аллокаций и блокировок.
- **Thread:** game thread, любая фаза чтения сущностей.
- **Unit:** Duration (тип возврата)
- **Thread level:** Game
- **Phase:** game thread, любая фаза чтения сущностей.
- **Price:** Cheap — до двух вербов; без аллокаций и блокировок.
- **Source:** —
- **Since:** —

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../paradigms.md) · [изменения](CHANGES.md). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).