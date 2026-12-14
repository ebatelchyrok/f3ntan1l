// C++23 language probe (/std:c++23preview). Compile-only, never linked or run:
// every check is a static_assert, so a toolchain that mis-handles a feature we
// plan to use fails the build instead of the plugin.
//
// Scope is exactly the language features chosen in docs/sdk_next_steps.md §9.3:
// deducing this, multidimensional operator[], static operator(), [[assume]],
// if consteval. No STL headers and no STL types (AGENTS.md §3): the file must
// also compile under the CRT-free COFF flags (/Zl /GS- /EHs-c- /GR-).
//
// Driver: tools/cxx23_probe.py (just cxx23-probe).

namespace cxx23_probe {

// No <type_traits>: the probe must stay free of STL headers.
template <class A, class B> inline constexpr bool kSame = false;
template <class A> inline constexpr bool kSame<A, A> = true;

// --- deducing this: one accessor instead of const/non-const overload pairs ---
struct Slot {
  int value = 0;
  constexpr auto &&Get(this auto &&self) noexcept { return self.value; }
};

constexpr int ReadSlot() {
  Slot s{7};
  const Slot c{9};
  s.Get() = 8;                       // non-const -> lvalue ref, assignable
  return s.Get() + c.Get();          // const -> const ref
}
static_assert(ReadSlot() == 17);
static_assert(kSame<decltype(Slot{}.Get()), int &>);
static_assert(kSame<decltype(static_cast<const Slot &>(Slot{}).Get()), const int &>);

// deducing this replaces CRTP: the mixin sees the most derived type.
struct Named {
  constexpr int Id(this const auto &self) noexcept { return self.id; }
};
struct Unit : Named {
  int id = 42;
};
static_assert(Unit{}.Id() == 42);

// recursive lambda without std::function or a Y-combinator.
constexpr int Fact(int n) {
  auto f = [](this auto &&self, int k) -> int { return k <= 1 ? 1 : k * self(k - 1); };
  return f(n);
}
static_assert(Fact(5) == 120);

// --- multidimensional operator[]: grid[x, y] ---------------------------------
struct Grid {
  int cells[3][4]{};
  constexpr int &operator[](int x, int y) noexcept { return cells[x][y]; }
  constexpr const int &operator[](int x, int y) const noexcept { return cells[x][y]; }
};
constexpr int GridSum() {
  Grid g;
  g[1, 2] = 5;
  g[2, 3] = 6;
  const Grid &cg = g;
  return cg[1, 2] + cg[2, 3] + cg[0, 0];
}
static_assert(GridSum() == 11);

// --- static operator(): stateless functor without an implicit this -----------
struct Less {
  static constexpr bool operator()(int a, int b) noexcept { return a < b; }
};
static_assert(Less{}(1, 2) && !Less::operator()(2, 1));
static_assert(sizeof(Less) == 1);
// static operator[] (P2589), same idea for table lookup.
struct Pow2 {
  static constexpr unsigned operator[](unsigned i) noexcept { return 1u << i; }
};
static_assert(Pow2{}[5] == 32u);

// --- [[assume]]: optimiser hint, no codegen change for a true condition -----
constexpr int Halve(int x) {
  [[assume(x >= 0)]];
  return x / 2;
}
static_assert(Halve(10) == 5);

// --- if consteval: separate compile-time and run-time paths ------------------
constexpr int Pick() {
  if consteval {
    return 1;
  } else {
    return 2;
  }
}
static_assert(Pick() == 1);
inline int PickAtRuntime() { return Pick(); }  // runtime path, returns 2

// Anchors so the TU emits real code in the .obj (the COFF audit then sees
// whether C++23 pulled in any runtime symbol).
extern "C" int cxx23_probe_entry(int v) {
  Grid g;
  g[1, 1] = v;
  Slot s{g[1, 1]};
  return Less{}(s.Get(), 10) ? Halve(s.Get()) + PickAtRuntime() : Fact(3);
}

} // namespace cxx23_probe
