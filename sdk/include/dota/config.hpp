#pragma once

// SAM-129 [D2b]: Config → меню и persist из полей; перенос состояния при hot
// reload.
//
// Автор пишет только данные:
//
//   struct LionCombo {
//     struct Config {
//       Toggle            enabled{true};
//       Slider<Distance>  search_radius{900_u, 300_u, 1500_u};
//       Key               combo_key{static_cast<int32_t>(Enum::KeyCode::Space)};
//       PriorityList<AbilityId> order{AbilityId::LionImpale, ...};
//       const char*       search_radius_label = "Радиус поиска";
//     } cfg;
//     int hits = 0;  // состояние: переживает reload при совпадении имени+типа
//   };
//
// Дальше всё строит SDK: Plugin<T> находит член `cfg`, обходит поля через
// fn::reflect и создаёт группу плагина с виджетами (те же вербы меню, новых
// нет); сохранение/восстановление и stash при reload идут одним блоб-кодеком
// (имя + TypeTag + байты) поверх Storage_* и Reload_StashState/TakeState.
// Подписи: имя поля как есть, либо соседнее поле `<имя>_label` (без макросов).
//
// Ограничения: вид Config — агрегат (иначе fn::reflect не видит поля и будет
// static_assert с подсказкой); Choice<E> — для перечислений с базой 0
// (индекс = int(value), при чтении clamp); ручки сущностей переносятся только
// с перепроверкой валидности; указатели, StopToken и нетривиально копируемое
// (квота, задачи, корутины в полёте) не переносятся — в лог.
//
// Инварианты AGENTS.md: без макросов/исключений/RTTI/std-контейнеров;
// COFF-safe (только вербы хоста, счётные буферы, ручные циклы).

#include "dota/detail/runtime_bind.hpp"
#include "dota/human_concepts.hpp"
#include "fn/persist.hpp"
#include "fn/reflect.hpp"
#include "fn/settings.hpp"
#include "fn/stop_token.hpp"

#include <concepts>
#include <cstddef>
#include <cstdint>
#include <span>
#include <string_view>
#include <type_traits>
#include <utility>

namespace dota::config {

// ---- Типы полей конфига (значения-тривиалы + id виджета, не стаж) ----

struct Toggle {
  bool value = true;
  mutable uint64_t widget_ = 0; // 0 = виджет ещё не построен

  constexpr Toggle() noexcept = default;
  constexpr explicit Toggle(bool v) noexcept : value(v) {}

  bool Get() const noexcept {
    if (widget_ && detail::g_Api && detail::g_Api->Menu_GetBool)
      return detail::g_Api->Menu_GetBool(widget_);
    return value;
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void Set(bool v) noexcept {
    value = v;
    if (widget_ && detail::g_Api && detail::g_Api->Menu_SetBool)
      detail::g_Api->Menu_SetBool(widget_, v);
  }
  operator bool() const noexcept { return Get(); }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void PullFromWidget() noexcept { value = Get(); }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool Snapshot() const noexcept { return Get(); }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void Restore(bool v) noexcept { Set(v); }
};

// Шкала в единицах: Distance (.units), Duration (.seconds), float, int32_t.
// Агрегат без конструкторов: так проб fn::reflect (Slider{p} -> value{p})
// видит поле; инициализация Slider<Distance>{900_u, 300_u, 1500_u}.
template <typename U> struct Slider {
  // SAM-114 E20: шкала только в единицах с .units/.seconds, float, int32_t.
  static_assert(::dota::SliderUnit<U>,
                "[SAM114-E20] Slider — Distance, Duration, float или int32_t: "
                "у единицы должны быть поля .units (Distance) или .seconds "
                "(Duration).");
  U value{};
  U min_{};
  U max_{};
  mutable uint64_t widget_ = 0;

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  static float ToFloat(const U &v) noexcept {
    if constexpr (std::is_same_v<U, float>) {
      return v;
    } else if constexpr (std::is_same_v<U, int32_t>) {
      return static_cast<float>(v);
    } else if constexpr (requires(const U &x) { x.units; }) {
      return v.units;
    } else if constexpr (requires(const U &x) { x.seconds; }) {
      return v.seconds;
    } else {
      static_assert(!std::is_same_v<U, U>, "config::Slider: Unit needs .units "
                                           "or .seconds (Distance/Duration), "
                                           "or use float/int32_t");
      return 0.0f;
    }
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  static U FromFloat(float f) noexcept {
    if constexpr (std::is_same_v<U, float>) {
      return f;
    } else if constexpr (std::is_same_v<U, int32_t>) {
      return static_cast<int32_t>(f);
    } else if constexpr (requires { U{0.0f}; }) {
      return U{f};
    } else {
      static_assert(!std::is_same_v<U, U>, "config::Slider: Unit needs an "
                                           "explicit float constructor");
      return U{};
    }
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  U Get() const noexcept {
    if (widget_ && detail::g_Api && detail::g_Api->Menu_GetFloat)
      return FromFloat(detail::g_Api->Menu_GetFloat(widget_));
    return value;
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void Set(U v) noexcept {
    value = v;
    if (widget_ && detail::g_Api && detail::g_Api->Menu_SetFloat)
      detail::g_Api->Menu_SetFloat(widget_, ToFloat(v));
  }
  operator U() const noexcept { return Get(); }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void PullFromWidget() noexcept { value = Get(); }

  struct Snap {
    U value{};
    U min_{};
    U max_{};
  };
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  Snap Snapshot() const noexcept { return {Get(), min_, max_}; }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void Restore(Snap s) noexcept {
    min_ = s.min_;
    max_ = s.max_;
    Set(s.value);
  }
};

// Клавиша: привязка хранится в поле (верба чтения бинда из виджета нет —
// как у UI::KeyBind), живое состояние — из виджета или Input_IsKeyDown.
// Агрегат без конструкторов (проб fn::reflect однозначен); код клавиши —
// static_cast<int32_t>(Enum::KeyCode::...).
struct Key {
  int32_t vk = 0;
  uint8_t mode = 0; // 0 hold, 1 toggle — как UI::KeyMode
  mutable uint64_t widget_ = 0;

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool IsActive() const noexcept {
    if (widget_ && detail::g_Api && detail::g_Api->Menu_GetBool)
      return detail::g_Api->Menu_GetBool(widget_);
    if (detail::g_Api && detail::g_Api->Input_IsKeyDown && vk != 0)
      return detail::g_Api->Input_IsKeyDown(static_cast<uint32_t>(vk));
    return false;
  }
  operator bool() const noexcept { return IsActive(); }

  struct State {
    int32_t vk = 0;
    uint8_t mode = 0;
  };
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  State Snapshot() const noexcept { return {vk, mode}; }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void Restore(State s) noexcept {
    vk = s.vk;
    mode = s.mode;
  }
};

// Выбор из перечисления с базой 0: индекс виджета = int(value).
// Агрегат без конструкторов (проб fn::reflect однозначен):
// Choice<Mode>{Mode::B, kModeLabels}.
template <typename E> struct Choice {
  // SAM-114 E18: выбор — из перечисления с базой 0 (индекс = int(value)).
  static_assert(std::is_enum_v<E>,
                "[SAM114-E18] Choice<E> — перечисление с базой 0 (индекс "
                "виджета = int(value), при чтении clamp): не-enum меню не "
                "строит.");
  using Snap = E;
  E value{};
  std::span<const std::string_view> labels{};
  mutable uint64_t widget_ = 0;

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  E Get() const noexcept {
    if (widget_ && detail::g_Api && detail::g_Api->Menu_GetInt) {
      const int32_t i = detail::g_Api->Menu_GetInt(widget_);
      if (i < 0)
        return static_cast<E>(0);
      // Список могли усечь в новой версии: clamp по labels, как обещано.
      if (!labels.empty() && i >= static_cast<int32_t>(labels.size()))
        return static_cast<E>(labels.size() - 1);
      return static_cast<E>(i);
    }
    return value;
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void Set(E v) noexcept {
    value = v;
    if (widget_ && detail::g_Api && detail::g_Api->Menu_SetInt)
      detail::g_Api->Menu_SetInt(widget_, static_cast<int32_t>(v));
  }
  operator E() const noexcept { return Get(); }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void PullFromWidget() noexcept { value = Get(); }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  E Snapshot() const noexcept { return Get(); }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void Restore(E v) noexcept { Set(v); }
};

// Порядок приоритетов поверх Menu_CreatePriorityList (Id: AbilityId/ItemId/
// HeroId — static_cast<Hash32>, как PackMenuHashes в menu_and_callbacks).
template <typename Id, size_t N = 8> struct PriorityList {
  // SAM-114 E19: порядок приоритетов — только идентификаторы домена.
  static_assert(::dota::DomainId<Id>,
                "[SAM114-E19] PriorityList хранит идентификаторы домена "
                "(AbilityId, ItemId, HeroId). Текст и числа не подойдут: "
                "возьмите enum из dota.");
  Id ids_[N]{};
  uint8_t count_ = 0;
  mutable uint64_t widget_ = 0;

  constexpr PriorityList() noexcept = default;
  template <typename... Rest>
    requires(sizeof...(Rest) < N && (std::is_same_v<Id, Rest> && ...))
  constexpr PriorityList(Id first, Rest... rest) noexcept
      : ids_{first, rest...}, count_(static_cast<uint8_t>(1 + sizeof...(Rest))) {
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  std::span<const Id> Order() const noexcept {
    return {ids_, count_ < N ? count_ : N};
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  size_t Size() const noexcept { return count_; }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void PullFromWidget() noexcept {
    if (!widget_ || !detail::g_Api || !detail::g_Api->Menu_GetPriorityOrder)
      return;
    Hash32 raw[N]{};
    const size_t n = detail::g_Api->Menu_GetPriorityOrder(widget_, raw, N);
    count_ = 0;
    for (size_t i = 0; i < n && i < N; ++i) {
      ids_[count_++] = static_cast<Id>(raw[i]);
    }
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void PushToWidget() const noexcept {
    if (!widget_ || !detail::g_Api || !detail::g_Api->Menu_SetPriorityOrder)
      return;
    Hash32 raw[N]{};
    for (size_t i = 0; i < count_ && i < N; ++i)
      raw[i] = static_cast<Hash32>(ids_[i]);
    detail::g_Api->Menu_SetPriorityOrder(
        widget_, std::span<const Hash32>(raw, count_ < N ? count_ : N));
  }

  struct Snap {
    Id ids_[N]{};
    uint8_t count_ = 0;
  };
  // Виджет — правда: снапшот читает живой порядок, кэш не трогает.
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  Snap Snapshot() const noexcept {
    Snap s{};
    if (widget_ && detail::g_Api && detail::g_Api->Menu_GetPriorityOrder) {
      Hash32 raw[N]{};
      const size_t n =
          detail::g_Api->Menu_GetPriorityOrder(widget_, raw, N);
      for (size_t i = 0; i < n && i < N; ++i)
        s.ids_[s.count_++] = static_cast<Id>(raw[i]);
      return s;
    }
    s.count_ = count_;
    for (size_t i = 0; i < count_ && i < N; ++i)
      s.ids_[i] = ids_[i];
    return s;
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void Restore(Snap s) noexcept {
    count_ = s.count_ > N ? static_cast<uint8_t>(N) : s.count_;
    for (size_t i = 0; i < count_; ++i)
      ids_[i] = s.ids_[i];
    PushToWidget();
  }
};

template <typename T>
concept IsConfigField =
    std::is_same_v<std::remove_cvref_t<T>, Toggle> ||
    std::is_same_v<std::remove_cvref_t<T>, Key> ||
    requires { typename std::remove_cvref_t<T>::Snap; };

template <typename T>
concept HasCfg =
    requires(T &t) { t.cfg; } &&
    ::fn::Reflectable<std::remove_cvref_t<decltype(T::cfg)>>;

// Ручка сущности (Handle, обёртки с приведением и CEntity/CHero с Id()):
// перенос только с перепроверкой валидности живым миром.
template <typename T>
concept HasEntityId = requires(const std::remove_cvref_t<T> &t) {
  { t.Id() } -> std::convertible_to<Handle>;
};
template <typename T>
concept IsEntityHandle =
    !std::is_pointer_v<std::remove_cvref_t<T>> &&
    (std::is_convertible_v<const std::remove_cvref_t<T> &, Handle> ||
     (HasEntityId<T> &&
      std::constructible_from<std::remove_cvref_t<T>, Handle>));

// Единый путь поле -> Handle: приведением, иначе через Id().
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <typename F> Handle ToHandle(const F &f) noexcept {
  // SAM-114 E11: ручка или сущность с Id(), не число и не указатель.
  static_assert(IsEntityHandle<F>,
                "[SAM114-E11] Цель приказа — сущность с методом Id() "
                "(CEntity, CNPC, CHero, CAbility): передайте объект сущности, "
                "а не сырой handle или число.");
  if constexpr (std::is_convertible_v<const F &, Handle>)
    return static_cast<Handle>(f);
  else
    return f.Id();
}

// ---- Лог без CRT: префикс + имя + суффикс в счётный буфер ----

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline void EmitLog(uint8_t level, const char *prefix, std::string_view name,
                    const char *suffix) noexcept {
  if (!prefix || !detail::g_Api || !detail::g_Api->Log_Write)
    return;
  char buf[192]{};
  size_t n = 0;
  auto put = [&](const char *s) {
    for (; *s && n + 1 < sizeof(buf); ++s)
      buf[n++] = *s;
  };
  auto put_n = [&](std::string_view s, size_t cap) {
    for (size_t i = 0; i < s.size() && i < cap && n + 1 < sizeof(buf); ++i)
      buf[n++] = s[i];
  };
  put(prefix);
  put_n(name, 96);
  put(suffix);
  detail::g_Api->Log_Write(level, std::string_view(buf, n));
}

// ---- Блоб-кодек: u32 magic/ver/count, записи имя+tag+байты ----

inline constexpr uint32_t kBlobMagic = 0x31474643u; // "CFG1"
inline constexpr uint32_t kBlobVersion = 1u;
inline constexpr size_t kMaxRecords = 128;
inline constexpr size_t kMaxNameLen = 96;
inline constexpr size_t kStashCap = 65536;
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline constexpr Hash32 kConfigBlobSalt = Hash("fenv.config.blob.v1");

struct Record {
  std::string_view name{};
  uint32_t tag = 0;
  const uint8_t *data = nullptr;
  uint32_t size = 0;
};

struct Writer {
  uint8_t *out = nullptr; // nullptr = сухой прогон (только счёт)
  size_t n = 0;
  uint32_t records = 0;

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void Put(const void *p, size_t len) noexcept {
    if (out && p && len)
      for (size_t i = 0; i < len; ++i)
        out[n + i] = static_cast<const uint8_t *>(p)[i];
    n += len;
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void Put32(uint32_t v) noexcept {
    const uint8_t b[4] = {static_cast<uint8_t>(v),
                          static_cast<uint8_t>(v >> 8),
                          static_cast<uint8_t>(v >> 16),
                          static_cast<uint8_t>(v >> 24)};
    Put(b, 4);
  }
  // Заголовок, который ждёт ParseBlob; count берётся из сухого прогона.
  // What: writes the blob header ParseBlob expects (magic, version, count).
  // Low-level: three Put32 calls (kBlobMagic, kBlobVersion, count).
  // Cost: 12 bytes, no allocations, no locks.
  // Thread: any thread; single-threaded blob assembly (dry run, then fill).
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — 12 bytes, no allocations, no locks.
  // Source: —
  // Since: —
  void PutHeader(uint32_t count) noexcept;
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void PutRecord(std::string_view name, uint32_t tag, const void *data,
                 size_t size) noexcept {
    ++records;
    Put32(static_cast<uint32_t>(name.size()));
    Put(name.data(), name.size());
    Put32(tag);
    Put32(static_cast<uint32_t>(size));
    Put(data, size);
  }
};

// What: writes the blob header ParseBlob expects (magic, version, count).
// Low-level: three Put32 calls (kBlobMagic, kBlobVersion, count).
// Cost: 12 bytes, no allocations, no locks.
// Thread: any thread; single-threaded blob assembly (dry run, then fill).
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — 12 bytes, no allocations, no locks.
// Source: —
// Since: —
inline void Writer::PutHeader(uint32_t count) noexcept {
  Put32(kBlobMagic);
  Put32(kBlobVersion);
  Put32(count);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline bool Read32(const uint8_t *&p, const uint8_t *end,
                   uint32_t &v) noexcept {
  if (end - p < 4)
    return false;
  v = static_cast<uint32_t>(p[0]) | (static_cast<uint32_t>(p[1]) << 8) |
      (static_cast<uint32_t>(p[2]) << 16) | (static_cast<uint32_t>(p[3]) << 24);
  p += 4;
  return true;
}

// Разбор блоба в счётный массив; битый хвост обрезается (fail-closed).
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline size_t ParseBlob(const void *blob, size_t size, Record *out,
                        size_t cap) noexcept {
  if (!blob || !out || !cap)
    return 0;
  const uint8_t *p = static_cast<const uint8_t *>(blob);
  const uint8_t *end = p + size;
  uint32_t magic = 0, ver = 0, count = 0;
  if (!Read32(p, end, magic) || magic != kBlobMagic)
    return 0;
  if (!Read32(p, end, ver) || ver != kBlobVersion)
    return 0;
  if (!Read32(p, end, count))
    return 0;
  size_t n = 0;
  for (uint32_t i = 0; i < count && n < cap; ++i) {
    uint32_t nl = 0, tag = 0, sz = 0;
    if (!Read32(p, end, nl) || nl == 0 || nl > kMaxNameLen)
      break;
    if (end - p < static_cast<ptrdiff_t>(nl))
      break;
    const char *ns = reinterpret_cast<const char *>(p);
    p += nl;
    if (!Read32(p, end, tag) || !Read32(p, end, sz))
      break;
    if (end - p < static_cast<ptrdiff_t>(sz))
      break;
    out[n++] = {std::string_view(ns, nl), tag, p, sz};
    p += sz;
  }
  return n;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline const Record *FindRecord(const Record *recs, size_t n,
                                std::string_view name) noexcept {
  for (size_t i = 0; i < n; ++i)
    if (recs[i].name == name)
      return &recs[i];
  return nullptr;
}

namespace detail_config {
// ---- K-10 шаг 4 / K-14: переименования через маркеры RenamedFrom ----

// What: старое и новое имя из маркера (пустые — не маркер).
// Low-level: чистый типаж, без вербов хоста.
// Cost: нет (compile time).
// Thread: any.
using ::fn::FixedString;
template <typename M> struct RenameNames {};
template <FixedString Old, FixedString New>
struct RenameNames<::fn::settings::RenamedFrom<Old, New>> {
  static constexpr std::string_view old_name{Old.value};
  static constexpr std::string_view new_name{New.value};
};

// What: старое имя поля leaf по маркерам родителя (пусто — переименования нет).
// Low-level: один обход полей родителя, без вербов хоста.
// Cost: O(число полей); нет аллокаций, нет блокировок.
// Thread: any.
template <typename T>
std::string_view AliasFor(const T &obj, std::string_view leaf) noexcept {
  static_assert(::fn::Reflectable<T>);
  std::string_view old;
  ::fn::reflect::ForEachField(obj, [&](std::string_view, const auto &f) {
    using F = std::remove_cvref_t<decltype(f)>;
    if constexpr (::fn::settings::IsRenameMarker<F>::value) {
      if (old.empty() && RenameNames<F>::new_name == leaf)
        old = RenameNames<F>::old_name;
    }
  });
  return old;
}
} // namespace detail_config

// What: запись блоба по текущему имени, иначе по старому имени из маркера
// RenamedFrom (переименование без смены версии, K-14); иначе null.
// Low-level: два линейных поиска по записям, без вербов хоста.
// Cost: O(записи + поля родителя); нет аллокаций, нет блокировок.
// Thread: any.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — O(записи + поля родителя); нет аллокаций, нет блокировок.
// Source: —
// Since: —
template <typename T>
inline const Record *FindRecordAliased(const T &obj, const Record *recs,
                                       size_t n, std::string_view full,
                                       std::string_view leaf,
                                       size_t prefix) noexcept {
  static_assert(::fn::Reflectable<T>);
  if (const Record *r = FindRecord(recs, n, full))
    return r;
  const std::string_view old = detail_config::AliasFor(obj, leaf);
  if (old.empty())
    return nullptr;
  // SAM-196: the alias keeps the parent prefix: `full` already holds
  // "<parent>.<leaf>", so the fallback is "<parent>.<old>". The old code
  // rebuilt the path in a zeroed buffer from `prefix` alone, so for nested
  // fields (prefix > 0) the parent bytes were NULs and the lookup missed —
  // a nested rename silently defaulted. Top level (prefix == 0) is unchanged.
  char path[128]{};
  size_t len = 0;
  const size_t parent = prefix < full.size() ? prefix : full.size();
  for (; len < parent && len + 1 < 128; ++len)
    path[len] = full[len];
  if (len > 0 && len + 1 < 128)
    path[len++] = '.';
  for (size_t i = 0; i < old.size() && len + 1 < 128; ++i)
    path[len++] = old[i];
  path[len] = '\0';
  return FindRecord(recs, n, std::string_view(path, len));
}

// ---- Снапшот поля: полезная нагрузка без id виджетов ----

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <typename F> auto SnapshotOf(const F &f) noexcept {
  return f.Snapshot(); // bool / Key::State / Slider<>::Snap / E / Prio::Snap
}

template <typename F>
using SnapshotT = decltype(SnapshotOf(std::declval<const F &>()));

// ---- Обход экземпляра: запись полей в Writer (dotted-имена) ----

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline void StashOne(Writer &w, std::string_view path, uint32_t tag,
                     const void *data, size_t size) noexcept {
  if (path.size() > kMaxNameLen || size > kStashCap)
    return;
  w.PutRecord(path, tag, data, size);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <typename T>
void StashFields(const T &obj, Writer &w, char *path, size_t prefix,
                 const char *origin) noexcept {
  static_assert(::fn::Reflectable<T>);
  ::fn::reflect::ForEachField(obj, [&](auto fname, const auto &field) {
    using F = std::remove_cvref_t<decltype(field)>;
    // suffix _label — подпись соседнего поля, не данные.
    if (fname.size() > 6 &&
        fname.substr(fname.size() - 6) == std::string_view("_label"))
      return;
    size_t len = prefix;
    if (len > 0 && len + 1 < 128)
      path[len++] = '.';
    for (size_t i = 0; i < fname.size() && len + 1 < 128; ++i)
      path[len++] = fname[i];
    path[len] = '\0';
    const std::string_view full(path, len);
    // K-10 шаг 4 / K-14: маркер RenamedFrom — не данные, только старое имя.
    if constexpr (::fn::settings::IsRenameMarker<F>::value)
      return;
    if constexpr (IsConfigField<F>) {
      const auto snap = SnapshotOf(field);
      StashOne(w, full, ::fn::TypeTag<SnapshotT<F>>(), &snap, sizeof(snap));
    } else if constexpr (std::is_pointer_v<F>) {
      EmitLog(1, origin, full, ": pointer not carried across reload");
    } else if constexpr (std::is_same_v<F, ::fn::StopToken>) {
      EmitLog(1, origin, full, ": stop-token re-armed fresh, not carried");
    } else if constexpr (IsEntityHandle<F>) {
      const Handle h = ToHandle(field);
      StashOne(w, full, ::fn::TypeTag<Handle>(), &h, sizeof(h));
    } else if constexpr (std::is_arithmetic_v<F> || std::is_enum_v<F>) {
      StashOne(w, full, ::fn::TypeTag<F>(), &field, sizeof(field));
    } else if constexpr (::fn::Reflectable<F>) {
      StashFields(field, w, path, len, origin);
    } else {
      EmitLog(1, origin, full, ": type not stashable, default after reload");
    }
  });
}

// ---- Восстановление: совпало имя+тип — перенести, иначе default+лог ----

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <typename F>
bool RestoreLeaf(F &field, const Record *r, std::string_view full,
                 const char *origin) noexcept {
  if constexpr (IsConfigField<F>) {
    using S = SnapshotT<F>;
    // SAM-114 E17: снапшот для stash обязан быть тривиально копируемым.
    static_assert(std::is_trivially_copyable_v<S>,
                  "[SAM114-E17] Snapshot поля конфига обязан быть тривиально "
                  "копируемым: снапшот переносится в stash побайтово.");
    if (r && r->tag == ::fn::TypeTag<S>() && r->size == sizeof(S)) {
      S s{};
      for (size_t i = 0; i < sizeof(S); ++i)
        reinterpret_cast<uint8_t *>(&s)[i] = r->data[i];
      field.Restore(s);
      return true;
    }
    if (r)
      EmitLog(1, origin, full, ": type changed, default kept");
    else
      EmitLog(1, origin, full, ": new field, default value");
    return false;
  } else if constexpr (IsEntityHandle<F>) {
    if (r && r->tag == ::fn::TypeTag<Handle>() && r->size == sizeof(Handle)) {
      Handle h{};
      for (size_t i = 0; i < sizeof(Handle); ++i)
        reinterpret_cast<uint8_t *>(&h)[i] = r->data[i];
      // Перепроверка живым миром: протухшая ручка → default + лог.
      const bool ok = h.IsValid() && detail::g_Api &&
                      detail::g_Api->Entity_IsAlive &&
                      detail::g_Api->Entity_IsAlive(h);
      if (ok) {
        field = static_cast<F>(h);
        return true;
      }
      EmitLog(1, origin, full, ": handle no longer valid, default kept");
      return false;
    }
    if (r)
      EmitLog(1, origin, full, ": type changed, default kept");
    else
      EmitLog(1, origin, full, ": new field, default value");
    return false;
  } else if constexpr (std::is_arithmetic_v<F> || std::is_enum_v<F>) {
    if (r && r->tag == ::fn::TypeTag<F>() && r->size == sizeof(F)) {
      for (size_t i = 0; i < sizeof(F); ++i)
        reinterpret_cast<uint8_t *>(&field)[i] = r->data[i];
      return true;
    }
    if (r)
      EmitLog(1, origin, full, ": type changed, default kept");
    else
      EmitLog(1, origin, full, ": new field, default value");
    return false;
  } else if constexpr (::fn::Reflectable<F>) {
    return false; // рекурсию ведёт вызывающий RestoreFields
  } else {
    if (r)
      EmitLog(1, origin, full, ": type changed, default kept");
    return false;
  }
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <typename T>
void RestoreFields(T &obj, const Record *recs, size_t n, char *path,
                   size_t prefix, const char *origin) noexcept {
  static_assert(::fn::Reflectable<T>);
  ::fn::reflect::ForEachField(obj, [&](auto fname, auto &field) {
    using F = std::remove_cvref_t<decltype(field)>;
    if (fname.size() > 6 &&
        fname.substr(fname.size() - 6) == std::string_view("_label"))
      return;
    size_t len = prefix;
    if (len > 0 && len + 1 < 128)
      path[len++] = '.';
    for (size_t i = 0; i < fname.size() && len + 1 < 128; ++i)
      path[len++] = fname[i];
    path[len] = '\0';
    const std::string_view full(path, len);
    // K-10 шаг 4 / K-14: маркер RenamedFrom — не данные, только старое имя.
    if constexpr (::fn::settings::IsRenameMarker<F>::value)
      return;
    if constexpr (::fn::Reflectable<F> && !IsConfigField<F> &&
                  !IsEntityHandle<F> && !std::is_arithmetic_v<F> &&
                  !std::is_enum_v<F> && !std::is_pointer_v<F> &&
                  !std::is_same_v<F, ::fn::StopToken>) {
      RestoreFields(field, recs, n, path, len, origin);
    } else {
      RestoreLeaf(field, FindRecordAliased(obj, recs, n, full, fname, prefix),
                  full, origin);
    }
  });
}

// Удалённые поля: есть в блобе, нет в типе — в лог, без ошибки.
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <typename T>
void LogDropped(const T &obj, const Record *recs, size_t n,
                const char *origin) noexcept {
  static_assert(::fn::Reflectable<T>);
  char names[kMaxRecords][128]{};
  size_t count = 0;
  char path[128]{};
  const auto collect = [&](const auto &self, const auto &o, char *p,
                           size_t pre) -> void {
    ::fn::reflect::ForEachField(o, [&](auto fname, const auto &field) {
      using F = std::remove_cvref_t<decltype(field)>;
      if (fname.size() > 6 &&
          fname.substr(fname.size() - 6) == std::string_view("_label"))
        return;
      size_t len = pre;
      if (len > 0 && len + 1 < 128)
        p[len++] = '.';
      for (size_t i = 0; i < fname.size() && len + 1 < 128; ++i)
        p[len++] = fname[i];
      p[len] = '\0';
      if (count < kMaxRecords) {
        for (size_t i = 0; i <= len; ++i)
          names[count][i] = p[i];
        ++count;
      }
      if constexpr (::fn::Reflectable<F> && !IsConfigField<F> &&
                    !IsEntityHandle<F> && !std::is_arithmetic_v<F> &&
                    !std::is_enum_v<F> && !std::is_pointer_v<F> &&
                    !std::is_same_v<F, ::fn::StopToken>)
        self(self, field, p, len);
    });
  };
  collect(collect, obj, path, 0);
  for (size_t i = 0; i < n; ++i) {
    bool hit = false;
    for (size_t j = 0; j < count && !hit; ++j)
      hit = (recs[i].name == std::string_view(names[j]));
    if (!hit)
      EmitLog(1, origin, recs[i].name, ": removed field, value dropped");
  }
}

// ---- Публичные операции: stash / restore / persist ----

inline constexpr std::string_view kPluginRecordName = "@plugin";

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <typename T>
bool StashInstance(const T &obj, std::string_view plugin) noexcept {
  static_assert(::fn::Reflectable<T>);
  if (!detail::g_Api || !detail::g_Api->Reload_StashState ||
      !detail::g_Api->Mem_Alloc || !detail::g_Api->Mem_Free)
    return false;
  char path[128]{};
  Writer dry{};
  dry.PutHeader(0);
  dry.PutRecord(kPluginRecordName, Hash(plugin), nullptr, 0);
  StashFields(obj, dry, path, 0, nullptr); // сухой прогон: тихо
  Writer w{};
  w.out = static_cast<uint8_t *>(detail::g_Api->Mem_Alloc(dry.n, 1));
  if (!w.out)
    return false;
  w.PutHeader(dry.records);
  w.PutRecord(kPluginRecordName, Hash(plugin), nullptr, 0);
  StashFields(obj, w, path, 0, "stash");
  detail::g_Api->Reload_StashState(w.out, w.n);
  detail::g_Api->Mem_Free(w.out);
  return true;
}

// Деструктивное чтение stash хоста в объект; false — stash пуст/бит/чужой
// (чужой кладётся обратно через StashState, чтобы его забрал свой плагин).
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <typename T>
bool RestoreInstance(T &obj, std::string_view plugin) noexcept {
  static_assert(::fn::Reflectable<T>);
  if (!detail::g_Api || !detail::g_Api->Reload_TakeState ||
      !detail::g_Api->Reload_StashState || !detail::g_Api->Mem_Alloc ||
      !detail::g_Api->Mem_Free)
    return false;
  const size_t need = detail::g_Api->Reload_TakeState(nullptr, 0);
  if (!need || need > kStashCap)
    return false;
  uint8_t *buf = static_cast<uint8_t *>(detail::g_Api->Mem_Alloc(need, 1));
  if (!buf)
    return false;
  const size_t got = detail::g_Api->Reload_TakeState(buf, need);
  Record recs[kMaxRecords]{};
  const size_t n = ParseBlob(buf, got, recs, kMaxRecords);
  const bool own =
      n > 0 && recs[0].name == kPluginRecordName &&
      recs[0].tag == Hash(plugin) && recs[0].size == 0;
  if (!own) {
    detail::g_Api->Reload_StashState(buf, got); // чужой — вернуть на место
    detail::g_Api->Mem_Free(buf);
    return false;
  }
  char path[128]{};
  RestoreFields(obj, recs + 1, n - 1, path, 0, "reload");
  LogDropped(obj, recs + 1, n - 1, "reload");
  detail::g_Api->Mem_Free(buf);
  return true;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline Hash32 BlobKey(std::string_view plugin) noexcept {
  return Hash(plugin) ^ kConfigBlobSalt;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <typename Cfg> bool SavePersisted(const Cfg &cfg, std::string_view plugin) noexcept {
  static_assert(::fn::Reflectable<Cfg>);
  if (!detail::g_Api || !detail::g_Api->Storage_Set ||
      !detail::g_Api->Mem_Alloc || !detail::g_Api->Mem_Free)
    return false;
  char path[128]{};
  Writer dry{};
  dry.PutHeader(0);
  StashFields(cfg, dry, path, 0, nullptr); // сухой прогон: тихо
  uint8_t *buf = static_cast<uint8_t *>(detail::g_Api->Mem_Alloc(dry.n, 1));
  if (!buf)
    return false;
  Writer w{buf, 0};
  w.PutHeader(dry.records);
  StashFields(cfg, w, path, 0, "cfg");
  const bool ok =
      detail::g_Api->Storage_Set(BlobKey(plugin), buf, w.n);
  detail::g_Api->Mem_Free(buf);
  return ok;
}

// Неизвестные сохранённые поля игнорируются с записью в лог (внутри
// LogDropped), значения по умолчанию — при несовпадении имени/типа.
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <typename Cfg> bool LoadPersisted(Cfg &cfg, std::string_view plugin) noexcept {
  static_assert(::fn::Reflectable<Cfg>);
  if (!detail::g_Api || !detail::g_Api->Storage_Get ||
      !detail::g_Api->Mem_Alloc || !detail::g_Api->Mem_Free)
    return false;
  size_t need = 0;
  if (!detail::g_Api->Storage_Get(BlobKey(plugin), nullptr, 0, &need) || !need)
    return false;
  if (need > kStashCap)
    return false;
  uint8_t *buf = static_cast<uint8_t *>(detail::g_Api->Mem_Alloc(need, 1));
  if (!buf)
    return false;
  size_t got = 0;
  const bool ok =
      detail::g_Api->Storage_Get(BlobKey(plugin), buf, need, &got);
  if (ok && got) {
    Record recs[kMaxRecords]{};
    const size_t n = ParseBlob(buf, got, recs, kMaxRecords);
    char path[128]{};
    RestoreFields(cfg, recs, n, path, 0, "cfg");
    LogDropped(cfg, recs, n, "cfg");
  }
  detail::g_Api->Mem_Free(buf);
  return ok;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <typename T> bool SaveIfCfg(const T &obj, std::string_view plugin) noexcept {
  if constexpr (HasCfg<T>)
    return SavePersisted(obj.cfg, plugin);
  else
    return false;
}

// ---- Меню из Config: группа плагина + виджеты из тех же вербов ----

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <typename Cfg>
std::string_view FieldLabel(Cfg &cfg, std::string_view fname) noexcept {
  static_assert(::fn::Reflectable<Cfg>);
  std::string_view label = fname;
  char want[128]{};
  size_t wl = 0;
  for (size_t i = 0; i < fname.size() && wl + 1 < sizeof(want); ++i)
    want[wl++] = fname[i];
  const char tail[] = "_label";
  for (size_t i = 0; i < 6 && wl + 1 < sizeof(want); ++i)
    want[wl++] = tail[i];
  want[wl] = '\0';
  const std::string_view key(want, wl);
  ::fn::reflect::ForEachField(cfg, [&](auto n2, auto &f2) {
    if (n2 != key)
      return;
    using L = std::remove_cvref_t<decltype(f2)>;
    if constexpr (std::is_same_v<L, std::string_view>) {
      label = f2;
    } else if constexpr (std::is_same_v<L, const char *> ||
                         std::is_same_v<L, char *>) {
      if (f2)
        label = std::string_view(f2);
    }
  });
  return label;
}

// Поле — правда: после создания виджет доводится до значения поля (важно
// при смене типа поля между reload: виджет со старым kind переиспользуется
// хостом, поле обязано остаться восстановленным, а не прочитать чужой kind).
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline void BuildField(uint64_t group, std::string_view label, Toggle &f) {
  if (!detail::g_Api || !detail::g_Api->Menu_CreateWidget)
    return;
  const bool def = f.value;
  f.widget_ = detail::g_Api->Menu_CreateWidget(group, 0, label, &def);
  f.Set(f.value);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <typename U>
void BuildField(uint64_t group, std::string_view label, Slider<U> &f) {
  if (!detail::g_Api || !detail::g_Api->Menu_CreateWidget)
    return;
  const float init[3] = {Slider<U>::ToFloat(f.min_), Slider<U>::ToFloat(f.max_),
                         Slider<U>::ToFloat(f.value)};
  f.widget_ = detail::g_Api->Menu_CreateWidget(group, 2, label, init);
  f.Set(f.value);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline void BuildField(uint64_t group, std::string_view label, Key &f) {
  if (!detail::g_Api || !detail::g_Api->Menu_CreateWidget)
    return;
  struct KbInit {
    int32_t vk;
    uint8_t mode;
  };
  const KbInit init{f.vk, f.mode};
  f.widget_ = detail::g_Api->Menu_CreateWidget(group, 4, label, &init);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <typename E>
void BuildField(uint64_t group, std::string_view label, Choice<E> &f) {
  if (!detail::g_Api || !detail::g_Api->Menu_CreateCombo)
    return;
  int32_t idx = static_cast<int32_t>(f.value);
  if (idx < 0)
    idx = 0;
  if (!f.labels.empty() && idx >= static_cast<int32_t>(f.labels.size()))
    idx = static_cast<int32_t>(f.labels.size()) - 1;
  f.widget_ = detail::g_Api->Menu_CreateCombo(group, label, f.labels, idx);
  f.Set(f.value);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <typename Id, size_t N>
void BuildField(uint64_t group, std::string_view label,
                PriorityList<Id, N> &f) {
  if (!detail::g_Api || !detail::g_Api->Menu_CreatePriorityList)
    return;
  Hash32 raw[N]{};
  const size_t n = f.count_ < N ? f.count_ : N;
  for (size_t i = 0; i < n; ++i)
    raw[i] = static_cast<Hash32>(f.ids_[i]);
  f.widget_ = detail::g_Api->Menu_CreatePriorityList(
      group, label, std::span<const Hash32>(raw, n));
  f.PushToWidget();
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <typename Cfg>
void BuildFields(Cfg &cfg, uint64_t tab, uint64_t group) noexcept {
  static_assert(::fn::Reflectable<Cfg>);
  ::fn::reflect::ForEachField(cfg, [&](auto fname, auto &field) {
    using F = std::remove_cvref_t<decltype(field)>;
    if (fname.size() > 6 &&
        fname.substr(fname.size() - 6) == std::string_view("_label"))
      return;
    if constexpr (IsConfigField<F>) {
      BuildField(group, FieldLabel(cfg, fname), field);
    } else if constexpr (std::is_arithmetic_v<F> || std::is_enum_v<F> ||
                         IsEntityHandle<F> || std::is_pointer_v<F> ||
                         std::is_same_v<F, ::fn::StopToken>) {
      // Поле без виджета (скаляр состояния, ручка, указатель): в меню ему
      // показывать нечего, перенос/сохранение несёт блоб (StashFields).
    } else if constexpr (::fn::Reflectable<F>) {
      if (!detail::g_Api || !detail::g_Api->Menu_CreateGroup)
        return;
      const uint64_t sub =
          detail::g_Api->Menu_CreateGroup(tab, FieldLabel(cfg, fname));
      if (sub)
        BuildFields(field, sub, sub); // глубже — под свою подгруппу, не на таб
    } else {
      static_assert(!sizeof(F *),
                    "[SAM114-E18] dota::config: unsupported Config field "
                    "type — use Toggle, Slider<Unit>, Key, Choice<Enum>, "
                    "PriorityList<Id> or a nested aggregate (see "
                    "docs/sdk_v4_runtime_and_dx.md section 3.1)");
    }
  });
}

// Группа «Config» на табе плагина; возвращает id группы (0 — нет хоста).
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <typename Cfg> uint64_t BuildMenu(Cfg &cfg, std::string_view plugin) {
  static_assert(::fn::Reflectable<Cfg>);
  if (!detail::g_Api || !detail::g_Api->Menu_CreateTab ||
      !detail::g_Api->Menu_CreateGroup)
    return 0;
  const uint64_t tab =
      detail::g_Api->Menu_CreateTab("General", plugin, plugin);
  if (!tab)
    return 0;
  const uint64_t group = detail::g_Api->Menu_CreateGroup(tab, "Config");
  if (!group)
    return 0;
  BuildFields(cfg, tab, group);
  return group;
}

// Точка входа Plugin<T>: stash свежее диска — восстанавливаем его, иначе
// грузим persist; затем строим меню (дефы виджетов — из восстановленного).
// Состояние всего экземпляра переживает reload только если сам T —
// рефлектабельный агрегат; cfg грузится всегда.
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <typename T>
void WirePluginConfig(T &inst, std::string_view plugin) {
  if constexpr (HasCfg<T>) {
    bool restored = false;
    if constexpr (::fn::Reflectable<T>)
      restored = RestoreInstance(inst, plugin);
    if (!restored)
      LoadPersisted(inst.cfg, plugin);
    BuildMenu(inst.cfg, plugin);
  }
}

} // namespace dota::config

