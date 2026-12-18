# API: `sdk/include/dota/reliability.hpp`

## `dota::SDK::ExposeVersioned`

```cpp
template <typename T> inline bool ExposeVersioned(const T* impl, SemVer version) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::SDK::UseVersioned`

```cpp
template <typename T> inline const T* UseVersioned(SemVer min_version, SemVer* out_actual_ver = nullptr) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::SDK::SetBudgetUs`

```cpp
} namespace Watchdog { inline void SetBudgetUs(uint32_t max_microseconds) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::SDK::LastElapsedUs`

```cpp
inline uint32_t LastElapsedUs() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::SDK::Record`

```cpp
static void Record(const FlightRecordEntry& entry) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::SDK::RecordDecision`

```cpp
static void RecordDecision( std::string_view tag, const CNPC& actor, WorldPos pos, uint8_t channel_mask = 0, uint16_t priority = 100, Category cat = Decision) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::SDK::RecentEntriesInto`

```cpp
static size_t RecentEntriesInto(std::span<FlightRecordEntry> out) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::SDK::RecentEntriesStream`

```cpp
static fn::Vec<FlightRecordEntry, 128> RecentEntriesStream() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::SDK::deprecated`

```cpp
[[deprecated( )]] static std::span<const FlightRecordEntry> RecentEntries() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::SDK::DumpToFile`

```cpp
static bool DumpToFile(std::string_view file_path) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
