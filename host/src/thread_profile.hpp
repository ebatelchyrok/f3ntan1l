// thread_profile.hpp — замерочный отчёт о потоках процесса (SAM-117, §2.4).
//
// Только хост (WinAPI разрешён, std разрешён): COFF-таргетам сюда нельзя.
// Кнопка меню «снять профиль потоков (10 с)»: перечисляет потоки процесса
// (CreateToolhelp32Snapshot), имена (GetThreadDescription), модуль стартового
// адреса (NtQueryInformationThread ThreadQuerySetWin32StartAddress +
// GetModuleHandleEx), CPU-циклы (QueryThreadCycleTime) с привязкой к тикам
// пула (pool_tick на каждой секундной пробе). Пишет таблицу в лог
// (OutputDebugStringA): поток → модуль → доля CPU, плюс потоповое окно
// (тики пробы → топ-потребитель).
//
// Живой замер — [owner-check] на живом матче; здесь только инструмент.
// Вне Windows — заглушка (лог «unsupported»), чтобы заголовок собирался везде.
#pragma once

// COFF/host separation: COFF plugin targets must never see this.
#ifdef DOTA_BUILD_COFF
#error "thread_profile.hpp is host-only (DOTA_HOST_BUILD)."
#endif

#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <functional>
#include <string>
#include <thread>
#include <utility>
#include <vector>

#if defined(_WIN32)
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>
#include <TlHelp32.h>
#endif

namespace host {

// Колбэки сессии: текущий тик пула + строка в лог хоста.
struct ThreadProfileCallbacks {
  std::function<uint32_t()> tick_now;
  std::function<void(const char *line)> log_line;
};

#if defined(_WIN32)

// Старт 10-секундной сессии в откреплённом потоке (кнопку меню не блокирует).
// Колбэки обязаны пережить сессию (g_JobSystem — static, OutputDebugStringA —
// глобальна). Повторный старт при живой сессии — вторая сессия просто пишет
// свой отчёт следом (замер дешёвый: ~десятки QueryThreadCycleTime в секунду).
inline void StartThreadProfileSession(ThreadProfileCallbacks cb) {
  std::thread([cb = std::move(cb)]() mutable {
    auto log = [&](const char *line) {
      if (cb.log_line)
        cb.log_line(line);
    };
    const uint32_t tick0 = cb.tick_now ? cb.tick_now() : 0;
    // Перечисление потоков процесса.
    struct Entry {
      HANDLE h = nullptr;
      uint32_t tid = 0;
      char name[64]{};
      char module[64]{};
      uint64_t prev_cycles = 0;
      uint64_t total_cycles = 0;
      bool dead = false;
    };
    std::vector<Entry> threads;
    HANDLE snap = CreateToolhelp32Snapshot(TH32CS_SNAPTHREAD, 0);
    if (snap == INVALID_HANDLE_VALUE) {
      log("[Fentanyl] Thread profile: snapshot failed.");
      return;
    }
    // Start-адрес — через NtQueryInformationThread (класс 9), указатель
    // берём из ntdll без статического импорта.
    using NtQIT = LONG(WINAPI *)(HANDLE, LONG, PVOID, ULONG, PULONG);
    auto nt_qit = reinterpret_cast<NtQIT>(GetProcAddress(
        GetModuleHandleW(L"ntdll.dll"), "NtQueryInformationThread"));
    THREADENTRY32 te{};
    te.dwSize = sizeof(te);
    if (Thread32First(snap, &te) != FALSE) {
      const DWORD self = GetCurrentProcessId();
      do {
        if (te.th32OwnerProcessID != self)
          continue;
        HANDLE h = OpenThread(THREAD_QUERY_INFORMATION, FALSE, te.th32ThreadID);
        if (h == nullptr)
          continue; // поток умер между snapshot и open
        Entry e{};
        e.h = h;
        e.tid = te.th32ThreadID;
        // Имя (может отсутствовать — тогда tid).
        PWSTR descr = nullptr;
        if (SUCCEEDED(GetThreadDescription(h, &descr)) && descr != nullptr) {
          // 0 = не влезло/ошибка: буфер может остаться частично заполненным —
          // помечаем обрезку, конец строки принудительный (семантика безопасна).
          if (WideCharToMultiByte(CP_UTF8, 0, descr, -1, e.name, sizeof(e.name),
                                  nullptr, nullptr) == 0) {
            std::snprintf(e.name, sizeof(e.name), "tid#%u?",
                          static_cast<unsigned>(e.tid));
          }
          e.name[sizeof(e.name) - 1] = '\0';
          LocalFree(descr); // как в существующем коде топологии (suite120)
        } else {
          std::snprintf(e.name, sizeof(e.name), "tid#%u",
                        static_cast<unsigned>(e.tid));
        }
        // Модуль стартового адреса.
        void *start_addr = nullptr;
        ULONG ret_len = 0;
        if (nt_qit != nullptr &&
            nt_qit(h, 9 /*ThreadQuerySetWin32StartAddress*/, &start_addr,
                   sizeof(start_addr), &ret_len) >= 0 &&
            start_addr != nullptr) {
          HMODULE mod = nullptr;
          if (GetModuleHandleExW(
                  GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                      GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                  reinterpret_cast<LPCWSTR>(start_addr), &mod) != FALSE &&
              mod != nullptr) {
            wchar_t path[MAX_PATH]{};
            if (GetModuleFileNameW(mod, path, MAX_PATH) != 0) {
              const wchar_t *base = path;
              for (const wchar_t *p = path; *p; ++p)
                if (*p == L'\\' || *p == L'/')
                  base = p + 1;
              if (WideCharToMultiByte(CP_UTF8, 0, base, -1, e.module,
                                      sizeof(e.module), nullptr,
                                      nullptr) == 0) {
                // Не влезло/ошибка — ниже подставится "<unknown>".
                e.module[0] = '\0';
              }
              e.module[sizeof(e.module) - 1] = '\0';
            }
          }
        }
        if (e.module[0] == '\0')
          std::snprintf(e.module, sizeof(e.module), "<unknown>");
        ULONG64 cycles = 0;
        if (QueryThreadCycleTime(h, &cycles) != FALSE)
          e.prev_cycles = cycles;
        else
          e.dead = true;
        threads.push_back(e);
      } while (Thread32Next(snap, &te) != FALSE);
    }
    CloseHandle(snap);
    if (threads.empty()) {
      log("[Fentanyl] Thread profile: no threads enumerated.");
      return;
    }
    // 10 секундных проб: циклы + тик пула (привязка к фазам тика).
    struct Sample {
      uint32_t tick = 0;
      uint64_t top_cycles = 0;
      uint32_t top_tid = 0;
    };
    Sample samples[10]{};
    for (int s = 0; s < 10; ++s) {
      Sleep(1000);
      samples[s].tick = cb.tick_now ? cb.tick_now() : 0;
      for (auto &e : threads) {
        if (e.dead)
          continue;
        ULONG64 cycles = 0;
        if (QueryThreadCycleTime(e.h, &cycles) == FALSE) {
          e.dead = true; // умер посреди сессии: частичные данные сохраняем
          continue;
        }
        const uint64_t d = cycles - e.prev_cycles;
        e.prev_cycles = cycles;
        e.total_cycles += d;
        if (d > samples[s].top_cycles) {
          samples[s].top_cycles = d;
          samples[s].top_tid = e.tid;
        }
      }
    }
    const uint32_t tick1 = cb.tick_now ? cb.tick_now() : 0;
    for (auto &e : threads) {
      if (e.h != nullptr)
        CloseHandle(e.h);
      e.h = nullptr;
    }
    uint64_t grand = 0;
    for (const auto &e : threads)
      grand += e.total_cycles;
    char line[256]{};
    std::snprintf(line, sizeof(line),
                  "[Fentanyl] Thread profile: 10s, ticks %u-%u, %zu threads.",
                  tick0, tick1, threads.size());
    log(line);
    // Таблица: поток → модуль → доля CPU (по убыванию, топ-32).
    std::sort(threads.begin(), threads.end(),
              [](const Entry &a, const Entry &b) {
                return a.total_cycles > b.total_cycles;
              });
    size_t shown = 0;
    for (const auto &e : threads) {
      if (shown >= 32)
        break;
      const double share =
          grand != 0 ? 100.0 * static_cast<double>(e.total_cycles) /
                           static_cast<double>(grand)
                     : 0.0;
      std::snprintf(line, sizeof(line),
                    "[Fentanyl]   tid=%u %-28s %-20s share=%5.1f%%%s",
                    static_cast<unsigned>(e.tid), e.name, e.module, share,
                    e.dead ? " (died)" : "");
      log(line);
      ++shown;
    }
    // Окна по секундам: диапазон тиков → топ-потребитель окна.
    for (int s = 0; s < 10; ++s) {
      const uint32_t from = (s == 0) ? tick0 : samples[s - 1].tick;
      std::snprintf(line, sizeof(line),
                    "[Fentanyl]   sec %2d: ticks %u-%u top tid=%u", s + 1, from,
                    samples[s].tick,
                    static_cast<unsigned>(samples[s].top_tid));
      log(line);
    }
  }).detach();
}

#else // !defined(_WIN32)

inline void StartThreadProfileSession(ThreadProfileCallbacks cb) {
  if (cb.log_line)
    cb.log_line("[Fentanyl] Thread profile: unsupported on this platform.");
}

#endif

} // namespace host
