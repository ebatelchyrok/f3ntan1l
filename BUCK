# Root BUCK targets for Dota 2 Fentanyl

alias(
    name = "host",
    actual = "//host:fentanyl_host",
)

alias(
    name = "tests",
    actual = "//tests:fentanyl_sdk_tests",
)

# Plugin aggregates are produced by //plugins from glob(["*.cpp"]).
# Nothing here enumerates individual plugin names.
alias(
    name = "all_plugins_dll",
    actual = "//plugins:all_plugins_dll",
)

alias(
    name = "all_plugins_coff",
    actual = "//plugins:all_plugins_coff",
)
