#pragma once

// Сгенерировано: just gen (IR b61350d5cc4f243b, Dota build 11300839). Не править.
// Per-message GC structs over netmsg::GcMessage (SAM-62 section 2.3): one
// struct per rostered GameIR message, Send() through the L0 Net_RequestGC
// verb. Roster: tools/codegen-cue/gc_messages.cue (message + id-enum
// member); field numbers: dota::proto::*_fields (GameIR protobuf tables).
// No JSON anywhere in the public path. Messages without a known id get
// no struct: the type shows what the platform can route.

#include <cstddef>
#include <cstdint>

#include "dota/generated/protobuf_fields.gen.hpp"
#include "dota/generated/schema_enums_server.gen.hpp"
#include "dota/net_messages.hpp"

namespace dota::gcmsg {

struct CMsgGCBanStatusRequest {
  static constexpr uint32_t kMsgId =
      static_cast<uint32_t>(schema_enum::server::EDOTAGCMsg::k_EMsgGCBanStatusRequest);
  template <size_t kReqSize, size_t kRespSize>
  using Call = netmsg::GcMessage<kMsgId, kReqSize, kRespSize>;
  // Low-level equivalent: netmsg::GcMessage<kMsgId, Req, Resp> by hand.
};

struct CMsgGCBanStatusResponse {
  static constexpr uint32_t kMsgId =
      static_cast<uint32_t>(schema_enum::server::EDOTAGCMsg::k_EMsgGCBanStatusResponse);
  template <size_t kReqSize, size_t kRespSize>
  using Call = netmsg::GcMessage<kMsgId, kReqSize, kRespSize>;
  // Low-level equivalent: netmsg::GcMessage<kMsgId, Req, Resp> by hand.
};

struct CMsgGCMatchDetailsRequest {
  static constexpr uint32_t kMsgId =
      static_cast<uint32_t>(schema_enum::server::EDOTAGCMsg::k_EMsgGCMatchDetailsRequest);
  template <size_t kReqSize, size_t kRespSize>
  using Call = netmsg::GcMessage<kMsgId, kReqSize, kRespSize>;
  // Low-level equivalent: netmsg::GcMessage<kMsgId, Req, Resp> by hand.
};

struct CMsgGCMatchDetailsResponse {
  static constexpr uint32_t kMsgId =
      static_cast<uint32_t>(schema_enum::server::EDOTAGCMsg::k_EMsgGCMatchDetailsResponse);
  template <size_t kReqSize, size_t kRespSize>
  using Call = netmsg::GcMessage<kMsgId, kReqSize, kRespSize>;
  // Low-level equivalent: netmsg::GcMessage<kMsgId, Req, Resp> by hand.
};

struct CMsgLeaverDetected {
  static constexpr uint32_t kMsgId =
      static_cast<uint32_t>(schema_enum::server::EDOTAGCMsg::k_EMsgGCLeaverDetected);
  template <size_t kReqSize, size_t kRespSize>
  using Call = netmsg::GcMessage<kMsgId, kReqSize, kRespSize>;
  // Low-level equivalent: netmsg::GcMessage<kMsgId, Req, Resp> by hand.
};

struct CMsgLeaverDetectedResponse {
  static constexpr uint32_t kMsgId =
      static_cast<uint32_t>(schema_enum::server::EDOTAGCMsg::k_EMsgGCLeaverDetectedResponse);
  template <size_t kReqSize, size_t kRespSize>
  using Call = netmsg::GcMessage<kMsgId, kReqSize, kRespSize>;
  // Low-level equivalent: netmsg::GcMessage<kMsgId, Req, Resp> by hand.
};

struct CMsgSpectateFriendGame {
  static constexpr uint32_t kMsgId =
      static_cast<uint32_t>(schema_enum::server::EDOTAGCMsg::k_EMsgGCSpectateFriendGame);
  template <size_t kReqSize, size_t kRespSize>
  using Call = netmsg::GcMessage<kMsgId, kReqSize, kRespSize>;
  // Low-level equivalent: netmsg::GcMessage<kMsgId, Req, Resp> by hand.
};

struct CMsgStartFindingMatch {
  static constexpr uint32_t kMsgId =
      static_cast<uint32_t>(schema_enum::server::EDOTAGCMsg::k_EMsgGCStartFindingMatch);
  template <size_t kReqSize, size_t kRespSize>
  using Call = netmsg::GcMessage<kMsgId, kReqSize, kRespSize>;
  // Low-level equivalent: netmsg::GcMessage<kMsgId, Req, Resp> by hand.
};

struct CMsgStopFindingMatch {
  static constexpr uint32_t kMsgId =
      static_cast<uint32_t>(schema_enum::server::EDOTAGCMsg::k_EMsgGCStopFindingMatch);
  template <size_t kReqSize, size_t kRespSize>
  using Call = netmsg::GcMessage<kMsgId, kReqSize, kRespSize>;
  // Low-level equivalent: netmsg::GcMessage<kMsgId, Req, Resp> by hand.
};

} // namespace dota::gcmsg
