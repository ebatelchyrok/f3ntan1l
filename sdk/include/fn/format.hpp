#pragma once

// Checked formatting entry points for COFF/.obj plugins (T1).
// FmtString (fn/strbuf.hpp) already rejects placeholder/argument count and
// shape mismatches at compile time; this header adds the type half: the
// Formattable concept (SFINAE-friendly, so !requires probes stay in-TU) and
// the FormatTo/Format entry points whose static_assert names the offending
// argument kind with a fix hint. Sinks: any FmtSink (fn::StrBuf,
// fn::SmallString). Custom types opt in via ADL with a generic overload
// (void FnFormat(Sink&, const T&)); game units (Distance, Duration,
// Health, ...) opt in from dota/units.hpp with suffixed output.

#include "fn/strbuf.hpp"

#include <type_traits>

namespace fn {

// SFINAE-friendly formattability check: true when FormatValue can print a
// T into a sink. Negatives stay in-TU as static_assert(!Formattable<...>).
template <typename Sink, typename T>
concept Formattable =
    FmtSink<Sink> &&
    requires(Sink &s, int prec, const T &v) { FormatValue(s, prec, v); };

// Checked write into any sink. Count/shape mismatches fail in FmtString;
// unprintable argument types fail below with a fix hint.
template <typename Sink, typename... A>
void FormatTo(Sink &s, FmtString<std::type_identity_t<A>...> fmt,
              const A &...args) {
  static_assert(FmtSink<Sink>, "fn::FormatTo: sink must provide "
                               "Append/AppendInt/AppendUInt/AppendFloatFmt "
                               "(fn::StrBuf and fn::SmallString qualify)");
  static_assert((Formattable<Sink, A> && ...),
                "fn::Format: argument type is not formattable; use an "
                "integer, float, bool, char, string, enum, or a dota unit — "
                "or add an ADL overload FnFormat(Sink&, const T&) or "
                "FnFormat(Sink&, int, const T&)");
  AppendFmt(s, fmt, args...);
}

// Checked formatting into a fresh StrBuf (sibling of the legacy fn::Fmt,
// which keeps its body and behavior).
template <size_t N, typename... A>
StrBuf<N> Format(FmtString<std::type_identity_t<A>...> fmt,
                 const A &...args) {
  StrBuf<N> sb;
  FormatTo(sb, fmt, args...);
  return sb;
}

namespace detail_smoke {

struct SmokingPipe {
  int x = 0;
};

constexpr bool FormatSmoke() {
  // Arity/shape table of the consteval checker (the mismatch itself is a
  // hard compile error, so only the logic truth-table stays in-TU).
  static_assert(detail_fmt::CountHoles("{} {}") == 2);
  static_assert(detail_fmt::CountHoles("{{}} {}") == 1);
  static_assert(detail_fmt::ValidSpecs("{:.2}"));
  static_assert(!detail_fmt::ValidSpecs("{"));
  static_assert(!detail_fmt::ValidSpecs("{.}"));
  static_assert(!detail_fmt::ValidSpecs("{:}"));
  // Type gate: printable vs. not, without instantiating anything.
  static_assert(Formattable<StrBuf<32>, int>);
  static_assert(Formattable<StrBuf<32>, float>);
  static_assert(Formattable<StrBuf<32>, bool>);
  static_assert(Formattable<StrBuf<32>, std::string_view>);
  static_assert(!Formattable<StrBuf<32>, SmokingPipe>);
  static_assert(!Formattable<int, int>);
  return true;
}

} // namespace detail_smoke

static_assert(detail_smoke::FormatSmoke(), "fn::Format smoke");

} // namespace fn
