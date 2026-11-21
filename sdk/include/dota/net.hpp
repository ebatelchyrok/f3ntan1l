#pragma once

#include "dota/entities.hpp"
#include "dota/async.hpp"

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
        return Hash(__FUNCSIG__);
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

template <typename ProtoMsg, typename HandlerFn>
inline uint64_t RegisterInterceptor(bool is_recv, HandlerFn&& handler, int32_t priority) noexcept {
    if (!detail::g_Api || !detail::g_Api->Net_InterceptPacket) return 0ULL;
    using DecayFn = std::decay_t<HandlerFn>;
    using Holder  = PacketInterceptHolder<ProtoMsg, DecayFn>;
    auto* h = new Holder(std::forward<HandlerFn>(handler));
    const uint64_t id = detail::g_Api->Net_InterceptPacket(
        is_recv, MsgIdOf<ProtoMsg>(), &Holder::Thunk, h, priority);
    if (id == 0ULL) {
        delete h;
        return 0ULL;
    }
    h->id = id;
    h->next = g_NetInterceptors;
    g_NetInterceptors = h;
    return id;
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

template <typename ProtoMsg>
inline void SendToServer(const ProtoMsg& msg, bool reliable = true) noexcept {
    if (!detail::g_Api || !detail::g_Api->Net_SendPacket) return;
    detail::g_Api->Net_SendPacket(detail_net::MsgIdOf<ProtoMsg>(), &msg, sizeof(ProtoMsg), reliable);
}

template <typename ProtoMsg>
inline void SpoofClientRecv(const ProtoMsg& fake_server_msg) noexcept {
    if (!detail::g_Api || !detail::g_Api->Net_SpoofRecvPacket) return;
    detail::g_Api->Net_SpoofRecvPacket(detail_net::MsgIdOf<ProtoMsg>(), &fake_server_msg, sizeof(ProtoMsg));
}

template <typename ProtoMsg, typename HandlerFn>
inline uint64_t InterceptSend(HandlerFn&& handler, int32_t priority = 100) noexcept {
    return detail_net::RegisterInterceptor<ProtoMsg>(false, std::forward<HandlerFn>(handler), priority);
}

template <typename ProtoMsg, typename HandlerFn>
inline uint64_t InterceptRecv(HandlerFn&& handler, int32_t priority = 100) noexcept {
    return detail_net::RegisterInterceptor<ProtoMsg>(true, std::forward<HandlerFn>(handler), priority);
}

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

inline CUserCmd* GetCurrentUserCmd() noexcept {
    return detail::g_Api && detail::g_Api->Net_GetCurrentUserCmd
               ? detail::g_Api->Net_GetCurrentUserCmd()
               : nullptr;
}

// Value snapshot; COFF-safe (no shared buffer, no allocation).
// `valid == false` means the host has no callable channel source: every other
// field is zero and must not be read as a measurement. MockWorld returns a
// deterministic synthetic snapshot with `valid == true`.
inline NetChannelStatsAbi GetChannelStats() noexcept {
    NetChannelStatsAbi out{};
    if (detail::g_Api && detail::g_Api->Net_GetChannelStats) {
        detail::g_Api->Net_GetChannelStats(&out);
    }
    return out;
}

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
