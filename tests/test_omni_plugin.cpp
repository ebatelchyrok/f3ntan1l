#include <dota/coff_caps.hpp>
#include <dota/dota.hpp>
#include <dota/jobs.hpp>
#include <dota/mem_abi.hpp>
#include <dota/services.hpp>
#include <dota/shapes.hpp>
#include <fn/persist.hpp>
#include <fn/reflect.hpp>
#include <fn/sync.hpp>
#include <fn/sync_send.hpp>

#include <atomic>

using namespace dota;
using namespace dota::literals;

namespace {

struct DummyClientPacket {
    static constexpr uint32_t kMsgId = 0x54455354u;
    uint32_t seq   = 0;
    int32_t  value = 0;
};

struct TestPluginTuning {
    static constexpr Distance kScanRadius     = 1400_u;
    static constexpr Distance kRingRadius     = 220_u;
    static constexpr Vec2     kHudPos         = {20.0f, 40.0f};
    static constexpr Vec2     kRingHudPos     = {32.0f, 72.0f};
    static constexpr float    kHudFontSize    = 14.0f;
    static constexpr float    kRingHudRadius  = 10.0f;
    static constexpr float    kArcHudRadius   = 14.0f;
};

struct OmniReloadStats {
    uint32_t reload_count = 0;
    uint32_t total_ticks  = 0;
    size_t   last_nearby  = 0;
};

// SAM-113 COFF probe: Config-like aggregate reflected at runtime; folded
// into HotState-visible stats so the .obj keeps it — Suite 4a audits
// externals (reflect is pure constexpr: no new externals allowed).
struct Sam113ProbeTuning {
    float range = 0.0f;
    int32_t mode = 0;
};

// SAM-57 §11d: one-shot unload-quarantine gate. Layout — зеркало
// suite57::QuarantineCtl в fentanyl_sdk_tests.cpp (HotState-тег считается от
// sizeof/alignof, меняются только синхронно).
inline constexpr uint64_t kQuarantineOwner = 0x5714ULL;
struct QuarantineCtl {
    uint32_t request = 0; // тест → плагин: создать гейт-задачу (one-shot)
    uint32_t spawned = 0; // плагин → тест: задача создана
    uint32_t gate    = 0; // тест → задача: 1 = отпустить
    uint32_t started = 0; // задача → тест: исполняется на воркере
    uint32_t done    = 0; // задача → тест: завершена
    uint32_t unload_spawn = 0; // тест → OnUnload: one-shot спавн гейт-задачи из OnUnload (§11d-bis)
    uint64_t handle  = 0; // плагин → тест: JobHandle гейт-задачи
};
struct UnloadCount {
    uint32_t n = 0; // сколько раз вызван OnUnload (карантин — 0 до успеха)
};

// SAM-159: plugin-owned service probe — dies with the module on unload,
// reload and fault (Suite 159f). Layout — зеркало ProbeServiceMirror
// в fentanyl_sdk_tests.cpp (Suite SAM-175), меняются только синхронно.
// SAM-175: поля подписок доказывают контракт kCapIntercept сьюту:
// lifecycle-подписка обязана проходить без права, мидлварь — нет.
struct ProbeService {
    static constexpr dota::Hash64 kServiceId =
        dota::Hash64Str("TestOmniPlugin/ProbeService");
    uint32_t magic = 0x159F;
    uint64_t lifecycle_sub = 0;   // плагин → тест: id подписки OnUpdate
    uint64_t middleware_sub = 0;  // плагин → тест: id подписки OnEntityCreate
    uint32_t consume_flag = 0;    // тест → плагин: lifecycle-колбэк вернёт Consume
    // SAM-178 (K-11, порядок загрузки): 1 — OnLoad увидел чужой versioned
    // сервис (тест регистрирует Sam178Peer до загрузки). В конце, чтобы не
    // сдвинуть смещения старых полей (зеркало — ProbeServiceMirror).
    uint32_t peer_seen_in_onload = 0; // плагин → тест: сервис был виден в OnLoad
};

// SAM-178 (K-11): versioned-сервис «другого плагина» для end-to-end теста
// порядка: потребитель открывает его в OnLoad через Need. В проде
// регистрирует соседний плагин; в сьюте — сам тест (owner 0) уникальным id.
struct Sam178PeerService {
    static constexpr dota::Hash64 kServiceId =
        dota::Hash64Str("Sam178/PeerProbe");
    static constexpr dota::SemVer kMinVersion{1, 0, 0};
    static constexpr dota::SemVer kVersion{1, 0, 0};
    uint32_t magic = 0x1780;
};

// SAM-175: тривиальные колбэки зонда (возвращают Continue, видимого эффекта
// на игру нет). Lifecycle-зонд идёт приоритетом выше AutoWire (500): с
// consume_flag он проверяет, что хост режет Consume без права и пропускает
// с правом.
inline Enum::Flow ProbeLifecycleThunk(void* ctx, const void*, size_t) noexcept {
    auto* probe = static_cast<ProbeService*>(ctx);
    if (probe->consume_flag != 0u)
        return Enum::Flow::Consume;
    return Enum::Flow::Continue;
}

inline Enum::Flow ProbeMiddlewareThunk(void*, const void*, size_t) noexcept {
    return Enum::Flow::Continue;
}

// SAM-174 (B2-8) unload-leak probe: armed from the test via HotState, the
// next OnLoad intentionally leaks one tagged + one guarded block with a
// consteval site, then disarms (other suites load this object leak-free).
struct Sam174LeakCtl {
    uint32_t arm = 0;
};

// Некооперативная задача: stop-флаг хоста игнорирует (карантин держится до
// gate=1), пулу помогает через yield_now — воркер не клинит, CPU не жжёт.
// Синхронизация с тестовым потоком — через atomic_ref: plain-доступ к этим
// полям из разных потоков был бы data race (§11d).
inline void QuarantineGateThunk(void* ctx) noexcept {
    auto* ctl = static_cast<QuarantineCtl*>(ctx);
    std::atomic_ref<uint32_t>{ctl->started}.store(1, std::memory_order_release);
    while (std::atomic_ref<uint32_t>{ctl->gate}.load(std::memory_order_acquire) == 0) {
        (void)dota::jobs::ll::yield_now();
    }
    std::atomic_ref<uint32_t>{ctl->done}.store(1, std::memory_order_release);
}

// SAM-122 COFF probe: ручные ресиверы для sender'ов ожидания — значение и
// пустота складываются в probe-состояние, stopped/error только отмечают
// завершение (поведение проверяет Suite 122, здесь — только externals).
struct Sam122ValRcvr {
  uint32_t* out;
  bool* done;
  void SetValue(uint32_t v) noexcept {
    *out  = v;
    *done = true;
  }
  void SetError(fn::exec::ExecError) noexcept { *done = true; }
  void SetStopped() noexcept { *done = true; }
};

struct Sam122VoidRcvr {
  bool* done;
  void SetValue() noexcept { *done = true; }
  void SetError(fn::exec::ExecError) noexcept { *done = true; }
  void SetStopped() noexcept { *done = true; }
};

struct Sam122Pair {
  uint64_t lo = 0;
  uint64_t hi = 0;
};

using TargetAdvice = fn::Variant<CNPC, WorldPos, int32_t>;

inline fn::Result<TargetAdvice, const char*> EvaluatePhase2Target(
    CHero me,
    fn::Option<CNPC> target_opt,
    size_t nearby_count) noexcept {
    CNPC tgt = co_await target_opt;
    if (nearby_count == 0u) {
        co_return TargetAdvice{int32_t{-1}};
    }
    if (tgt.HasLinkensProtected()) {
        if (auto popper = me.BestLinkensPopper(tgt); popper.HasValue()) {
            co_return TargetAdvice{tgt};
        }
    }
    if (tgt.IsInRange(me, me.AttackRange())) {
        co_return TargetAdvice{tgt};
    }
    co_return TargetAdvice{WorldPos{tgt.Pos().ValueOr(Vector{})}};
}

} // namespace

class TestOmniPlugin {
    CMenuTab    tab_      = Menu::Create("General", "Testing", "Omni Verification").Icon(ui::Icon::Cog);
    CMenuGroup  grp_      = tab_.Create("Core").CreateGroup("Controls");
    CMenuSwitch enabled_  = grp_.Switch("Enable Test Omni", true, ui::Icon::Check);

    dota::HotState<OmniReloadStats> reload_stats_{"TestOmniPlugin/ReloadStats"};
    dota::HotState<QuarantineCtl> quarantine_ctl_{"TestOmniPlugin/JobQuarantine"};
    dota::HotState<Sam174LeakCtl> sam174_leak_{"TestOmniPlugin/Sam174Leak"};
    dota::HotState<UnloadCount> unload_count_{"TestOmniPlugin/UnloadCount"};
    fn::Vec<uint64_t, 2> observed_entities_{};
    uint32_t             menu_cb_hits_       = 0;
    uint32_t             projectile_hits_    = 0;
    uint32_t             intercept_hits_     = 0;
    uint32_t             ticks_executed_     = 0;
    uint64_t             net_intercept_id_   = 0;
    float                last_pred_hp_       = 0.0f;
    fn::Store<8, 32>     sam86_state_{};
    // SAM-122 COFF probe: все типы pool-aware синхронизации в .obj для
    // аудита Suite 4a (externals обязаны остаться в whitelist). Состояние
    // только своё, видимых эффектов на игру нет.
    fn::Mutex sam122_mutex_;
    fn::Channel<uint32_t, 4> sam122_chan_;
    fn::Channel<uint32_t, 2> sam122_close_chan_;
    fn::Event sam122_event_;
    fn::CountdownLatch sam122_latch_{1};
    fn::AtomicCell<uint64_t> sam122_cell64_;
    fn::AtomicCell<Sam122Pair> sam122_cell128_;
    fn::Once sam122_once_;
    uint32_t sam122_hits_ = 0;
    bool                 last_los_           = false;
    bool                 last_tower_aggro_   = false;
    bool                 last_can_purchase_  = false;
    bool                 last_courier_fly_   = false;
    Vec3                 last_hero_pos_{};
    Handle               last_combat_target_{};
    WorldPos             last_advice_pos_{};
    int32_t              last_advice_code_   = 0;

public:
    ProbeService probe_service_{};

    bool OnLoad() {
        // SAM-174 (B2-8): armed leak probe — two intentionally unreturned
        // blocks (tagged heap + dev guard page) with a consteval site, so
        // the unload sweep reports class + allocation site + owner. Runs in
        // module context, so ResolveCallerCoffEnv attributes both blocks to
        // this module. Disarms immediately: unrelated suites stay leak-free.
        if (sam174_leak_->arm != 0) {
            sam174_leak_->arm = 0;
            constexpr uint32_t kSite = dota::Hash("sam174-leak");
            constexpr uint8_t kPlugin =
                static_cast<uint8_t>(dota::MemClass::Plugin);
            if (const auto *t = ::dota::detail::g_Api) {
                if (t->Mem_AllocTagged != nullptr)
                    (void)t->Mem_AllocTagged(64, 8, kPlugin, kSite, 174);
                if (t->Mem_AllocGuardedAt != nullptr)
                    (void)t->Mem_AllocGuardedAt(32, 16, kSite, 175);
            }
        }
        ++reload_stats_->reload_count;
        // SAM-159: the probe service is owned by this module (ResolveCaller
        // attributes the Register to our env); Suite 159f asserts it dies
        // with the module. Best-effort: load must not depend on it.
        (void)dota::SDK::Expose<ProbeService>(&probe_service_);
        // SAM-178 (K-11/K-01, порядок загрузки): открыть чужой versioned
        // сервис в OnLoad — через общий detail-хелпер без template-id
        // (MSVC C3878). Флаг читает сьют через ProbeService; порядок файлов
        // на результат не влияет, это и проверяет end-to-end тест.
        {
            dota::SemVer actual{};
            probe_service_.peer_seen_in_onload =
                dota::detail::ServiceQueryVersionedRaw(
                    Sam178PeerService::kServiceId,
                    Sam178PeerService::kMinVersion, &actual) != nullptr
                    ? 1u
                    : 0u;
        }
        // SAM-175: K-08 contract probes (Suite SAM-175 reads them back
        // through the service): the lifecycle sub must succeed without
        // kCapIntercept, the middleware sub only with it. The lifecycle
        // probe rides above AutoWire (500) so consume_flag starves ticks
        // only when the module is entitled to middleware.
        probe_service_.lifecycle_sub = dota::detail::SubscribeTrackedHook(
            dota::Topic::OnUpdate, &ProbeLifecycleThunk, &probe_service_,
            1000);
        probe_service_.middleware_sub = dota::detail::SubscribeTrackedHook(
            dota::Topic::OnEntityCreate, &ProbeMiddlewareThunk,
            &probe_service_, 0);
        enabled_.SetCallback([this]() noexcept { ++menu_cb_hits_; }, true);
        net_intercept_id_ = dota::net::InterceptSend<DummyClientPacket>(
            [this](DummyClientPacket& pkt) noexcept -> dota::net::PacketAction {
                ++intercept_hits_;
                pkt.value += 1;
                return dota::net::PacketAction::Pass;
            });
        return net_intercept_id_ != 0ULL;
    }

    void OnUnload() {
        std::atomic_ref<uint32_t>{unload_count_->n}.fetch_add(1, std::memory_order_acq_rel);
        // SAM-57 §11d-bis: one-shot спавн гейт-задачи owner'а из OnUnload.
        // Задача обязана СТАРТОВАТЬ до возврата: queued-узел второй
        // CancelJobsByOwner в UnloadCoffAt выселит (EvictOwnedLocked) и
        // карантина-после-OnUnload не будет — только активная задача держит
        // дренирование до таймаута. Ждём started с верхней границей по now_ns
        // (YieldNow вне воркера — false без инлайн-исполнения, дедлока нет);
        // при истечении границы — выходим, дальше решает тест (CHECK, не hang).
        QuarantineCtl& uctl = quarantine_ctl_.Get();
        if (std::atomic_ref<uint32_t>{uctl.unload_spawn}.exchange(0, std::memory_order_acq_rel) != 0) {
            dota::JobsTaskDesc d{};
            d.fn          = &QuarantineGateThunk;
            d.ctx         = &uctl;
            d.owner_token = kQuarantineOwner;
            const uint64_t h = dota::jobs::ll::spawn(d);
            std::atomic_ref<uint64_t>{uctl.handle}.store(h, std::memory_order_release);
            std::atomic_ref<uint32_t>{uctl.spawned}.store(1, std::memory_order_release);
            const uint64_t t0 = dota::jobs::ll::now_ns();
            while (std::atomic_ref<uint32_t>{uctl.started}.load(std::memory_order_acquire) == 0) {
                (void)dota::jobs::ll::yield_now();
                if (dota::jobs::ll::now_ns() - t0 > 10'000'000'000ULL)
                    break;
            }
        }
        observed_entities_.Clear();
    }

    void OnEntityCreate(CEntity ent) {
        if (ent && observed_entities_.Size() < 16u) {
            observed_entities_.Push(ent.HandleRaw());
        }
        // SAM-57 §11d: one-shot гейт карантина. Тест выставляет request через
        // HotState и дёргает Tick; задача наследует owner модуля через верб
        // (ResolveCallerCoffEnv), ctx — процесс-глобальный HotState (живёт
        // дольше выгрузки, UAF исключён конструктивно).
        QuarantineCtl& ctl = quarantine_ctl_.Get();
        // Кросс-поточные поля — только через atomic_ref (тест пишет
        // request/gate и читает spawned/started/done/handle, §11d).
        if (std::atomic_ref<uint32_t>{ctl.request}.load(std::memory_order_acquire) != 0 &&
            std::atomic_ref<uint32_t>{ctl.spawned}.load(std::memory_order_acquire) == 0) {
            std::atomic_ref<uint32_t>{ctl.spawned}.store(1, std::memory_order_release);
            std::atomic_ref<uint32_t>{ctl.request}.store(0, std::memory_order_release);
            dota::JobsTaskDesc d{};
            d.fn          = &QuarantineGateThunk;
            d.ctx         = &ctl;
            d.owner_token = kQuarantineOwner;
            const uint64_t h = dota::jobs::ll::spawn(d);
            std::atomic_ref<uint64_t>{ctl.handle}.store(h, std::memory_order_release);
        }
    }

    void OnTrackingProjectile(const dota::TrackingProjectile& proj) {
        if (proj.IsValid()) {
            ++projectile_hits_;
            (void)proj.EstimatedDamage();
        }
    }

    void OnUpdate() {
        if (!enabled_.Get()) return;

        // SAM-119 COFF probe: зона без макросов (имя/файл/строка — встроенные
        // функции компилятора через source_location, новых external не тянет).
        // Suite 4a аудитит этот .obj: externals обязаны остаться в whitelist.
        fn::Zone update_zone;

        CHero me = ::dota::Heroes::GetLocal();
        if (!me || !me.IsAlive()) return;
        ++ticks_executed_;

        fn::Defer tick_guard([this, me]() noexcept {
            ++reload_stats_->total_ticks;
            last_hero_pos_ = me.Pos().ValueOr(Vector{});
        });

        dota::ScratchScope tick_scratch;
        const size_t nearby_count = dota::simd::CountInRadius2D(
            ::dota::q::detail::LiveView(), me.Pos().ValueOr(Vector{}), TestPluginTuning::kScanRadius);
        reload_stats_->last_nearby = nearby_count;
        auto* scratch_probe = tick_scratch.Alloc<uint32_t>(4);
        if (scratch_probe) {
            scratch_probe[0] = static_cast<uint32_t>(nearby_count);
        }

        if (auto self_seen = dota::awareness::LastSeen(me); self_seen.HasValue()) {
            (void)self_seen->TimeSinceSeen();
        }

        // Exercise tiny local fn::Vec on QuotaHeap to verify clean scope-exit free
        {
            fn::Vec<float, 2> scratch_scores;
            scratch_scores.Push(30.0f);
            scratch_scores.Push(10.0f);
            scratch_scores.Push(20.0f);
            scratch_scores.SortBy([](float x) noexcept { return x; });
            (void)scratch_scores.SumBy([](float x) noexcept { return x; });
        }

        // SAM-86 COFF probe: CRT-free fn::math + dota::math shapes +
        // fn::persist over live (runtime) positions, folded into
        // HotState-visible stats so the .obj keeps them — Suite 4a audits
        // their externals (must stay within the safe-external whitelist).
        {
            const Vec2 p2 = me.Pos().ValueOr(Vector{}).To2D();
            const bool inside =
                dota::math::Contains(dota::math::Circle{p2, 600.0f}, p2);
            const float yaw = fn::Sin(fn::Atan2(p2.y, p2.x));
            const uint32_t key = fn::PersistKey("sam86.probe");
            (void)sam86_state_.Put(key, 1u, yaw);
            float back = 0.0f;
            (void)sam86_state_.Get(key, 1u, back);
            if (inside && back == yaw)
                ++reload_stats_->last_nearby;
        }

        // SAM-113 COFF probe: fn::reflect over live tuning values; the field
        // count, first name and mutation fold into HotState-visible stats so
        // the .obj keeps them — Suite 4a audits their externals (must stay
        // in the whitelist: reflect emits no calls at all).
        {
            Sam113ProbeTuning rt{600.0f, 2};
            size_t seen = 0;
            bool first_is_range = false;
            fn::reflect::ForEachField(rt, [&](std::string_view name, auto& field) {
                if (seen == 0)
                    first_is_range = (name == "range");
                field += 1;
                ++seen;
            });
            if (seen == fn::reflect::FieldCount<Sam113ProbeTuning> &&
                first_is_range && rt.range == 601.0f && rt.mode == 3)
                ++reload_stats_->last_nearby;
        }

        // SAM-122 COFF probe: pool-aware sync — все типы в .obj для аудита
        // Suite 4a. Lock едет только адресом: исполнение — задача пула
        // (см. Suite 122), на игровом потоке блокирующего Lock нет.
        {
            if (sam122_mutex_.TryLock())
                sam122_mutex_.Unlock();
            auto lock_ptr =
                static_cast<void (fn::Mutex::*)(fn::WorkerTag) noexcept>(&fn::Mutex::Lock);
            (void)lock_ptr;
            if (sam122_mutex_.YieldCount() > 0)
                ++sam122_hits_;
            (void)sam122_chan_.TrySend(ticks_executed_);
            {
                uint32_t got = 0;
                bool done    = false;
                Sam122ValRcvr rcvr{&got, &done};
                auto op = sam122_chan_.Recv().Connect(rcvr);
                op.Start();
                if (done)
                    sam122_hits_ += got & 1u;
            }
            if (!sam122_close_chan_.IsClosed()) {
                (void)sam122_close_chan_.TrySend(7u);
                sam122_close_chan_.Close();
                uint32_t got = 0;
                bool done    = false;
                Sam122ValRcvr rcvr{&got, &done};
                auto op = sam122_close_chan_.Recv().Connect(rcvr);
                op.Start(); // drain: забирает 7 даже после Close
                if (done && got == 7u)
                    ++sam122_hits_;
                bool done2 = false;
                Sam122ValRcvr rcvr2{&got, &done2};
                auto op2 = sam122_close_chan_.Recv().Connect(rcvr2);
                op2.Start(); // пусто после Close: stopped
                if (done2)
                    ++sam122_hits_;
            }
            sam122_event_.Fire();
            {
                bool done = false;
                Sam122VoidRcvr rcvr{&done};
                auto op = sam122_event_.Wait().Connect(rcvr);
                op.Start();
                if (done)
                    ++sam122_hits_;
            }
            if (sam122_event_.IsSet())
                ++sam122_hits_;
            sam122_latch_.CountDown();
            {
                bool done = false;
                Sam122VoidRcvr rcvr{&done};
                auto op = sam122_latch_.Wait().Connect(rcvr);
                op.Start();
                if (done)
                    ++sam122_hits_;
            }
            if (sam122_latch_.Count() == 0)
                ++sam122_hits_;
            sam122_cell64_.Store(ticks_executed_);
            const uint64_t seen64 = sam122_cell64_.Load();
            uint64_t exp64        = seen64;
            if (sam122_cell64_.CompareExchange(exp64, seen64 + 1u))
                ++sam122_hits_;
            const Sam122Pair probe128{ticks_executed_, ticks_executed_};
            sam122_cell128_.Store(probe128);
            const Sam122Pair back128 = sam122_cell128_.Load();
            if (back128.lo == ticks_executed_ && back128.hi == ticks_executed_)
                ++sam122_hits_;
            Sam122Pair exp128{ticks_executed_, ticks_executed_};
            const Sam122Pair des128{ticks_executed_ + 1u, ticks_executed_ + 1u};
            if (sam122_cell128_.CompareExchange(exp128, des128))
                ++sam122_hits_;
            if (sam122_once_.CallOnce([]() noexcept {}))
                ++sam122_hits_;
            if (sam122_once_.IsDone())
                ++sam122_hits_;
        }

        // COFF scratch-safety probe: caller-provided buffers only, no
        // shared statics — safe under fn::par and re-entrant ticks.
        {
            CHero hero_buf[32]{};
            const size_t n_heroes =
                Heroes::GetAllInto(std::span<CHero>(hero_buf, 32));
            size_t enemies = 0;
            for (size_t i = 0; i < n_heroes; ++i) {
                if (hero_buf[i] && me.IsEnemy(hero_buf[i]))
                    ++enemies;
            }
            const auto hero_stream = Heroes::All();
            const auto camp_stream = monitors::GetNeutralCampsStream();
            const auto tp_stream = monitors::GetActiveTeleportsStream();
            const auto ab_stream = me.AbilitiesStream();
            const auto item_stream = me.ItemsStream();
            (void)enemies;
            (void)hero_stream;
            (void)camp_stream;
            (void)tp_stream;
            (void)ab_stream;
            (void)item_stream;
        }

        // Player economy, buyback, shop, courier, and team actions
        CPlayer local_player = Players::Local();
        if (local_player.IsValid()) {
            (void)local_player.TotalGold();
            (void)local_player.BuybackSurplus();
            (void)local_player.CanBuyback();
        }
        last_can_purchase_ = Shop::CanPurchase(ItemId::Bottle, me);

        if (CCourier courier = Couriers::Local(); courier) {
            (void)courier.State();
            last_courier_fly_ = courier.IsFlying();
        }

        (void)TeamActions::GlyphCooldown();
        (void)TeamActions::CanUseGlyph();
        (void)TeamActions::ScanCharges();

        // World runes & trees + input & line of sight
        auto closest_rune = ::dota::World::detail_q::FetchAbiObjects<CRune, RuneInfoAbi, 32>(
            ::dota::detail::g_Api ? ::dota::detail::g_Api->World_GetRunes : nullptr).InRadiusOf(me, TestPluginTuning::kScanRadius).ClosestTo(me);
        auto closest_tree = ::dota::World::detail_q::FetchAbiObjects<CTree, TreeInfoAbi, 128>(
            ::dota::detail::g_Api ? ::dota::detail::g_Api->World_GetTrees : nullptr).InRadiusOf(me, TestPluginTuning::kScanRadius).ClosestTo(me);
        if (closest_tree) {
            (void)closest_tree->IsStanding();
            (void)closest_tree->DistanceTo(me);
        }

        WorldPos cursor_pos = Input::CursorWorldPos();
        last_los_           = Trace::HasLineOfSight(me.Pos().ValueOr(Vector{}), cursor_pos, false);
        last_tower_aggro_   = Aggro::IsTargetedByTower(me);

        // Pick enemy target (dota::combat preferred, fallback creep)
        fn::Option<CNPC> target_opt{};
        if (auto enemy_hero = dota::combat::SelectTarget(me, TestPluginTuning::kScanRadius)) {
            target_opt = CNPC(enemy_hero->Id());
            if (auto popper = me.BestLinkensPopper(*enemy_hero); popper.HasValue() && enemy_hero->HasLinkensProtected()) {
                (void)dota::combat::TryPopLinkens(me, *enemy_hero);
            }
        } else if (auto enemy_creep = ::dota::Entities::Creeps().EnemiesOf(me).Alive().InRadiusOf(me, TestPluginTuning::kScanRadius).ClosestTo(me)) {
            target_opt = *enemy_creep;
        }

        if (auto eval = EvaluatePhase2Target(me, target_opt, nearby_count); eval.IsOk()) {
            fn::Match(
                eval.Value(),
                [this](const CNPC& u) noexcept { last_combat_target_ = u.Id(); },
                [this](const WorldPos& wp) noexcept { last_advice_pos_ = wp; },
                [this](int32_t code) noexcept { last_advice_code_ = code; });
        }

        if (target_opt) {
            last_pred_hp_ = HealthPrediction::PredictHP(*target_opt, me.AttackLandingTime(*target_opt));
        }

        // Deterministic Order 1: PickUpRune
        if (closest_rune) {
            closest_rune->PickUp(me);
        }

        // Deterministic Order 2: BlinkTowards
        if (auto blink = me.Item<items::BlinkDagger>(); blink && blink->CanCast()) {
            WorldPos blink_dest = target_opt ? WorldPos(target_opt->Pos().ValueOr(Vector{})) : cursor_pos;
            blink->BlinkTowards(blink_dest);
        }

        // Typed abilities + SpecialKey strong-unit getters + behavioral cast
        if (target_opt) {
            auto lina = me.As<heroes::Lina>();
            abilities::LinaLightStrikeArray lsa = lina
                                                      ? lina->LightStrikeArray()
                                                      : me.GetAbility<abilities::LinaLightStrikeArray>();
            if (lsa) {
                Distance aoe = lsa.LightStrikeArrayAoe();
                Damage   dmg = lsa.LightStrikeArrayDamage();
                Duration stn = lsa.LightStrikeArrayStunDuration();
                if (aoe.IsPositive() && dmg.IsPositive() && stn.IsPositive() && lsa.CanCastAt(target_opt->Pos().ValueOr(Vector{}))) {
                    lsa.CastAt(target_opt->Pos().ValueOr(Vector{}));
                }
            }

            abilities::LinaLagunaBlade laguna = lina
                                                    ? lina->LagunaBlade()
                                                    : me.GetAbility<abilities::LinaLagunaBlade>();
            if (laguna) {
                Damage   ldmg = laguna.DamageValue();
                Duration dly  = laguna.DamageDelay();
                (void)dly;
                if (ldmg.IsPositive() && laguna.CanCastOn(*target_opt)) {
                    laguna.CastOn(*target_opt);
                }
            }

            // Deterministic Order 3: AttackTarget
            if (me.CanAttack() && last_pred_hp_ >= 0.0f) {
                me.AttackTarget(*target_opt, Enum::OrderPriority::ComboCast);
            }
        }
    }

    void OnDraw() {
        if (!enabled_.Get()) return;
        CHero me = ::dota::Heroes::GetLocal();
        if (!me || !me.IsAlive()) return;

        Draw::Circle3D(me.Pos().ValueOr(Vector{}), TestPluginTuning::kRingRadius, Color::Cyan(), 2.0f);
        Render::ProgressRing(
            TestPluginTuning::kRingHudPos,
            TestPluginTuning::kRingHudRadius,
            me.HealthPct(),
            Color::Green());
        Render::Arc2D(
            TestPluginTuning::kRingHudPos,
            TestPluginTuning::kArcHudRadius,
            0.0f,
            180.0f,
            Color::Cyan(),
            2.0f);
        fn::StrBuf<128> hud;
        hud << "TestOmni ticks=" << ticks_executed_
            << " ents=" << observed_entities_.Size()
            << " proj=" << projectile_hits_
            << " cb=" << menu_cb_hits_
            << " rel=" << reload_stats_->reload_count;
        Draw::Text(TestPluginTuning::kHudPos, hud.View(), Color::White(), TestPluginTuning::kHudFontSize);
    }
};

// SAM-U: манифест kCapRaw (Suite RAW проверяет, что вербы доходят до
// модуля только при выданном хостом И объявленном здесь бите).
// SAM-175 round-1: честный набор (ордеры, сервисы, сеть, отрисовка — всё,
// что плагин реально использует; kCapServices объявлен, иначе гейт
// по declared отберёт Service_* даже при выданной хостом маске).
DOTA_EXPORT_ATTR const uint64_t DotaPluginCaps =
    dota::coff::kCapRaw | dota::coff::kCapServices | dota::coff::kCapOrders |
    dota::coff::kCapDraw | dota::coff::kCapNet;

// SAM-175 round-2: необязательное право (сокращённый режим без сервисов:
// OnLoad регистрирует сервис best-effort). Сьют проверяет сигнал reduced
// через FentanylCoffReducedCapsForTest.
DOTA_EXPORT_ATTR const uint64_t DotaPluginCapsOptional =
    dota::coff::kCapServices;

// SAM-178 (K-15, режимы): плагин матча — в Lobby он Suspended, в Match
// снова Running (см. end-to-end тест в Suite SAM-178). Остальные сьюты
// режим не меняют (дефолт хоста — Match), поэтому их поведение прежнее.
DOTA_EXPORT_ATTR const uint32_t DotaPluginModes = ::fn::kModeMatch;

DOTA_SCRIPT(TestOmniPlugin)
