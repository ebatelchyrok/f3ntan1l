# API: `sdk/include/dota/user_panel.hpp`

## `dota::user::SafeStr`

```cpp
constexpr std::string_view SafeStr(const char *s) noexcept {
```

- **What:** nullptr-безопасная строка для прямой вставки в StrBuf (конструирование string_view из nullptr — UB, прячем за хелпером).
- **Low-level:** тернарник, без вербов хоста.
- **Cost:** ноль.
- **Thread:** любой поток, любая фаза тика.
- **Unit:** —
- **Thread level:** Any
- **Phase:** любой поток, любая фаза тика.
- **Price:** ноль.
- **Source:** —
- **Since:** —

## `dota::user::AppendJsonStr`

```cpp
template <size_t N> void AppendJsonStr(::fn::StrBuf<N> &out, std::string_view v) noexcept {
```

- **What:** JSON-строка с экранированием: имя из манифеста может содержать кавычку, неэкранированная вставка ломает JSON или подделывает поля.
- **Low-level:** посимвольный проход, без вербов хоста.
- **Cost:** O(байты), без аллокаций.
- **Thread:** любой поток, любая фаза тика.
- **Unit:** —
- **Thread level:** Any
- **Phase:** любой поток, любая фаза тика.
- **Price:** Cheap — O(байты), без аллокаций.
- **Source:** —
- **Since:** —

## `dota::user::CapKey`

```cpp
constexpr std::string_view CapKey(uint64_t cap) noexcept {
```

- **What:** ключ локализации одного права для файлов перевода пакета (U-24).
- **Low-level:** чистый switch по биту права, без вербов хоста.
- **Cost:** нет аллокаций, нет блокировок.
- **Thread:** любой поток, любая фаза тика.
- **Unit:** —
- **Thread level:** Any
- **Phase:** любой поток, любая фаза тика.
- **Price:** Cheap — нет аллокаций, нет блокировок.
- **Source:** —
- **Since:** —

## `dota::user::CapText`

```cpp
constexpr std::string_view CapText(uint64_t cap, Lang lang) noexcept {
```

- **What:** что право значит простыми словами (карточка U-16, kCapOrders: «может отдавать приказы вашему герою»).
- **Low-level:** чистый switch, без вербов хоста.
- **Cost:** нет аллокаций, нет блокировок.
- **Thread:** любой поток, любая фаза тика.
- **Unit:** —
- **Thread level:** Any
- **Phase:** любой поток, любая фаза тика.
- **Price:** Cheap — нет аллокаций, нет блокировок.
- **Source:** —
- **Since:** —

## `dota::user::TrustKey`

```cpp
constexpr std::string_view TrustKey(TrustLevel t) noexcept {
```

- **What:** ключ локализации уровня доверия.
- **Low-level:** чистый switch, без вербов хоста.
- **Cost:** нет аллокаций, нет блокировок.
- **Thread:** любой поток, любая фаза тика.
- **Unit:** —
- **Thread level:** Any
- **Phase:** любой поток, любая фаза тика.
- **Price:** Cheap — нет аллокаций, нет блокировок.
- **Source:** —
- **Since:** —

## `dota::user::TrustText`

```cpp
constexpr std::string_view TrustText(TrustLevel t, Lang lang) noexcept {
```

- **What:** уровень доверия простыми словами (подпись/хеш, K-18).
- **Low-level:** чистый switch, без вербов хоста.
- **Cost:** нет аллокаций, нет блокировок.
- **Thread:** любой поток, любая фаза тика.
- **Unit:** —
- **Thread level:** Any
- **Phase:** любой поток, любая фаза тика.
- **Price:** Cheap — нет аллокаций, нет блокировок.
- **Source:** —
- **Since:** —

## `dota::user::RowFor`

```cpp
constexpr CapRow RowFor(uint64_t cap, uint64_t required, uint64_t optional, uint64_t granted) noexcept {
```

- **What:** строка карточки для одного бита права.
- **Low-level:** битовые маски манифеста, без вербов хоста.
- **Cost:** нет аллокаций, нет блокировок.
- **Thread:** любой поток, любая фаза тика.
- **Unit:** —
- **Thread level:** Any
- **Phase:** любой поток, любая фаза тика.
- **Price:** Cheap — нет аллокаций, нет блокировок.
- **Source:** —
- **Since:** —

## `dota::user::DecideCard`

```cpp
constexpr CardVerdict DecideCard(uint64_t required, uint64_t optional, uint64_t granted) noexcept {
```

- **What:** решение по карточке (U-16): отказ в необязательном праве — сокращённый режим, отказ в обязательном — плагин не грузится с понятным текстом. Инвариант optional ⊆ required держит CheckManifest.
- **Low-level:** битовые маски, без вербов хоста.
- **Cost:** нет аллокаций, нет блокировок.
- **Thread:** любой поток, любая фаза тика.
- **Unit:** —
- **Thread level:** Any
- **Phase:** любой поток, любая фаза тика.
- **Price:** Cheap — нет аллокаций, нет блокировок.
- **Source:** —
- **Since:** —

## `dota::user::CheckCompat`

```cpp
constexpr Compat CheckCompat(uint32_t host_version, uint32_t plugin_version) noexcept {
```

- **What:** совместимость плагина с хостом (V-17: считается автоматически, не со слов автора). Чужой мажор — отказ с командой миграции; погрупповой гейт по abi_requires остаётся в загрузчике (DecideTableLoad).
- **Low-level:** AbiMajor обеих версий, без вербов хоста.
- **Cost:** нет аллокаций, нет блокировок.
- **Thread:** любой поток, любая фаза тика.
- **Unit:** —
- **Thread level:** Any
- **Phase:** любой поток, любая фаза тика.
- **Price:** Cheap — нет аллокаций, нет блокировок.
- **Source:** —
- **Since:** —

## `dota::user::CheckCompat`

```cpp
inline Compat CheckCompat(uint32_t host_version, uint32_t plugin_version, std::string_view abi_requires) noexcept {
```

- **What:** совместимость с учётом манифеста abi_requires: тот же мажор, но группа новее хоста (например "Net>=29.1") — host_ok=false, как у загрузчика (DecideTableLoad); пустое поле — legacy, грузится тот же мажор.
- **Low-level:** CheckRequires по индекс-группе ABI, без вербов хоста.
- **Cost:** разбор короткой строки, без аллокаций.
- **Thread:** любой поток, любая фаза тика.
- **Unit:** —
- **Thread level:** Any
- **Phase:** любой поток, любая фаза тика.
- **Price:** Cheap — разбор короткой строки, без аллокаций.
- **Source:** —
- **Since:** —

## `dota::user::StateKey`

```cpp
constexpr std::string_view StateKey(PluginState s) noexcept {
```

- **What:** ключ локализации состояния плагина (U-24).
- **Low-level:** чистый switch, без вербов хоста.
- **Cost:** нет аллокаций, нет блокировок.
- **Thread:** любой поток, любая фаза тика.
- **Unit:** —
- **Thread level:** Any
- **Phase:** любой поток, любая фаза тика.
- **Price:** Cheap — нет аллокаций, нет блокировок.
- **Source:** —
- **Since:** —

## `dota::user::StateName`

```cpp
constexpr std::string_view StateName(PluginState s) noexcept {
```

- **What:** короткое имя состояния для JSON панели (рядом с флагом observe).
- **Low-level:** чистый switch, без вербов хоста.
- **Cost:** нет аллокаций, нет блокировок.
- **Thread:** любой поток, любая фаза тика.
- **Unit:** —
- **Thread level:** Any
- **Phase:** любой поток, любая фаза тика.
- **Price:** Cheap — нет аллокаций, нет блокировок.
- **Source:** —
- **Since:** —

## `dota::user::IsObserved`

```cpp
constexpr bool IsObserved(const PluginRow &r) noexcept {
```

- **What:** единый предикат/сеттер Observe (M-20): state и флаг не расходятся — JSON и `f3n ps` смотрят через IsObserved, включают через NoteObserve.
- **Low-level:** два поля, без вербов хоста.
- **Cost:** ноль.
- **Thread:** любой поток, любая фаза тика.
- **Unit:** —
- **Thread level:** Any
- **Phase:** любой поток, любая фаза тика.
- **Price:** ноль.
- **Source:** —
- **Since:** —

## `dota::user::NoteObserve`

```cpp
inline void NoteObserve(PluginRow &r, bool on) noexcept {
```

- **What:** включить/выключить Observe одним вызовом (держит state и флаг в согласии; выключение Observed возвращает Running, чужие состояния не трогает).
- **Low-level:** два поля, без вербов хоста.
- **Cost:** ноль.
- **Thread:** любой поток, любая фаза тика.
- **Unit:** —
- **Thread level:** Any
- **Phase:** любой поток, любая фаза тика.
- **Price:** ноль.
- **Source:** —
- **Since:** —

## `dota::user::FindRow`

```cpp
inline PluginRow *FindRow(PanelSnapshot &s, uint32_t id) noexcept {
```

- **What:** найти строку по id плагина (для счётчиков перебиваний).
- **Low-level:** линейный поиск по ≤16 строкам, без вербов хоста.
- **Cost:** O(16), без аллокаций.
- **Thread:** любой поток, любая фаза тика.
- **Unit:** —
- **Thread level:** Any
- **Phase:** любой поток, любая фаза тика.
- **Price:** Cheap — O(16), без аллокаций.
- **Source:** —
- **Since:** —

## `dota::user::UpdateRow`

```cpp
inline void UpdateRow(PanelSnapshot &s, const PluginRow &row) noexcept {
```

- **What:** добавить или заменить строку плагина (по id).
- **Low-level:** линейный поиск + копия, без вербов хоста.
- **Cost:** O(16), без аллокаций.
- **Thread:** игровой поток.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — O(16), без аллокаций.
- **Source:** —
- **Since:** —

## `dota::user::ApplyConflict`

```cpp
inline void ApplyConflict(PanelSnapshot &s, const order_pipe::Conflict &c) noexcept {
```

- **What:** записать бой из арбитража в панель (U-19): журнал + счётчики «кто кого перебил» (решение Q: смена приоритета/выключение — из панели).
- **Low-level:** кольцо конфликтов + счётчики строк, без вербов хоста.
- **Cost:** O(16), без аллокаций.
- **Thread:** игровой поток, фаза Commit.
- **Unit:** —
- **Thread level:** Game
- **Phase:** игровой поток, фаза Commit.
- **Price:** Cheap — O(16), без аллокаций.
- **Source:** —
- **Since:** —

## `dota::user::ConflictKey`

```cpp
constexpr std::string_view ConflictKey() noexcept { return ; }
```

- **What:** ключ локализации строки конфликта (U-24, B4-7).
- **Low-level:** константа, без вербов хоста.
- **Cost:** ноль.
- **Thread:** любой поток, любая фаза тика.
- **Unit:** —
- **Thread level:** Any
- **Phase:** любой поток, любая фаза тика.
- **Price:** ноль.
- **Source:** —
- **Since:** —

## `dota::user::ConflictLine`

```cpp
template <size_t N> void ConflictLine(const order_pipe::Conflict &c, const char *winner_name, const char *loser_name, ::fn::StrBuf<N> &out, Lang lang = Lang::En) noexcept {
```

- **What:** строка конфликта человеческим языком (U-18: «кто кого перебивает и по какому приоритету»). Имена — статические строки вызывающего.
- **Low-level:** StrBuf-конкатенация, без вербов хоста.
- **Cost:** без аллокаций (вместимость буфера вызывающего).
- **Thread:** любой поток, любая фаза тика.
- **Unit:** —
- **Thread level:** Any
- **Phase:** любой поток, любая фаза тика.
- **Price:** Cheap — без аллокаций (вместимость буфера вызывающего).
- **Source:** —
- **Since:** —

## `dota::user::RenderJson`

```cpp
template <size_t N> void RenderJson(const PanelSnapshot &s, ::fn::StrBuf<N> &out) noexcept {
```

- **What:** снимок панели в JSON (тест данных панели, U-18/U-19). Строки экранируются (AppendJsonStr), состояние плагина — полем "state".
- **Low-level:** StrBuf-конкатенация, без вербов хоста.
- **Cost:** без аллокаций (вместимость буфера вызывающего).
- **Thread:** любой поток, любая фаза тика.
- **Unit:** —
- **Thread level:** Any
- **Phase:** любой поток, любая фаза тика.
- **Price:** Cheap — без аллокаций (вместимость буфера вызывающего).
- **Source:** —
- **Since:** —

## `dota::user::ModeKey`

```cpp
constexpr std::string_view ModeKey(ControlMode m) noexcept {
```

- **What:** ключ локализации режима управления.
- **Low-level:** чистый switch, без вербов хоста.
- **Cost:** нет аллокаций, нет блокировок.
- **Thread:** любой поток, любая фаза тика.
- **Unit:** —
- **Thread level:** Any
- **Phase:** любой поток, любая фаза тика.
- **Price:** Cheap — нет аллокаций, нет блокировок.
- **Source:** —
- **Since:** —

## `dota::user::EngageGlobal`

```cpp
inline void EngageGlobal(KillSwitch &k) noexcept { k.global_halt = true; }
```

- **What:** включить глобальный выключатель приказов.
- **Low-level:** флаг, без вербов хоста.
- **Cost:** ноль.
- **Thread:** игровой поток.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** ноль.
- **Source:** —
- **Since:** —

## `dota::user::ReleaseGlobal`

```cpp
inline void ReleaseGlobal(KillSwitch &k) noexcept { k.global_halt = false; }
```

- **What:** снять глобальный выключатель приказов.
- **Low-level:** флаг, без вербов хоста.
- **Cost:** ноль.
- **Thread:** игровой поток.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** ноль.
- **Source:** —
- **Since:** —

## `dota::user::HaltPlugin`

```cpp
inline bool HaltPlugin(KillSwitch &k, uint32_t id) noexcept {
```

- **What:** выключить приказы одного плагина (id < kMaxPanelPlugins). Возвращает false, если выключатель не защёлкнулся (чужой id).
- **Low-level:** флаг, без вербов хоста.
- **Cost:** ноль.
- **Thread:** игровой поток.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** ноль.
- **Source:** —
- **Since:** —

## `dota::user::UnhaltPlugin`

```cpp
inline bool UnhaltPlugin(KillSwitch &k, uint32_t id) noexcept {
```

- **What:** вернуть приказы одного плагина. Возвращает false при чужом id.
- **Low-level:** флаг, без вербов хоста.
- **Cost:** ноль.
- **Thread:** игровой поток.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** ноль.
- **Source:** —
- **Since:** —

## `dota::user::ControlModeOf`

```cpp
constexpr ControlMode ControlModeOf(const KillSwitch &k) noexcept {
```

- **What:** режим панели из выключателей (связывает ControlMode с KillSwitch: safe mode и глобальный стоп видны как режимы, точечный стоп — флагом).
- **Low-level:** чтение флагов, без вербов хоста.
- **Cost:** ноль.
- **Thread:** любой поток, любая фаза тика.
- **Unit:** —
- **Thread level:** Any
- **Phase:** любой поток, любая фаза тика.
- **Price:** ноль.
- **Source:** —
- **Since:** —

## `dota::user::IsBlocked`

```cpp
inline bool IsBlocked(const KillSwitch &k, uint32_t id) noexcept {
```

- **What:** заблокированы ли приказы плагина (глобально/точечно/safe mode).
- **Low-level:** чтение флагов, без вербов хоста.
- **Cost:** ноль.
- **Thread:** любой поток, любая фаза тика.
- **Unit:** —
- **Thread level:** Any
- **Phase:** любой поток, любая фаза тика.
- **Price:** ноль.
- **Source:** —
- **Since:** —

## `dota::user::FromFault`

```cpp
inline SafeFailure FromFault(const char *plugin, const ::fn::Fault &f) noexcept {
```

- **What:** собрать карточку сбоя из Fault (стек и файл намеренно не копируем).
- **Low-level:** два поля Fault, без вербов хоста.
- **Cost:** нет аллокаций, нет блокировок.
- **Thread:** любой поток, любая фаза тика.
- **Unit:** —
- **Thread level:** Any
- **Phase:** любой поток, любая фаза тика.
- **Price:** Cheap — нет аллокаций, нет блокировок.
- **Source:** —
- **Since:** —

## `dota::user::FailureKey`

```cpp
constexpr std::string_view FailureKey() noexcept { return ; }
```

- **What:** ключ локализации карточки сбоя (U-24, B4-7).
- **Low-level:** константа, без вербов хоста.
- **Cost:** ноль.
- **Thread:** любой поток, любая фаза тика.
- **Unit:** —
- **Thread level:** Any
- **Phase:** любой поток, любая фаза тика.
- **Price:** ноль.
- **Source:** —
- **Since:** —

## `dota::user::FailureLine`

```cpp
template <size_t N> void FailureLine(const SafeFailure &s, ::fn::StrBuf<N> &out, Lang lang = Lang::En) noexcept {
```

- **What:** короткий текст сбоя в буфер («плагин выключен: причина») с доступными действиями из лестницы восстановления.
- **Low-level:** StrBuf-конкатенация, без вербов хоста.
- **Cost:** без аллокаций (вместимость буфера вызывающего).
- **Thread:** любой поток, любая фаза тика.
- **Unit:** —
- **Thread level:** Any
- **Phase:** любой поток, любая фаза тика.
- **Price:** Cheap — без аллокаций (вместимость буфера вызывающего).
- **Source:** —
- **Since:** —

## `dota::user::CmpVersions`

```cpp
constexpr int CmpVersions(::fn::ManifestVersion a, ::fn::ManifestVersion b) noexcept {
```

- **What:** сравнение версий манифеста (major.minor.patch, покомпонентно).
- **Low-level:** три сравнения, без вербов хоста.
- **Cost:** ноль.
- **Thread:** любой поток, любая фаза тика.
- **Unit:** —
- **Thread level:** Any
- **Phase:** любой поток, любая фаза тика.
- **Price:** ноль.
- **Source:** —
- **Since:** —

## `dota::user::NeedsUpdate`

```cpp
constexpr bool NeedsUpdate(::fn::ManifestVersion cur, ::fn::ManifestVersion avail) noexcept {
```

- **What:** есть ли обновление новее текущей версии.
- **Low-level:** CmpVersions, без вербов хоста.
- **Cost:** ноль.
- **Thread:** любой поток, любая фаза тика.
- **Unit:** —
- **Thread level:** Any
- **Phase:** любой поток, любая фаза тика.
- **Price:** ноль.
- **Source:** —
- **Since:** —

## `dota::user::UpdateKey`

```cpp
constexpr std::string_view UpdateKey() noexcept { return ; }
```

- **What:** ключ локализации строки обновления (U-24, B4-7).
- **Low-level:** константа, без вербов хоста.
- **Cost:** ноль.
- **Thread:** любой поток, любая фаза тика.
- **Unit:** —
- **Thread level:** Any
- **Phase:** любой поток, любая фаза тика.
- **Price:** ноль.
- **Source:** —
- **Since:** —

## `dota::user::UpdateLine`

```cpp
template <size_t N> void UpdateLine(const UpdateOffer &u, ::fn::StrBuf<N> &out, Lang lang = Lang::En) noexcept {
```

- **What:** строка обновления в буфер («плагин: a.b.c → x.y.z») с ключом списка изменений и версией отката, когда они заданы.
- **Low-level:** StrBuf-конкатенация, без вербов хоста.
- **Cost:** без аллокаций (вместимость буфера вызывающего).
- **Thread:** любой поток, любая фаза тика.
- **Unit:** —
- **Thread level:** Any
- **Phase:** любой поток, любая фаза тика.
- **Price:** Cheap — без аллокаций (вместимость буфера вызывающего).
- **Source:** —
- **Since:** —

## `dota::user::SetReportVersions`

```cpp
inline void SetReportVersions(ProblemReport &r, uint32_t host_version, ::fn::ManifestVersion plugin_version) noexcept {
```

- **What:** зафиксировать версии хоста и плагина в отчёте.
- **Low-level:** копия полей, без вербов хоста.
- **Cost:** ноль.
- **Thread:** любой поток.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** ноль.
- **Source:** —
- **Since:** —

## `dota::user::SetReportFault`

```cpp
inline void SetReportFault(ProblemReport &r, const char *plugin, const ::fn::Fault &f) noexcept {
```

- **What:** указать плагин и сбой отчёта.
- **Low-level:** копия полей, без вербов хоста.
- **Cost:** нет аллокаций, нет блокировок.
- **Thread:** любой поток.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — нет аллокаций, нет блокировок.
- **Source:** —
- **Since:** —

## `dota::user::IncludeMatchRecording`

```cpp
inline void IncludeMatchRecording(ProblemReport &r) noexcept {
```

- **What:** явно приложить запись матча (по умолчанию её нет и она остаётся на диске пользователя, U-22). Единственный путь включить матч в пакет.
- **Low-level:** флаг, без вербов хоста.
- **Cost:** ноль.
- **Thread:** любой поток.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** ноль.
- **Source:** —
- **Since:** —

## `dota::user::ConfirmReport`

```cpp
inline void ConfirmReport(ProblemReport &r) noexcept { r.confirmed = true; }
```

- **What:** пользователь просмотрел Preview и согласился (без этого пакет никуда не уходит, U-26). Единственный путь подтвердить отправку.
- **Low-level:** флаг, без вербов хоста.
- **Cost:** ноль.
- **Thread:** любой поток.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** ноль.
- **Source:** —
- **Since:** —

## `dota::user::ReportKey`

```cpp
constexpr std::string_view ReportKey() noexcept { return ; }
```

- **What:** ключ локализации просмотра отчёта (U-24, B4-7).
- **Low-level:** константа, без вербов хоста.
- **Cost:** ноль.
- **Thread:** любой поток.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** ноль.
- **Source:** —
- **Since:** —

## `dota::user::PreviewReport`

```cpp
template <size_t N> void PreviewReport(const ProblemReport &r, ::fn::StrBuf<N> &out, Lang lang = Lang::En) noexcept {
```

- **What:** содержимое пакета для просмотра перед отправкой (U-22): версии, что внутри и правда ли приложена запись матча.
- **Low-level:** StrBuf-конкатенация, без вербов хоста.
- **Cost:** без аллокаций (вместимость буфера вызывающего).
- **Thread:** любой поток.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — без аллокаций (вместимость буфера вызывающего).
- **Source:** —
- **Since:** —

## `dota::user::SealForSend`

```cpp
inline ::fn::Result<bool, ::fn::Fault> SealForSend(const ProblemReport &r) noexcept {
```

- **What:** запечатать пакет для отправки: успех только после ConfirmReport и при заданном сбое, иначе Fault (ничего никуда не уходит молча).
- **Low-level:** проверка флагов, без вербов хоста.
- **Cost:** нет аллокаций, нет блокировок.
- **Thread:** любой поток.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — нет аллокаций, нет блокировок.
- **Source:** —
- **Since:** —

## `dota::user::TelemetryCanSend`

```cpp
constexpr bool TelemetryCanSend(const TelemetryGate &g) noexcept {
```

- **What:** можно ли отправлять: оба флага затвора подняты.
- **Low-level:** конъюнкция флагов, без вербов хоста.
- **Cost:** ноль.
- **Thread:** любой поток.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** ноль.
- **Source:** —
- **Since:** —

## `dota::user::TelemetryPreviewKey`

```cpp
constexpr std::string_view TelemetryPreviewKey() noexcept {
```

- **What:** ключ локализации заголовка просмотра телеметрии (U-24, B4-7).
- **Low-level:** константа, без вербов хоста.
- **Cost:** ноль.
- **Thread:** любой поток.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** ноль.
- **Source:** —
- **Since:** —

## `dota::user::TelemetryConsentKey`

```cpp
constexpr std::string_view TelemetryConsentKey() noexcept {
```

- **What:** ключ локализации строки согласия (U-24, B4-7).
- **Low-level:** константа, без вербов хоста.
- **Cost:** ноль.
- **Thread:** любой поток.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** ноль.
- **Source:** —
- **Since:** —

## `dota::user::PreviewTelemetry`

```cpp
template <size_t N> void PreviewTelemetry(const TelemetryEvent &e, const TelemetryGate &g, ::fn::StrBuf<N> &out, Lang lang = Lang::En) noexcept {
```

- **What:** содержимое телеметрии для просмотра перед отправкой (U-26): категория, деталь, есть ли чужие данные, состояние согласия.
- **Low-level:** StrBuf-конкатенация, без вербов хоста.
- **Cost:** без аллокаций (вместимость буфера вызывающего).
- **Thread:** любой поток.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — без аллокаций (вместимость буфера вызывающего).
- **Source:** —
- **Since:** —

## `dota::user::SealTelemetry`

```cpp
inline ::fn::Result<bool, ::fn::Fault> SealTelemetry(const TelemetryGate &g, const TelemetryEvent &e) noexcept {
```

- **What:** запечатать телеметрию для отправки: отказ без затвора согласия и всегда отказ при чужих данных (U-26). Сети здесь нет — отправка идёт через Http с kCapNet только после успеха Seal.
- **Low-level:** проверка флагов, без вербов хоста.
- **Cost:** нет аллокаций, нет блокировок.
- **Thread:** любой поток.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — нет аллокаций, нет блокировок.
- **Source:** —
- **Since:** —

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../choose-style.md) · [изменения](CHANGES.md). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).