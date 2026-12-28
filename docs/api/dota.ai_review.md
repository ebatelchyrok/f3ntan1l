# API: `sdk/include/dota/ai_review.hpp`

## `dota::ai::ExplainUtil`

```cpp
inline DecisionReason ExplainUtil( const utility::UtilPick &pick, const utility::Scorer &scorer, const uint64_t *factor_names, const utility::UtilScored *first, const utility::UtilScored *last) noexcept {
```

- **What:** собрать причину utility-выбора (I-27): все слагаемые Scorer с весами и вкладами, победитель/второй/margin и отставание каждого варианта.
- **Low-level:** чтение UtilPick/UtilScored, linear pass, вербов нет.
- **Cost:** O(вариантов), без аллокаций.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(вариантов), без аллокаций.
- **Source:** —
- **Since:** —

## `dota::ai::FormatReason`

```cpp
inline uint32_t FormatReason(const DecisionReason &r, char *out, size_t cap) noexcept {
```

- **What:** однострочная причина для журнала и оверлея (I-27): действие, оценка, margin, все факторы и отставания «почему не X». Пишет в буфер вызывающего, возвращает длину без NUL; при тесном буфере обрезает и всё равно завершает нулём.
- **Low-level:** fn::StrBuf + Append*, вербов нет.
- **Cost:** O(факторов + вариантов), без аллокаций.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(факторов + вариантов), без аллокаций.
- **Source:** —
- **Since:** —

## `dota::ai::ReplayLog::Add`

```cpp
bool Add(const ReplayWindow &w) noexcept {
```

- **What:** добавить окно (ложь — журнал полон; старое не затирается).
- **Low-level:** запись в хвост, вербов нет.
- **Cost:** O(1), без аллокаций.
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1), без аллокаций.
- **Source:** —
- **Since:** —

## `dota::ai::EvaluateReplay`

```cpp
inline ReplayReport EvaluateReplay(const ReplayLog &log) noexcept {
```

- **What:** посчитать метрики записи (I-28): Бриер по уверенности vs исходу,
- **Low-level:** цикл по окнам + sim::AddCalibration/CalibrationError, вербов нет.
- **Cost:** O(окон), без аллокаций.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(окон), без аллокаций.
- **Source:** —
- **Since:** —

## `dota::ai::uint64_t`

```cpp
using ReplayDecideFn = uint64_t (*)(uint64_t situation, void *ctx) noexcept;
```

- **What:** функция мозга для воспроизведения/сравнения записи: по отпечатку ситуации и контексту выдаёт выбранное действие.
- **Low-level:** обычный указатель, ни во что не lowers.
- **Cost:** вызов.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Costly — вызов.
- **Source:** —
- **Since:** —

## `dota::ai::ReplayReproducible`

```cpp
inline bool ReplayReproducible(const ReplayLog &log, ReplayDecideFn fn, void *ctx, uint32_t *mismatches = nullptr) noexcept {
```

- **What:** проверить воспроизводимость записи (I-28): повторный прогон мозга по тем же отпечаткам ситуаций даёт те же выборы, что записаны. Пустой журнал воспроизводим; битый fn при непустом журнале — нет.
- **Low-level:** цикл по использованным окнам + вызов fn, вербов нет.
- **Cost:** O(окон) вызовов мозга, без аллокаций.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Costly — O(окон) вызовов мозга, без аллокаций.
- **Source:** —
- **Since:** —

## `dota::ai::CompareAb`

```cpp
inline AbReport CompareAb(const ReplayLog &log, ReplayDecideFn a, void *ca, ReplayDecideFn b, void *cb) noexcept {
```

- **What:** сравнить две версии мозга на одних окнах записи (I-28): совпадения выборов, победы по эталону (a_only/b_only), итог b_better.
- **Low-level:** цикл по использованным окнам + два вызова fn, вербов нет.
- **Cost:** O(окон) вызовов мозга, без аллокаций.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Costly — O(окон) вызовов мозга, без аллокаций.
- **Source:** —
- **Since:** —

## `dota::ai::ShadowStep`

```cpp
inline bool ShadowStep(ShadowState &st, uint64_t primary, uint64_t shadow) noexcept {
```

- **What:** один такт режима тени (I-28): сравнить выбор старого и нового мозга, увеличить счётчики и вернуть факт расхождения; приказов функция не emits по построению (только чистые числа).
- **Low-level:** сравнение двух id, вербов нет.
- **Cost:** O(1), без аллокаций.
- **Thread:** owning thread тика.
- **Unit:** —
- **Thread level:** Any
- **Phase:** owning thread тика.
- **Price:** Cheap — O(1), без аллокаций.
- **Source:** —
- **Since:** —

## `dota::ai::RoleName`

```cpp
constexpr const char *RoleName(Role r) noexcept {
```

- **What:** имя роли для лога и инспектора (статика, никогда null).
- **Low-level:** чистый switch, без вербов.
- **Cost:** нет аллокаций, constexpr.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — нет аллокаций, constexpr.
- **Source:** —
- **Since:** —

## `dota::ai::PresetTuning`

```cpp
inline Tuning PresetTuning(Role role) noexcept {
```

- **What:** параметры пресета роли (I-34); неизвестная роль — первый пресет.
- **Low-level:** чтение таблицы kRolePresets, вербов нет.
- **Cost:** O(1), без аллокаций.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1), без аллокаций.
- **Source:** —
- **Since:** —

## `dota::ai::SanitizeTuning`

```cpp
inline Tuning SanitizeTuning(const Tuning &t) noexcept {
```

- **What:** санировать параметры автора (I-26): NaN и отрицательные веса/ штрафы/гистерезис — 0, min_score зажат в [0, 1].
- **Low-level:** сравнения и зажимы, вербов нет.
- **Cost:** O(1), без аллокаций.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1), без аллокаций.
- **Source:** —
- **Since:** —

## `dota::ai::VoterWeight`

```cpp
inline float VoterWeight(const EnsembleVoter &v) noexcept {
```

- **What:** вес голоса (I-31): base_weight × (1 − ECE на похожих ситуациях); без наблюдений берётся приор kUnknownCalibrationEce, отрицательные/NaN обнуляются.
- **Low-level:** арифметика с зажимом, вербов нет.
- **Cost:** O(1), без аллокаций.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1), без аллокаций.
- **Source:** —
- **Since:** —

## `dota::ai::VoterFromCalibration`

```cpp
inline EnsembleVoter VoterFromCalibration( uint64_t id, float base_weight, const sim::CalibrationBatch &similar) noexcept {
```

- **What:** собрать голосующего из пачки калибровки похожих ситуаций (I-31):
- **Low-level:** CalibrationError + заполнение полей, вербов нет.
- **Cost:** O(точек), без аллокаций.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(точек), без аллокаций.
- **Source:** —
- **Since:** —

## `dota::ai::EnsembleVote`

```cpp
inline EnsembleResult EnsembleVote(const EnsembleVoter *voters, const uint64_t *actions, const float *confidences, uint32_t n) noexcept {
```

- **What:** голосование ансамбля (I-31): вес голоса = VoterWeight × уверенность в [0, 1]; максимум суммарного веса, равенство — первому по порядку; пусто/нулевые веса — has=false с причиной kEnsembleEmpty/kEnsembleNoWeight.
- **Low-level:** линейные проходы по массивам автора, вербов нет.
- **Cost:** O(голосов × действий), без аллокаций.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(голосов × действий), без аллокаций.
- **Source:** —
- **Since:** —

## `dota::ai::ExplainEnsemble`

```cpp
inline DecisionReason ExplainEnsemble(const EnsembleResult &e) noexcept {
```

- **What:** собрать причину решения ансамбля (I-31/I-27): голоса и их веса — факторы, суммарный вес по действиям — таблица вариантов.
- **Low-level:** чтение EnsembleResult, linear pass, вербов нет.
- **Cost:** O(голосов), без аллокаций.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(голосов), без аллокаций.
- **Source:** —
- **Since:** —

## `dota::ai::ReviewAfterEvent`

```cpp
inline AfterEventReview ReviewAfterEvent( const sim::World &base, const sim::Plan &chosen, uint64_t chosen_id, const BranchAlternative *alts, uint32_t nalts, const sim::SearchConfig &cfg, const sim::SearchParams &params, uint64_t event = 0u
```

- **What:** контрфактический разбор после события (I-29): прогоняет выбранный план и альтернативы в форках ветви мира (W) с теми же моделью врага, горизонтом и оценкой; возвращает короткий отчёт для автора и подсказки.
- **Low-level:** Fork/SetFidelity/ApplyPlan/ApplyEnemyBehavior/Advance/
- **Cost:** O((1 + альтернатив) × прогонов × (строки + strikes)), без аллокаций.
- **Thread:** owning thread ветви.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O((1 + альтернатив) × прогонов × (строки + strikes)), без аллокаций.
- **Source:** —
- **Since:** —

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../choose-style.md) · [изменения](CHANGES.md). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).