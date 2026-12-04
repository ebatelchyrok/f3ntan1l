# Declarative overlays: per-build / per-game deltas over `families.cue`.

Mechanism (CUE file unification, additive only):

    cue export tools/codegen-cue/schema.cue tools/codegen-cue/families.cue `
        tools/codegen-cue/overlays/7004-additions.cue -e routing

Every `-f` file is unified into one instance; a key present in both base
and overlay must agree (conflict = loud error, never a silent override).
Lists are not patched element-wise — entries are keyed maps, so an overlay
adds or constrains whole entries:

```cue
// overlays/7005-additions.cue
routing: {
	families: {
		NewUnit: {family: "newunit", class: "C_DOTA_New_Unit"}
	}
}
```

Rules:

- ADDITIVE ONLY. A patch that renames or removes an engine class must FAIL
  the fail-closed verifier (`just gen-routing`) instead of being papered
  over here; fix the base and re-verify against census + fresh dump.
- Every overlay file must pass `cue vet` together with the base package.
- `7004.cue` below pins the currently-verified build with a zero delta: it
  exists so the next patch has a place to land, and so CI can prove that
  "no overlay" and "empty overlay" export byte-identical IR.
