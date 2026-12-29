// Build 7004 / SR 11300839 overlay: zero delta.
//
// Everything this build needs is already in families.cue (verified by
// `just codegen-rs-parity` / `just gen-check` against the committed
// header). This file proves the overlay machinery changes nothing:
// `cue export` with and without it must be byte-identical (see
// tools/codegen-rs overlay test).

routing: {}
