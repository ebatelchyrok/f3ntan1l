#pragma once
#ifndef FENTANYL_CODEGEN_EMIT_COMMANDS_HPP
#define FENTANYL_CODEGEN_EMIT_COMMANDS_HPP

// Per-family emit commands (`--emit <family>`).
//
// Every emitter refuses to write into sdk/include, reports degraded inputs as
// WARN/SKIP lines and returns
// kExitOk/kExitFailure/kExitUsage/kExitUnimplemented exactly as the single-TU
// tool did. CommandEmit (commands.cpp) owns the family
// -> command routing.

#include "cli.hpp"
#include "fentanyl/codegen/emit_domain.hpp"
#include "fentanyl/codegen/emit_events.hpp"
#include "fentanyl/codegen/emit_schema.hpp"

int CommandEmitSchema(const Cli &cli, fentanyl::codegen::SchemaFamily family);
int CommandEmitEvents(const Cli &cli, fentanyl::codegen::EventFamily family);
int CommandEmitLoc(const Cli &cli);
int CommandEmitDomain(const Cli &cli, fentanyl::codegen::DomainFamily family);
int CommandEmitGameDatabase(const Cli &cli);
int CommandEmitAbilitySpecials(const Cli &cli);
int CommandEmitSpecialKinds(const Cli &cli);
int CommandEmitMap(const Cli &cli);
int CommandEmitEngineInterfaces(const Cli &cli);
int CommandEmitHud(const Cli &cli);
int CommandEmitNetprops(const Cli &cli);
int CommandEmitGlobals(const Cli &cli);
int CommandEmitPlayersTeams(const Cli &cli);
int CommandEmitEntitiesRoles(const Cli &cli);
int CommandEmitSchemaEnums(const Cli &cli);
int CommandEmitProtobufFields(const Cli &cli);

// BEGIN feat/cg-batch2 families (resources | script-ids | netmsgs).
int CommandEmitResources(const Cli &cli);
int CommandEmitScriptIds(const Cli &cli);
int CommandEmitNetMsgs(const Cli &cli);
// END feat/cg-batch2 families.

// Schema surfaces: the fail-closed script/blob field gates.
int CommandEmitScriptSurface(const Cli &cli);
int CommandEmitBlobSurface(const Cli &cli);

#endif // FENTANYL_CODEGEN_EMIT_COMMANDS_HPP
