// SAM-206: логика <dota/raw.hpp> без хоста и без игры (фейковая таблица вербов).
//
// Проверяет то, что принадлежит заголовку, а не хосту: Reason как NTTP,
// Err вместо падения, Denied без вербов, маршалинг VCall/CallAt (float, void,
// this), RAII Detour/VmtHook (снятие в деструкторе, move), Follow, Addr,
// Field/Step/Cancel/Table под гейтом kCapRaw (Denied без вербов, Ok с вербами).
// SEH, libhat и safetyhook проверяет Suite RAW в fentanyl_sdk_tests.cpp.

#include <dota/raw.hpp>

#include <dota/generated/schema_field_ids.gen.hpp>
#include <dota/generated/schema_field_traits.gen.hpp>
#include <dota/low.hpp>

#include <cstdio>
#include <cstring>
#include <span>
#include <string>
#include <vector>

namespace {

int g_failures = 0;
#define CHECK(expr)                                                            \
  do {                                                                         \
    if (!(expr)) {                                                             \
      ++g_failures;                                                            \
      std::fprintf(stderr, "[FAIL] line %d: %s\n", __LINE__, #expr);           \
    }                                                                          \
  } while (0)

using namespace dota::raw;

// ---- фейковый хост -------------------------------------------------------
std::vector<std::string> g_reasons;
int g_removed = 0;
uint64_t g_next_id = 1;

bool Readable(uint64_t a, size_t n) { return a >= 0x10000 && n > 0; }

bool FakeRead(uint64_t addr, void *out, size_t n, std::string_view reason,
              dota::UnsafeFault *f) {
  g_reasons.emplace_back(reason);
  if (!Readable(addr, n)) {
    f->kind = FaultKind::Access;
    f->addr = addr;
    return false;
  }
  std::memcpy(out, reinterpret_cast<const void *>(static_cast<uintptr_t>(addr)), n);
  return true;
}
bool FakeWrite(uint64_t addr, const void *in, size_t n, std::string_view reason,
               dota::UnsafeFault *f) {
  g_reasons.emplace_back(reason);
  if (!Readable(addr, n)) {
    f->kind = FaultKind::Access;
    f->addr = addr;
    return false;
  }
  std::memcpy(reinterpret_cast<void *>(static_cast<uintptr_t>(addr)), in, n);
  return true;
}
bool FakeGuard(void (*thunk)(void *), void *ctx, uint64_t, std::string_view reason,
               dota::UnsafeFault *) {
  g_reasons.emplace_back(reason);
  thunk(ctx);
  return true;
}
uint64_t FakeDetour(uint64_t target, void *, void **orig, std::string_view,
                    dota::UnsafeFault *f) {
  if (!target) {
    f->kind = FaultKind::BadArgs;
    return 0;
  }
  *orig = reinterpret_cast<void *>(static_cast<uintptr_t>(target));
  return g_next_id++;
}
bool FakeRemove(uint64_t) {
  ++g_removed;
  return true;
}

// ---- цели ----------------------------------------------------------------
struct Obj {
  void **vtbl;
  int base;
};
int VAdd(void *self, int x) { return static_cast<Obj *>(self)->base + x; }
float VScale(void *self, float k, double d) {
  return static_cast<float>(static_cast<Obj *>(self)->base) * k + static_cast<float>(d);
}
int g_void_hits = 0;
void VVoid(void *, int n) { g_void_hits += n; }
int Plain(int a, int b) { return a * b; }
int HookStub(int a, int b) { return a - b; }

bool FakeSchemaRead(dota::Handle h, dota::Hash32 mod,
                    std::span<const dota::Hash32> chain, void *out, size_t n) {
  (void)mod;
  if (!h.IsValid() || chain.empty() || n != sizeof(int32_t))
    return false;
  if (chain[0] !=
      static_cast<dota::Hash32>(dota::schema::FieldId::m_iHealth))
    return false;
  *static_cast<int32_t *>(out) = 1337;
  return true;
}

struct FakeTask {
  int steps = 0;
  int cancels = 0;
  bool Step() noexcept {
    ++steps;
    return true;
  }
  void Cancel() noexcept { ++cancels; }
};

} // namespace

int main() {
  // Без таблицы: Denied, не падение.
  {
    int v = 5;
    auto r = Peek<int>(why<"header test: no table at all">, Addr{&v});
    CHECK(r.IsErr() && r.Error().kind == FaultKind::Denied);
    CHECK(!Available());
    CHECK(ledger::Count() == 0);
    // Новые вербы A-23 без kCapRaw: пусто/ложь/nullptr, задача не тронута.
    dota::Handle h;
    h.raw = 1;
    auto f = Field<dota::schema::FieldId::m_iHealth>(
        why<"header test: field denied">, h, dota::low::kClientMod());
    CHECK(!f.HasValue());
    FakeTask t;
    CHECK(!Step(why<"header test: step denied">, t) && t.steps == 0);
    CHECK(!Cancel(why<"header test: cancel denied">, t) && t.cancels == 0);
    CHECK(Table(why<"header test: table denied">) == nullptr);
  }

  dota::detail::CoreApiTable table{};
  table.Mem_ReadGuarded = &FakeRead;
  table.Mem_WriteGuarded = &FakeWrite;
  table.Unsafe_Guard = &FakeGuard;
  table.Schema_ReadField = &FakeSchemaRead;
  table.Detour_Install = &FakeDetour;
  table.Detour_Remove = &FakeRemove;
  dota::detail::g_Api = &table;
  CHECK(Available());

  // Reason как NTTP: текст доезжает до верба без аллокаций.
  {
    int v = 41;
    auto r = Peek<int>(why<"header test: reason text">, Addr{&v});
    CHECK(r.IsOk() && r.Value() == 41);
    CHECK(!g_reasons.empty() && g_reasons.back() == "header test: reason text");
    static_assert(Reason<"abc">::text == "abc");
    static_assert(ReasonTag<decltype(why<"abc">)>);
    static_assert(!ReasonTag<int>);
  }

  // Err вместо падения; Poke; Follow.
  {
    auto bad = Peek<int>(why<"header test: low page">, Addr{uint64_t{8}});
    CHECK(bad.IsErr() && bad.Error().kind == FaultKind::Access && bad.Error().addr == 8);
    int slot = 1;
    CHECK(Poke(why<"header test: poke int">, Addr{&slot}, 9).IsOk() && slot == 9);
    struct N { N *next; int x; };
    N c{nullptr, 3}, b{&c, 2}, a{&b, 1};
    auto f = Follow(why<"header test: follow two hops">, Addr{&a}, 0, 0);
    CHECK(f.IsOk() && f.Value() == Addr{&c});
    auto last_null = Follow(why<"header test: follow ends in null">, Addr{&a}, 0, 0, 0);
    CHECK(last_null.IsOk() && !last_null.Value());
    auto broken = Follow(why<"header test: follow through null">, Addr{&a}, 0, 0, 0, 0);
    CHECK(broken.IsErr() && broken.Error().kind == FaultKind::NotFound);
  }

  // CallAt / VCall: this неявный, float/double, void, слот.
  {
    alignas(16) void *vt[4] = {reinterpret_cast<void *>(&VAdd),
                               reinterpret_cast<void *>(&VScale),
                               reinterpret_cast<void *>(&VVoid), nullptr};
    Obj o{vt, 10};
    auto add = VCall<int(int)>(why<"header test: vcall add">, Addr{&o}, 0u, 5);
    CHECK(add.IsOk() && add.Value() == 15);
    auto sc = VCall<float(float, double)>(why<"header test: vcall float">, Addr{&o},
                                          1u, 2.0f, 0.5);
    CHECK(sc.IsOk() && sc.Value() == 20.5f);
    auto vd = VCall<void(int)>(why<"header test: vcall void">, Addr{&o}, 2u, 4);
    CHECK(vd.IsOk() && g_void_hits == 4);
    auto empty = VCall<int(int)>(why<"header test: vcall empty slot">, Addr{&o}, 3u, 1);
    CHECK(empty.IsErr() && empty.Error().kind == FaultKind::NotFound);
    auto at = CallAt<int(int, int)>(why<"header test: callat plain">,
                                    Addr{reinterpret_cast<void *>(&Plain)}, 6, 7);
    CHECK(at.IsOk() && at.Value() == 42);
    auto slotaddr = VSlot(why<"header test: vslot">, Addr{&o}, 0u);
    CHECK(slotaddr.IsOk() && slotaddr.Value() == Addr{reinterpret_cast<void *>(&VAdd)});
  }

  // Detour: RAII (деструктор и move снимают ровно один раз), Err без верба.
  {
    g_removed = 0;
    {
      auto inst = Detour<int(int, int)>::Install(
          why<"header test: detour raii">,
          Addr{reinterpret_cast<void *>(&Plain)}, &HookStub);
      CHECK(inst.IsOk());
      Detour<int(int, int)> d = std::move(inst.Value());
      CHECK(d);
      CHECK(d.Call(3, 4) == 12); // оригинал — фейковый трамплин = Plain
      Detour<int(int, int)> moved = std::move(d);
      CHECK(!d && moved);
      CHECK(g_removed == 0);
    }
    CHECK(g_removed == 1);
    auto bad = Detour<int(int, int)>::Install(why<"header test: detour null">, Addr{},
                                              &HookStub);
    CHECK(bad.IsErr() && bad.Error().kind == FaultKind::BadArgs);
    // Верб модуля обнулён (kCapRaw не выдан): Denied.
    table.Detour_Install = nullptr;
    auto den = Detour<int(int, int)>::Install(
        why<"header test: detour denied">, Addr{reinterpret_cast<void *>(&Plain)},
        &HookStub);
    CHECK(den.IsErr() && den.Error().kind == FaultKind::Denied);
    table.Detour_Install = &FakeDetour;
  }

  // Field/Step/Cancel/Table с kCapRaw: чтение поля, шаги, прямой доступ.
  // Причина едет в хост через Unsafe_Guard: фейк пишет её в g_reasons.
  {
    dota::Handle h;
    h.raw = 1;
    auto f = Field<dota::schema::FieldId::m_iHealth>(
        why<"header test: field ok">, h, dota::low::kClientMod());
    CHECK(f.HasValue() && f.Value() == 1337);
    CHECK(!g_reasons.empty() &&
          g_reasons.back() == "header test: field ok");
    auto miss = Field<dota::schema::FieldId::m_iHealthMax>(
        why<"header test: field unknown">, h, dota::low::kClientMod());
    CHECK(!miss.HasValue());
    dota::Handle dead;
    auto gone = Field<dota::schema::FieldId::m_iHealth>(
        why<"header test: field dead handle">, dead, dota::low::kClientMod());
    CHECK(!gone.HasValue());
    FakeTask t;
    CHECK(Step(why<"header test: step ok">, t) && t.steps == 1);
    CHECK(Cancel(why<"header test: cancel ok">, t) && t.cancels == 1);
    CHECK(Table(why<"header test: table ok">) == &table);
    CHECK(!g_reasons.empty() && g_reasons.back() == "header test: table ok");
  }

  // Addr: арифметика и приведение.
  {
    constexpr Addr a{uint64_t{100}};
    static_assert((a + 28).value == 128);
    static_assert((a - 36).value == 64);
    static_assert(Addr{uint64_t{200}} - a == 100);
    static_assert(Addr{} == Addr{uint64_t{0}});
    CHECK(!Addr{});
    int x = 0;
    CHECK(Addr{&x}.As<int *>() == &x);
  }

  static_assert(Module("client.dll") == dota::Hash("client.dll"));
  static_assert((dota::coff::kCapAll & dota::coff::kCapRaw) == 0);
  static_assert(kManifestCaps == dota::coff::kCapRaw);

  dota::detail::g_Api = nullptr;
  if (g_failures == 0)
    std::printf("raw_header_test: PASSED\n");
  return g_failures == 0 ? 0 : 1;
}
