// Plan wave 4 (fn:: T1 gaps): FixedString, FnRef, EnumMap/EnumSet, Span2D,
// PriorityQueue, Interner. Compile-time checks are static_asserts; the
// runtime half is Run() which returns 0 on success (host-test callable).
#include <fn/enum_map.hpp>
#include <fn/fixed_string.hpp>
#include <fn/fn_ref.hpp>
#include <fn/hash_types.hpp>
#include <fn/interner.hpp>
#include <fn/priority_queue.hpp>
#include <fn/span2d.hpp>

namespace fn_t1 {

// Strong hashes: no implicit mixing, no implicit conversion from integers.
static_assert(fn::DomainHash::Of("lion").value == fn::Fnv1a32("lion"));
static_assert(!std::is_convertible_v<fn::DomainHash, fn::SchemaHash>);
static_assert(!std::is_convertible_v<fn::SchemaHash, fn::DomainHash>);
static_assert(!std::is_convertible_v<uint32_t, fn::DomainHash>);
static_assert(!std::is_constructible_v<fn::SchemaHash, uint32_t>);
static_assert(!std::is_constructible_v<fn::SchemaHash, fn::DomainHash>);
static_assert(fn::SchemaHash::FromRaw(7) == fn::SchemaHash::FromRaw(7));

template <fn::FixedString S> struct Named { static constexpr auto kName = S; };
static_assert(Named<"lion">::kName.size() == 4);
static_assert(Named<"lion">::kName.View() == "lion");
static_assert(Named<"lion">::kName.Fnv32() == fn::Fnv1a32("lion"));
static_assert(Named<"a">::kName == Named<"a">::kName);
static_assert(!(fn::FixedString{"a"} == fn::FixedString{"ab"}));
static_assert((fn::FixedString{"ab"} + fn::FixedString{"cd"}).View() == "abcd");

enum class Dmg : uint8_t { Phys, Magic, Pure, kCount };
constexpr int Check() {
    fn::EnumMap<Dmg, int> m;
    m[Dmg::Magic] = 5;
    fn::EnumSet<Dmg> s;
    s.Insert(Dmg::Pure);
    s.Insert(Dmg::Phys);
    s.Erase(Dmg::Phys);
    return m[Dmg::Magic] + m[Dmg::Phys] + static_cast<int>(s.Count()) + (s.Contains(Dmg::Pure) ? 10 : 0);
}
static_assert(Check() == 16);
static_assert(fn::EnumMap<Dmg, int>::size() == 3);

constexpr int Grid() {
    int buf[6] = {1, 2, 3, 4, 5, 6};
    fn::Span2D<int> g(buf, 3, 2);
    auto sub = g.Sub(1, 0, 9, 9);
    return g(2, 1) * 100 + sub(1, 1) * 10 + static_cast<int>(sub.Width()) + (g.At(3, 0) == nullptr ? 1000 : 0);
}
static_assert(Grid() == 1000 + 600 + 60 + 2);

inline int CallRef(fn::FnRef<int(int)> f) { return f(4); }

inline int Run() {
    if (CallRef([](int x) { return x * 2; }) != 8) return 10;
    fn::PriorityQueue<int> pq;
    for (int v : {5, 1, 9, 3, 7, 2, 8, 6, 4, 0}) pq.Push(v);
    for (int want = 9; want >= 0; --want) {
        auto t = pq.Pop();
        if (!t.HasValue() || t.Value() != want) return 1;
    }
    if (pq.Pop().HasValue()) return 2;

    fn::Interner in;
    const uint32_t a = in.Intern("modifier_lion_voodoo");
    const uint32_t b = in.Intern("modifier_lion_impale");
    if (a == b || a == fn::Interner::kNone) return 3;
    for (int i = 0; i < 500; ++i) {
        char buf[16]; int n = 0; int x = i; do { buf[n++] = char('0' + x % 10); x /= 10; } while (x);
        in.Intern(std::string_view(buf, n));
    }
    if (in.Intern("modifier_lion_voodoo") != a) return 4;
    if (in.Name(b) != "modifier_lion_impale") return 5;
    if (in.Find("nope") != fn::Interner::kNone) return 6;
    if (in.Size() != 502) return 7;
    return 0;
}

} // namespace fn_t1

#ifdef FN_T1_PROBE_MAIN
int main() { return fn_t1::Run(); }
#endif
