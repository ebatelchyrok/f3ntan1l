#pragma once


#include "fn/strbuf.hpp"

#include <type_traits>

namespace fn {

template <typename Sink, typename T>
concept Formattable =
    FmtSink<Sink> &&
    requires(Sink &s, int prec, const T &v) { FormatValue(s, prec, v); };

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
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

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <size_t N, typename... A>
StrBuf<N> Format(FmtString<std::type_identity_t<A>...> fmt,
                 const A &...args) {
  StrBuf<N> sb;
  FormatTo(sb, fmt, args...);
  return sb;
}

} // namespace fn
