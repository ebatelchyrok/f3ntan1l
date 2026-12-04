package codegen

// Testdata overlay: proves additive mechanics (used by `just cue-check`).
// Never part of any package export on its own; unified explicitly:
//   cue export tools/codegen-cue/schema.cue tools/codegen-cue/families.cue \
//     tools/codegen-cue/testdata/add.cue -e routing
routing: {
	families: {
		Probe: {family: "probe", class: "C_Probe_Only"}
	}
}
