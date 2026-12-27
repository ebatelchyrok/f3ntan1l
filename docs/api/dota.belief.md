# API: `sdk/include/dota/belief.hpp`

## `dota::belief::Hash`

```cpp
inline constexpr uint32_t kModelGhost = Hash();
```

- **What:** provenance-метка оценок убеждений (та же роль, что predict::kModelLinear).
- **Low-level:** константа dota::Hash("belief.ghost"), ни во что не lowers.
- **Cost:** нет.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** —

## `dota::belief::Hash`

```cpp
inline constexpr uint32_t kModelIntent = Hash();
```

- **What:** provenance-метка намерений (источник смеси правил, не трекинга).
- **Low-level:** константа dota::Hash("belief.intent"), ни во что не lowers.
- **Cost:** нет.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** —

## `dota::belief::Hash`

```cpp
inline constexpr uint32_t kModelTimer = Hash();
```

- **What:** provenance-метка предсказанных таймеров (наблюдение + период).
- **Low-level:** константа dota::Hash("belief.timer"), ни во что не lowers.
- **Cost:** нет.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** —

## `dota::belief::Ghost::Has`

```cpp
constexpr bool Has() const noexcept { return has_; }
```

- **What:** есть ли хоть одно наблюдение.
- **Low-level:** чтение флага, ни во что не lowers.
- **Cost:** нет.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** —

## `dota::belief::Ghost::Age`

```cpp
constexpr Duration Age(float now) const noexcept {
```

- **What:** возраст убеждения в секундах (0 без наблюдений и при сбросе часов).
- **Low-level:** вычитание + max, ни во что не lowers.
- **Cost:** регистры; без аллокаций.
- **Thread:** any.
- **Unit:** Duration (тип возврата)
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — регистры; без аллокаций.
- **Source:** —
- **Since:** —

## `dota::belief::Ghost::Observe`

```cpp
constexpr void Observe(const T &v, float now, float conf) noexcept {
```

- **What:** записать наблюдение скаляра (виден: позиция/состояние + доверие).
- **Low-level:** запись полей, ни во что не lowers.
- **Cost:** одна копия T; без аллокаций.
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — одна копия T; без аллокаций.
- **Source:** —
- **Since:** —

## `dota::belief::Ghost::Clear`

```cpp
constexpr void Clear() noexcept { has_ = false; }
```

- **What:** сбросить убеждение (юнит подтверждён мёртвым/нерелевантным).
- **Low-level:** сброс флага, ни во что не lowers.
- **Cost:** нет.
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** —

## `dota::belief::GhostInterval`

```cpp
template <typename T> requires ScalarBelief<T> inline ScalarWindow<T> GhostInterval(const Ghost<T> &g, float now, T tol, T grow_per_sec) noexcept {
```

- **What:** окно скалярного убеждения [v - hw, v + hw] (I-06), где hw = tol + grow_per_sec × возраст; без наблюдений окно — точка T{}.
- **Low-level:** арифметика T + возраст, ни во что не lowers.
- **Cost:** O(1); без аллокаций.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1); без аллокаций.
- **Source:** —
- **Since:** —

## `dota::belief::GhostSample`

```cpp
template <typename T> requires ScalarBelief<T> inline T GhostSample(const Ghost<T> &g, fn::Pcg32 &rng, float now, T tol, T grow_per_sec) noexcept {
```

- **What:** равномерная выборка скаляра из окна (I-12: Sample для ветвей).
- **Low-level:** GhostInterval + fn::Pcg32, ни во что не lowers.
- **Cost:** O(1); без аллокаций.
- **Thread:** any (генератор принадлежит вызывающему).
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1); без аллокаций.
- **Source:** —
- **Since:** —

## `dota::belief::BestIntent`

```cpp
constexpr Intent BestIntent(const IntentScores &s) noexcept {
```

- **What:** индекс argmax (ничья — меньший enum: Unknown бьёт ничью, слабые улики не превращаются в действие).
- **Low-level:** линейный проход, ни во что не lowers.
- **Cost:** O(намерений); без аллокаций.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(намерений); без аллокаций.
- **Source:** —
- **Since:** —

## `dota::belief::IntentFilter::Has`

```cpp
constexpr bool Has() const noexcept { return has_; }
```

- **What:** есть ли хоть одно обновление.
- **Low-level:** чтение флага, ни во что не lowers.
- **Cost:** нет.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** —

## `dota::belief::IntentFilter::Update`

```cpp
constexpr void Update(const IntentScores &obs, float alpha) noexcept {
```

- **What:** подмешать новое наблюдение (alpha — вес нового, 0..1 с зажимом).
- **Low-level:** взвешенная сумма массивов, ни во что не lowers.
- **Cost:** O(намерений); без аллокаций.
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(намерений); без аллокаций.
- **Source:** —
- **Since:** —

## `dota::belief::IntentFilter::Scores`

```cpp
IntentScores Scores() const noexcept { return cur_; }
```

- **What:** текущее сглаженное распределение (пусто — все нули).
- **Low-level:** чтение полей, ни во что не lowers.
- **Cost:** копия 6 чисел.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** копия 6 чисел.
- **Source:** —
- **Since:** —

## `dota::belief::IntentFilter::Best`

```cpp
Intent Best() const noexcept { return BestIntent(cur_); }
```

- **What:** лидирующее намерение сглаженной истории.
- **Low-level:** BestIntent над cur_, ни во что не lowers.
- **Cost:** O(намерений); без аллокаций.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(намерений); без аллокаций.
- **Source:** —
- **Since:** —

## `dota::belief::IntentFilter::Margin`

```cpp
float Margin() const noexcept {
```

- **What:** отрыв лидера от второго (мера уверенности модели, I-14: доля эксплуатации растёт с уверенностью).
- **Low-level:** один проход, ни во что не lowers.
- **Cost:** O(намерений); без аллокаций.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(намерений); без аллокаций.
- **Source:** —
- **Since:** —

## `dota::belief::IntentFilter::Clear`

```cpp
constexpr void Clear() noexcept {
```

- **What:** сбросить историю (матч/герой сменился).
- **Low-level:** сброс флага и массива, ни во что не lowers.
- **Cost:** нет.
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** —

## `dota::belief::UnknownTimer`

```cpp
inline PredictedTimer UnknownTimer() noexcept {
```

- **What:** неизвестный таймер одной строкой (нет наблюдений).
- **Low-level:** конструкт значения, ни во что не lowers.
- **Cost:** нет.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** —

## `dota::belief::CooldownBelief::Has`

```cpp
constexpr bool Has() const noexcept { return has_; }
```

- **What:** есть ли наблюдённый каст.
- **Low-level:** чтение флага, ни во что не lowers.
- **Cost:** нет.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** —

## `dota::belief::CooldownBelief::ObserveCast`

```cpp
constexpr void ObserveCast(float now, Duration cd_total) noexcept {
```

- **What:** записать видимый каст (момент + полный откат из спец-значений).
- **Low-level:** запись полей, ни во что не lowers.
- **Cost:** нет.
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** —

## `dota::belief::CooldownBelief::Predict`

```cpp
PredictedTimer Predict(float now) const noexcept {
```

- **What:** предсказать остаток отката (I-30): остаток > 0 — не готова (ready 0, окно-точка), иначе готова (ready 1, остаток 0).
- **Low-level:** арифметика, ни во что не lowers.
- **Cost:** O(1); без аллокаций.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1); без аллокаций.
- **Source:** —
- **Since:** —

## `dota::belief::CooldownBelief::Clear`

```cpp
constexpr void Clear() noexcept { has_ = false; }
```

- **What:** сбросить убеждение (способность изучена заново/герой сменился).
- **Low-level:** сброс флага, ни во что не lowers.
- **Cost:** нет.
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** —

## `dota::belief::RespawnBelief::Has`

```cpp
constexpr bool Has() const noexcept { return has_; }
```

- **What:** есть ли наблюдённая смерть.
- **Low-level:** чтение флага, ни во что не lowers.
- **Cost:** нет.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** —

## `dota::belief::RespawnBelief::ObserveDeath`

```cpp
constexpr void ObserveDeath(float now, Duration respawn_len) noexcept {
```

- **What:** записать видимую смерть (момент + длительность возрождения).
- **Low-level:** запись полей, ни во что не lowers.
- **Cost:** нет.
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** —

## `dota::belief::RespawnBelief::Predict`

```cpp
PredictedTimer Predict(float now) const noexcept {
```

- **What:** предсказать остаток возрождения (I-30): остаток > 0 — мёртв (ready 0 = ещё не жив), иначе жив (ready 1, остаток 0).
- **Low-level:** арифметика, ни во что не lowers.
- **Cost:** O(1); без аллокаций.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1); без аллокаций.
- **Source:** —
- **Since:** —

## `dota::belief::RespawnBelief::Clear`

```cpp
constexpr void Clear() noexcept { has_ = false; }
```

- **What:** сбросить убеждение (ошибка наблюдения/герой выкуплен).
- **Low-level:** сброс флага, ни во что не lowers.
- **Cost:** нет.
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** —

## `dota::belief::EventTimer::Has`

```cpp
constexpr bool Has() const noexcept { return has_; }
```

- **What:** есть ли наблюдённое событие.
- **Low-level:** чтение флага, ни во что не lowers.
- **Cost:** нет.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** —

## `dota::belief::EventTimer::SetPeriod`

```cpp
constexpr void SetPeriod(Duration period) noexcept {
```

- **What:** задать период спавна (типизированный; <= 0 — «период неизвестен»).
- **Low-level:** запись поля, ни во что не lowers.
- **Cost:** нет.
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** —

## `dota::belief::EventTimer::ObserveEvent`

```cpp
constexpr void ObserveEvent(float now) noexcept {
```

- **What:** записать наблюдённое событие (забор руны, падение Рошана).
- **Low-level:** запись полей, ни во что не lowers.
- **Cost:** нет.
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** —

## `dota::belief::EventTimer::Predict`

```cpp
PredictedTimer Predict(float now) const noexcept {
```

- **What:** предсказать время до следующего события (I-30): остаток > 0 — ждём (ready 0), иначе событие должно было случиться (ready 1).
- **Low-level:** арифметика, ни во что не lowers.
- **Cost:** O(1); без аллокаций.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1); без аллокаций.
- **Source:** —
- **Since:** —

## `dota::belief::EventTimer::Clear`

```cpp
constexpr void Clear() noexcept { has_ = false; }
```

- **What:** сбросить таймер (событие больше не отслеживается).
- **Low-level:** сброс флага, ни во что не lowers.
- **Cost:** нет.
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** —

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../choose-style.md) · [изменения](CHANGES.md). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).