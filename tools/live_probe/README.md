# tools/live_probe — read-only live memory probes

Small, dependency-free helpers for verifying engine facts against a running Dota 2
without hooks, injection, or process mutation. They exist to answer specific
questions in [docs/dota_internals](../../docs/dota_internals), not to become part
of the SDK.

## Contract

- Target is opened with `PROCESS_QUERY_LIMITED_INFORMATION | PROCESS_VM_READ`
  only. There is no `PROCESS_VM_WRITE`, no `PROCESS_VM_OPERATION`, no
  `CreateRemoteThread`, no `WriteProcessMemory` anywhere in this directory.
- Every memory read is fault-closed: a failed `ReadProcessMemory` marks that one
  field unreadable and the tool moves on. Nothing is retried, nothing is guessed.
- Addresses are **inputs**, never constants. No RVA from an experiment lands in
  `sdk/include` or `plugins/`; runtime resolution there stays
  `SchemaSystem_001` + PE patterns per the project invariants.
- Rows are bounded (`kMaxRows`), strings are probed with a fixed 96-byte cap.
- Results are evidence for documentation. A documented address is only promoted
  to VERIFIED when a tool output in the same session demonstrates it.

## `um_oracle.exe` — bounded RAM reader

Build (MSVC x64, no CRT tricks needed; this is a host-side research tool):

```bat
call "C:\Program Files\Microsoft Visual Studio\2022\Enterprise\VC\Auxiliary\Build\vcvars64.bat"
cl /nologo /std:c++20 /O2 /EHsc /W4 tools\live_probe\um_oracle.cpp /Fe:buck-out\um_oracle.exe
```

Usage:

```
um_oracle --pid <pid> --module <client.dll|server.dll|host.dll> --rva <hex>
          [--count <n>] [--stride <hex>] [--chain]
          [--expect-vtable-rva <hex>] [--expect-module <dll>]
          [--abs <hex>] [--raw]
```

- Default mode dumps `count` rows of `stride` bytes starting at `module + rva`,
  printing every 8-byte word, the low dword when it looks like a small id, and
  any word that resolves to printable ASCII (so name pointers show up as text).
- `--chain` reads the qword at `module + rva` as a pointer and then reads the
  first qword of that object (its vtable).
- `--expect-vtable-rva` compares that vtable against `--expect-module + this
  RVA` (or `--module + this RVA` when `--expect-module` is absent) and prints
  `MATCH` / `MISMATCH`, which is the identity proof used for interface globals.
  You need `--expect-module` whenever the table and the instance live in
  different modules (MapUtils: registry in `server.dll`, object in
  `host.dll`).
- `--abs` reads at an absolute address instead of a module-relative one (for
  following a pointer you just resolved).
- `--raw` prints hex+ascii rows instead of the qword/pointer analysis, which is
  what you want when decoding a struct whose fields are byte-granular (12-byte
  vectors, byte flags) — for example one projectile record.

Examples that produced the current findings:

```
um_oracle --pid 3444 --module client.dll --rva 0x3EE4560 --count 171 --stride 0x20
um_oracle --pid 3444 --module server.dll --rva 0x4CDAC00 --count 12 --stride 0x18
um_oracle --pid 3444 --module server.dll --rva 0x555E1E8 --count 1 --stride 8 --chain --expect-module host.dll --expect-vtable-rva 0x122CC0
um_oracle --pid 3444 --module client.dll --rva 0x63FEA80 --count 1 --stride 8 --chain --expect-vtable-rva 0x4AC54E0
```

The MapUtils case is why `--expect-module` exists: the registry row lives in
`server.dll`, but the implementation object and its vtable live in `host.dll`,
so the expectation must be resolved against `host.dll`, not `server.dll`.

## `extract_um_map.py` — UserMessage id → name table

Regex-extracts `id name` pairs from an `um_oracle` table dump.

```bat
um_oracle --pid <pid> --module client.dll --rva 0x3EE4560 --count 171 --stride 0x20 > buck-out\live_um_client_table.txt
python tools\live_probe\extract_um_map.py
```

Output goes to `buck-out/live_um_client_map.txt` and the script prints the id
range plus any gaps in the sequence.

## `pe_string_refs.py` — offline reference scan (no process contact)

Finds a string in a PE file, then every 8-byte absolute-VA reference and every
dword RVA reference to it, and dumps the surrounding row so table layouts
become visible.

```bat
python tools\live_probe\pe_string_refs.py "…\server.dll" --string DotaMapUtils001 --width 24
python tools\live_probe\pe_string_refs.py "…\server.dll" --string ApplyDamage
```

Useful signal: an interface triplet table shows up as
`name_ptr → global_ptr → flags`; a zero-reference result means the string is
reached indirectly and static chasing will not find the handler.

## `pe_dump.py` — raw bytes around an RVA

```bat
python tools\live_probe\pe_dump.py "…\server.dll" 0x3D3B8F0 --before 48 --after 160
```

Prints hex plus ASCII so adjacent strings (for example a
`description | script-name | binding-name` trio) are readable without a
disassembler.

## Safety notes

- Point these tools at your own client process only.
- Reading a wrong address is harmless by construction (fault-closed), but the
  evidence is worthless, so record the module + RVA you actually used.
- Never paste an RVA from a run into `sdk/include`, `plugins/`, or a generated
  header. Those layers resolve at runtime; this directory is for finding out
  what the runtime should resolve to.
