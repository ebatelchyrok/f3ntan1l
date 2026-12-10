#pragma once

// SAM-84: потокобезопасные примитивы поверх хост-API, без CRT.
// Только <atomic> (интринсики, без внешних символов для COFF-аудита) и
// хост-верб Jobs_YieldNow для backoff; никаких OS-мьютексов, thread_local,
// исключений, RTTI и STL-контейнеров. Всё noexcept.

#include "dota/detail/abi_autogen.hpp"

#include <atomic>
#include <cstdint>
#include <emmintrin.h>
#include <type_traits>

namespace fn {

// Мьютекс плагина: спин на atomic_flag. Контендед-backoff уступает пулу
// через хост-верб Jobs_YieldNow (без верба — чистый _mm_pause спин).
// Не держать через тики и не звать из игрового потока надолго: уступивший
// тик срывает бюджет кадра. Держать только короткие критические секции.
class SpinLock {
    std::atomic_flag flag_ = ATOMIC_FLAG_INIT;

public:
    SpinLock() noexcept = default;
    SpinLock(const SpinLock&) = delete;
    SpinLock& operator=(const SpinLock&) = delete;

    void lock() noexcept {
        // Быстрый путь — однократный захват; медленный — пауза, затем yield.
        // YieldNow возвращает true, когда задаче пора сворачиваться (stop при
        // OnUnload): помогать пулу дальше нельзя (чужой узел при дренировании
        // трогать небезопасно), поэтому помощь отключается навсегда, спин —
        // только на паузе. Семантика мьютекса сохраняется: выходим только с
        // захваченным флагом; секции обязаны оставаться короткими.
        uint32_t spins = 0;
        bool stop_seen = false;
        while (flag_.test_and_set(std::memory_order_acquire)) {
            if (spins < 256) {
                _mm_pause();
                ++spins;
            } else if (!stop_seen && ::dota::detail::g_Api &&
                       ::dota::detail::g_Api->Jobs_YieldNow) {
                // Хост-API вместо сна: воркер крадёт чужую работу, игровой
                // поток просто крутит паузу (YieldNow там — no-op хоста).
                if (::dota::detail::g_Api->Jobs_YieldNow())
                    stop_seen = true;
            } else {
                _mm_pause();
            }
        }
    }

    bool try_lock() noexcept {
        return !flag_.test_and_set(std::memory_order_acquire);
    }

    void unlock() noexcept { flag_.clear(std::memory_order_release); }
};

// Единственный мьютекс, доступный в CRT-free COFF: алиас спинлока.
// OS-блокировок нет by design (хост не предоставляет верба сна).
using Mutex = SpinLock;

// Однократная инициализация без CRT: первый вызвавший выполняет fn,
// остальные ждут готовности (тот же pause/yield backoff, что у SpinLock).
// fn обязан быть nothrow: исключение в COFF — __CxxFrameHandler4.
class Once {
    // 0 = не начато, 1 = выполняется, 2 = готово.
    std::atomic<uint8_t> state_{0};

public:
    Once() noexcept = default;
    Once(const Once&) = delete;
    Once& operator=(const Once&) = delete;

    // true = fn выполнен этим вызовом; false = уже было готово (или другой
    // поток выполняет прямо сейчас — тогда ждём и возвращаем false).
    template <typename Fn>
    bool CallOnce(Fn&& fn) noexcept {
        static_assert(std::is_nothrow_invocable_v<Fn&>,
                      "fn::Once requires a nothrow callable (no exceptions in COFF)");
        uint8_t expect = 0;
        if (state_.compare_exchange_strong(expect, 1,
                                           std::memory_order_acq_rel)) {
            fn();
            state_.store(2, std::memory_order_release);
            return true;
        }
        // YieldNow возвращает true, когда задаче пора сворачиваться (stop при
        // OnUnload): помощь пулу отключается (см. SpinLock::lock), ждём только
        // на паузе. Ранний выход невозможен: Once обязан дождаться готовности.
        bool stop_seen = false;
        while (state_.load(std::memory_order_acquire) != 2) {
            if (!stop_seen && ::dota::detail::g_Api &&
                ::dota::detail::g_Api->Jobs_YieldNow) {
                if (::dota::detail::g_Api->Jobs_YieldNow())
                    stop_seen = true;
            } else {
                _mm_pause();
            }
        }
        return false;
    }

    bool IsDone() const noexcept {
        return state_.load(std::memory_order_acquire) == 2;
    }
};

} // namespace fn
