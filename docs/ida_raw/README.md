# IDA raw artifacts

These files are exported directly from IDA Pro (headless `idat`) against the local
Dota 2 DLLs. They are evidence for the dumper/codegen contracts, not normative
SDK headers.

Build: local Steam Dota 2, 2026-11-21. Image base `0x180000000`.

## Files

- `schemasystem_exports.txt` — exports.
- `schemasystem_strings.txt` — strings (address, text).
- `schemasystem_functions.txt` — all 1089 functions with Hex-Rays pseudocode
  (truncated to 6000 chars each).
- `networksystem_exports.txt` — exports.
- `networksystem_strings.txt` — strings.
- `networksystem_functions.txt` — function addresses/names (6965).
- `networksystem_selected.txt` — pseudocode of 71 functions reached by xrefs
  from FlattenedSerializer/ClassInfo/MNetwork/Serializer/Delta strings.

`docs/ida_findings.md` contains the verified high-level facts (exports,
vtables, `InstallSchemaBindings` semantics, interface list).

Rules for agents: cite `file:line` from these artifacts. Do not claim an IDA
call you did not make; only the lead session has IDA MCP. Mark inferences.
