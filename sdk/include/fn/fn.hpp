#pragma once

#include "fn/crt.hpp"
#include "fn/mem.hpp"
#include "fn/option.hpp"
#include "fn/result.hpp"
#include "fn/fault.hpp"
#include "fn/span.hpp"
#include "fn/defer.hpp"
#include "fn/enum_flags.hpp"
#include "fn/hash.hpp"
#include "fn/bits.hpp"
#include "fn/stop_token.hpp"
#include "fn/time.hpp"
#include "fn/units.hpp"
#include "fn/opaque.hpp"
#include "fn/refined.hpp"
#include "fn/flags.hpp"
#include "fn/manifest.hpp"

namespace fn {

// ==================== 4. SBO DELEGATE WITHOUT RTTI OR HEAP (fn::Fn) ====================
// InlineFunction: std::function analogue without any allocator. The callable
// is stored inline (N bytes, Align alignment); construction fails to compile
// when the capture does not fit, instead of falling back to the heap
// (the heap fallback lives in dota::rx::SmallFn, which plugins must not use
// in COFF). Fn keeps the historical 32-byte footprint.
template <typename Sig, size_t N = 32, size_t Align = 8>
class InplaceFn;

template <typename R, typename... Args, size_t N, size_t Align>
class InplaceFn<R(Args...), N, Align> {
    static_assert(N > 0, "fn::InplaceFn capacity must be > 0");
    static_assert(Align > 0 && (Align & (Align - 1)) == 0,
                  "fn::InplaceFn alignment must be a power of two");
    alignas(Align) uint8_t buf_[N]{};
    R (*invoke_)(const uint8_t*, Args...) = nullptr;
    void (*destroy_)(uint8_t*) noexcept   = nullptr;

public:
    constexpr InplaceFn() noexcept = default;

    template <typename F>
    requires (!std::is_same_v<std::decay_t<F>, InplaceFn>)
    InplaceFn(F&& f) {
        using Decayed = std::decay_t<F>;
        static_assert(sizeof(Decayed) <= N,
                      "Lambda capture exceeds fn::InplaceFn inline buffer; "
                      "capture less or raise N");
        static_assert(alignof(Decayed) <= Align,
                      "Lambda capture over-aligns fn::InplaceFn buffer; "
                      "raise Align");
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

    InplaceFn(const InplaceFn&) = delete;
    InplaceFn& operator=(const InplaceFn&) = delete;
    ~InplaceFn() noexcept { if (destroy_) destroy_(buf_); }

    constexpr explicit operator bool() const noexcept { return invoke_ != nullptr; }

    R operator()(Args... args) const {
        FN_ASSERT(invoke_ != nullptr, "Calling empty fn::InplaceFn");
        return invoke_(buf_, std::forward<Args>(args)...);
    }
};

template <typename Sig>
using Fn = InplaceFn<Sig, 32, 8>;

template <typename Sig>
using InlineFunction = Fn<Sig>;

} // namespace fn
