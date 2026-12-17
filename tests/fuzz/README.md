# Fuzz harnesses (SAM-99)

Three parsers of untrusted bytes, three harnesses. Each C++ file exports
`LLVMFuzzerTestOneInput`, so it builds under libFuzzer (`clang++
-fsanitize=fuzzer,address`) and AFL++ (`afl-clang-fast++`); with
`-DFUZZ_PROTO_VIEW_STANDALONE` (`fuzz_proto_view.cpp`) — or without
`FUZZING_BUILD_MODE_UNSAFE_FOR_PRODUCTION` (`fuzz_coff_audit.cpp`) — it
builds as a standalone runner (MSVC, CI short runs) with embedded regression
seeds plus a bounded deterministic mutation loop (`--seconds/--iters/--seed`).

| Harness | Target | Notes |
|---|---|---|
| `fuzz_coff_audit.cpp` | `FentanylCoffAuditBuffer` (host DLL) | needs `--host-dll`; corpus = real `.obj` from buck-out |
| `fuzz_proto_view.cpp` | `dota::proto::ProtoView` (header-only) | portable; also runs on Linux CI under libFuzzer |
| `fuzz_fn_jsonkv.cpp` | `fn::json` Dom/SAX + `fn::kv` KV1/KV3 (header-only) | portable; also runs on Linux CI under libFuzzer (SAM-186) |
| `kv.rs::fuzz_kv_no_panic_no_hang` | GameIR KeyValues parser | `cargo test` (`FUZZ_KV_ITERS`, default 2000) |

Run: `just fuzz-short` (PR, seconds) / `just fuzz-long` (scheduled).
New crasher → regression: paste its bytes into that harness's
`kRegressionCases`/seeds array (and, for COFF, mirror in suite 21b of
`tests/fentanyl_sdk_tests.cpp` when the audit contract is involved).
