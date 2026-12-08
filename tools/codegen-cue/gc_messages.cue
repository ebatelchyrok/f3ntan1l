package codegen

// Curated GC message roster for codegen-rs --emit gc-messages (SAM-62 §2.3,
// event template for net). Per-message structs are generated ONLY for these
// entries: each pins a GameIR protobuf message (which must exist as a
// dota::proto::<msg>_fields namespace in the committed protobuf_fields
// snapshot) to its L0 route id (which must exist as <idEnum>::<idMember> in
// the committed schema-enums snapshot). The emitter fails closed when either
// side is missing, so a game update surfaces as a red gc-messages-check,
// never as silent drift. Messages without a known id get no struct: the type
// shows what the platform can route. Extending = appending a verified entry
// here (both sides read from the committed snapshots), never editing output.

#GcMessage: {
	msg:      string
	idEnum:   string
	idMember: string
}

gcMessages: [...#GcMessage] & [
	{
		msg: "CMsgGCBanStatusRequest"
		idEnum: "EDOTAGCMsg"
		idMember: "k_EMsgGCBanStatusRequest"
	},
	{
		msg: "CMsgGCBanStatusResponse"
		idEnum: "EDOTAGCMsg"
		idMember: "k_EMsgGCBanStatusResponse"
	},
	{
		msg: "CMsgGCMatchDetailsRequest"
		idEnum: "EDOTAGCMsg"
		idMember: "k_EMsgGCMatchDetailsRequest"
	},
	{
		msg: "CMsgGCMatchDetailsResponse"
		idEnum: "EDOTAGCMsg"
		idMember: "k_EMsgGCMatchDetailsResponse"
	},
	{
		msg: "CMsgLeaverDetected"
		idEnum: "EDOTAGCMsg"
		idMember: "k_EMsgGCLeaverDetected"
	},
	{
		msg: "CMsgLeaverDetectedResponse"
		idEnum: "EDOTAGCMsg"
		idMember: "k_EMsgGCLeaverDetectedResponse"
	},
	{
		msg: "CMsgSpectateFriendGame"
		idEnum: "EDOTAGCMsg"
		idMember: "k_EMsgGCSpectateFriendGame"
	},
	{
		msg: "CMsgStartFindingMatch"
		idEnum: "EDOTAGCMsg"
		idMember: "k_EMsgGCStartFindingMatch"
	},
	{
		msg: "CMsgStopFindingMatch"
		idEnum: "EDOTAGCMsg"
		idMember: "k_EMsgGCStopFindingMatch"
	},
]
