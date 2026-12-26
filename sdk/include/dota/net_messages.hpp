// Typed net-message structs with Send() over the L0 transport (SAM-62 §2.3,
// event template for net). Mirrors events/fire-builders: Params in, bytes
// out, no JSON anywhere in the public path. Message ids come from GameIR
// constants (dota::proto field ids); payloads are plain structs carried by
// the existing verbs Net_IssueStructuredOrder / Net_RequestGC /
// Net_SendPacket. No new ABI, no strings, no CRT, COFF-safe.
#pragma once

#include <cstddef>
#include <cstdint>

#include "dota/detail/bridge_def.hpp"
#include "dota/generated/protobuf_fields.gen.hpp"
#include "dota/net.hpp"
#include "dota/types.hpp"

namespace dota::netmsg {

// ---- Structured orders: typed wrapper over Net_IssueStructuredOrder ----
// Low-level equivalent: fill StructuredOrderAbi by hand, call the verb.
struct MoveOrder {
  Handle issuer{};
  WorldPos pos{};
  int32_t priority = 85;
  bool queue = false;

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  StructuredOrderAbi ToAbi() const noexcept {
    StructuredOrderAbi ord{};
    ord.order = Enum::UnitOrder::MoveToPosition;
    ord.issuers[0] = issuer;
    ord.issuer_count = 1;
    ord.position = Vec3{pos.x, pos.y, pos.z};
    ord.queue = queue;
    return ord;
  }

  // Reuses net::Issue (same verb, same bytes); ToAbi above stays as the
  // low-level hand-packing equivalent.
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void Send() const noexcept {
    const CNPC npc{issuer};
    net::Issue(net::StructuredOrder{
        .order = Enum::UnitOrder::MoveToPosition,
        .issuers = std::span<const CNPC>(&npc, 1),
        .position = Vector{pos},
        .queue = queue,
    }, priority);
  }
};

struct CastTargetOrder {
  Handle issuer{};
  Handle target{};
  Handle ability{};
  int32_t priority = 85;
  bool queue = false;

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  StructuredOrderAbi ToAbi() const noexcept {
    StructuredOrderAbi ord{};
    ord.order = Enum::UnitOrder::CastTarget;
    ord.issuers[0] = issuer;
    ord.issuer_count = 1;
    ord.target = target;
    ord.ability = ability;
    ord.queue = queue;
    return ord;
  }

  // Same L0 transport as MoveOrder above: net::Issue over
  // Net_IssueStructuredOrder in the same tick logic line. ToAbi above stays
  // as the low-level hand-packing equivalent.
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void Send() const noexcept {
    const CNPC npc{issuer};
    const CEntity tgt{target};
    const CAbility abil{ability};
    net::Issue(net::StructuredOrder{
        .order = Enum::UnitOrder::CastTarget,
        .issuers = std::span<const CNPC>(&npc, 1),
        .target = tgt,
        .ability = abil,
        .queue = queue,
    }, priority);
  }
};

// ---- GC message: typed request/response over Net_RequestGC ------------
// Field numbers are the GameIR protobuf constants (proto::*_fields), never
// string keys. Fixed-size buffer: no allocation on the hot path. Sync
// counterpart of net::RequestGC (same verb): a coroutine Task cannot serve
// sync callers, so this owns fixed request/response buffers instead.
template <uint32_t kMsgId, size_t kReqSize, size_t kRespSize>
struct GcMessage {
  static constexpr uint32_t kMessageId = kMsgId;
  uint8_t request[kReqSize]{};
  uint8_t response[kRespSize]{};
  size_t response_size = 0;

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool Send() noexcept {
    if (!detail::g_Api || !detail::g_Api->Net_RequestGC)
      return false;
    // In/out capacity contract (same as net::RequestGC): the host reads the
    // initial value as the response buffer capacity, so seed it. The
    // post-call check below is only a backstop, it cannot prevent overflow.
    size_t out_size = kRespSize;
    const bool ok = detail::g_Api->Net_RequestGC(
        kMessageId, request, kReqSize, response, &out_size);
    // Fail-closed on host overrun: a recalculated size past the cap reports
    // 0 instead of a bogus byte count, and Send still returns false.
    response_size = (ok && out_size <= kRespSize) ? out_size : 0;
    return ok && out_size <= kRespSize;
  }
};

} // namespace dota::netmsg
