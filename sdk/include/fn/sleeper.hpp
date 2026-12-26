#pragma once

#include <cstddef>
#include <cstdint>

#include "fn/crt.hpp"

namespace fn {

class Sleeper {
    float wake_time_ = 0.0f;

public:
    constexpr Sleeper() noexcept = default;

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    bool Sleeping() const noexcept {
        const CrtApi* crt = detail::LoadCrt();
        float now = (crt && crt->GameTime) ? crt->GameTime() : 0.0f;
        return now < wake_time_;
    }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    bool Ready() const noexcept { return !Sleeping(); }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    void Sleep(float seconds) noexcept {
        const CrtApi* crt = detail::LoadCrt();
        float now = (crt && crt->GameTime) ? crt->GameTime() : 0.0f;
        wake_time_ = now + seconds;
    }
    template <typename DurT>
    requires requires(DurT d) { d.seconds; }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    void Sleep(DurT d) noexcept {
        Sleep(static_cast<float>(d.seconds));
    }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    void Reset() noexcept { wake_time_ = 0.0f; }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    bool TryAcquire(float cooldown_sec) noexcept {
        if (Sleeping()) return false;
        Sleep(cooldown_sec);
        return true;
    }
    template <typename DurT>
    requires requires(DurT d) { d.seconds; }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    bool TryAcquire(DurT d) noexcept {
        return TryAcquire(static_cast<float>(d.seconds));
    }
};

class Interval {
    Sleeper sleeper_{};

public:
    constexpr Interval() noexcept = default;

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    bool Every(float sec) noexcept {
        return sleeper_.TryAcquire(sec);
    }

    template <typename DurT>
    requires requires(DurT d) { d.seconds; }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    bool Every(DurT d) noexcept {
        return sleeper_.TryAcquire(d);
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    bool Ready() const noexcept { return sleeper_.Ready(); }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    void Reset() noexcept { sleeper_.Reset(); }
};

} // namespace fn
