#pragma once

// SAM-122: синхронизация, знающая о пуле (дизайн: docs/sdk_v4_runtime_and_dx.md §2.8).
// Всё, что может ждать, — sender (см. fn/sync_send.hpp) или Try*. Блокирующего
// ожидания на игровом потоке нет даже как сигнатуры: Mutex::Lock требует тег
// воркера, который выдаёт только fn::OnWorker() внутри задачи пула.
// Без исключений, RTTI, TLS, аллокаций; Direct и COFF; только <atomic>,
// интринсики (_mm_pause, _InterlockedCompareExchange128 — не CRT-вызовы) и
// хост-верб Jobs_YieldNow (без верба — честный pause-спин).

#include "dota/detail/abi_autogen.hpp"
#include "fn/crt.hpp"

#include <atomic>
#include <cstdint>
#include <emmintrin.h>
#include <type_traits>

#ifdef _MSC_VER
#include <intrin.h> // _InterlockedCompareExchange128: интринсик, без внешних символов
#endif

namespace fn {
namespace detail {

// Побайтовое копирование фиксированного размера: цикл по константе
// инстанцирования компилятор разворачивает без вызова memcpy (тот дал бы
// внешний CRT-символ в COFF .obj). Прецедент — ручной цикл TaskDesc::Inline.
template <typename Dst, typename Src>
inline void SyncBytesCopy(Dst* dst, const Src* src, size_t n) noexcept {
    auto* d = reinterpret_cast<unsigned char*>(dst);
    const auto* s = reinterpret_cast<const unsigned char*>(src);
    for (size_t i = 0; i < n; ++i) {
        d[i] = s[i];
    }
}

} // namespace detail

// Мьютекс плагина: короткий спин, затем вместо сна — Jobs_YieldNow (воркер
// исполняет чужие задачи, пока ждёт). Не держать через тики и не звать из
// игрового потока надолго: уступивший тик срывает бюджет кадра. Держать
// только короткие критические секции.
class SpinLock {
    std::atomic_flag flag_ = ATOMIC_FLAG_INIT;

public:
    SpinLock() noexcept = default;
    SpinLock(const SpinLock&) = delete;
    SpinLock& operator=(const SpinLock&) = delete;

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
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

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    bool try_lock() noexcept {
        return !flag_.test_and_set(std::memory_order_acquire);
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    void unlock() noexcept { flag_.clear(std::memory_order_release); }
};

// Тег контекста воркера: единственный ключ к Mutex::Lock. Конструктор
// закрыт — получить тег можно только через fn::OnWorker() внутри задачи
// пула (там же — runtime-проверка, что это не игровой поток).
struct WorkerTag {
    WorkerTag(const WorkerTag&) noexcept = default;
    WorkerTag& operator=(const WorkerTag&) noexcept = default;

private:
    constexpr WorkerTag() noexcept = default;
    friend WorkerTag OnWorker() noexcept;
};

// Выдаёт WorkerTag для Mutex::Lock. Звать только внутри задачи пула
// (тело Jobs_Spawn/Jobs_ParallelFor/SpawnThunk): на игровом потоке —
// FN_ASSERT. Без хост-верба Jobs_IsMainThread проверить нечего —
// возвращаем тег молча (задач без пула не существует, всё уже main).
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline WorkerTag OnWorker() noexcept {
    const auto* api = ::dota::detail::g_Api;
    if (api && api->Jobs_IsMainThread) {
        FN_ASSERT(!api->Jobs_IsMainThread(),
                  "fn::OnWorker must run on a pool worker, never on the game thread");
    }
    return WorkerTag{};
}

// Мьютекс, знающий о пуле (SAM-122). Поведение ожидания — как у SpinLock
// (спин, затем Jobs_YieldNow), но блокирующий Lock существует только с
// тегом воркера: Lock() без аргумента не компилируется (см. deleted ниже).
// На игровом потоке доступен только TryLock — блокировки там нет как
// сигнатуры. Порядок памяти: захват — acquire (видны записи прошлой
// критической секции), освобождение — release; счётчик yield — relaxed
// (только наблюдаемость для тестов, в синхронизацию не входит).
// Совместимость (SAM-84 → SAM-122): раньше `fn::Mutex` был алиасом SpinLock
// со строчными `lock()/try_lock()/unlock()`; теперь это отдельный класс с
// `Lock(WorkerTag)/TryLock()/Unlock()`. Старое написание чинится заменой
// типа на `fn::SpinLock` (сохранён без изменений) либо вызовов — на новый
// API; блокирующий `lock()` без тега на игровом потоке запрещён дизайном
// (§2.8: ждать там нечему — только `TryLock`).
class Mutex {
    std::atomic_flag flag_ = ATOMIC_FLAG_INIT;
    // Задача пула, удерживающая мьютекс (handle через Jobs_CurrentTask в
    // момент захвата; 0 — свободен либо держатель вне пула). Ждущий воркер
    // читает его и донирует свой эффективный приоритет держателю
    // (Jobs_BoostTask), снимает донацию после захвата (Jobs_UnboostTask).
    // Без вербов (g_Api) — обычный спин без донации, корректность та же.
    std::atomic<uint64_t> holder_task_{0};
    // Сколько раз ожидание доходило до Jobs_YieldNow (релаксированный:
    // наблюдаемость, не синхронизация). Нужен стресс-тесту: доказывает, что
    // воркеры помогали пулу, а не простаивали в спине.
    std::atomic<uint64_t> yields_{0};

    static constexpr uint32_t kPauseSpins = 256;

    // What: handle текущей задачи пула (0 вне пула/без верба) для holder_task_.
    // Low-level: один верб Jobs_CurrentTask (чтение TLS хоста), своих TLS/externals нет.
    // Cost: один предикат + верб при захвате/освобождении, без локов и аллокаций.
    // Thread: воркер пула внутри Lock/TryLock/Unlock; вне пула возвращает 0.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: один предикат + верб при захвате/освобождении, без локов и аллокаций.
    // Source: —
    // Since: —
    static uint64_t CurrentTask() noexcept {
        const auto* api = ::dota::detail::g_Api;
        if (api && api->Jobs_CurrentTask)
            return api->Jobs_CurrentTask();
        return 0;
    }

public:
    Mutex() noexcept = default;
    Mutex(const Mutex&) = delete;
    Mutex& operator=(const Mutex&) = delete;

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    void Lock(WorkerTag) noexcept {
        // Тег можно пронести на игровой поток (он копируемый — захват
        // задачей), поэтому поток перепроверяется здесь, а не только в
        // OnWorker: на игровом потоке — громкий FN_ASSERT вместо
        // повесившей кадр блокировки. FN_ASSERT не снимается в релизе.
        const auto* api = ::dota::detail::g_Api;
        if (api && api->Jobs_IsMainThread) {
            FN_ASSERT(!api->Jobs_IsMainThread(),
                      "fn::Mutex::Lock is worker-only; on the game thread "
                      "only TryLock() exists (blocking wait is not a signature there)");
        }
        // Быстрый путь без донаций: не захватили — дальше медленный путь.
        if (!flag_.test_and_set(std::memory_order_acquire)) {
            holder_task_.store(CurrentTask(), std::memory_order_release);
            return;
        }
        // Медленный путь: донируем держателю свой эффективный приоритет
        // (SAM-163, R-03: наследование через Mutex — Background-держатель
        // временно выполняется как Reflex-ждущий). Донация — один эпизод на
        // смену держателя: смена holder_task_ снимает старую донацию и
        // ставит новую (транзит к новому держателю после handoff).
        uint64_t donated_to = 0;
        const auto undonate = [&](uint64_t holder) noexcept {
            if (holder == 0)
                return;
            const auto* a = ::dota::detail::g_Api;
            if (a && a->Jobs_UnboostTask)
                a->Jobs_UnboostTask(holder);
        };
        uint32_t spins = 0;
        bool stop_seen = false;
        while (flag_.test_and_set(std::memory_order_acquire)) {
            // Донация — до пауз: держатель должен подняться как можно раньше.
            const uint64_t holder =
                holder_task_.load(std::memory_order_acquire);
            if (holder != donated_to) {
                undonate(donated_to);
                donated_to = 0;
                const auto* a = ::dota::detail::g_Api;
                if (a && a->Jobs_CurrentTask && a->Jobs_BoostTask &&
                    holder != 0 && holder != a->Jobs_CurrentTask()) {
                    a->Jobs_BoostTask(holder);
                    donated_to = holder;
                }
            }
            if (spins < kPauseSpins) {
                _mm_pause();
                ++spins;
            } else if (!stop_seen && ::dota::detail::g_Api &&
                       ::dota::detail::g_Api->Jobs_YieldNow) {
                yields_.fetch_add(1, std::memory_order_relaxed);
                // Тот же контракт помощи, что у SpinLock::lock: true —
                // сворачиваемся, помощь пулу больше не трогаем.
                if (::dota::detail::g_Api->Jobs_YieldNow())
                    stop_seen = true;
            } else {
                _mm_pause();
            }
        }
        // Захватили: фиксируем себя держателем (release — пара к acquire
        // чтению ждущих) и снимаем свою донацию с предшественника (хост
        // считает доноров — чужие донации целы).
        holder_task_.store(CurrentTask(), std::memory_order_release);
        undonate(donated_to);
    }

    // Подсказка вместо сигнатуры: блокирующего Lock() без тега воркера не
    // существует — на игровом потоке ждать нельзя. Нужен короткий спин под
    // локом из задачи пула: Lock(fn::OnWorker()). Только проба: TryLock().
    // Намеренно `= delete`, а не шаблон со static_assert: только deleted
    // ломает `requires(m.Lock())`, на котором стоит негативный compile-тест
    // QA (tests/static_typing.cpp); текст подсказки MSVC на deleted не
    // переносит, поэтому она живёт здесь, в шапке доки и в fn_runtime.md.
    void Lock() = delete;

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    bool TryLock() noexcept {
        if (flag_.test_and_set(std::memory_order_acquire))
            return false;
        holder_task_.store(CurrentTask(), std::memory_order_release);
        return true;
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    void Unlock() noexcept {
        // Держателя снимаем до флага: ждущий видит либо 0 (донация
        // пропускается), либо уже нового держателя — stale-донация
        // ушедшему не ставится (хост отбрасывает stale-handle).
        holder_task_.store(0, std::memory_order_release);
        flag_.clear(std::memory_order_release);
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    uint64_t YieldCount() const noexcept {
        return yields_.load(std::memory_order_relaxed);
    }
};

// Атомарная ячейка для тривиально копируемых T до 16 байт (SAM-122): чтобы
// не изобретать seqlock вручную. До 8 байт — обычный std::atomic (только
// нативно-атомарные размеры: lock-free проверяется static_assert, иначе
// MSVC ушёл бы в таблицу блокировок с внешними символами); 9–16 байт —
// _InterlockedCompareExchange128 (интринсик, не CRT: аудит .obj externals
// чист). Размеры 3/5/6/7 не нативно-атомарны: дополните до 4/8 или до 9+.
// Порядок памяти: Load — acquire, Store — release, CompareExchange —
// acq_rel; широкий путь — seq_cst по построению (cmpxchg16b — полный барьер).
template <typename T>
class AtomicCell {
    static_assert(std::is_trivially_copyable_v<T>,
                  "fn::AtomicCell requires a trivially copyable T (memcpyable, no dtor)");
    static_assert(sizeof(T) <= 16,
                  "fn::AtomicCell holds at most 16 bytes; shard larger state or use fn::Mutex");
    static_assert(sizeof(void*) == 8 || sizeof(T) <= 8,
                  "fn::AtomicCell wider than 8 bytes needs 64-bit (cmpxchg16b)");

    static constexpr bool kNarrow = (sizeof(T) <= 8);

    // Узкий путь: только lock-free размеры, иначе MSVC взял бы блокировку.
    static_assert(kNarrow ? std::atomic<T>::is_always_lock_free : true,
                  "fn::AtomicCell up to 8 bytes needs a natively atomic size "
                  "(1/2/4/8): pad 3/5/6/7-byte payloads to 4/8 or grow to 9+");

    // Хранение по ширине: только одна ветвь существует в инстанцировании.
    // !kNarrow — 128-битный слот (cmpxchg16b требует 16-байтного выравнивания).
    struct WideSlot {
        alignas(16) unsigned char bytes[16]{};
    };
    std::conditional_t<kNarrow, std::atomic<T>, WideSlot> storage_{};

public:
    AtomicCell() noexcept = default;
    AtomicCell(const AtomicCell&) = delete;
    AtomicCell& operator=(const AtomicCell&) = delete;

    explicit AtomicCell(T v) noexcept { Store(v); }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    T Load() const noexcept {
        if constexpr (kNarrow) {
            return storage_.load(std::memory_order_acquire);
        } else {
#ifdef _MSC_VER
            // Загрузка через CAS тем же значением: comparand стартует с
            // нулей, актуальный кадр возвращается в него при первой же
            // неудаче. Общее хранилище plain-циклом не читаем — рядом с
            // CAS-записями это был бы формальный data race.
            int64_t cur[2] = {0, 0};
            while (_InterlockedCompareExchange128(WideDst(), cur[1], cur[0], cur) == 0) {
            }
            T out{};
            detail::SyncBytesCopy(&out, cur, sizeof(T));
            return out;
#else
            // GNU: seq_cst CAS-цикл тем же значением (нужен cmpxchg16b, на
            // x86-64 хосте есть всегда; COFF идёт через MSVC-ветвь выше).
            __int128* dst = WideDst128();
            __int128 exp = 0;
            __int128 want = 0;
            while (!__atomic_compare_exchange_n(dst, &exp, want, false, __ATOMIC_SEQ_CST,
                                                __ATOMIC_SEQ_CST)) {
                want = exp;
            }
            T out{};
            detail::SyncBytesCopy(&out, &exp, sizeof(T));
            return out;
#endif
        }
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    void Store(T v) noexcept {
        if constexpr (kNarrow) {
            storage_.store(v, std::memory_order_release);
        } else {
#ifdef _MSC_VER
            int64_t want[2] = {0, 0};
            detail::SyncBytesCopy(want, &v, sizeof(T));
            // comparand — с нулей (см. Load выше): plain-чтения общего
            // хранилища здесь тоже нет.
            int64_t cur[2] = {0, 0};
            while (_InterlockedCompareExchange128(WideDst(), want[1], want[0], cur) == 0) {
            }
#else
            __int128 want = 0;
            detail::SyncBytesCopy(&want, &v, sizeof(T));
            __int128* dst = WideDst128();
            __int128 exp = 0;
            while (!__atomic_compare_exchange_n(dst, &exp, want, false, __ATOMIC_SEQ_CST,
                                                __ATOMIC_SEQ_CST)) {
            }
#endif
        }
    }

    // Контракт CAS: при неудаче expected перезаписывается текущим.
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    bool CompareExchange(T& expected, T desired) noexcept {
        if constexpr (kNarrow) {
            return storage_.compare_exchange_strong(expected, desired, std::memory_order_acq_rel);
        } else {
#ifdef _MSC_VER
            int64_t want[2] = {0, 0};
            detail::SyncBytesCopy(want, &desired, sizeof(T));
            int64_t cur[2] = {0, 0};
            detail::SyncBytesCopy(cur, &expected, sizeof(T));
            const bool ok =
                _InterlockedCompareExchange128(WideDst(), want[1], want[0], cur) != 0;
            detail::SyncBytesCopy(&expected, cur, sizeof(T));
            return ok;
#else
            __int128 want = 0;
            detail::SyncBytesCopy(&want, &desired, sizeof(T));
            __int128 exp = 0;
            detail::SyncBytesCopy(&exp, &expected, sizeof(T));
            const bool ok = __atomic_compare_exchange_n(WideDst128(), &exp, want, false,
                                                        __ATOMIC_SEQ_CST, __ATOMIC_SEQ_CST);
            detail::SyncBytesCopy(&expected, &exp, sizeof(T));
            return ok;
#endif
        }
    }

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
private:
#ifdef _MSC_VER
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    volatile int64_t* WideDst() const noexcept {
        return reinterpret_cast<volatile int64_t*>(const_cast<unsigned char*>(storage_.bytes));
    }
#else
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    __int128* WideDst128() const noexcept {
        return reinterpret_cast<__int128*>(const_cast<unsigned char*>(storage_.bytes));
    }
#endif
};

// Однократная инициализация без CRT: первый вызвавший выполняет fn,
// остальные ждут готовности (тот же pause/yield backoff, что у SpinLock).
// fn обязан быть nothrow: исключение в COFF — __CxxFrameHandler4.
// Порядок памяти: гонка за старт — CAS acq_rel (победитель видит всё, что
// было до; проигравшие синхронизируются с флагом), публикация готовности —
// store release, чтение флага — load acquire (видны записи init-функции).
class Once {
    // 0 = не начато, 1 = выполняется, 2 = готово.
    std::atomic<uint8_t> state_{0};

public:
    Once() noexcept = default;
    Once(const Once&) = delete;
    Once& operator=(const Once&) = delete;

    // Блокирующий вариант — только для воркера пула: при гонке ждёт
    // готовности чужого init (pause/yield backoff). На игровом потоке в
    // гонке вешает кадр — там только TryCallOnce ниже (или вызов, когда
    // IsDone() уже true: быстрый путь не ждёт нигде).
    // true = fn выполнен этим вызовом; false = уже было готово (или другой
    // поток выполняет прямо сейчас — тогда ждём и возвращаем false).
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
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

    // Неблокирующий вариант для игрового потока: никогда не ждёт.
    // true = fn выполнен этим вызовом; false = не выполнен здесь (уже было
    // готово — см. IsDone() — либо другой поток выполняет прямо сейчас,
    // тогда повторите позже или дождитесь готовности на воркере через
    // CallOnce).
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    template <typename Fn>
    bool TryCallOnce(Fn&& fn) noexcept {
        static_assert(std::is_nothrow_invocable_v<Fn&>,
                      "fn::Once requires a nothrow callable (no exceptions in COFF)");
        uint8_t expect = 0;
        if (state_.compare_exchange_strong(expect, 1,
                                           std::memory_order_acq_rel)) {
            fn();
            state_.store(2, std::memory_order_release);
            return true;
        }
        return false;
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    bool IsDone() const noexcept {
        return state_.load(std::memory_order_acquire) == 2;
    }
};

} // namespace fn
