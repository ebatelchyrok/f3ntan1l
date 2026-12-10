#pragma once

#include "fn/crt.hpp"
#include "fn/mem.hpp"
#include "fn/option.hpp"
#include "fn/result.hpp"
#include "fn/span.hpp"
#include "fn/defer.hpp"
#include "fn/enum_flags.hpp"
#include "fn/hash.hpp"
#include "fn/bits.hpp"
#include "fn/stop_token.hpp"
#include "fn/time.hpp"

namespace fn {

// ==================== 4. SBO DELEGATE WITHOUT RTTI OR HEAP (fn::Fn) ====================
template <typename Sig>
class Fn;

template <typename R, typename... Args>
class Fn<R(Args...)> {
    static constexpr size_t kInlineSize = 32;
    alignas(8) uint8_t buf_[kInlineSize]{};
    R (*invoke_)(const uint8_t*, Args...) = nullptr;
    void (*destroy_)(uint8_t*) noexcept   = nullptr;

public:
    constexpr Fn() noexcept = default;

    template <typename F>
    requires (!std::is_same_v<std::decay_t<F>, Fn>)
    Fn(F&& f) {
        using Decayed = std::decay_t<F>;
        static_assert(sizeof(Decayed) <= kInlineSize,
                      "Lambda capture exceeds 32-byte inline fn::Fn buffer");
        ::new (buf_) Decayed(std::forward<F>(f));
        invoke_ = [](const uint8_t* storage, Args... args) -> R {
            return (*reinterpret_cast<const Decayed*>(storage))(std::forward<Args>(args)...);
        };
        if constexpr (!std::is_trivially_destructible_v<Decayed>) {
            destroy_ = [](uint8_t* storage) noexcept {
                reinterpret_cast<Decayed*>(storage)->~Decayed();
            };
        }
    }

    Fn(const Fn&) = delete;
    Fn& operator=(const Fn&) = delete;
    ~Fn() noexcept { if (destroy_) destroy_(buf_); }

    constexpr explicit operator bool() const noexcept { return invoke_ != nullptr; }

    R operator()(Args... args) const {
        FN_ASSERT(invoke_ != nullptr, "Calling empty fn::Fn");
        return invoke_(buf_, std::forward<Args>(args)...);
    }
};

} // namespace fn
