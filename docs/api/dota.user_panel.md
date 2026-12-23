# API: `sdk/include/dota/user_panel.hpp`

## `dota::user::SafeStr`

```cpp
constexpr std::string_view SafeStr(const char *s) noexcept {
```

- **What:** What: nullptr-безопасная строка для прямой вставки в StrBuf
- **Low-level:** Low-level: тернарник, без вербов хоста.
- **Cost:** Cost: ноль.
- **Thread:** Thread: любой поток, любая фаза тика. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** любой поток, любая фаза тика.
- **Price:** ноль.
- **Source:** —
- **Since:** build 11300839

## `dota::user::AppendJsonStr`

```cpp
template <size_t N> void AppendJsonStr(::fn::StrBuf<N> &out, std::string_view v) noexcept {
```

- **What:** What: JSON-строка с экранированием: имя из манифеста может содержать
- **Low-level:** Low-level: посимвольный проход, без вербов хоста.
- **Cost:** Cost: O(байты), без аллокаций.
- **Thread:** Thread: любой поток, любая фаза тика. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** любой поток, любая фаза тика.
- **Price:** O(байты), без аллокаций.
- **Source:** —
- **Since:** build 11300839

## `dota::user::CapKey`

```cpp
constexpr std::string_view CapKey(uint64_t cap) noexcept {
```

- **What:** What: ключ локализации одного права для файлов перевода пакета (U-24).
- **Low-level:** Low-level: чистый switch по биту права, без вербов хоста.
- **Cost:** Cost: нет аллокаций, нет блокировок.
- **Thread:** Thread: любой поток, любая фаза тика. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** любой поток, любая фаза тика.
- **Price:** нет аллокаций, нет блокировок.
- **Source:** —
- **Since:** build 11300839

## `dota::user::CapText`

```cpp
constexpr std::string_view CapText(uint64_t cap, Lang lang) noexcept {
```

- **What:** What: что право значит простыми словами (карточка U-16, kCapOrders:
- **Low-level:** Low-level: чистый switch, без вербов хоста.
- **Cost:** Cost: нет аллокаций, нет блокировок.
- **Thread:** Thread: любой поток, любая фаза тика. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** любой поток, любая фаза тика.
- **Price:** нет аллокаций, нет блокировок.
- **Source:** —
- **Since:** build 11300839

## `dota::user::TrustKey`

```cpp
constexpr std::string_view TrustKey(TrustLevel t) noexcept {
```

- **What:** What: ключ локализации уровня доверия.
- **Low-level:** Low-level: чистый switch, без вербов хоста.
- **Cost:** Cost: нет аллокаций, нет блокировок.
- **Thread:** Thread: любой поток, любая фаза тика. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** любой поток, любая фаза тика.
- **Price:** нет аллокаций, нет блокировок.
- **Source:** —
- **Since:** build 11300839

## `dota::user::TrustText`

```cpp
constexpr std::string_view TrustText(TrustLevel t, Lang lang) noexcept {
```

- **What:** What: уровень доверия простыми словами (подпись/хеш, K-18).
- **Low-level:** Low-level: чистый switch, без вербов хоста.
- **Cost:** Cost: нет аллокаций, нет блокировок.
- **Thread:** Thread: любой поток, любая фаза тика. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** любой поток, любая фаза тика.
- **Price:** нет аллокаций, нет блокировок.
- **Source:** —
- **Since:** build 11300839

## `dota::user::RowFor`

```cpp
constexpr CapRow RowFor(uint64_t cap, uint64_t required, uint64_t optional, uint64_t granted) noexcept {
```

- **What:** What: строка карточки для одного бита права.
- **Low-level:** Low-level: битовые маски манифеста, без вербов хоста.
- **Cost:** Cost: нет аллокаций, нет блокировок.
- **Thread:** Thread: любой поток, любая фаза тика. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** любой поток, любая фаза тика.
- **Price:** нет аллокаций, нет блокировок.
- **Source:** —
- **Since:** build 11300839

## `dota::user::DecideCard`

```cpp
constexpr CardVerdict DecideCard(uint64_t required, uint64_t optional, uint64_t granted) noexcept {
```

- **What:** What: решение по карточке (U-16): отказ в необязательном праве —
- **Low-level:** Low-level: битовые маски, без вербов хоста.
- **Cost:** Cost: нет аллокаций, нет блокировок.
- **Thread:** Thread: любой поток, любая фаза тика. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** любой поток, любая фаза тика.
- **Price:** нет аллокаций, нет блокировок.
- **Source:** —
- **Since:** build 11300839

## `dota::user::CheckCompat`

```cpp
constexpr Compat CheckCompat(uint32_t host_version, uint32_t plugin_version) noexcept {
```

- **What:** What: совместимость плагина с хостом (V-17: считается автоматически,
- **Low-level:** Low-level: AbiMajor обеих версий, без вербов хоста.
- **Cost:** Cost: нет аллокаций, нет блокировок.
- **Thread:** Thread: любой поток, любая фаза тика. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** любой поток, любая фаза тика.
- **Price:** нет аллокаций, нет блокировок.
- **Source:** —
- **Since:** build 11300839

## `dota::user::CheckCompat`

```cpp
inline Compat CheckCompat(uint32_t host_version, uint32_t plugin_version, std::string_view abi_requires) noexcept {
```

- **What:** What: совместимость с учётом манифеста abi_requires: тот же мажор, но
- **Low-level:** Low-level: CheckRequires по индекс-группе ABI, без вербов хоста.
- **Cost:** Cost: разбор короткой строки, без аллокаций.
- **Thread:** Thread: любой поток, любая фаза тика. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** любой поток, любая фаза тика.
- **Price:** разбор короткой строки, без аллокаций.
- **Source:** —
- **Since:** build 11300839

## `dota::user::StateKey`

```cpp
constexpr std::string_view StateKey(PluginState s) noexcept {
```

- **What:** What: ключ локализации состояния плагина (U-24).
- **Low-level:** Low-level: чистый switch, без вербов хоста.
- **Cost:** Cost: нет аллокаций, нет блокировок.
- **Thread:** Thread: любой поток, любая фаза тика. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** любой поток, любая фаза тика.
- **Price:** нет аллокаций, нет блокировок.
- **Source:** —
- **Since:** build 11300839

## `dota::user::StateName`

```cpp
constexpr std::string_view StateName(PluginState s) noexcept {
```

- **What:** What: короткое имя состояния для JSON панели (рядом с флагом observe).
- **Low-level:** Low-level: чистый switch, без вербов хоста.
- **Cost:** Cost: нет аллокаций, нет блокировок.
- **Thread:** Thread: любой поток, любая фаза тика. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** любой поток, любая фаза тика.
- **Price:** нет аллокаций, нет блокировок.
- **Source:** —
- **Since:** build 11300839

## `dota::user::IsObserved`

```cpp
constexpr bool IsObserved(const PluginRow &r) noexcept {
```

- **What:** What: единый предикат/сеттер Observe (M-20): state и флаг не расходятся —
- **Low-level:** Low-level: два поля, без вербов хоста.
- **Cost:** Cost: ноль.
- **Thread:** Thread: любой поток, любая фаза тика. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** любой поток, любая фаза тика.
- **Price:** ноль.
- **Source:** —
- **Since:** build 11300839

## `dota::user::NoteObserve`

```cpp
inline void NoteObserve(PluginRow &r, bool on) noexcept {
```

- **What:** What: включить/выключить Observe одним вызовом (держит state и флаг
- **Low-level:** Low-level: два поля, без вербов хоста.
- **Cost:** Cost: ноль.
- **Thread:** Thread: любой поток, любая фаза тика. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** любой поток, любая фаза тика.
- **Price:** ноль.
- **Source:** —
- **Since:** build 11300839

## `dota::user::FindRow`

```cpp
inline PluginRow *FindRow(PanelSnapshot &s, uint32_t id) noexcept {
```

- **What:** What: найти строку по id плагина (для счётчиков перебиваний).
- **Low-level:** Low-level: линейный поиск по ≤16 строкам, без вербов хоста.
- **Cost:** Cost: O(16), без аллокаций.
- **Thread:** Thread: любой поток, любая фаза тика. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** любой поток, любая фаза тика.
- **Price:** O(16), без аллокаций.
- **Source:** —
- **Since:** build 11300839

## `dota::user::UpdateRow`

```cpp
inline void UpdateRow(PanelSnapshot &s, const PluginRow &row) noexcept {
```

- **What:** What: добавить или заменить строку плагина (по id).
- **Low-level:** Low-level: линейный поиск + копия, без вербов хоста.
- **Cost:** Cost: O(16), без аллокаций.
- **Thread:** Thread: игровой поток. Thread level: Game
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** O(16), без аллокаций.
- **Source:** —
- **Since:** build 11300839

## `dota::user::ApplyConflict`

```cpp
inline void ApplyConflict(PanelSnapshot &s, const order_pipe::Conflict &c) noexcept {
```

- **What:** What: записать бой из арбитража в панель (U-19): журнал + счётчики
- **Low-level:** Low-level: кольцо конфликтов + счётчики строк, без вербов хоста.
- **Cost:** Cost: O(16), без аллокаций.
- **Thread:** Thread: игровой поток, фаза Commit. Thread level: Game
- **Unit:** —
- **Thread level:** Game
- **Phase:** игровой поток, фаза Commit.
- **Price:** O(16), без аллокаций.
- **Source:** —
- **Since:** build 11300839

## `dota::user::ConflictKey`

```cpp
constexpr std::string_view ConflictKey() noexcept { return ; }
```

- **What:** What: ключ локализации строки конфликта (U-24, B4-7).
- **Low-level:** Low-level: константа, без вербов хоста.
- **Cost:** Cost: ноль.
- **Thread:** Thread: любой поток, любая фаза тика. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** любой поток, любая фаза тика.
- **Price:** ноль.
- **Source:** —
- **Since:** build 11300839

## `dota::user::ConflictLine`

```cpp
template <size_t N> void ConflictLine(const order_pipe::Conflict &c, const char *winner_name, const char *loser_name, ::fn::StrBuf<N> &out, Lang lang = Lang::En) noexcept {
```

- **What:** What: строка конфликта человеческим языком (U-18: «кто кого перебивает
- **Low-level:** Low-level: StrBuf-конкатенация, без вербов хоста.
- **Cost:** Cost: без аллокаций (вместимость буфера вызывающего).
- **Thread:** Thread: любой поток, любая фаза тика. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** любой поток, любая фаза тика.
- **Price:** без аллокаций (вместимость буфера вызывающего).
- **Source:** —
- **Since:** build 11300839

## `dota::user::RenderJson`

```cpp
template <size_t N> void RenderJson(const PanelSnapshot &s, ::fn::StrBuf<N> &out) noexcept {
```

- **What:** What: снимок панели в JSON (тест данных панели, U-18/U-19). Строки
- **Low-level:** Low-level: StrBuf-конкатенация, без вербов хоста.
- **Cost:** Cost: без аллокаций (вместимость буфера вызывающего).
- **Thread:** Thread: любой поток, любая фаза тика. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** любой поток, любая фаза тика.
- **Price:** без аллокаций (вместимость буфера вызывающего).
- **Source:** —
- **Since:** build 11300839

## `dota::user::ModeKey`

```cpp
constexpr std::string_view ModeKey(ControlMode m) noexcept {
```

- **What:** What: ключ локализации режима управления.
- **Low-level:** Low-level: чистый switch, без вербов хоста.
- **Cost:** Cost: нет аллокаций, нет блокировок.
- **Thread:** Thread: любой поток, любая фаза тика. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** любой поток, любая фаза тика.
- **Price:** нет аллокаций, нет блокировок.
- **Source:** —
- **Since:** build 11300839

## `dota::user::EngageGlobal`

```cpp
inline void EngageGlobal(KillSwitch &k) noexcept { k.global_halt = true; }
```

- **What:** What: включить глобальный выключатель приказов.
- **Low-level:** Low-level: флаг, без вербов хоста.
- **Cost:** Cost: ноль.
- **Thread:** Thread: игровой поток. Thread level: Game
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** ноль.
- **Source:** —
- **Since:** build 11300839

## `dota::user::ReleaseGlobal`

```cpp
inline void ReleaseGlobal(KillSwitch &k) noexcept { k.global_halt = false; }
```

- **What:** What: снять глобальный выключатель приказов.
- **Low-level:** Low-level: флаг, без вербов хоста.
- **Cost:** Cost: ноль.
- **Thread:** Thread: игровой поток. Thread level: Game
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** ноль.
- **Source:** —
- **Since:** build 11300839

## `dota::user::HaltPlugin`

```cpp
inline bool HaltPlugin(KillSwitch &k, uint32_t id) noexcept {
```

- **What:** What: выключить приказы одного плагина (id < kMaxPanelPlugins).
- **Low-level:** Low-level: флаг, без вербов хоста.
- **Cost:** Cost: ноль.
- **Thread:** Thread: игровой поток. Thread level: Game
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** ноль.
- **Source:** —
- **Since:** build 11300839

## `dota::user::UnhaltPlugin`

```cpp
inline bool UnhaltPlugin(KillSwitch &k, uint32_t id) noexcept {
```

- **What:** What: вернуть приказы одного плагина. Возвращает false при чужом id.
- **Low-level:** Low-level: флаг, без вербов хоста.
- **Cost:** Cost: ноль.
- **Thread:** Thread: игровой поток. Thread level: Game
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** ноль.
- **Source:** —
- **Since:** build 11300839

## `dota::user::ControlModeOf`

```cpp
constexpr ControlMode ControlModeOf(const KillSwitch &k) noexcept {
```

- **What:** What: режим панели из выключателей (связывает ControlMode с KillSwitch:
- **Low-level:** Low-level: чтение флагов, без вербов хоста.
- **Cost:** Cost: ноль.
- **Thread:** Thread: любой поток, любая фаза тика. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** любой поток, любая фаза тика.
- **Price:** ноль.
- **Source:** —
- **Since:** build 11300839

## `dota::user::IsBlocked`

```cpp
inline bool IsBlocked(const KillSwitch &k, uint32_t id) noexcept {
```

- **What:** What: заблокированы ли приказы плагина (глобально/точечно/safe mode).
- **Low-level:** Low-level: чтение флагов, без вербов хоста.
- **Cost:** Cost: ноль.
- **Thread:** Thread: любой поток, любая фаза тика. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** любой поток, любая фаза тика.
- **Price:** ноль.
- **Source:** —
- **Since:** build 11300839

## `dota::user::FromFault`

```cpp
inline SafeFailure FromFault(const char *plugin, const ::fn::Fault &f) noexcept {
```

- **What:** What: собрать карточку сбоя из Fault (стек и файл намеренно не копируем).
- **Low-level:** Low-level: два поля Fault, без вербов хоста.
- **Cost:** Cost: нет аллокаций, нет блокировок.
- **Thread:** Thread: любой поток, любая фаза тика. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** любой поток, любая фаза тика.
- **Price:** нет аллокаций, нет блокировок.
- **Source:** —
- **Since:** build 11300839

## `dota::user::FailureKey`

```cpp
constexpr std::string_view FailureKey() noexcept { return ; }
```

- **What:** What: ключ локализации карточки сбоя (U-24, B4-7).
- **Low-level:** Low-level: константа, без вербов хоста.
- **Cost:** Cost: ноль.
- **Thread:** Thread: любой поток, любая фаза тика. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** любой поток, любая фаза тика.
- **Price:** ноль.
- **Source:** —
- **Since:** build 11300839

## `dota::user::FailureLine`

```cpp
template <size_t N> void FailureLine(const SafeFailure &s, ::fn::StrBuf<N> &out, Lang lang = Lang::En) noexcept {
```

- **What:** What: короткий текст сбоя в буфер («плагин выключен: причина»)
- **Low-level:** Low-level: StrBuf-конкатенация, без вербов хоста.
- **Cost:** Cost: без аллокаций (вместимость буфера вызывающего).
- **Thread:** Thread: любой поток, любая фаза тика. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** любой поток, любая фаза тика.
- **Price:** без аллокаций (вместимость буфера вызывающего).
- **Source:** —
- **Since:** build 11300839

## `dota::user::CmpVersions`

```cpp
constexpr int CmpVersions(::fn::ManifestVersion a, ::fn::ManifestVersion b) noexcept {
```

- **What:** What: сравнение версий манифеста (major.minor.patch, покомпонентно).
- **Low-level:** Low-level: три сравнения, без вербов хоста.
- **Cost:** Cost: ноль.
- **Thread:** Thread: любой поток, любая фаза тика. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** любой поток, любая фаза тика.
- **Price:** ноль.
- **Source:** —
- **Since:** build 11300839

## `dota::user::NeedsUpdate`

```cpp
constexpr bool NeedsUpdate(::fn::ManifestVersion cur, ::fn::ManifestVersion avail) noexcept {
```

- **What:** What: есть ли обновление новее текущей версии.
- **Low-level:** Low-level: CmpVersions, без вербов хоста.
- **Cost:** Cost: ноль.
- **Thread:** Thread: любой поток, любая фаза тика. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** любой поток, любая фаза тика.
- **Price:** ноль.
- **Source:** —
- **Since:** build 11300839

## `dota::user::UpdateKey`

```cpp
constexpr std::string_view UpdateKey() noexcept { return ; }
```

- **What:** What: ключ локализации строки обновления (U-24, B4-7).
- **Low-level:** Low-level: константа, без вербов хоста.
- **Cost:** Cost: ноль.
- **Thread:** Thread: любой поток, любая фаза тика. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** любой поток, любая фаза тика.
- **Price:** ноль.
- **Source:** —
- **Since:** build 11300839

## `dota::user::UpdateLine`

```cpp
template <size_t N> void UpdateLine(const UpdateOffer &u, ::fn::StrBuf<N> &out, Lang lang = Lang::En) noexcept {
```

- **What:** What: строка обновления в буфер («плагин: a.b.c → x.y.z») с ключом
- **Low-level:** Low-level: StrBuf-конкатенация, без вербов хоста.
- **Cost:** Cost: без аллокаций (вместимость буфера вызывающего).
- **Thread:** Thread: любой поток, любая фаза тика. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** любой поток, любая фаза тика.
- **Price:** без аллокаций (вместимость буфера вызывающего).
- **Source:** —
- **Since:** build 11300839

## `dota::user::SetReportVersions`

```cpp
inline void SetReportVersions(ProblemReport &r, uint32_t host_version, ::fn::ManifestVersion plugin_version) noexcept {
```

- **What:** What: зафиксировать версии хоста и плагина в отчёте.
- **Low-level:** Low-level: копия полей, без вербов хоста.
- **Cost:** Cost: ноль.
- **Thread:** Thread: любой поток. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** ноль.
- **Source:** —
- **Since:** build 11300839

## `dota::user::SetReportFault`

```cpp
inline void SetReportFault(ProblemReport &r, const char *plugin, const ::fn::Fault &f) noexcept {
```

- **What:** What: указать плагин и сбой отчёта.
- **Low-level:** Low-level: копия полей, без вербов хоста.
- **Cost:** Cost: нет аллокаций, нет блокировок.
- **Thread:** Thread: любой поток. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет аллокаций, нет блокировок.
- **Source:** —
- **Since:** build 11300839

## `dota::user::IncludeMatchRecording`

```cpp
inline void IncludeMatchRecording(ProblemReport &r) noexcept {
```

- **What:** What: явно приложить запись матча (по умолчанию её нет и она остаётся
- **Low-level:** Low-level: флаг, без вербов хоста.
- **Cost:** Cost: ноль.
- **Thread:** Thread: любой поток. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** ноль.
- **Source:** —
- **Since:** build 11300839

## `dota::user::ConfirmReport`

```cpp
inline void ConfirmReport(ProblemReport &r) noexcept { r.confirmed = true; }
```

- **What:** What: пользователь просмотрел Preview и согласился (без этого пакет
- **Low-level:** Low-level: флаг, без вербов хоста.
- **Cost:** Cost: ноль.
- **Thread:** Thread: любой поток. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** ноль.
- **Source:** —
- **Since:** build 11300839

## `dota::user::ReportKey`

```cpp
constexpr std::string_view ReportKey() noexcept { return ; }
```

- **What:** What: ключ локализации просмотра отчёта (U-24, B4-7).
- **Low-level:** Low-level: константа, без вербов хоста.
- **Cost:** Cost: ноль.
- **Thread:** Thread: любой поток. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** ноль.
- **Source:** —
- **Since:** build 11300839

## `dota::user::PreviewReport`

```cpp
template <size_t N> void PreviewReport(const ProblemReport &r, ::fn::StrBuf<N> &out, Lang lang = Lang::En) noexcept {
```

- **What:** What: содержимое пакета для просмотра перед отправкой (U-22): версии,
- **Low-level:** Low-level: StrBuf-конкатенация, без вербов хоста.
- **Cost:** Cost: без аллокаций (вместимость буфера вызывающего).
- **Thread:** Thread: любой поток. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** без аллокаций (вместимость буфера вызывающего).
- **Source:** —
- **Since:** build 11300839

## `dota::user::SealForSend`

```cpp
inline ::fn::Result<bool, ::fn::Fault> SealForSend(const ProblemReport &r) noexcept {
```

- **What:** What: запечатать пакет для отправки: успех только после ConfirmReport
- **Low-level:** Low-level: проверка флагов, без вербов хоста.
- **Cost:** Cost: нет аллокаций, нет блокировок.
- **Thread:** Thread: любой поток. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет аллокаций, нет блокировок.
- **Source:** —
- **Since:** build 11300839

## `dota::user::TelemetryCanSend`

```cpp
constexpr bool TelemetryCanSend(const TelemetryGate &g) noexcept {
```

- **What:** What: можно ли отправлять: оба флага затвора подняты.
- **Low-level:** Low-level: конъюнкция флагов, без вербов хоста.
- **Cost:** Cost: ноль.
- **Thread:** Thread: любой поток. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** ноль.
- **Source:** —
- **Since:** build 11300839

## `dota::user::TelemetryPreviewKey`

```cpp
constexpr std::string_view TelemetryPreviewKey() noexcept {
```

- **What:** What: ключ локализации заголовка просмотра телеметрии (U-24, B4-7).
- **Low-level:** Low-level: константа, без вербов хоста.
- **Cost:** Cost: ноль.
- **Thread:** Thread: любой поток. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** ноль.
- **Source:** —
- **Since:** build 11300839

## `dota::user::TelemetryConsentKey`

```cpp
constexpr std::string_view TelemetryConsentKey() noexcept {
```

- **What:** What: ключ локализации строки согласия (U-24, B4-7).
- **Low-level:** Low-level: константа, без вербов хоста.
- **Cost:** Cost: ноль.
- **Thread:** Thread: любой поток. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** ноль.
- **Source:** —
- **Since:** build 11300839

## `dota::user::PreviewTelemetry`

```cpp
template <size_t N> void PreviewTelemetry(const TelemetryEvent &e, const TelemetryGate &g, ::fn::StrBuf<N> &out, Lang lang = Lang::En) noexcept {
```

- **What:** What: содержимое телеметрии для просмотра перед отправкой (U-26):
- **Low-level:** Low-level: StrBuf-конкатенация, без вербов хоста.
- **Cost:** Cost: без аллокаций (вместимость буфера вызывающего).
- **Thread:** Thread: любой поток. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** без аллокаций (вместимость буфера вызывающего).
- **Source:** —
- **Since:** build 11300839

## `dota::user::SealTelemetry`

```cpp
inline ::fn::Result<bool, ::fn::Fault> SealTelemetry(const TelemetryGate &g, const TelemetryEvent &e) noexcept {
```

- **What:** What: запечатать телеметрию для отправки: отказ без затвора согласия
- **Low-level:** Low-level: проверка флагов, без вербов хоста.
- **Cost:** Cost: нет аллокаций, нет блокировок.
- **Thread:** Thread: любой поток. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет аллокаций, нет блокировок.
- **Source:** —
- **Since:** build 11300839

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../paradigms.md) · [изменения](CHANGES.md). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).