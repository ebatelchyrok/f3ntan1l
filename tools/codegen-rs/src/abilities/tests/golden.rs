// SAM-143: the golden fixtures live at `tools/codegen-rs/tests/golden/`
// (Cargo integration-test dir, see QA in SAM-143). A `#[path]` with `..`
// fails module resolution in this toolchain, so this child module only
// re-includes that file (default child resolution, no parent-escaping path).
include!("../../../tests/golden/mod.rs");
