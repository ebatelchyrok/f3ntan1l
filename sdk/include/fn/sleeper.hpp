#pragma once

#include <cstddef>
#include <cstdint>

#include "fn/crt.hpp"

namespace fn {

// ==================== 8. GAME TIMERS (SLEEPER & NX_ONCE_EVERY) ====================
class Sleeper {
    float wake_time_ = 0.0f;

public:
    constexpr Sleeper() noexcept = default;

    bool Sleeping() const noexcept {
        const CrtApi* crt = detail::LoadCrt();
        float now = (crt && crt->GameTime) ? crt->GameTime() : 0.0f;
        return now < wake_time_;
    }
    bool Ready() const noexcept { return !Sleeping(); }
    void Sleep(float seconds) noexcept {
        const CrtApi* crt = detail::LoadCrt();
        float now = (crt && crt->GameTime) ? crt->GameTime() : 0.0f;
        wake_time_ = now + seconds;
    }
    template <typename DurT>
    requires requires(DurT d) { d.seconds; }
    void Sleep(DurT d) noexcept {
        Sleep(static_cast<float>(d.seconds));
    }
    void Reset() noexcept { wake_time_ = 0.0f; }

    bool TryAcquire(float cooldown_sec) noexcept {
        if (Sleeping()) return false;
        Sleep(cooldown_sec);
        return true;
    }
    template <typename DurT>
    requires requires(DurT d) { d.seconds; }
    bool TryAcquire(DurT d) noexcept {
        return TryAcquire(static_cast<float>(d.seconds));
    }
};

class Interval {
    Sleeper sleeper_{};

public:
    constexpr Interval() noexcept = default;

    bool Every(float sec) noexcept {
        return sleeper_.TryAcquire(sec);
    }

    template <typename DurT>
    requires requires(DurT d) { d.seconds; }
    bool Every(DurT d) noexcept {
        return sleeper_.TryAcquire(d);
    }

    bool Ready() const noexcept { return sleeper_.Ready(); }
    void Reset() noexcept { sleeper_.Reset(); }
};

#define FN_CAT_INNER(a, b) a##b
#define FN_CAT(a, b) FN_CAT_INNER(a, b)

#define FN_ONCE_EVERY(interval_sec) \
    for (static ::fn::Sleeper FN_CAT(_fn_once_timer_, __LINE__){}; \
         FN_CAT(_fn_once_timer_, __LINE__).TryAcquire(interval_sec); )

#ifndef NX_ONCE_EVERY
#define NX_ONCE_EVERY(interval_sec) FN_ONCE_EVERY(interval_sec)
#endif

} // namespace fn
