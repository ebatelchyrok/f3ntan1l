# API: `sdk/include/dota/reliability.hpp`

## `dota::Supervision::ReportComponentFault`

```cpp
inline bool ReportComponentFault(uint32_t failed, uint32_t total, uint32_t* out_begin, uint32_t* out_count) noexcept {
```

- **What:** What: заявить о сбое своего компонента (индекс failed из total своих).
- **Low-level:** Low-level: один верб Supervision_ReportComponentFault, без копирования.
- **Cost:** Cost: мьютекс таблицы модулей, без аллокаций.
- **Thread:** Thread: любой поток (верб резолвит вызывающий модуль сам).

## `dota::Supervision::ReportFaultAndRestart`

```cpp
template <typename RestartOne> inline bool ReportFaultAndRestart(uint32_t failed, uint32_t total, RestartOne&& restart_one) noexcept {
```

- **What:** What: заявить о сбое и перезапустить возвращённый scope in-image.
- **Low-level:** Low-level: ReportComponentFault + вызовы читателя, без вербов.
- **Cost:** Cost: как ReportComponentFault плюс стоимость самих перезапусков.
- **Thread:** Thread: поток вызывающего (обычно тот же, что упал).
