#pragma once

// <dota/raw.hpp> — dota::raw: легальный путь эксперта к сырой памяти,
// сигнатурам, виртуальным методам и хукам движка (план v3 §A-23; было SAM-U, docs/sdk_next_steps.md
// §10). Это НЕ обход песочницы, а отдельный слой рядом с core/low:
// «нельзя в core, но можно в raw — с причиной, отчётом и без падений».
//
// Правила слоя
//  1. Каждая операция принимает первым аргументом причину
//     `raw::why<"текст">` (строка как NTTP). Текст попадает в реестр хоста
//     (raw::ledger, инспектор, лог) и в отчёт сборки
//     (tools/raw_report.py сканирует исходники плагинов на why<"...">).
//  2. Ни одна операция не падает и не возвращает молчаливый ноль: результат —
//     fn::Result<T, Fault> / fn::Option<T>. SEH-сбой, чужой/освобождённый
//     адрес, неоднозначная сигнатура — это Err(Fault{kind, addr, code}).
//  3. Доступ даёт capability kCapRaw: выдаёт хост (dev/локально — да, релиз —
//     нет) И плагин объявляет в манифесте (`DotaPluginCaps`, см. ниже).
//     Без бита вербы в таблице модуля равны nullptr, а вызовы возвращают
//     Err(Denied). Самоповышения нет: бит нельзя запросить вербом.
//  4. Всё, что ставится (Detour, VmtHook), — RAII; хост дополнительно снимает
//     хуки модуля при выгрузке (sweep), трамплин не переживает образ плагина.
//
// Манифест (одна строка в .cpp плагина, без макросов):
//     DOTA_EXPORT_ATTR const uint64_t DotaPluginCaps = dota::raw::kManifestCaps;
//
// Заголовок не входит в <dota/dota.hpp>: подключение видно в гейте.
//
// Эквиваленты в low-слое (для сравнения; raw добавляет защиту и причину):
//   low::GetField<T>(h, mod, hash)        — чтение поля сущности по хэндлу
//   raw::Peek<T>(why<"...">, addr)     — чтение T по сырому адресу под SEH
//   raw::RawOf(h)                      — хэндл -> сырой адрес (если жив)

#include "dota/coff_caps.hpp"
#include "dota/detail/abi_autogen.hpp"
#include "dota/field_traits.hpp"
#include "dota/schema_proxy.hpp"
#include "dota/types.hpp"
#include "dota/raw_abi.hpp"
#include "fn/option.hpp"
#include "fn/result.hpp"

#include <cstddef>
#include <cstdint>
#include <cstring>
#include <new>
#include <span>
#include <string_view>
#include <tuple>
#include <type_traits>
#include <utility>

namespace dota::raw {

using Fault = ::dota::UnsafeFault;
using FaultKind = ::dota::UnsafeFaultKind;
using PatternResult = ::dota::UnsafePatternResult;
using SectionInfo = ::dota::UnsafeSectionInfo;
using LedgerEntry = ::dota::UnsafeLedgerEntry;

// Манифест плагина (значение для экспортируемой константы DotaPluginCaps).
inline constexpr uint64_t kManifestCaps = ::dota::coff::kCapRaw;

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
constexpr std::string_view FaultName(FaultKind k) noexcept {
  switch (k) {
  case FaultKind::None: return "none";
  case FaultKind::Access: return "access violation";
  case FaultKind::Guard: return "guard page / stack";
  case FaultKind::Misaligned: return "misaligned access";
  case FaultKind::Illegal: return "illegal instruction";
  case FaultKind::Arith: return "arithmetic fault";
  case FaultKind::Other: return "other SEH exception";
  case FaultKind::BadArgs: return "bad arguments";
  case FaultKind::NotFound: return "not found";
  case FaultKind::Ambiguous: return "ambiguous (matched more than once)";
  case FaultKind::Denied: return "denied (kCapRaw not granted/declared)";
  case FaultKind::HookFailed: return "hook install failed";
  }
  return "unknown";
}

// ---------------------------------------------------------------------------
// Причина: `raw::why<"...">`. Текст — часть типа, в рантайме это
// string_view на .rdata плагина (хост копирует усечённую строку в реестр).
// ---------------------------------------------------------------------------
namespace detail {

template <size_t N> struct FixedStr {
  char v[N]{};
  constexpr FixedStr(const char (&s)[N]) noexcept {
    for (size_t i = 0; i < N; ++i)
      v[i] = s[i];
  }
  constexpr std::string_view view() const noexcept {
    return std::string_view(v, N - 1);
  }
};

} // namespace detail

template <detail::FixedStr S> struct Reason {
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  static constexpr std::string_view text = S.view();
  static_assert(!text.empty(), "raw::why<\"\">: причина не может быть пустой");
};

template <detail::FixedStr S> inline constexpr Reason<S> why{};

template <typename T> struct IsReason : std::false_type {};
template <detail::FixedStr S> struct IsReason<Reason<S>> : std::true_type {};
template <typename T>
concept ReasonTag = IsReason<std::remove_cvref_t<T>>::value;

// ---------------------------------------------------------------------------
// Addr — сырой адрес процесса. Арифметика явная; в Direct и COFF одинакова.
// ---------------------------------------------------------------------------
struct Addr {
  uint64_t value = 0;

  constexpr Addr() noexcept = default;
  constexpr explicit Addr(uint64_t v) noexcept : value(v) {}
  explicit Addr(const void *p) noexcept
      : value(static_cast<uint64_t>(reinterpret_cast<uintptr_t>(p))) {}

  constexpr explicit operator bool() const noexcept { return value != 0; }
  constexpr Addr operator+(uint64_t off) const noexcept { return Addr{value + off}; }
  constexpr Addr operator-(uint64_t off) const noexcept { return Addr{value - off}; }
  constexpr uint64_t operator-(Addr o) const noexcept { return value - o.value; }
  constexpr bool operator==(const Addr &) const noexcept = default;
  constexpr auto operator<=>(const Addr &) const noexcept = default;

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  template <typename P> P As() const noexcept {
    static_assert(std::is_pointer_v<P>, "Addr::As<T*>()");
    return reinterpret_cast<P>(static_cast<uintptr_t>(value));
  }
};

namespace detail {

inline const ::dota::detail::CoreApiTable *Api() noexcept {
  return ::dota::detail::g_Api;
}

inline Fault Denied() noexcept {
  Fault f{};
  f.kind = FaultKind::Denied;
  return f;
}

template <typename T> using Res = ::fn::Result<T, Fault>;

// Thunk-контексты для новых вербов A-23: причина едет в хост вместе с
// вызовом через Unsafe_Guard (реестр, verb=Call), а не остаётся в типе R.
// Всё тривиально копируемое, без захватов: COFF-safe.
template <typename T> struct FieldReadCtx {
  dota::Handle h;
  dota::Hash32 mod;
  dota::Hash32 field;
  T value{};
  bool ok = false;
};

template <typename T> void FieldReadThunk(void *p) noexcept {
  auto *c = static_cast<FieldReadCtx<T> *>(p);
  const dota::Hash32 path[1] = {c->field};
  c->value = ::dota::detail::ReadSchemaFieldByChain<T>(
      c->h, c->mod, std::span<const dota::Hash32>(path, 1), T{}, &c->ok);
}

template <typename Task> struct StepCtx {
  Task *task;
  bool done = false;
};

template <typename Task> void StepThunk(void *p) noexcept {
  auto *c = static_cast<StepCtx<Task> *>(p);
  c->done = c->task->Step();
}

template <typename Task> struct CancelCtx {
  Task *task;
};

template <typename Task> void CancelThunk(void *p) noexcept {
  static_cast<CancelCtx<Task> *>(p)->task->Cancel();
}

inline void TableThunk(void *p) noexcept {
  *static_cast<const dota::detail::CoreApiTable **>(p) = Api();
}

} // namespace detail

// Доступен ли слой сейчас (хост выдал kCapRaw и плагин его объявил).
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline bool Available() noexcept {
  const auto *api = detail::Api();
  return api && api->Mem_ReadGuarded && api->Unsafe_Guard;
}

// ---------------------------------------------------------------------------
// Чтение/запись памяти под SEH.
// ---------------------------------------------------------------------------

// Прочитать n байт в out. Err(Fault) вместо падения.
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <ReasonTag R>
detail::Res<void> Read(R, Addr from, void *out, size_t n) noexcept {
  const auto *api = detail::Api();
  if (!api || !api->Mem_ReadGuarded)
    return detail::Res<void>::Err(detail::Denied());
  Fault f{};
  if (!api->Mem_ReadGuarded(from.value, out, n, R::text, &f))
    return detail::Res<void>::Err(f);
  return detail::Res<void>::MakeOk();
}

// Копия T по адресу (без висячей ссылки): `Peek<CGameSceneNode>(why<"...">, a)`.
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <typename T, ReasonTag R>
  requires std::is_trivially_copyable_v<T>
detail::Res<T> Peek(R reason, Addr from) noexcept {
  alignas(T) unsigned char buf[sizeof(T)];
  auto r = Read(reason, from, buf, sizeof(T));
  if (r.IsErr())
    return detail::Res<T>::Err(r.Error());
  T value;
  std::memcpy(&value, buf, sizeof(T));
  return detail::Res<T>::Ok(value);
}

// Запись n байт. Страницы без права записи (код, .rdata) не патчатся молча:
// для кода есть Detour/VmtHook. Err(Access) вместо падения.
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <ReasonTag R>
detail::Res<void> Write(R, Addr to, const void *in, size_t n) noexcept {
  const auto *api = detail::Api();
  if (!api || !api->Mem_WriteGuarded)
    return detail::Res<void>::Err(detail::Denied());
  Fault f{};
  if (!api->Mem_WriteGuarded(to.value, in, n, R::text, &f))
    return detail::Res<void>::Err(f);
  return detail::Res<void>::MakeOk();
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <typename T, ReasonTag R>
  requires std::is_trivially_copyable_v<T>
detail::Res<void> Poke(R reason, Addr to, const T &value) noexcept {
  return Write(reason, to, &value, sizeof(T));
}

// Цепочка указателей: base -> *(base+o0) -> *(.. + o1) ... -> адрес.
// Каждый шаг читается под SEH. Обрыв (сбой чтения или нулевой указатель
// ПЕРЕД последним шагом) — Err с адресом обрыва; нулевой результат
// последнего шага — законный Ok(Addr{0}).
template <ReasonTag R, typename... Offs>
  requires(std::is_convertible_v<Offs, uint64_t> && ...)
detail::Res<Addr> Follow(R reason, Addr base, Offs... offsets) noexcept {
  Addr cur = base;
  Fault bad{};
  bool failed = false;
  size_t left = sizeof...(Offs);
  auto step = [&](uint64_t off) noexcept {
    if (failed)
      return;
    if (!cur && left != sizeof...(Offs)) {
      bad.kind = FaultKind::NotFound; // промежуточный нулевой указатель
      bad.addr = off;
      failed = true;
      return;
    }
    auto p = Peek<uint64_t>(reason, cur + off);
    if (p.IsErr()) {
      bad = p.Error();
      failed = true;
      return;
    }
    cur = Addr{p.Value()};
    --left;
  };
  (step(static_cast<uint64_t>(offsets)), ...);
  if (failed)
    return detail::Res<Addr>::Err(bad);
  return detail::Res<Addr>::Ok(cur);
}

// Хэндл сущности -> сырой адрес объекта (если жив) и обратно.
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline ::fn::Option<Addr> RawOf(::dota::Handle h) noexcept {
  const auto *api = detail::Api();
  if (!api || !api->Schema_ResolveRawPtr)
    return std::nullopt;
  void *p = api->Schema_ResolveRawPtr(h);
  if (!p)
    return std::nullopt;
  return Addr{p};
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline ::fn::Option<::dota::Handle> HandleOf(Addr a) noexcept {
  const auto *api = detail::Api();
  if (!api || !api->Schema_HandleFromRawPtr || !a)
    return std::nullopt;
  const ::dota::Handle h = api->Schema_HandleFromRawPtr(a.As<const void *>());
  if (!h.IsValid())
    return std::nullopt;
  return h;
}

// ---------------------------------------------------------------------------
// Вызов функции и виртуального метода под SEH.
//   CallAt<R(Args...)>(why<"...">, fn_addr, args...)
//   VCall<R(Args...)>(why<"...">, object, slot, args...)   // this — неявно
// Типизированно: любые аргументы/возврат (в т.ч. float/struct), без
// маршалинга. Сбой внутри цели (AV, деление на ноль) -> Err(Fault).
// ---------------------------------------------------------------------------
namespace detail {

template <typename R, typename... Args> struct CallFrame {
  using Fn = R (*)(Args...);
  Fn fn;
  std::tuple<Args...> args;
  alignas(R) unsigned char ret[sizeof(R)]; // не конструируется до вызова

  static void Thunk(void *p) noexcept {
    auto *self = static_cast<CallFrame *>(p);
    ::new (static_cast<void *>(self->ret))
        R(std::apply(self->fn, std::move(self->args)));
  }
};

template <typename... Args> struct CallFrame<void, Args...> {
  using Fn = void (*)(Args...);
  Fn fn;
  std::tuple<Args...> args;

  static void Thunk(void *p) noexcept {
    auto *self = static_cast<CallFrame *>(p);
    std::apply(self->fn, std::move(self->args));
  }
};

template <typename R, typename... Args, ReasonTag Why>
Res<R> Invoke(Why, uint64_t target, Args... args) noexcept {
  const auto *api = Api();
  if (!api || !api->Unsafe_Guard)
    return Res<R>::Err(Denied());
  using Frame = CallFrame<R, Args...>;
  Frame frame{reinterpret_cast<typename Frame::Fn>(
                  static_cast<uintptr_t>(target)),
              std::tuple<Args...>(std::move(args)...)};
  Fault f{};
  if (!api->Unsafe_Guard(&Frame::Thunk, &frame, target, Why::text, &f))
    return Res<R>::Err(f);
  if constexpr (std::is_void_v<R>) {
    return Res<void>::MakeOk();
  } else {
    return Res<R>::Ok(*reinterpret_cast<R *>(frame.ret));
  }
}

template <typename Sig> struct CallTraits;
template <typename R, typename... Args> struct CallTraits<R(Args...)> {
  using Ret = R;
  template <ReasonTag Why>
  static Res<R> CallAt(Why w, Addr fn, Args... a) noexcept {
    return Invoke<R, Args...>(w, fn.value, std::move(a)...);
  }
  template <ReasonTag Why>
  static Res<R> VCall(Why w, Addr object, uint32_t slot, Args... a) noexcept {
    auto vt = Peek<uint64_t>(w, object);
    if (vt.IsErr())
      return Res<R>::Err(vt.Error());
    auto fn = Peek<uint64_t>(w, Addr{vt.Value()} + uint64_t{slot} * 8u);
    if (fn.IsErr())
      return Res<R>::Err(fn.Error());
    if (fn.Value() == 0) {
      Fault f{};
      f.kind = FaultKind::NotFound;
      f.addr = vt.Value() + uint64_t{slot} * 8u;
      return Res<R>::Err(f);
    }
    // this — первый аргумент (x64: RCX), как у thiscall MSVC.
    return Invoke<R, void *, Args...>(w, fn.Value(), object.As<void *>(),
                                      std::move(a)...);
  }
};

} // namespace detail

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <typename Sig, ReasonTag Why, typename... A>
auto CallAt(Why w, Addr fn, A &&...a) noexcept {
  return detail::CallTraits<Sig>::CallAt(w, fn, std::forward<A>(a)...);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <typename Sig, ReasonTag Why, typename... A>
auto VCall(Why w, Addr object, uint32_t slot, A &&...a) noexcept {
  return detail::CallTraits<Sig>::VCall(w, object, slot, std::forward<A>(a)...);
}

// Адрес виртуального метода без вызова (для сравнения/логов).
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <ReasonTag R>
detail::Res<Addr> VSlot(R reason, Addr object, uint32_t slot) noexcept {
  auto vt = Peek<uint64_t>(reason, object);
  if (vt.IsErr())
    return detail::Res<Addr>::Err(vt.Error());
  auto fn = Peek<uint64_t>(reason, Addr{vt.Value()} + uint64_t{slot} * 8u);
  if (fn.IsErr())
    return detail::Res<Addr>::Err(fn.Error());
  return detail::Res<Addr>::Ok(Addr{fn.Value()});
}

// ---------------------------------------------------------------------------
// Модули и сигнатуры (libhat на стороне хоста).
// ---------------------------------------------------------------------------
using ModuleId = ::dota::Hash32;

// Имя модуля в нижнем регистре: Module("client.dll").
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
constexpr ModuleId Module(std::string_view lower_case_name) noexcept {
  return ::dota::Hash(lower_case_name);
}

struct ModuleView {
  ::dota::UnsafeModuleInfo info{};

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  Addr Base() const noexcept { return Addr{info.base}; }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  uint32_t Size() const noexcept { return info.size; }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool Contains(Addr a) const noexcept {
    return a.value >= info.base && a.value < info.base + info.size;
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  uint32_t SectionCount() const noexcept { return info.section_count; }
  // Секция по PE-имени (".text"): диапазон абсолютных адресов.
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  ::fn::Option<std::pair<Addr, uint32_t>> Section(std::string_view name) const noexcept {
    const uint32_t n = info.section_count < ::dota::kUnsafeMaxSections
                           ? info.section_count
                           : static_cast<uint32_t>(::dota::kUnsafeMaxSections);
    for (uint32_t i = 0; i < n; ++i) {
      std::string_view s(info.sections[i].name, 8);
      if (const size_t z = s.find('\0'); z != std::string_view::npos)
        s = s.substr(0, z);
      if (s == name)
        return std::pair<Addr, uint32_t>{Addr{info.base + info.sections[i].rva},
                                         info.sections[i].size};
    }
    return std::nullopt;
  }
};

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <ReasonTag R>
::fn::Option<ModuleView> ModuleInfo(R, ModuleId module) noexcept {
  const auto *api = detail::Api();
  if (!api || !api->Module_Info)
    return std::nullopt;
  ModuleView v{};
  if (!api->Module_Info(module, R::text, &v.info))
    return std::nullopt;
  return v;
}

struct PatternOptions {
  bool first_match = false; // не требовать exactly-once
  bool exec_only = false;   // только исполняемые секции
  bool no_cache = false;
};

struct PatternHit {
  Addr addr;
  uint32_t rva = 0; // для отчёта; не хардкодить
  uint32_t matches = 0;
  bool cached = false;
};

// Сигнатура "48 8B ?? ?? 89" в модуле. По умолчанию exactly-once: 0 или 2+
// совпадений — Err(NotFound/Ambiguous). Адрес выведен из байтов, как и у хоста
// (patterns.json): правило «ноль хардкода» не нарушается.
template <ReasonTag R>
detail::Res<PatternHit> FindPattern(R, ModuleId module, std::string_view signature,
                                    PatternOptions opt = {}) noexcept {
  const auto *api = detail::Api();
  if (!api || !api->Pattern_Resolve)
    return detail::Res<PatternHit>::Err(detail::Denied());
  uint32_t flags = 0;
  if (opt.first_match) flags |= ::dota::kPatFirstMatch;
  if (opt.exec_only) flags |= ::dota::kPatExecOnly;
  if (opt.no_cache) flags |= ::dota::kPatNoCache;
  PatternResult out{};
  Fault f{};
  if (!api->Pattern_Resolve(module, signature, flags, R::text, &out, &f))
    return detail::Res<PatternHit>::Err(f);
  return detail::Res<PatternHit>::Ok(PatternHit{Addr{out.addr}, out.rva,
                                                out.matches, out.cached != 0});
}

// Относительная ссылка внутри инструкции: `call rel32` / `lea reg,[rip+rel32]`.
// `at` — адрес rel32; результат — цель = at + 4 + rel32.
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <ReasonTag R>
detail::Res<Addr> ResolveRel32(R reason, Addr at) noexcept {
  auto rel = Peek<int32_t>(reason, at);
  if (rel.IsErr())
    return detail::Res<Addr>::Err(rel.Error());
  return detail::Res<Addr>::Ok(
      Addr{at.value + 4u + static_cast<uint64_t>(static_cast<int64_t>(rel.Value()))});
}

// ---------------------------------------------------------------------------
// Detour (inline-хук, safetyhook в хосте) — RAII.
//   auto d = raw::Detour<int(void*, float)>::Install(why<"...">, target, &Hook);
//   int Hook(void* self, float x) { return d->Original(self, x) + 1; }
// ---------------------------------------------------------------------------
template <typename Sig> class Detour;

template <typename R, typename... Args> class Detour<R(Args...)> {
public:
  using Fn = R (*)(Args...);

  Detour() noexcept = default;
  Detour(const Detour &) = delete;
  Detour &operator=(const Detour &) = delete;
  Detour(Detour &&o) noexcept : id_(o.id_), orig_(o.orig_) {
    o.id_ = 0;
    o.orig_ = nullptr;
  }
  Detour &operator=(Detour &&o) noexcept {
    if (this != &o) {
      Remove();
      id_ = o.id_;
      orig_ = o.orig_;
      o.id_ = 0;
      o.orig_ = nullptr;
    }
    return *this;
  }
  ~Detour() { Remove(); }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  template <ReasonTag Why>
  [[nodiscard]] static detail::Res<Detour> Install(Why, Addr target,
                                                    Fn hook) noexcept {
    const auto *api = detail::Api();
    if (!api || !api->Detour_Install)
      return detail::Res<Detour>::Err(detail::Denied());
    void *orig = nullptr;
    Fault f{};
    const uint64_t id = api->Detour_Install(
        target.value, reinterpret_cast<void *>(hook), &orig, Why::text, &f);
    if (id == 0)
      return detail::Res<Detour>::Err(f);
    Detour d;
    d.id_ = id;
    d.orig_ = reinterpret_cast<Fn>(orig);
    return detail::Res<Detour>::Ok(std::move(d));
  }

  explicit operator bool() const noexcept { return id_ != 0; }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  Fn Original() const noexcept { return orig_; }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  R Call(Args... a) const { return orig_(std::forward<Args>(a)...); }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void Remove() noexcept {
    if (id_ == 0)
      return;
    const auto *api = detail::Api();
    if (api && api->Detour_Remove)
      api->Detour_Remove(id_);
    id_ = 0;
    orig_ = nullptr;
  }

private:
  uint64_t id_ = 0;
  Fn orig_ = nullptr;
};

// ---------------------------------------------------------------------------
// VmtHook: подмена слота виртуальной таблицы одного объекта (клон VMT) — RAII.
//   auto h = raw::VmtHook<float(float)>::Install(why<"...">, obj, 12, &Hook);
//   float Hook(void* self, float x) { return h->Call(self, x); }
// `Sig` — без this; хук и оригинал принимают `void* self` первым аргументом.
// ---------------------------------------------------------------------------
template <typename Sig> class VmtHook;

template <typename R, typename... Args> class VmtHook<R(Args...)> {
public:
  using Fn = R (*)(void *, Args...);

  VmtHook() noexcept = default;
  VmtHook(const VmtHook &) = delete;
  VmtHook &operator=(const VmtHook &) = delete;
  VmtHook(VmtHook &&o) noexcept : id_(o.id_), orig_(o.orig_) {
    o.id_ = 0;
    o.orig_ = nullptr;
  }
  VmtHook &operator=(VmtHook &&o) noexcept {
    if (this != &o) {
      Remove();
      id_ = o.id_;
      orig_ = o.orig_;
      o.id_ = 0;
      o.orig_ = nullptr;
    }
    return *this;
  }
  ~VmtHook() { Remove(); }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  template <ReasonTag Why>
  [[nodiscard]] static detail::Res<VmtHook> Install(Why, Addr object,
                                                     uint32_t slot,
                                                     Fn hook) noexcept {
    const auto *api = detail::Api();
    if (!api || !api->VmtHook_Install)
      return detail::Res<VmtHook>::Err(detail::Denied());
    void *orig = nullptr;
    Fault f{};
    const uint64_t id = api->VmtHook_Install(
        object.value, slot, reinterpret_cast<void *>(hook), &orig, Why::text, &f);
    if (id == 0)
      return detail::Res<VmtHook>::Err(f);
    VmtHook h;
    h.id_ = id;
    h.orig_ = reinterpret_cast<Fn>(orig);
    return detail::Res<VmtHook>::Ok(std::move(h));
  }

  explicit operator bool() const noexcept { return id_ != 0; }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  Fn Original() const noexcept { return orig_; }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  R Call(void *self, Args... a) const {
    return orig_(self, std::forward<Args>(a)...);
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void Remove() noexcept {
    if (id_ == 0)
      return;
    const auto *api = detail::Api();
    if (api && api->VmtHook_Remove)
      api->VmtHook_Remove(id_);
    id_ = 0;
    orig_ = nullptr;
  }

private:
  uint64_t id_ = 0;
  Fn orig_ = nullptr;
};

// ---------------------------------------------------------------------------
// Сырые поля схем, ручные шаги задач, прямые вызовы X-таблицы (план v3 §A-23).
// Всё ниже требует kCapRaw: без выданного хостом И объявленного в манифесте
// права возвращает пусто/ложь/nullptr. Причина why<"..."> едет в хост вместе
// с вызовом через Unsafe_Guard: попадает в реестр причин (raw::ledger,
// verb=Call — его видит инспектор), в лог хоста и в отчёт сборки
// (tools/raw_report.py). Без верба Guard (нет kCapRaw в копии таблицы модуля)
// всё ниже отказывает, а не выполняется напрямую.
// ---------------------------------------------------------------------------

// What: сырое поле схемы по типизированному id — то же, что хост и так наблюдает.
// Поле — compile-time FNV-enum dota::schema::FieldId (никаких строк и сырых
// Hash32 в месте вызова); тип значения — FieldTrait<Id>::ValueType.
// Low-level: Schema_ReadField внутри Unsafe_Guard-thunk (+ Handle/WorldPos
// wire-конверсия, как у low::GetField); причина — в реестре хоста.
// Cost: один верб Guard + одно чтение поля, без аллокаций.
// Thread: игровой поток (фаза тика), как любое чтение полей сущностей.
// Unit: —
// Thread level: Game
// Phase: игровой поток (фаза тика), как любое чтение полей сущностей.
// Price: Cheap — один верб Guard + одно чтение поля, без аллокаций.
// Source: —
// Since: —
template <schema::FieldId Id, ReasonTag R,
          typename T = typename schema::FieldTrait<Id>::ValueType>
  requires std::is_trivially_copyable_v<T>
fn::Option<T> Field(R, dota::Handle h, dota::Hash32 mod) noexcept {
  const auto *api = detail::Api();
  if (!Available() || !api->Schema_ReadField)
    return fn::Option<T>{};
  detail::FieldReadCtx<T> ctx{h, mod, static_cast<dota::Hash32>(Id), T{}, false};
  Fault f{};
  if (!api->Unsafe_Guard(&detail::FieldReadThunk<T>, &ctx, h.raw, R::text, &f))
    return fn::Option<T>{};
  if (!ctx.ok)
    return fn::Option<T>{};
  return fn::Option<T>{ctx.value};
}

// What: ручной шаг задачи — продвинуть фрейм до следующего ожидания.
// Low-level: task.Step() внутри Unsafe_Guard-thunk (SEH-остров хоста +
// причина в реестре, verb=Call); без верба Guard — отказ, не прямой вызов.
// Cost: один верб Guard сверх стоимости самого шага.
// Thread: любой, где законен task.Step().
// Unit: —
// Thread level: Any
// Phase: —
// Price: один верб Guard сверх стоимости самого шага.
// Source: —
// Since: —
template <ReasonTag R, typename Task>
bool Step(R, Task &task) noexcept(noexcept(task.Step())) {
  const auto *api = detail::Api();
  if (!Available())
    return false;
  detail::StepCtx<Task> ctx{&task, false};
  Fault f{};
  if (!api->Unsafe_Guard(&detail::StepThunk<Task>, &ctx,
                          static_cast<uint64_t>(reinterpret_cast<uintptr_t>(&task)),
                          R::text, &f))
    return false;
  return ctx.done;
}

// What: ручная отмена задачи с размоткой Defer-цепочки.
// Low-level: task.Cancel() внутри Unsafe_Guard-thunk (SEH-остров хоста +
// причина в реестре, verb=Call); без верба Guard — отказ, не прямой вызов.
// Cost: один верб Guard сверх стоимости самой отмены.
// Thread: любой, где законен task.Cancel().
// Unit: —
// Thread level: Any
// Phase: —
// Price: один верб Guard сверх стоимости самой отмены.
// Source: —
// Since: —
template <ReasonTag R, typename Task>
bool Cancel(R, Task &task) noexcept(noexcept(task.Cancel())) {
  const auto *api = detail::Api();
  if (!Available())
    return false;
  detail::CancelCtx<Task> ctx{&task};
  Fault f{};
  if (!api->Unsafe_Guard(&detail::CancelThunk<Task>, &ctx,
                          static_cast<uint64_t>(reinterpret_cast<uintptr_t>(&task)),
                          R::text, &f))
    return false;
  return true;
}

// What: прямой доступ к X-таблице вербов — единственный легальный путь
// вызывать вербы напрямую из плагина (план v3 §A-23).
// Low-level: указатель таблицы через Unsafe_Guard-thunk (причина в реестре,
// verb=Call); вызовы через таблицу — обычные вербы со своими причинами.
// Cost: один верб Guard на вызов (таблицу обычно получают один раз и кэшируют).
// Thread: как у вызываемого верба.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Costly — один верб Guard на вызов (таблицу обычно получают один раз и кэшируют).
// Source: —
// Since: —
template <ReasonTag R>
const dota::detail::CoreApiTable *Table(R) noexcept {
  const auto *api = detail::Api();
  if (!Available())
    return nullptr;
  const dota::detail::CoreApiTable *out = nullptr;
  Fault f{};
  if (!api->Unsafe_Guard(&detail::TableThunk, &out,
                          static_cast<uint64_t>(reinterpret_cast<uintptr_t>(api)),
                          R::text, &f))
    return nullptr;
  return out;
}

// ---------------------------------------------------------------------------
// Реестр причин хоста (то же, что видит инспектор): кто, что и зачем делал.
// ---------------------------------------------------------------------------
namespace ledger {

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline size_t Count() noexcept {
  const auto *api = detail::Api();
  return api && api->Unsafe_LedgerCount ? api->Unsafe_LedgerCount() : 0;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline ::fn::Option<LedgerEntry> At(size_t index) noexcept {
  const auto *api = detail::Api();
  if (!api || !api->Unsafe_LedgerAt)
    return std::nullopt;
  LedgerEntry e{};
  if (!api->Unsafe_LedgerAt(index, &e))
    return std::nullopt;
  return e;
}

} // namespace ledger

} // namespace dota::raw
