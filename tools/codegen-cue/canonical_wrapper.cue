package codegen

// Wrapper parity exclusions (SAM-51, `just wrapper-coverage-check`).
// Ability/item class names from third_party/wrapper-master.zip
// (@WrapperClass values) that intentionally have NO generated facade.
// Normalized the same way as the gate (lowercase, non-alphanumeric stripped).
// Empty today: every wrapper ability is covered by abilities/*.gen.hpp or
// heroes/*.gen.hpp. Add a name here only with a reason comment — a bare
// entry hides a coverage regression.
wrapperCoverage: {
    excludedAbilities: [...string]
    excludedItems: [...string]
}

wrapperCoverage: {
    excludedAbilities: []
    excludedItems: []
}
