package codegen

// Testdata negative: must FAIL `cue vet` (used by `just cue-check`).
// Never part of any package export.
routing: {
	families: {
		Bad: {family: "bad", class: "Not A Class!!!"}
	}
}
