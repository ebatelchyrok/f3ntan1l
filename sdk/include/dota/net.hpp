#pragma once

#include "dota/entities.hpp"
#include "dota/async.hpp"
#include "dota/order_pipeline.hpp"
#include "dota/proto_wire.hpp"
#include "fn/estimate.hpp"
#include "fn/hash.hpp"

namespace dota::net {

enum class PacketAction : uint8_t {
    Pass    = 0,
    Mutated = 1,
    Drop    = 2,
};

using ::dota::CUserCmd;

namespace detail_net {

template <typename ProtoMsg>
constexpr uint32_t MsgIdOf() noexcept {
    if constexpr (requires { ProtoMsg::kMsgId; }) {
        return static_cast<uint32_t>(ProtoMsg::kMsgId);
    } else if constexpr (requires { ProtoMsg::kMessageId; }) {
        return static_cast<uint32_t>(ProtoMsg::kMessageId);
    } else {
#if defined(_MSC_VER)
        return Hash(__FUNCSIG__);
#else
        return Hash(__PRETTY_FUNCTION__);
#endif
    }
}

struct NetInterceptNode {
    uint64_t          id         = 0;
    NetInterceptNode* next       = nullptr;
    void (*destroy_fn)(NetInterceptNode*) noexcept = nullptr;
};

inline NetInterceptNode* g_NetInterceptors = nullptr;

template <typename ProtoMsg, typename DecayFn>
struct PacketInterceptHolder : NetInterceptNode {
    DecayFn fn;

    template <typename Fn>
    explicit PacketInterceptHolder(Fn&& f) noexcept(std::is_nothrow_constructible_v<DecayFn, Fn&&>)
        : NetInterceptNode{0ULL, nullptr, &Destroy}, fn(std::forward<Fn>(f)) {}

    static uint8_t Thunk(void* ctx, void* payload, size_t size) {
        if (!payload || size < sizeof(ProtoMsg)) return static_cast<uint8_t>(PacketAction::Pass);
        return static_cast<uint8_t>(
            static_cast<PacketInterceptHolder*>(ctx)->fn(*static_cast<ProtoMsg*>(payload)));
    }

    static void Destroy(NetInterceptNode* node) noexcept {
        delete static_cast<PacketInterceptHolder*>(node);
    }
};

// Shared tail of interceptor registration: asks the host for an id and
// links the node into the unload-swept list. Failure destroys the node.
inline uint64_t LinkInterceptor(bool is_recv, uint32_t msg_id,
        uint8_t (*thunk)(void* ctx, void* payload, size_t size),
        NetInterceptNode* node, int32_t priority) noexcept {
    if (!detail::g_Api || !detail::g_Api->Net_InterceptPacket) {
        if (node != nullptr && node->destroy_fn != nullptr) node->destroy_fn(node);
        return 0ULL;
    }
    if (thunk == nullptr || node == nullptr) return 0ULL;
    const uint64_t id = detail::g_Api->Net_InterceptPacket(
        is_recv, msg_id, thunk, node, priority);
    if (id == 0ULL) {
        node->destroy_fn(node);
        return 0ULL;
    }
    node->id = id;
    node->next = g_NetInterceptors;
    g_NetInterceptors = node;
    return id;
}

template <typename ProtoMsg, typename HandlerFn>
inline uint64_t RegisterInterceptor(bool is_recv, HandlerFn&& handler, int32_t priority) noexcept {
    using DecayFn = std::decay_t<HandlerFn>;
    using Holder  = PacketInterceptHolder<ProtoMsg, DecayFn>;
    auto* h = new Holder(std::forward<HandlerFn>(handler));
    return LinkInterceptor(is_recv, MsgIdOf<ProtoMsg>(), &Holder::Thunk, h, priority);
}

// Wire-aware holder: the handler takes a zero-copy ProtoView over the
// packet bytes (never a struct cast), so real protobuf payloads decode.
// Null/empty payloads report Pass without calling the handler (the mock GC
// observe path fires recv interceptors with an empty payload).
template <typename Msg, typename DecayFn>
struct ViewInterceptHolder : NetInterceptNode {
    DecayFn fn;

    template <typename Fn>
    explicit ViewInterceptHolder(Fn&& f) noexcept(std::is_nothrow_constructible_v<DecayFn, Fn&&>)
        : NetInterceptNode{0ULL, nullptr, &Destroy}, fn(std::forward<Fn>(f)) {}

    static uint8_t Thunk(void* ctx, void* payload, size_t size) {
        if (ctx == nullptr || payload == nullptr || size == 0)
            return static_cast<uint8_t>(PacketAction::Pass);
        const proto::ProtoView view{payload, size};
        return static_cast<uint8_t>(
            static_cast<ViewInterceptHolder*>(ctx)->fn(view));
    }

    static void Destroy(NetInterceptNode* node) noexcept {
        delete static_cast<ViewInterceptHolder*>(node);
    }
};

template <typename Msg, typename HandlerFn>
inline uint64_t RegisterViewInterceptor(bool is_recv, HandlerFn&& handler, int32_t priority) noexcept {
    using DecayFn = std::decay_t<HandlerFn>;
    using Holder  = ViewInterceptHolder<Msg, DecayFn>;
    auto* h = new Holder(std::forward<HandlerFn>(handler));
    return LinkInterceptor(is_recv, MsgIdOf<Msg>(), &Holder::Thunk, h, priority);
}

inline void CleanupPluginNetInterceptors() noexcept {
    while (g_NetInterceptors) {
        NetInterceptNode* node = g_NetInterceptors;
        g_NetInterceptors = node->next;
        if (detail::g_Api && detail::g_Api->Net_UninterceptPacket && node->id != 0ULL) {
            detail::g_Api->Net_UninterceptPacket(node->id);
        }
        if (node->destroy_fn) node->destroy_fn(node);
    }
}

} // namespace detail_net

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <typename ProtoMsg>
inline void SendToServer(const ProtoMsg& msg, bool reliable = true) noexcept {
    if (!detail::g_Api || !detail::g_Api->Net_SendPacket) return;
    detail::g_Api->Net_SendPacket(detail_net::MsgIdOf<ProtoMsg>(), &msg, sizeof(ProtoMsg), reliable);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <typename ProtoMsg>
inline void SpoofClientRecv(const ProtoMsg& fake_server_msg) noexcept {
    if (!detail::g_Api || !detail::g_Api->Net_SpoofRecvPacket) return;
    detail::g_Api->Net_SpoofRecvPacket(detail_net::MsgIdOf<ProtoMsg>(), &fake_server_msg, sizeof(ProtoMsg));
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <typename ProtoMsg, typename HandlerFn>
inline uint64_t InterceptSend(HandlerFn&& handler, int32_t priority = 100) noexcept {
    return detail_net::RegisterInterceptor<ProtoMsg>(false, std::forward<HandlerFn>(handler), priority);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <typename ProtoMsg, typename HandlerFn>
inline uint64_t InterceptRecv(HandlerFn&& handler, int32_t priority = 100) noexcept {
    return detail_net::RegisterInterceptor<ProtoMsg>(true, std::forward<HandlerFn>(handler), priority);
}

// Wire-aware interceptors (SAM-94): the handler receives a zero-copy
// proto::ProtoView over the packet bytes and returns Pass / Mutated / Drop.
// The message type only pins the L0 route id; no struct cast happens.
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <typename Msg, typename HandlerFn>
inline uint64_t InterceptSendView(HandlerFn&& handler, int32_t priority = 100) noexcept {
    return detail_net::RegisterViewInterceptor<Msg>(false, std::forward<HandlerFn>(handler), priority);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <typename Msg, typename HandlerFn>
inline uint64_t InterceptRecvView(HandlerFn&& handler, int32_t priority = 100) noexcept {
    return detail_net::RegisterViewInterceptor<Msg>(true, std::forward<HandlerFn>(handler), priority);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline void Unintercept(uint64_t id) noexcept {
    if (id == 0ULL) return;
    detail_net::NetInterceptNode** cur = &detail_net::g_NetInterceptors;
    while (*cur) {
        if ((*cur)->id == id) {
            detail_net::NetInterceptNode* node = *cur;
            *cur = node->next;
            if (detail::g_Api && detail::g_Api->Net_UninterceptPacket) {
                detail::g_Api->Net_UninterceptPacket(node->id);
            }
            if (node->destroy_fn) node->destroy_fn(node);
            return;
        }
        cur = &((*cur)->next);
    }
    if (detail::g_Api && detail::g_Api->Net_UninterceptPacket) {
        detail::g_Api->Net_UninterceptPacket(id);
    }
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <typename ReqProto, typename RespProto>
inline Task<std::optional<RespProto>> RequestGC(uint32_t emsg_id, const ReqProto& req) noexcept {
    if (!detail::g_Api || !detail::g_Api->Net_RequestGC) {
        co_return std::nullopt;
    }
    RespProto resp{};
    size_t resp_sz = sizeof(RespProto);
    if (detail::g_Api->Net_RequestGC(emsg_id, &req, sizeof(ReqProto), &resp, &resp_sz) &&
        resp_sz >= sizeof(RespProto)) {
        co_return resp;
    }
    co_return std::nullopt;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline CUserCmd* GetCurrentUserCmd() noexcept {
    return detail::g_Api && detail::g_Api->Net_GetCurrentUserCmd
               ? detail::g_Api->Net_GetCurrentUserCmd()
               : nullptr;
}

// Value snapshot; COFF-safe (no shared buffer, no allocation).
// `valid == false` means the host has no callable channel source: every other
// field is zero and must not be read as a measurement. MockWorld returns a
// deterministic synthetic snapshot with `valid == true`.
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline NetChannelStatsAbi GetChannelStats() noexcept {
    NetChannelStatsAbi out{};
    if (detail::g_Api && detail::g_Api->Net_GetChannelStats) {
        detail::g_Api->Net_GetChannelStats(&out);
    }
    return out;
}

// What: номинальный тикрейт сервера Source 2 (Гц): движок тикает фиксированно,
// живого измерения хост не отдаёт — значение константа, модель помечена
// nominal, а не measured. Квантование OrderLatency/LatencyEstimator идёт от
// него же через параметры tick_hz.
// Low-level: константа, без вербов хоста.
// Cost: ноль.
// Thread: любой поток, любая фаза тика.
inline constexpr float kNominalTickHz = 30.0f;

// What: общая таблица подтверждений Sent→Acked (M-03): хост и тесты
// складывают сюда каждый замер через NoteOrderAckSample, по-видовые оценки
// читаются через OrderLatencyFor. Владелец таблицы — вызывающий
// (как у LatencyTable).
// Low-level: function-local статика с constexpr-конструктором (без динамики
// CRT), без вербов хоста.
// Cost: O(1) на доступ.
// Thread: любой поток (синхронизирует владелец, как LatencyTable).
// Unit: —
// Thread level: Any
// Phase: —
// Price: O(1) на доступ.
// Source: —
// Since: —
inline dota::order_pipe::LatencyTable<8, 16>& OrderAckTable() noexcept {
    static dota::order_pipe::LatencyTable<8, 16> table{};
    return table;
}

// What: записать замер Sent→Acked для вида ордера (M-03: сюда складывает
// подтверждения хост; неположительный замер и пустой вид — игнор).
// Low-level: LatencyTable::Observe, без вербов хоста.
// Cost: O(Kinds), без аллокаций.
// Thread: любой поток (синхронизирует владелец).
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — O(Kinds), без аллокаций.
// Source: —
// Since: —
inline void NoteOrderAckSample(Enum::UnitOrder kind,
                              dota::Duration rtt) noexcept {
    OrderAckTable().Observe(kind, rtt);
}

// What: оценка задержки приказа как Estimate (M-03/O-22): фолбэк канала из
// Net_GetChannelStats, когда по-видовых замеров ещё нет. Значение — средняя
// задержка канала, квантованная вверх до целого тика (тот же идиом, что у
// LatencyEstimator::Estimate); доверие — из потерь канала (1 − avg_loss,
// NaN/мусор clamp'ит конструктор Estimate), а не константа. Без сигнала
// хоста — ноль с доверием 0.
// Low-level: один верб Net_GetChannelStats, без аллокаций.
// Cost: O(1) на вызов.
// Thread: любой поток, любая фаза тика.
// Unit: Duration (тип возврата)
// Thread level: Any
// Phase: любой поток, любая фаза тика.
// Price: Cheap — O(1) на вызов.
// Source: —
// Since: —
inline fn::Estimate<dota::Duration> OrderLatency(float tick_hz = kNominalTickHz) noexcept {
    constexpr uint32_t kModel = fn::Fnv1a32("net-channel");
    const NetChannelStatsAbi st = GetChannelStats();
    if (!st.valid || !(st.avg_latency_ms > 0.0f))
        return fn::Estimate<dota::Duration>{dota::Duration{0.0f}, 0.0f, kModel};
    float seconds = st.avg_latency_ms / 1000.0f;
    if (tick_hz > 0.0f) {
        const float tick_dt = 1.0f / tick_hz;
        const float t = seconds / tick_dt;
        if (t > 0.0f && t < 9000000.0f) {
            int32_t q = static_cast<int32_t>(t);
            if (static_cast<float>(q) < t)
                ++q;
            seconds = static_cast<float>(q) * tick_dt;
        }
    }
    return fn::Estimate<dota::Duration>{
        dota::Duration{seconds}, 1.0f - st.avg_loss, kModel};
}

// What: по-видовая оценка задержки Sent→Acked (M-03): медиана подтверждений
// вида из общей таблицы, квантованная до тика, с доверием по заполненности.
// Замеров по виду ещё нет — честный фолбэк канала OrderLatency(tick_hz).
// Low-level: LatencyTable::EstimateFor + фолбэк выше, без аллокаций.
// Cost: O(Kinds + Cap^2), без аллокаций.
// Thread: любой поток, любая фаза тика.
// Unit: Duration (тип возврата)
// Thread level: Any
// Phase: любой поток, любая фаза тика.
// Price: Cheap — O(Kinds + Cap^2), без аллокаций.
// Source: —
// Since: —
inline fn::Estimate<dota::Duration> OrderLatencyFor(
    Enum::UnitOrder kind, float tick_hz = kNominalTickHz) noexcept {
    const fn::Estimate<dota::Duration> e =
        OrderAckTable().EstimateFor(kind, tick_hz);
    if (e.Confidence() > 0.0f)
        return e;
    return OrderLatency(tick_hz);
}

// What: пинг канала как Estimate (O-22/§24.36): сырое время сети из
// Net_GetChannelStats без квантования в тик (провод, не тики); доверие — из
// потерь канала (1 − avg_loss), как у OrderLatency. Без сигнала хоста —
// ноль с доверием 0. Живой GameRules_GetPing — мгновенный замер без доверия,
// сюда не входит.
// Low-level: один верб Net_GetChannelStats, без аллокаций.
// Cost: O(1) на вызов.
// Thread: любой поток, любая фаза тика.
// Unit: Duration (тип возврата)
// Thread level: Any
// Phase: любой поток, любая фаза тика.
// Price: Cheap — O(1) на вызов.
// Source: —
// Since: —
inline fn::Estimate<dota::Duration> Ping() noexcept {
    constexpr uint32_t kModel = fn::Fnv1a32("net-channel");
    const NetChannelStatsAbi st = GetChannelStats();
    if (!st.valid || !(st.avg_latency_ms > 0.0f))
        return fn::Estimate<dota::Duration>{dota::Duration{0.0f}, 0.0f, kModel};
    return fn::Estimate<dota::Duration>{
        dota::Duration{st.avg_latency_ms / 1000.0f}, 1.0f - st.avg_loss, kModel};
}

// What: доля потерь канала как Estimate [0, 1] (O-22/§24.36): то же окно
// Net_GetChannelStats, что у Ping/OrderLatency. Валидный снимок — доверие 1
// (замер, а не вывод); мусор/отсутствие сигнала — ноль с доверием 0.
// Правило-пример: точность точных фич деградирует с ростом потерь.
// Low-level: один верб Net_GetChannelStats, без аллокаций.
// Cost: O(1) на вызов.
// Thread: любой поток, любая фаза тика.
// Unit: —
// Thread level: Any
// Phase: любой поток, любая фаза тика.
// Price: Cheap — O(1) на вызов.
// Source: —
// Since: —
inline fn::Estimate<float> Loss() noexcept {
    constexpr uint32_t kModel = fn::Fnv1a32("net-channel");
    const NetChannelStatsAbi st = GetChannelStats();
    if (!st.valid || !(st.avg_loss >= 0.0f))
        return fn::Estimate<float>{0.0f, 0.0f, kModel};
    const float loss = st.avg_loss > 1.0f ? 1.0f : st.avg_loss;
    return fn::Estimate<float>{loss, 1.0f, kModel};
}

// What: тикрейт сервера как Estimate (Гц, O-22): номинал движка
// kNominalTickHz — живого измерения хост не отдаёт, поэтому модель помечена
// nominal; доверие 1 — значение фиксировано движком, а не измерено.
// Low-level: константа, без вербов хоста.
// Cost: ноль.
// Thread: любой поток, любая фаза тика.
// Unit: —
// Thread level: Any
// Phase: любой поток, любая фаза тика.
// Price: ноль.
// Source: —
// Since: —
inline fn::Estimate<float> TickRate() noexcept {
    constexpr uint32_t kModel = fn::Fnv1a32("net-nominal-tick");
    return fn::Estimate<float>{kNominalTickHz, 1.0f, kModel};
}

// What: окно интерполяции клиента как Estimate (O-22/§24.36): живых
// cl_interp* в реестре ConVarId нет (добавление — через кодоген, не руками),
// поэтому окно выводится из номинала тикрейта — один тик (1 / tick_hz).
// Модель та же nominal, доверие 1: это константа движка, а не замер.
// Low-level: константа, без вербов хоста.
// Cost: ноль.
// Thread: любой поток, любая фаза тика.
// Unit: Duration (тип возврата)
// Thread level: Any
// Phase: любой поток, любая фаза тика.
// Price: ноль.
// Source: —
// Since: —
inline fn::Estimate<dota::Duration> InterpWindow(float tick_hz = kNominalTickHz) noexcept {
    constexpr uint32_t kModel = fn::Fnv1a32("net-nominal-tick");
    if (!(tick_hz > 0.0f))
        return fn::Estimate<dota::Duration>{dota::Duration{0.0f}, 0.0f, kModel};
    return fn::Estimate<dota::Duration>{dota::Duration{1.0f / tick_hz}, 1.0f, kModel};
}

// What: фасад сети за g.Net() (O-22/§24.36): те же свободные функции выше,
// но spelling из плана — g.Net().OrderLatency()/Ping()/TickRate(). Stateless
// value-тип (как timers::Timers и RecRef): вербы — внутри каждого вызова.
// Low-level: делегаты к Ping/Loss/TickRate/OrderLatency/OrderLatencyFor.
// Cost: ноль на создание; цена — цена вызванного замера.
// Thread: любой поток, любая фаза тика.
struct NetRef {
    // What: оценка задержки приказа как Estimate (делегат net::OrderLatency).
    // Low-level: делегат, без аллокаций.
    // Cost: O(1) на вызов.
    // Thread: любой поток, любая фаза тика.
    // Unit: Duration (тип возврата)
    // Thread level: Any
    // Phase: любой поток, любая фаза тика.
    // Price: Cheap — O(1) на вызов.
    // Source: —
    // Since: —
    fn::Estimate<dota::Duration> OrderLatency(float tick_hz = kNominalTickHz) const noexcept {
        return net::OrderLatency(tick_hz);
    }
    // What: по-видовая оценка задержки Sent→Acked (делегат
    // net::OrderLatencyFor).
    // Low-level: делегат, без аллокаций.
    // Cost: O(Kinds + Cap^2), без аллокаций.
    // Thread: любой поток, любая фаза тика.
    // Unit: Duration (тип возврата)
    // Thread level: Any
    // Phase: любой поток, любая фаза тика.
    // Price: Cheap — O(Kinds + Cap^2), без аллокаций.
    // Source: —
    // Since: —
    fn::Estimate<dota::Duration> OrderLatencyFor(
        Enum::UnitOrder kind, float tick_hz = kNominalTickHz) const noexcept {
        return net::OrderLatencyFor(kind, tick_hz);
    }
    // What: пинг канала как Estimate (делегат net::Ping).
    // Low-level: делегат, без аллокаций.
    // Cost: O(1) на вызов.
    // Thread: любой поток, любая фаза тика.
    // Unit: Duration (тип возврата)
    // Thread level: Any
    // Phase: любой поток, любая фаза тика.
    // Price: Cheap — O(1) на вызов.
    // Source: —
    // Since: —
    fn::Estimate<dota::Duration> Ping() const noexcept { return net::Ping(); }
    // What: доля потерь канала как Estimate [0, 1] (делегат net::Loss).
    // Low-level: делегат, без аллокаций.
    // Cost: O(1) на вызов.
    // Thread: любой поток, любая фаза тика.
    // Unit: —
    // Thread level: Any
    // Phase: любой поток, любая фаза тика.
    // Price: Cheap — O(1) на вызов.
    // Source: —
    // Since: —
    fn::Estimate<float> Loss() const noexcept { return net::Loss(); }
    // What: тикрейт сервера как Estimate, Гц (делегат net::TickRate).
    // Low-level: делегат, без аллокаций.
    // Cost: ноль.
    // Thread: любой поток, любая фаза тика.
    // Unit: —
    // Thread level: Any
    // Phase: любой поток, любая фаза тика.
    // Price: ноль.
    // Source: —
    // Since: —
    fn::Estimate<float> TickRate() const noexcept { return net::TickRate(); }
    // What: окно интерполяции клиента как Estimate (делегат
    // net::InterpWindow).
    // Low-level: делегат, без аллокаций.
    // Cost: ноль.
    // Thread: любой поток, любая фаза тика.
    // Unit: Duration (тип возврата)
    // Thread level: Any
    // Phase: любой поток, любая фаза тика.
    // Price: ноль.
    // Source: —
    // Since: —
    fn::Estimate<dota::Duration> InterpWindow(float tick_hz = kNominalTickHz) const noexcept {
        return net::InterpWindow(tick_hz);
    }
};

struct StructuredOrder {
    Enum::UnitOrder       order            = Enum::UnitOrder::None;
    std::span<const CNPC> issuers{};
    CEntity               target{};
    Vector                position{};
    Vector                vector_direction{};
    CAbility              ability{};
    Enum::ForcedType      forced_input     = Enum::ForcedType::None;
    bool                  queue            = false;
    bool                  bypass_humanizer = false;
};

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline void Issue(const StructuredOrder& ord, int32_t priority = 100) noexcept {
    if (!detail::g_Api || !detail::g_Api->Net_IssueStructuredOrder) return;
    StructuredOrderAbi abi{};
    abi.order = ord.order;
    size_t n = ord.issuers.size() < abi.issuers.size() ? ord.issuers.size() : abi.issuers.size();
    for (size_t i = 0; i < n; ++i) abi.issuers[i] = ord.issuers[i].Id();
    abi.issuer_count     = static_cast<uint32_t>(n);
    abi.target           = ord.target.Id();
    abi.position         = ord.position;
    abi.vector_direction = ord.vector_direction;
    abi.ability          = ord.ability.Id();
    abi.forced_input     = ord.forced_input;
    abi.queue            = ord.queue;
    abi.bypass_humanizer = ord.bypass_humanizer;
    detail::g_Api->Net_IssueStructuredOrder(abi, priority);
}

} // namespace dota::net

namespace dota {

// `Net::` is the canonical facade spelling used in the SDK index/docs; it is
// an alias of the low-level `dota::net` namespace (no separate API surface).
namespace Net = net;

} // namespace dota
