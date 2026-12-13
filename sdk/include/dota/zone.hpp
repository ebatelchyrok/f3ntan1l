#pragma once

// SAM-119 (R10): fn::Zone — RAII-зона профайлера без макросов (§2.9).
//
//   void Think(...) {
//     fn::Zone z;              // имя/файл/строка вызывающей функции
//     fn::Zone z{"score"};     // именованная зона
//   }
//
// Имя и место берутся из std::source_location::current() как аргумента по
// умолчанию конструктора: чистый C++20, без макросов, работает в COFF
// (__builtin_FUNCTION/__builtin_LINE — встроенные функции компилятора).
// Деструктор закрывает зону. Без верба Trace_ZoneBegin — no-op, при
// выключенном трейсе цена — одна проверка указателя верба (сам верб хоста
// тоже early-out по одной relaxed-проверке флага).
//
// COFF-контракт: только POD-доступ через g_Api (косвенный вызов, без новых
// externals), без исключений/RTTI/STL/thread_local (AGENTS.md §3).

#include <source_location>

#include "dota/detail/abi_autogen.hpp"

namespace fn {

class Zone {
 public:
  explicit Zone(const char *name = nullptr,
                std::source_location loc =
                    std::source_location::current()) noexcept {
    const auto *api = ::dota::detail::g_Api;
    if (api && api->Trace_ZoneBegin) {
      api->Trace_ZoneBegin(name != nullptr ? name : loc.function_name(),
                           loc.file_name(), loc.line());
      active_ = true;
    }
  }

  ~Zone() noexcept {
    if (active_) {
      const auto *api = ::dota::detail::g_Api;
      if (api && api->Trace_ZoneEnd) api->Trace_ZoneEnd();
    }
  }

  Zone(const Zone &) = delete;
  Zone &operator=(const Zone &) = delete;

 private:
  bool active_ = false;
};

}  // namespace fn
