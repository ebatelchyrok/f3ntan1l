# wrapper-master.zip (Octarine, reference snapshot) — notes for this repository

Reference-only snapshot of the Octarine TS wrapper (`octarine-wrapper`
1.0.0, GPL-3.0-or-later): `octarine.d.ts`, `octarine-core.d.ts`,
`entity_data.gen.txt` and the `wrapper/Objects/**` classes. It is NOT a build
input and is never compiled or linked; ideas/data are used, code is not
copied.

## Consumer

- `just wrapper-coverage-check` (also in `just verify` and CI job `checks`) →
  `tools/check/wrapper_coverage.py --self-test` and
  `tools/check/wrapper_coverage.py`.
- Gate: every `@WrapperClass` ability/item/hero in the archive resolves to a
  committed facade under `sdk/include/dota/generated/{abilities,heroes,items}`,
  allowing `canonicalAbilityClasses` pins and
  `tools/codegen-cue/canonical_wrapper.cue` exclusions.
- Report: `build/wrapper-parity.md` lists entity-class gaps against
  `generated/entities_roles.gen.hpp` and method gaps of the wrapper Base
  classes and `octarine-core.d.ts` interfaces against `bridge_def.hpp` verbs
  and the `umbrella_parity` headers.

## Updating the snapshot

Replace `third_party/wrapper-master.zip` with the new archive, then run
`just wrapper-coverage-check` (its self-test runs first). Uncovered classes fail the gate; add a pin or
an exclusion with a reason in `tools/codegen-cue/canonical_wrapper.cue`, or
generate the missing facade.
