#pragma once

// fn::test — микро-фреймворк тестов плагина без макросов (SAM-188,
// план v3 F-19). Регистрация — таблицей constexpr, запуск — по списку
// (CLI `f3n test` из волны 4 находит таблицу через манифест).
//
//   inline constexpr fn::test::Case kCases[] = {
//       {"combo without mana", &NoMana},
//       {"blink out of range", &BlinkRange},
//   };
//   inline constexpr fn::test::Suite kTests{"my plugin", kCases};
//
// Проверки — обычные функции с явным контекстом (синтаксические макросы
// вида EXPECT_* запрещены AGENTS.md §5): Expect, ExpectEq (печатает оба
// значения через Format), ExpectNear, ExpectThat + InRange. Тир T2,
// в релизную сборку плагина не попадает.

#include "fn/format.hpp"

#include <concepts>
#include <cstddef>
#include <cstdint>
#include <source_location>
#include <span>
#include <string_view>
#include <type_traits>

namespace fn::test {

struct Ctx {
  uint32_t checks = 0;
  uint32_t failed = 0;
  StrBuf<256> first_failure{};
};

// Значение, которое проверка умеет напечатать при падении.
template <typename T>
concept TestPrintable = Formattable<StrBuf<256>, T>;

// Пара для ExpectEq: обе стороны печатаются и сравниваются через ==.
template <typename A, typename B>
concept TestEqPair = TestPrintable<A> && TestPrintable<B> &&
                     requires(const A& a, const B& b) {
                       { a == b } -> std::convertible_to<bool>;
                     };

// Матчер для ExpectThat: Matches + Describe в фиксированный буфер.
template <typename M, typename T>
concept MatcherFor =
    requires(const M& m, const T& v, StrBuf<256>& sb) {
      { m.Matches(v) } -> std::same_as<bool>;
      { m.Describe(sb) } -> std::same_as<void>;
    };

// Простая проверка условия.
inline void Expect(Ctx& ctx, bool cond,
                   std::source_location loc =
                       std::source_location::current()) noexcept {
  ++ctx.checks;
  if (!cond && ctx.failed++ == 0) {
    ctx.first_failure.Clear();
    ctx.first_failure.Append("check failed at ");
    ctx.first_failure.Append(loc.file_name() ? loc.file_name() : "?");
    ctx.first_failure.Append(":");
    ctx.first_failure.AppendUInt(loc.line());
  }
}

// Проверка равенства с выводом обоих значений через Format.
template <typename A, typename B>
void ExpectEq(Ctx& ctx, const A& a, const B& b,
              std::source_location loc =
                  std::source_location::current()) {
  static_assert(TestEqPair<A, B>,
                "[SAM188-E05] fn::test::ExpectEq требует значения, которые "
                "печатаются через Format и сравниваются через ==: добавьте "
                "перегрузку FnFormat(Sink&, const T&) или сравните вручную "
                "через Expect.");
  ++ctx.checks;
  if (!(a == b) && ctx.failed++ == 0) {
    ctx.first_failure.Clear();
    ctx.first_failure.Append("ExpectEq failed at ");
    ctx.first_failure.Append(loc.file_name() ? loc.file_name() : "?");
    ctx.first_failure.Append(":");
    ctx.first_failure.AppendUInt(loc.line());
    ctx.first_failure.Append(": got ");
    FormatValue(ctx.first_failure, 2, a);
    ctx.first_failure.Append(" vs ");
    FormatValue(ctx.first_failure, 2, b);
  }
}

// Проверка чисел с допуском (|got - want| <= tol).
inline void ExpectNear(Ctx& ctx, double got, double want, double tol,
                       std::source_location loc =
                           std::source_location::current()) {
  ++ctx.checks;
  const double d = got >= want ? got - want : want - got;
  if (!(d <= tol) && ctx.failed++ == 0) {
    ctx.first_failure.Clear();
    ctx.first_failure.Append("ExpectNear failed at ");
    ctx.first_failure.Append(loc.file_name() ? loc.file_name() : "?");
    ctx.first_failure.Append(":");
    ctx.first_failure.AppendUInt(loc.line());
    ctx.first_failure.Append(": got ");
    FormatValue(ctx.first_failure, 6, got);
    ctx.first_failure.Append(" want ");
    FormatValue(ctx.first_failure, 6, want);
    ctx.first_failure.Append(" tol ");
    FormatValue(ctx.first_failure, 6, tol);
  }
}

// Проверка значения матчером (например InRange).
template <typename T, typename M>
void ExpectThat(Ctx& ctx, const T& v, const M& m,
                std::source_location loc =
                    std::source_location::current()) {
  static_assert(MatcherFor<M, T>,
                "[SAM188-E03] fn::test::ExpectThat требует матчер с "
                "Matches(v) -> bool и Describe(StrBuf<256>&) -> void "
                "(например fn::test::InRange): тип матчера не подходит "
                "к типу значения.");
  ++ctx.checks;
  if (!m.Matches(v) && ctx.failed++ == 0) {
    ctx.first_failure.Clear();
    ctx.first_failure.Append("ExpectThat failed at ");
    ctx.first_failure.Append(loc.file_name() ? loc.file_name() : "?");
    ctx.first_failure.Append(":");
    ctx.first_failure.AppendUInt(loc.line());
    ctx.first_failure.Append(": value ");
    if constexpr (TestPrintable<T>)
      FormatValue(ctx.first_failure, 2, v);
    else
      ctx.first_failure.Append("(unprintable)");
    ctx.first_failure.Append(" not ");
    m.Describe(ctx.first_failure);
  }
}

// Матчер диапазона [lo, hi] для ExpectThat.
template <typename T>
struct InRange {
  static_assert(TestPrintable<T>,
                "[SAM188-E05] fn::test::InRange печатает границы через "
                "Format: добавьте перегрузку FnFormat(Sink&, const T&).");

  T lo_{};
  T hi_{};

  constexpr bool Matches(const T& v) const noexcept {
    // NaN обязан не проходить: !(NaN < lo) && !(NaN > hi) было бы true.
    if constexpr (std::is_floating_point_v<T>) {
      return (v >= lo_) && (v <= hi_);
    } else {
      return !(v < lo_) && !(v > hi_);
    }
  }

  void Describe(StrBuf<256>& sb) const {
    sb.Append("in [");
    FormatValue(sb, 2, lo_);
    sb.Append(", ");
    FormatValue(sb, 2, hi_);
    sb.Append("]");
  }
};

template <typename T>
InRange(T, T) -> InRange<T>;

using BodyFn = void (*)(Ctx&);

struct Case {
  std::string_view name{};
  BodyFn run = nullptr;
};

// Конструирование кейса с проверкой при компиляции: нулевое тело —
// молча пропущенная проверка, поэтому такой код не собирается
// ([SAM188-E02] прямо из static_assert ниже, а не из вызывающего TU).
// Агрегатный литерал Case{"x", nullptr} остаётся собираемым для таблиц,
// построенных в рантайме: их ловит отчёт Run (та же метка [SAM188-E02]).
template <BodyFn F>
consteval Case MakeCase(std::string_view name) {
  static_assert(F != nullptr,
                "[SAM188-E02] fn::test::Case требует указатель void(Ctx&): "
                "кейс без тела молча пропустил бы проверку.");
  return Case{name, F};
}

struct Suite {
  std::string_view name{};
  std::span<const Case> cases{};
};

struct Summary {
  uint32_t cases = 0;
  uint32_t passed = 0;
  uint32_t failed = 0;
  uint32_t checks = 0;
  uint32_t failed_checks = 0;
};

using ReportFn = void (*)(std::string_view line, void* ctx) noexcept;

// Запуск таблицы: каждый кейс со своим Ctx; кейс с пустым телом —
// провал с кодом [SAM188-E02] в тексте отчёта. Новые таблицы стройте
// через MakeCase<Body>("имя"): нулевое тело тогда ловится при компиляции.
inline Summary Run(const Suite& suite, ReportFn report = nullptr,
                   void* report_ctx = nullptr) {
  Summary s{};
  s.cases = static_cast<uint32_t>(suite.cases.size());
  StrBuf<128> line{};
  for (const Case& c : suite.cases) {
    Ctx ctx{};
    if (c.run == nullptr) {
      ++s.failed;
      if (report != nullptr) {
        line.Clear();
        line.Append("FAIL ");
        line.Append(c.name);
        line.Append(": null body [SAM188-E02] fn::test::Case требует "
                    "указатель void(Ctx&): кейс без тела молча пропустил бы "
                    "проверку.");
        report(line.View(), report_ctx);
      }
      continue;
    }
    c.run(ctx);
    s.checks += ctx.checks;
    s.failed_checks += ctx.failed;
    if (ctx.failed == 0) {
      ++s.passed;
      if (report != nullptr) {
        line.Clear();
        line.Append("PASS ");
        line.Append(c.name);
        report(line.View(), report_ctx);
      }
    } else {
      ++s.failed;
      if (report != nullptr) {
        line.Clear();
        line.Append("FAIL ");
        line.Append(c.name);
        line.Append(": ");
        line.Append(ctx.first_failure.View());
        report(line.View(), report_ctx);
      }
    }
  }
  if (report != nullptr) {
    line.Clear();
    line.Append("suite ");
    line.Append(suite.name);
    line.Append(": ");
    line.AppendUInt(s.passed);
    line.Append("/");
    line.AppendUInt(s.cases);
    line.Append(" cases, ");
    line.AppendUInt(s.failed_checks);
    line.Append(" failed checks");
    report(line.View(), report_ctx);
  }
  return s;
}

} // namespace fn::test
