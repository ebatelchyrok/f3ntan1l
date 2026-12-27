#pragma once

#include "dota/scene_gfx_gui.hpp"
#include "dota/spaces.hpp"
#include "fn/exec.hpp"

#include <array>
#include <cstring>
#include <new>
#include <type_traits>
#include <utility>

namespace dota::rx {

namespace detail_rx {

inline constexpr size_t kMaxSignalSlots = 1024;
inline std::array<uint64_t, kMaxSignalSlots> g_SignalVersions{};
inline uint32_t g_NextSignalId = 1;

struct ObserverFrame {
    struct Dep {
        uint32_t slot     = 0;
        uint64_t seen_ver = 0;
    };
    std::array<Dep, 16> deps{};
    size_t              count = 0;
    ObserverFrame*      parent = nullptr;

    void AddDep(uint32_t slot, uint64_t ver) noexcept {
        for (size_t i = 0; i < count; ++i) {
            if (deps[i].slot == slot) {
                deps[i].seen_ver = ver;
                return;
            }
        }
        if (count < deps.size()) {
            deps[count++] = {slot, ver};
        }
        if (parent) {
            parent->AddDep(slot, ver);
        }
    }

    bool IsAnyDirty() const noexcept {
        for (size_t i = 0; i < count; ++i) {
            if (g_SignalVersions[deps[i].slot] != deps[i].seen_ver) return true;
        }
        return false;
    }
};

inline ObserverFrame* g_ActiveObserver = nullptr;

inline void RecordRead(uint32_t slot) noexcept {
    if (g_SignalVersions[slot] == 0) g_SignalVersions[slot] = 1;
    if (g_ActiveObserver) {
        g_ActiveObserver->AddDep(slot, g_SignalVersions[slot]);
    }
}

inline void NotifyWrite(uint32_t slot) noexcept {
    ++g_SignalVersions[slot];
}

// Exception-free, RTTI-free small callable wrapper safe under /Zl /EHs-c- /GR-
template <typename Sig>
class SmallFn;

template <typename R, typename... Args>
class SmallFn<R(Args...)> {
    static constexpr size_t kInlineBytes = 48;
    alignas(16) std::array<uint8_t, kInlineBytes> buf_{};
    void* heap_ptr_ = nullptr;
    R (*invoke_)(void*, Args...) = nullptr;
    void (*destroy_)(void*) noexcept = nullptr;

    void* Ptr() const noexcept {
        return heap_ptr_ ? heap_ptr_ : const_cast<void*>(static_cast<const void*>(buf_.data()));
    }

public:
    SmallFn() noexcept = default;

    template <typename Fn>
    requires (!std::is_same_v<std::decay_t<Fn>, SmallFn>)
    SmallFn(Fn&& fn) noexcept {
        using D = std::decay_t<Fn>;
        if constexpr (sizeof(D) <= kInlineBytes && alignof(D) <= 16 && std::is_nothrow_move_constructible_v<D>) {
            ::new (static_cast<void*>(buf_.data())) D(std::forward<Fn>(fn));
            destroy_ = [](void* p) noexcept { static_cast<D*>(p)->~D(); };
        } else {
            heap_ptr_ = new D(std::forward<Fn>(fn));
            destroy_ = [](void* p) noexcept { delete static_cast<D*>(p); };
        }
        invoke_ = [](void* p, Args... args) -> R {
            return (*static_cast<D*>(p))(std::forward<Args>(args)...);
        };
    }

    SmallFn(SmallFn&& o) noexcept = delete;
    SmallFn(const SmallFn&) = delete;
    SmallFn& operator=(const SmallFn&) = delete;

    ~SmallFn() noexcept {
        if (destroy_) destroy_(Ptr());
    }

    explicit operator bool() const noexcept { return invoke_ != nullptr; }

    R operator()(Args... args) const {
        return invoke_(Ptr(), std::forward<Args>(args)...);
    }
};

} // namespace detail_rx

template <typename T>
class Signal {
    uint32_t slot_ = 0;
    T        value_{};

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
public:
    explicit Signal(T initial = T{}) noexcept
        : slot_(detail_rx::g_NextSignalId++ % detail_rx::kMaxSignalSlots), value_(std::move(initial)) {
        if (detail_rx::g_SignalVersions[slot_] == 0) {
            detail_rx::g_SignalVersions[slot_] = 1;
        }
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    const T& Get() const noexcept {
        detail_rx::RecordRead(slot_);
        return value_;
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    const T& Peek() const noexcept { return value_; }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    void Set(T new_value) noexcept {
        if constexpr (requires(const T& a, const T& b) { a == b; }) {
            if (value_ == new_value) return;
        }
        value_ = std::move(new_value);
        detail_rx::NotifyWrite(slot_);
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    uint64_t Version() const noexcept { return detail_rx::g_SignalVersions[slot_]; }
    operator const T&() const noexcept { return Get(); }
};

template <typename T>
class Computed {
    detail_rx::SmallFn<T()>          eval_{};
    mutable T                        cached_{};
    mutable detail_rx::ObserverFrame deps_{};
    mutable bool                     evaluated_ = false;

public:
    template <typename Fn>
    explicit Computed(Fn&& evaluator) noexcept : eval_(std::forward<Fn>(evaluator)) {}

    const T& Get() const noexcept {
        if (!evaluated_ || deps_.IsAnyDirty()) {
            detail_rx::ObserverFrame frame{};
            frame.parent = detail_rx::g_ActiveObserver;
            detail_rx::g_ActiveObserver = &frame;
            cached_ = eval_();
            detail_rx::g_ActiveObserver = frame.parent;
            deps_ = frame;
            deps_.parent = nullptr;
            evaluated_ = true;
        } else if (detail_rx::g_ActiveObserver) {
            for (size_t i = 0; i < deps_.count; ++i) {
                detail_rx::g_ActiveObserver->AddDep(deps_.deps[i].slot, deps_.deps[i].seen_ver);
            }
        }
        return cached_;
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    void Invalidate() noexcept { evaluated_ = false; }
    operator const T&() const noexcept { return Get(); }
};

class BakedCanvas {
    gfx::BakedSurface        surf_{};
    detail_rx::ObserverFrame deps_{};
    bool                     has_baked_ = false;

public:
    BakedCanvas() noexcept = default;
    BakedCanvas(std::string_view id, Vec2 size) noexcept
        : surf_(gfx::BakedSurface::Create(id, size)) {}

    static BakedCanvas Create(std::string_view id, Vec2 size) noexcept {
        return BakedCanvas(id, size);
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    void Invalidate() noexcept {
        has_baked_ = false;
        surf_.Invalidate();
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    template <typename BakeFn>
    void Render(ScreenPos pos, BakeFn&& bake_commands, float opacity = 1.0f) noexcept {
        if (!has_baked_ || deps_.IsAnyDirty()) {
            surf_.Invalidate();
            surf_.Render(Vec2{pos.x, pos.y}, [&]() -> bool {
                detail_rx::ObserverFrame frame{};
                frame.parent = detail_rx::g_ActiveObserver;
                detail_rx::g_ActiveObserver = &frame;
                bool keep_dirty = false;
                if constexpr (std::is_same_v<decltype(bake_commands()), bool>) {
                    keep_dirty = bake_commands();
                } else {
                    bake_commands();
                }
                detail_rx::g_ActiveObserver = frame.parent;
                deps_ = frame;
                deps_.parent = nullptr;
                has_baked_ = !keep_dirty;
                return keep_dirty;
            }, opacity);
        } else {
            surf_.Render(Vec2{pos.x, pos.y}, []() -> bool { return false; }, opacity);
        }
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    void ApplyGaussianBlur(float radius) noexcept {
        surf_.ApplyGaussianBlur(radius);
    }
};

// Change notification (SAM-59, opt-in): the reactive layer itself stays
// pull-based (Signal::Get/Computed::Get); this sender lets a Task coroutine
// await the next recompute without callbacks. Resolves on the first game tick
// where Version() differs from the snapshot taken here; re-enqueues on
// GameTickScheduler otherwise (stopped parks, like all Task awaits).
template <typename T>
struct ChangedSender : fn::exec::detail::SenderTag {
    using value_type = void;
    using error_type = fn::exec::ExecError;
    static constexpr bool kNeedsMainTick = true;

    const Signal<T>* sig = nullptr;
    uint64_t seen = 0;

    template <typename Rcvr>
    struct Op {
        const Signal<T>* sig = nullptr;
        uint64_t seen = 0;
        Rcvr rcvr;

        // Unit: —
        // Thread level: —
        // Phase: —
        // Price: —
        // Source: —
        // Since: —
        void Start() noexcept {
            fn::exec::GameTick().Enqueue(&Dispatch, this);
        }

        // Unit: —
        // Thread level: —
        // Phase: —
        // Price: —
        // Source: —
        // Since: —
        static void Dispatch(void* ctx) noexcept {
            auto* self = static_cast<Op*>(ctx);
            if constexpr (requires(const Rcvr& r) { r.Abandoned(); }) {
                if (self->rcvr.Abandoned()) {
                    self->rcvr.SetStopped();
                    return;
                }
            }
            if (!self->sig || self->sig->Version() != self->seen) {
                self->rcvr.SetValue();
                return;
            }
            fn::exec::GameTick().Enqueue(&Dispatch, self);
        }
    };

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    template <typename Rcvr>
    Op<Rcvr> Connect(Rcvr rcvr) && noexcept {
        return Op<Rcvr>{sig, seen, std::move(rcvr)};
    }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    template <typename Rcvr>
    Op<Rcvr> Connect(Rcvr rcvr) const& noexcept {
        return Op<Rcvr>{sig, seen, std::move(rcvr)};
    }
};

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <typename T>
inline ChangedSender<T> WhenChanged(const Signal<T>& sig) noexcept {
    return ChangedSender<T>{{}, &sig, sig.Version()};
}

} // namespace dota::rx
