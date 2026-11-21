# Schema ABI contracts from IDA raw artifacts (read-only)

Source of truth: docs/ida_raw files + docs/ida_findings.md for this build only (local Steam Dota 2, image base 0x180000000, captured 2026-11-21). This agent did NOT call IDA; all claims cite artifact file:line. Status: VERIFIED = direct evidence; INFERRED = reasoned; UNRESOLVED = needs lead IDA work.

## 1. Contract table (engine side, this build)

| # | Contract | Evidence | Status |
|---|----------|----------|--------|
| C1 | DLL exports exactly CreateInterface, InstallSchemaBindings, BinaryProperties_GetValue, ExtractModuleMetadata, GetResourceManifestCount, GetResourceManifests | docs/ida_raw/schemasystem_exports.txt:1-8; strings txt:1000-1006 | VERIFIED |
| C2 | Interface name is SchemaSystem_001; log channel SchemaSystem | schemasystem_functions.txt:30-46; strings txt:690-692 | VERIFIED |
| C3 | Class/enum name hash is MurmurHash2-variant, seed 0xBAADFEED, mult 1540483477, finalizer (m*(h^(h>>13)))>>15 | schemasystem_functions.txt:1478-1526 (sub_180005F50); identical bodies sub_1800102B0 :8295-8345 and sub_1800103F0 :8363-8413; inline copy sub_1800162F0 :12751-12793 | VERIFIED. Engine hash is NOT FNV-1a; SDK FNV IDs are our own ABI |
| C4 | TypeScope vtable slot 25 (+200) = hash name then call slot 24 (+192); slot 27 (+216) = hash name then call slot 26 (+208) | sub_1800161C0 :12653-12664 calls (*this+200); sub_180016200 :12666-12677 calls (*this+216); sub_1800102B0 :8332,8340-8342 calls (*this+192); sub_1800103F0 :8400,8408-8410 calls (*this+208) | VERIFIED (slot = byte-offset/8) |
| C5 | Class-by-ID path reads table at scope +1376 (0x560) via sub_180018810, else delegates to parent scope at +264 slot +192; enum-by-ID mirrors at scope +7632 (0x1DD0) slot +208 | sub_180010390 :8347-8361; sub_1800104D0 :8415-8429 | VERIFIED |
| C6 | CUtlTSHash class pool base = scope +1376 = +0x560; enum pool base = scope +7632 = +0x1DD0. Parent link at +264. Scope key uses bang separator (strchr 33) | ctor sub_180011860 :9425-9585 (pool at +1376 :9538-9545, 256 buckets at +1472 :9546-9551; pool at +7632 :9560-9567, buckets at +7728 :9568-9573; +264=0 :9441; name +8 len 256 :9582); sub_180011280 :9172-9209; sub_180011350 :9211-9255 | VERIFIED for 0x560/0x1DD0/+264. Bucket stride/count 256x0x18 INFERRED from walker code |
| C7 | CSchemaSystem scope lookup: non-allocating find (sub_180011280) vs find-or-create (sub_180011350, allocs 13888 bytes, runs scope ctor). Symbol table at this+424, array at this+408; miss falls to (*this+88) = slot 11 | :9172-9209 (Find at a1+53, array a1[51], fallback +88); :9211-9255 (MemAlloc 13888, sub_180011860, sub_180017960) | VERIFIED as observed. Public slot numbers 12/13 per lead report ida_findings.md:65-79 |
| C8 | TypeScope vtable base 0x180058610, CSchemaSystem vtable 0x1800584B8; slots 2/3 are FindDeclaredClass/enum wrappers; slot 28 is CRT locale helper | ida_findings.md:65-91; wrappers :12653-12677; GetLocaleT :9791-9795 | VERIFIED-by-lead-report (bases absent from raw txt; re-verify per build) |
| C9 | Schema RTTI family exists: CSchemaSystem, CSchemaSystemTypeScope, CSchemaType + Builtin/Atomic variants/DeclaredClass/DeclaredEnum/Bitfield/FixedArray/Ptr, CSchemaRegistration, CExampleSchemaVData | strings txt:1171-1213 (AV TypeDescriptors); :80-99 example names | VERIFIED naming only; no COL/vtable-chain dump |
| C10 | InstallSchemaBindings is module registration (SchemaSystem_001 only, 0..3 callbacks + slot 28), NOT enumerator; BinaryProperties_GetValue(0=Release,3=schemasystem) is build metadata | ida_findings.md:41-64; sub_180010700 :8526+ (LoadModule + GetProcAddress InstallSchemaBindings + call SchemaSystem_001) | VERIFIED |
| C11 | Integer-keyed CUtlTSHash Find (sub_180018810 :14840-14941): bucket = f(key) consts 4097/2127912214/0xC761C23C/33/374761393/0xB55A4F09; node walk DWORD==key, next=node[1] (+8), double-checked under shared lock | :14841-14941 | VERIFIED shape; closed-form index INFERRED, do not reimplement, call vtable |
## 2. NOT proven by artifacts (inherited dezlock assumptions, UNRESOLVED)

Values below live in source2-dump/dezlock-dump/src/schema-manager.cpp:1-70,176-212 (mirrored in source2-dump/fenv-schema/worker/src/schema_walker.cpp:36-92) with NO direct evidence in current raw dumps:

1. SchemaClassInfoData_t legacy vs current offsets (size 0x18/0x20, fields 0x28/0x30, bases 0x38, metadata 0x48, dup-name marker +0x18, align 0x22/0x28, base-count 0x23/0x29, static-field removal). The +0x18 probe is a heuristic (schema-manager.cpp:204-212), not a contract.
2. SchemaClassFieldData_t stride 0x20 (name+0x0, type+0x8, offset+0x10, meta-count+0x14, meta-ptr+0x18); SchemaBaseClassInfoData_t stride 0x10 (offset+0x0, class+0x8); static-field shape; metadata entry 0x10; SchemaEnumInfoData_t (name+0x8, module+0x10, size+0x18, count+0x1C, ptr+0x20) and enumerator stride 0x20 (name+0x0, value+0x8).
3. CUtlTSHash V2 geometry (pool 0x60/0x80, buckets 256x0x18, m_pFirst+0x8 / m_pFirstUncommitted+0x10, node key+0x0/next+0x8/data+0x10, free-list walk). Ctor proves pool bases + 256-entry arrays (C6) but NOT element/bucket struct sizes. Enum probe list 0x1DD0..0x1E50 / scan 0x1D00..0x2800 and old-doc +0x0BE8 conflict note: ctor value +0x1DD0 wins for this build.
4. CSchemaType layout (name+0x8, GetSizes = vtable[3]) and CUtlString/CUtlSymbolTable helpers.
5. Full MSVC RTTI chains (TypeDescriptor to COL to vtable). Only names VERIFIED (C9); hierarchy/parents UNRESOLVED.
6. Vtable RVAs 0x1800584B8/0x180058610 and slots 2/3/12/13/24-28 as stable ABI: this-build only, re-probe every build, fail loudly, keep pattern fallback.
## 3. Minimal verification left for lead (no SDK/dumper edits here)

1. Dump CSchemaSystemTypeScope vtable (expect 0x180058610), resolve slots 24/25/26/27 targets, decompile slot-24 (class-by-hash) and slot-26 (enum-by-hash) plus sub_180018810 callers at +1376/+7632; record struct offsets read for name/module/size/count/fields/bases/enumerators.
2. Decompile one class-info consumer and one enum-info consumer to pin SchemaClassInfoData_t / FieldData_t / BaseClass / StaticField / EnumInfoData_t offsets for this build.
3. Publish CUtlTSHash bucket/node struct sizes from (1) so walker stops probing pool sizes.
4. Re-run vtable-target check each engine update; any target change invalidates C4/C7/C8.

## 4. Guidance for walker/SDK code (behavior unchanged)

- Keep calling CSchemaSystem::vtable[13] (find scope) and TypeScope::vtable[2] (find class) behind SEH with target checks; InstallSchemaBindings stays registration-only.
- Keep 0x560 class-table base (now VERIFIED == 1376) and use 0x1DD0 (== 7632) as enum-table base for this build; keep everything else probed/guarded until section 3 is done.
- Never treat FNV-1a(name) as the engine hash (C3); never commit RVAs or vtable bases as permanent.
