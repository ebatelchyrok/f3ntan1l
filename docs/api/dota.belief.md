# API: `sdk/include/dota/belief.hpp`

## `dota::belief::Hash`

```cpp
inline constexpr uint32_t kModelGhost = Hash();
```

- **What:** What: provenance-метка оценок убеждений (та же роль, что predict::kModelLinear).
- **Low-level:** Low-level: константа dota::Hash("belief.ghost"), ни во что не lowers.
- **Cost:** Cost: нет.
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** build 11300839

## `dota::belief::Hash`

```cpp
inline constexpr uint32_t kModelIntent = Hash();
```

- **What:** What: provenance-метка намерений (источник смеси правил, не трекинга).
- **Low-level:** Low-level: константа dota::Hash("belief.intent"), ни во что не lowers.
- **Cost:** Cost: нет.
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** build 11300839

## `dota::belief::Hash`

```cpp
inline constexpr uint32_t kModelTimer = Hash();
```

- **What:** What: provenance-метка предсказанных таймеров (наблюдение + период).
- **Low-level:** Low-level: константа dota::Hash("belief.timer"), ни во что не lowers.
- **Cost:** Cost: нет.
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** build 11300839

## `dota::belief::Ghost::Has`

```cpp
constexpr bool Has() const noexcept { return has_; }
```

- **What:** What: есть ли хоть одно наблюдение.
- **Low-level:** Low-level: чтение флага, ни во что не lowers.
- **Cost:** Cost: нет.
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** build 11300839

## `dota::belief::Ghost::Age`

```cpp
constexpr Duration Age(float now) const noexcept {
```

- **What:** What: возраст убеждения в секундах (0 без наблюдений и при сбросе часов).
- **Low-level:** Low-level: вычитание + max, ни во что не lowers.
- **Cost:** Cost: регистры; без аллокаций.
- **Thread:** Thread: any. Thread level: Any
- **Unit:** Duration (тип возврата)
- **Thread level:** Any
- **Phase:** —
- **Price:** регистры; без аллокаций.
- **Source:** —
- **Since:** build 11300839

## `dota::belief::Ghost::Observe`

```cpp
constexpr void Observe(const T &v, float now, float conf) noexcept {
```

- **What:** What: записать наблюдение скаляра (виден: позиция/состояние + доверие).
- **Low-level:** Low-level: запись полей, ни во что не lowers.
- **Cost:** Cost: одна копия T; без аллокаций.
- **Thread:** Thread: owning thread. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** одна копия T; без аллокаций.
- **Source:** —
- **Since:** build 11300839

## `dota::belief::Ghost::Clear`

```cpp
constexpr void Clear() noexcept { has_ = false; }
```

- **What:** What: сбросить убеждение (юнит подтверждён мёртвым/нерелевантным).
- **Low-level:** Low-level: сброс флага, ни во что не lowers.
- **Cost:** Cost: нет.
- **Thread:** Thread: owning thread. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** build 11300839

## `dota::belief::GhostInterval`

```cpp
template <typename T> requires ScalarBelief<T> inline ScalarWindow<T> GhostInterval(const Ghost<T> &g, float now, T tol, T grow_per_sec) noexcept {
```

- **What:** What: окно скалярного убеждения [v - hw, v + hw] (I-06), где
- **Low-level:** Low-level: арифметика T + возраст, ни во что не lowers.
- **Cost:** Cost: O(1); без аллокаций.
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1); без аллокаций.
- **Source:** —
- **Since:** build 11300839

## `dota::belief::GhostSample`

```cpp
template <typename T> requires ScalarBelief<T> inline T GhostSample(const Ghost<T> &g, fn::Pcg32 &rng, float now, T tol, T grow_per_sec) noexcept {
```

- **What:** What: равномерная выборка скаляра из окна (I-12: Sample для ветвей).
- **Low-level:** Low-level: GhostInterval + fn::Pcg32, ни во что не lowers.
- **Cost:** Cost: O(1); без аллокаций.
- **Thread:** Thread: any (генератор принадлежит вызывающему). Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1); без аллокаций.
- **Source:** —
- **Since:** build 11300839

## `dota::belief::BestIntent`

```cpp
constexpr Intent BestIntent(const IntentScores &s) noexcept {
```

- **What:** What: индекс argmax (ничья — меньший enum: Unknown бьёт ничью,
- **Low-level:** Low-level: линейный проход, ни во что не lowers.
- **Cost:** Cost: O(намерений); без аллокаций.
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(намерений); без аллокаций.
- **Source:** —
- **Since:** build 11300839

## `dota::belief::IntentFilter::Has`

```cpp
constexpr bool Has() const noexcept { return has_; }
```

- **What:** What: есть ли хоть одно обновление.
- **Low-level:** Low-level: чтение флага, ни во что не lowers.
- **Cost:** Cost: нет.
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** build 11300839

## `dota::belief::IntentFilter::Update`

```cpp
constexpr void Update(const IntentScores &obs, float alpha) noexcept {
```

- **What:** What: подмешать новое наблюдение (alpha — вес нового, 0..1 с зажимом).
- **Low-level:** Low-level: взвешенная сумма массивов, ни во что не lowers.
- **Cost:** Cost: O(намерений); без аллокаций.
- **Thread:** Thread: owning thread. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(намерений); без аллокаций.
- **Source:** —
- **Since:** build 11300839

## `dota::belief::IntentFilter::Scores`

```cpp
IntentScores Scores() const noexcept { return cur_; }
```

- **What:** What: текущее сглаженное распределение (пусто — все нули).
- **Low-level:** Low-level: чтение полей, ни во что не lowers.
- **Cost:** Cost: копия 6 чисел.
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** копия 6 чисел.
- **Source:** —
- **Since:** build 11300839

## `dota::belief::IntentFilter::Best`

```cpp
Intent Best() const noexcept { return BestIntent(cur_); }
```

- **What:** What: лидирующее намерение сглаженной истории.
- **Low-level:** Low-level: BestIntent над cur_, ни во что не lowers.
- **Cost:** Cost: O(намерений); без аллокаций.
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(намерений); без аллокаций.
- **Source:** —
- **Since:** build 11300839

## `dota::belief::IntentFilter::Margin`

```cpp
float Margin() const noexcept {
```

- **What:** What: отрыв лидера от второго (мера уверенности модели, I-14:
- **Low-level:** Low-level: один проход, ни во что не lowers.
- **Cost:** Cost: O(намерений); без аллокаций.
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(намерений); без аллокаций.
- **Source:** —
- **Since:** build 11300839

## `dota::belief::IntentFilter::Clear`

```cpp
constexpr void Clear() noexcept {
```

- **What:** What: сбросить историю (матч/герой сменился).
- **Low-level:** Low-level: сброс флага и массива, ни во что не lowers.
- **Cost:** Cost: нет.
- **Thread:** Thread: owning thread. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** build 11300839

## `dota::belief::UnknownTimer`

```cpp
inline PredictedTimer UnknownTimer() noexcept {
```

- **What:** What: неизвестный таймер одной строкой (нет наблюдений).
- **Low-level:** Low-level: конструкт значения, ни во что не lowers.
- **Cost:** Cost: нет.
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** build 11300839

## `dota::belief::CooldownBelief::Has`

```cpp
constexpr bool Has() const noexcept { return has_; }
```

- **What:** What: есть ли наблюдённый каст.
- **Low-level:** Low-level: чтение флага, ни во что не lowers.
- **Cost:** Cost: нет.
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** build 11300839

## `dota::belief::CooldownBelief::ObserveCast`

```cpp
constexpr void ObserveCast(float now, Duration cd_total) noexcept {
```

- **What:** What: записать видимый каст (момент + полный откат из спец-значений).
- **Low-level:** Low-level: запись полей, ни во что не lowers.
- **Cost:** Cost: нет.
- **Thread:** Thread: owning thread. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** build 11300839

## `dota::belief::CooldownBelief::Predict`

```cpp
PredictedTimer Predict(float now) const noexcept {
```

- **What:** What: предсказать остаток отката (I-30): остаток > 0 — не готова
- **Low-level:** Low-level: арифметика, ни во что не lowers.
- **Cost:** Cost: O(1); без аллокаций.
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1); без аллокаций.
- **Source:** —
- **Since:** build 11300839

## `dota::belief::CooldownBelief::Clear`

```cpp
constexpr void Clear() noexcept { has_ = false; }
```

- **What:** What: сбросить убеждение (способность изучена заново/герой сменился).
- **Low-level:** Low-level: сброс флага, ни во что не lowers.
- **Cost:** Cost: нет.
- **Thread:** Thread: owning thread. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** build 11300839

## `dota::belief::RespawnBelief::Has`

```cpp
constexpr bool Has() const noexcept { return has_; }
```

- **What:** What: есть ли наблюдённая смерть.
- **Low-level:** Low-level: чтение флага, ни во что не lowers.
- **Cost:** Cost: нет.
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** build 11300839

## `dota::belief::RespawnBelief::ObserveDeath`

```cpp
constexpr void ObserveDeath(float now, Duration respawn_len) noexcept {
```

- **What:** What: записать видимую смерть (момент + длительность возрождения).
- **Low-level:** Low-level: запись полей, ни во что не lowers.
- **Cost:** Cost: нет.
- **Thread:** Thread: owning thread. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** build 11300839

## `dota::belief::RespawnBelief::Predict`

```cpp
PredictedTimer Predict(float now) const noexcept {
```

- **What:** What: предсказать остаток возрождения (I-30): остаток > 0 — мёртв
- **Low-level:** Low-level: арифметика, ни во что не lowers.
- **Cost:** Cost: O(1); без аллокаций.
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1); без аллокаций.
- **Source:** —
- **Since:** build 11300839

## `dota::belief::RespawnBelief::Clear`

```cpp
constexpr void Clear() noexcept { has_ = false; }
```

- **What:** What: сбросить убеждение (ошибка наблюдения/герой выкуплен).
- **Low-level:** Low-level: сброс флага, ни во что не lowers.
- **Cost:** Cost: нет.
- **Thread:** Thread: owning thread. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** build 11300839

## `dota::belief::EventTimer::Has`

```cpp
constexpr bool Has() const noexcept { return has_; }
```

- **What:** What: есть ли наблюдённое событие.
- **Low-level:** Low-level: чтение флага, ни во что не lowers.
- **Cost:** Cost: нет.
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** build 11300839

## `dota::belief::EventTimer::SetPeriod`

```cpp
constexpr void SetPeriod(Duration period) noexcept {
```

- **What:** What: задать период спавна (типизированный; <= 0 — «период неизвестен»).
- **Low-level:** Low-level: запись поля, ни во что не lowers.
- **Cost:** Cost: нет.
- **Thread:** Thread: owning thread. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** build 11300839

## `dota::belief::EventTimer::ObserveEvent`

```cpp
constexpr void ObserveEvent(float now) noexcept {
```

- **What:** What: записать наблюдённое событие (забор руны, падение Рошана).
- **Low-level:** Low-level: запись полей, ни во что не lowers.
- **Cost:** Cost: нет.
- **Thread:** Thread: owning thread. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** build 11300839

## `dota::belief::EventTimer::Predict`

```cpp
PredictedTimer Predict(float now) const noexcept {
```

- **What:** What: предсказать время до следующего события (I-30): остаток > 0 —
- **Low-level:** Low-level: арифметика, ни во что не lowers.
- **Cost:** Cost: O(1); без аллокаций.
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1); без аллокаций.
- **Source:** —
- **Since:** build 11300839

## `dota::belief::EventTimer::Clear`

```cpp
constexpr void Clear() noexcept { has_ = false; }
```

- **What:** What: сбросить таймер (событие больше не отслеживается).
- **Low-level:** Low-level: сброс флага, ни во что не lowers.
- **Cost:** Cost: нет.
- **Thread:** Thread: owning thread. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** build 11300839

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../paradigms.md) · [изменения](CHANGES.md). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).