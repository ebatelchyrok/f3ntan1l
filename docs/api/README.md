# docs/api — CHANGES per Dota build (SAM-142/K13)

Patch flow: `just gameir-export` before the game update, again after, then
`just gameir-diff old.json new.json` (report) and
`just gameir-changes old.json new.json` (this dir).

Outputs: `CHANGES-<build>.md` (new/removed/renamed entities, changed special
types, plugin-author language) and `renames-<build>.json` (machine rename map,
the fix-api (K12) codemod input: table/old/new/fingerprint/alias_cpp).

Lifecycle: a renamed game key keeps its old name one patch as a
`[[deprecated("переименовано в …")]]` alias, then the alias is removed.
Alias text ships inside CHANGES; pin it via the curated rename channel
(CUE `specialKeyRenames`/canonical `deprecated`, rendered by codegen-rs).
