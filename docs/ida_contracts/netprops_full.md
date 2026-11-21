# Netprops / FlattenedSerializer full pipeline — IDA (networksystem.dll)

Supersedes the layout guesses in [`netprops.md`](./netprops.md): the 46-byte field-record
stride, the serializer offsets and the proxy packing below are read from code, not inferred
from naming.

| item | value |
|---|---|
| module | `networksystem.dll` (Dota 2, x64 PE) |
| image base | `0x180000000` (all addresses below are VA; `RVA = VA - 0x180000000`) |
| MD5 | `4e2eac4eebffe17aa398e425b8f70f2a` |
| SHA-256 | `b3eaeb529cd6a3df6cd7855c86c0828be4dd21bd860bfa094366aea4e6eb7d7a` |
| build path | `C:\buildworker\source2_dota_rel_2019_win64\build\src\networksystem\*` |
| compiler | MSVC (IDA: Visual C++, 8/16/32/32/32/64/64) |

Status legend

* **VERIFIED** — literal bytes, decompiled expression, or data table observed in *this* IDB.
* **INFERRED** — follows from observed code but the C++ name/contract is not proven.
* **UNRESOLVED** — searched, not found / contradictory.

> **RVA policy.** Nothing here may be baked into `sdk/` or `plugins/` as a constant.
> Addresses are discovery aids for the worker's *resolver*, which must re-locate everything
> per build (see §9.4). ABI exposure stays FNV-1a keyed per `AGENTS.md` §2.

---

## 1. Entry point and the singleton object (VERIFIED)

| what | address |
|---|---|
| `CreateInterface` (export ordinal 2) | `0x1801C9320` |
| interface registry head (intrusive list) | `qword_18029DE10`; node `{void* (*factory)(); const char* name; node* next;}` |
| registry node for this interface | `qword_18029FCE0` = `{sub_1800A8490, "FlattenedSerializersVersion001", prevHead}` |
| registry populated at load | `sub_180002B50` sits in the static-initializer table at `0x180202260` (`.CRT` init array) |
| factory for the flattened serializers | `sub_1800A8490` (`return &off_180273BA0`) |
| **`CFlattenedSerializers` singleton object** | `0x180273BA0` |
| its vtable (`IFlattenedSerializers`) — unnamed in RTTI | `0x1802301B0` |
| separate name→address helper (not `CreateInterface`) | `sub_1800FDB30`; **no callers in this module** — role outside the DLL, UNRESOLVED |

`off_180273BA0` is the *symbol IDA gave the vptr slot*; the object starts at that same address
(vptr at `+0`, verified by `sub_1800B4AD0` being called as `(&off_180273BA0)[44]` and by
`CreateInterface` returning the address).

Selected vtable slots (VERIFIED by enumeration):

| slot | address | role |
|---|---|---|
| 0 | `sub_1800B5E20` | build local class serializers (`CEntitySystem::BuildEntityNetworking` entry) |
| 1 | `sub_1800AC3E0` | encode one entity through a serializer path |
| 2 | `sub_1800AC620` | unpack packed proxy-index path → per-level index array |
| 3 | `sub_1800AC4E0` | name of the field/type at a path |
| 13 | `sub_1800ACA90` | main encode/decode driver (~60 KB pseudocode, 8882 bytes) |
| 16 | `sub_1800B2370` → `sub_1800B2390` | spew one serializer permutation |
| 17 | `sub_1800B3760` | match a remote serializer against local metadata (calls `sub_18008E790`) |
| 38 | `sub_1800B2F50` | reset per-permutation field state, (re)create the 136-byte DTI/scratch object at `singleton+0x12D8` |
| 41 | `sub_1800B15B0` | read field list with listeners (reader category argument `128`, semantics INFERRED) |
| 44 | `sub_1800B4AD0` | shutdown hook |

Singleton fields seen in code (VERIFIED offsets, INFERRED member names):

| offset | type | evidence |
|---|---|---|
| `+0x000` | vptr (`0x1802301B0`) | `0x180273BA0` qword, called through |
| `+0x038` | serializer container: 32 pages × 0x90 (see §12.2), spans `fs+0x38 .. fs+0x1248` | `sub_1800C1690(this+56, &outVec)`; page loop in `sub_1800B5E20`/`sub_1800B55E0` (`+0x88` step `0x90`, end `fs+0x1238`), and the literal `&unk_180273BD8` passed in `sub_1800A9530` |
| `+0x048` | page 0 `u16` entry count | `sub_1800C1690`: `v4 = a1+16`, `*(_WORD*)v4` |
| `+0x050` | page 0 entry-array pointer (16-byte entries, value at `+8`) | `*(QWORD*)(v4+8) + 16*i + 8` |
| `+0x12A8` | `int` field-list listener count | `sub_1800AF030`, `sub_1800B15B0` |
| `+0x12B0` | listener pointer array | same |
| `+0x12D8` | scratch/DTI object pointer (136 bytes) | `sub_1800B2F50` |
| `+0x12EC` | `int` current/expected index | compared with `a5` before listener dispatch |
| `+0x12F0` | `int` (symbol/version marker) | `sub_1800AF030` |
| `+0x12F4` | `int` replay-compat iteration | copied to listener `+36` |
| `+0x12F8`/`+0x12FC` | `bool` force/replay flags | `*(BYTE*)(a1+4858)`, `+4860` |
| `+0x1300` | `bool` "client build" | `*(BYTE*)(a1+4861)` in `sub_1800B2F50` |

---

## 2. Wire schema (VERIFIED, parsed from the compiled `FileDescriptorProto` blobs)

The descriptors are stored as serialized protobuf in `.rdata`; I located each blob by scanning
for `0x0A <len> "<filename>"` and decoded them. `netmessages.proto` blob starts at
`0x18021D190` (end of the next blob `0x180226E40`); other blobs:
`networksystem_protomessages.proto` @ `0x18021BB90`, `network_connection.proto` @ `0x180223480`,
`networkbasetypes.proto` @ `0x180226E40`, `source2_steam_stats.proto` @ `0x180228BE0`,
`valveextensions.proto` @ `0x18022B3D0`.

### 2.1 `CSVCMsg_FlattenedSerializer` (svc = 41)

| # | name | type |
|---|---|---|
| 1 | `serializers` | repeated `ProtoFlattenedSerializer_t` |
| 2 | `symbols` | repeated `string` |
| 3 | `fields` | repeated `ProtoFlattenedSerializerField_t` |
| 4 | `coord_size_params` | `ProtoCoordSizeParams_t` |

### 2.2 `ProtoFlattenedSerializer_t`

| # | name | type |
|---|---|---|
| 1 | `serializer_name_sym` | int32 |
| 2 | `serializer_version` | int32 |
| 3 | `fields_index` | repeated int32 |

### 2.3 `ProtoFlattenedSerializerField_t`

| # | name | type | note |
|---|---|---|---|
| 1 | `var_type_sym` | int32 | symbol id of the C++ type name |
| 2 | `var_name_sym` | int32 | symbol id of the field name |
| 3 | `bit_count` | int32 | wire width produced by the encoder |
| 4 | `low_value` | **float** | quantisation range |
| 5 | `high_value` | **float** | quantisation range |
| 6 | `encode_flags` | int32 | `QFE_*` bits, see §5.3 |
| 7 | `field_serializer_name_sym` | int32 | child serializer (struct/array element) |
| 8 | `field_serializer_version` | int32 | |
| 9 | `send_node_sym` | int32 | symbol id of the send-node **/ user-group name** (filled from the per-field name table `serializer+0xA8[field+0x2A]`, VERIFIED in the emit path) |
| 10 | `var_encoder_sym` | int32 | encoder name symbol |
| 11 | `polymorphic_types` | repeated `.polymorphic_field_t` | |
| 12 | `var_serializer_sym` | int32 | |
| 13 | `var_enum_info` | `.proto_enum_info_t` | |

nested `polymorphic_field_t`: 1 `polymorphic_field_serializer_name_sym` (int32),
2 `polymorphic_field_serializer_version` (int32).
nested `proto_enum_info_t`: 1 `is_signed_enum` (bool).

### 2.4 `ProtoCoordSizeParams_t` (message-level, field 4)

1 `coord_integer_bits`, 2 `coord_fractional_bits`, 3 `coord_integer_bits_mp`,
4 `coord_fractional_bits_mp`, 5 `normal_fractional_bits`, 6 `angle_bits` — all int32.

### 2.5 `CSVCMsg_ClassInfo` (svc = 42)

| # | name | type |
|---|---|---|
| 1 | `create_on_client` | bool |
| 2 | `classes` | repeated `.class_t` |

`class_t`: **1** `class_id` (int32), **3** `class_name` (string). There is no field 2 —
do not synthesise one.

### 2.6 `CSVCMsg_SendTable` (legacy Source-1 shape, still compiled in)

`is_end`(1,bool), `net_table_name`(2,string), `needs_decoder`(3,bool), `props`(4,repeated
`sendprop_t`).
`sendprop_t`: 1 `type` (int32), 2 `var_name` (string), 3 `flags` (int32), 4 `priority` (int32),
5 `dt_name` (string), 6 `num_elements` (int32), 7 `low_value` (float), 8 `high_value` (float),
9 `num_bits` (int32).

### 2.7 SVC ids (VERIFIED enum values)

`svc_ServerInfo = 40`, `svc_FlattenedSerializer = 41`, `svc_ClassInfo = 42`.

### 2.8 Wire data vs local-only data

`bit_count`/`low_value`/`high_value`/`encode_flags`/`send_node` (= **send-node / user-group
name**)/`encoder`/`var_serializer`/`field_serializer`(+version)/`polymorphic_types`/enum-info
are transmitted. **Priority, send-proxy bindings, per-field storage offset and the concrete
change-callback function identity are not** — they are computed locally from game-code metadata
(§7). A consumer that needs them must read the local serializer graph, not the message.

Field-number ↔ emit-site mapping (VERIFIED in `sub_180063890`, the 96-byte temporary that is
copied verbatim into the `fields` element by `sub_18006A5E0`):

| temp offset | content | proto field |
|---|---|---|
| `+0x00` | field name | 2 `var_name_sym` |
| `+0x08` | type name | 1 `var_type_sym` |
| `+0x10` | send-node / user-group name (`serializer+0xA8[field+0x2A]`) | 9 `send_node_sym` |
| `+0x18` | encoder name (encoder vtable `+0x10`) | 10 `var_encoder_sym` |
| `+0x20` | child serializer name (`field+0x08`) | 7 `field_serializer_name_sym` |
| `+0x28` | field serializer name (`fieldSerializer+0x58`) | 12 `var_serializer_sym` |
| `+0x30` | lo32 = serializer version (`child+0x220`), hi32 = bit count | 8 / 3 |
| `+0x38` | low/high pair (two floats) | 4 / 5 |
| `+0x40` | encode flags | 6 |
| `+0x48` | polymorphic count + array | 11 |

(The exact struct-vs-int packing in the temporary is a compiler artifact; the proto numbers are
what matters.) Proto field 13 (`var_enum_info.is_signed_enum`) is **not** written by
`sub_180063890`; the signed-enum bit is carried in `fieldSerializer+0xD0 & 0x10` and is emitted
on a different path (not observed) — treat field 13 as optional on the wire.

---

## 3. Pipeline

```
game code (MNetwork* attributes, SchemaSystem DTI)
      │  BuildEntityClassNetworkSerializer        sub_1800B5E20   (vtable[0])
      ▼
CFlattenedSerializer graph  ←── BuildHierarchy_R    sub_18009C960 / sub_18009C1A0
      │                     ←── sub_18005D250 (storage-offset pass; name INFERRED)
      │                     ←── ApplyOverrides_R      sub_18009F6E0
      ▼
MaybeWriteFlattenedSerializers_R  sub_180063890
      │  emits CSVCMsg_FlattenedSerializer (symbol table + serializers + fields)
      ▼
svc_FlattenedSerializer (41) ──────────────► remote side
                                                 │
                                    remote matching / fake-field synthesis
                                    sub_1800B3760 → sub_18008E790
                                    sub_18008AD50 (InitFakeField), sub_18008AB80 (field metadata KV3)
      ▼
Encode/Decode per entity: vtable[13] sub_1800ACA90, EncodeField sub_18007E4D0,
WriteFieldList sub_180083BF0, DumpSerializedEntityToConsole sub_180061360
```

---

## 4. `CFlattenedSerializer`

Object size is not a hard constant in the code; the spew accounting in `sub_1800AA0A0`
uses `216` base bytes plus optional blocks (`+32`, `+40`, `48*count+16`) — **INFERRED ~216
bytes minimum**, not a formal `sizeof`.

| offset | type | VERIFIED evidence |
|---|---|---|
| `+0x000` | `const char*` name (== class name) | used as `field_serializer_name_sym` when this serializer is a field's child (`sub_180063890`); printed by `sub_1800B2390` as `*ser` |
| `+0x020` | `CFlattenedSerializer*` next permutation | `i = *(_QWORD*)(i+32)` chain walks in `sub_1800B2F50`, `sub_1800AA0A0`, `sub_1800B2390` |
| `+0x028` | `int` field count | `*(int*)(ser+40)` in `sub_18009B160`, `sub_180063890`, `sub_18005D250` |
| `+0x030` | `FlattenedSerializerField_t*` field array (stride 46) | every consumer |
| `+0x048` | `u16*` flat list of group member field indices | `sub_18005D250`: `*(QWORD*)(ser+72)+2*idx` |
| `+0x060` | `u32*` → records `{u16 first; u16 count}` per group index | `sub_18005D250`: `*(QWORD*)(ser+96)+4*group` |
| `+0x070`/`+0x078` | child serializer array (struct fields) | `sub_180063890` recursion, `sub_1800AA0A0` |
| `+0x0A8` | `CUtlString const**` **send-node / user-group names** (array of owning pointers, `*entry` = name) | `sub_18005C160`: `*(char***)(ser+168)+8*idx` then `*entry`; `sub_180063890` emits it as `send_node_sym` |
| `+0x0D0` | sub-object compared by `sub_180057FD0` | `sub_18005F430` (`v3 + 208`) |
| `+0x0F0` | sub-object compared by `sub_1800567A0` | `sub_18005F430` (`v3 + 240`) |
| `+0x120` | `int` auxiliary record count | `sub_18005DF10` (`ser+288`) |
| `+0x128` | 40-byte auxiliary records: `+8` = field-serializer pointer, `+16` = packed index set (RB-tree, built in `sub_18005DF10`); index unit (field vs group) **UNRESOLVED** | `sub_18005DF10`, `sub_18005D250` (`40*i + 8`) |
| `+0x138`/`+0x140` | second child list (array/pointer fields) | `sub_180063890` recursion, `sub_1800AA0A0` |
| `+0x180` | `int` user-group proxy record count | `sub_18009C1A0`, `sub_18005F430` (`a1+384`) |
| `+0x188` | 72-byte **user-group records** | `sub_18005F430` per-element compare, `sub_18009C1A0` writer |
| `+0x220` | `int` serializer version (`serializer_version`) | `*(DWORD*)(child+544)` in `sub_180063890` |
| `+0x224` | `int` per-iteration scratch (set to `-1`) | `sub_1800B2F50` |
| `+0x228` | `u8` `m_nSharedChangeCallbackCount` | incremented by `field+0x2B`, fatal-asserted above `0x100` in `sub_18009C1A0` (assert `m_nSharedChangeCallbackCount must be <= EncounteredSharedChangedChangeCallbackBitVec_t::knFixedBitSize`) |
| `+0x229` | `u8` flags: bit0 "delta/override skip", bit1 "already wrote" (VERIFIED by `&2` early-out), bit5 cleared by `sub_18009B310` (role INFERRED) | `sub_180063890` (`&2`), `sub_18009B310` (`&0xDF`) |

User-group record, 72 bytes at `+0x188` (VERIFIED via `sub_18009C1A0` writes and
`sub_18005F430` compares):

| offset | meaning | evidence |
|---|---|---|
| `+0x00` | `int` count of 88-byte sub-entries | `sub_18005F430` |
| `+0x08` | 88-byte sub-entry array | `sub_18005F430` (`sub_180056FE0` per element) |
| `+0x28` | send-proxy function #1 | `*(v19+40) = *(v16+16)` |
| `+0x30` | send-proxy function #2 / user data | `*(v19+48) = *(v16+24)` |
| `+0x38` | `const char*` group name | `*(v19+56) = *(v16+8)`, compared against scan source |
| `+0x40` | `u8` flag (replay-compat?) | `*(v19+64) = v81` |
| `+0x41` | `u8` flag from registration | `*(v19+65) = *(v16+32)` |

The matching source is a vector of 40-byte `{name@+8, fn@+16, fn@+24, flag@+32}` entries
(`sub_18009C1A0`, provenance `+0` from `a6+8`), i.e. the `MNetworkUserGroup` / usergroup-proxy
registration; a mismatch logs
`%s:  specified different usergroup proxy functions for '%s'`.

---

## 5. `FlattenedSerializerField_t` — 46 bytes (`0x2E`), VERIFIED

Stride 46 is proven by `46*i` addressing in `sub_18009B160`, `sub_18009B310`,
`sub_18005C160`, `sub_18005D250`, `sub_18005D330`, `sub_18005F430`, `sub_180063890`,
`sub_18009C1A0`, `sub_18007E4D0`, and by the memory accounting `23 * fieldCount` half-units
(×2 = 46) in `sub_1800AA0A0`.

| offset | type | meaning | evidence |
|---|---|---|---|
| `+0x00` | ptr | field-serializer object (`CDTIField`-family, §6) | dereferenced everywhere |
| `+0x08` | ptr | child `CFlattenedSerializer*` (struct / array element / pointer target) or null | `sub_180063890` (`field_serializer_name_sym`, `+0x220` version), `sub_18009B160` recursion |
| `+0x10` | `int` | polymorphic variant count | `sub_18005F430`, `sub_180063890`, `sub_18009B310` |
| `+0x18` | ptr | polymorphic table, 16-byte entries `{QWORD serializer; DWORD typeId; pad}` | `sub_18005F430` (`+0` qword, `+8` dword, stride 16 via `v28+=4; v29+v28*4`), `sub_180058280` (`result += 16` linear scan) |
| `+0x20` | ? | not touched by any decompiled consumer (6 bytes `+0x20..+0x25` unused) | **UNRESOLVED** |
| `+0x26` | `u16` | bitfield: bits `0..6` = **priority** (7 bits), bits `7..15` = other flags | `(*v9+38) & 0x7F` in `sub_18005C160` / `sub_1800AB550` |
| `+0x28` | `u16` | **storage offset in bytes** (max `0xFFFF`) | `sub_18005D250` writes it; `GatherAllFieldOffsets_R` fatal-errors above `0xFFFF` |
| `+0x2A` | `u8` | index into `serializer+0xA8` **send-node / user-group name** array; that name is what gets emitted as `send_node_sym` | `sub_18005C160`: `*(char***)(a1+168)+8*(char)(f+42)`; `sub_180063890` |
| `+0x2B` | `u8` | number of shared change-callback bit slots this field consumes | `sub_18009C1A0`: `*(ser+552) += *(f+43)` |
| `+0x2C` | `u8` | group/data index used for offset accumulation → `serializer+0x60` range table, `serializer+0x48` index list; 0 = no group | `sub_18005D250` (`f+44` → `ser+96`, `ser+72`), `sub_18007E4D0` (`ctx[5][f+44] + fieldSer+0x20`) |
| `+0x2D` | `u8` | index compared by `sub_18005DF10` against the `serializer+0x120/+0x128` record index, bucketing fields into those records | `sub_18005DF10` (`f+45 == v3`), `sub_18005F430` compares it |

`+0x2C`/`+0x2D` are both "user-group-ish" but drive different tables; the C++ member names are
**INFERRED**. `IsEqualSerializer` compares `+0x2A`, `+0x2C`, `+0x2D` and the child pointer, and
deliberately ignores `+0x26`/`+0x28` (derived values).

### 5.1 Offset computation (`sub_18005D250`, VERIFIED arithmetic)

```
offset = *(u16*)(fieldSerializer + 0x20)
if (field->groupIndex /*+0x2C*/ != 0):
    table = *(u32**)(serializer + 0x60)            // {u16 first; u16 count} per group
    rec   = table[groupIndex]
    idx   = *(u16**)(serializer + 0x48)            // flat list of field indices
    for k in 0 .. rec.count-1:
        i = idx[rec.first + k]
        offset += *(u16*)( (*(QWORD*)(serializer + 0x128 + 40*i + 8)) + 0x20 )
field->offset /*+0x28*/ = offset
```

So `field+0x28` is a **byte offset into the per-user-group network storage**, derived from the
member offset (`fieldSerializer+0x20`) plus the offsets of every field that shares the group
(a group is a contiguous run of members in the storage block).

### 5.2 Bit offsets vs byte offsets

* `field+0x28` = storage byte offset (u16, §5.1).
* wire **bit** offsets are produced during encoding by the delta calculator and validated in
  `sub_18007E4D0`:
  * `%s/%d:  AddFieldPathAndOffset (%s) added unexpected offset (%u : prev=%u) at element %d`
  * `%s/%d:  AddFieldPathAndOffset (%s) added too large of a bit offset (%u : prev=%u) ...`
    (limit `0x800000` bits per step).
* read side: `CSerializedEntityFieldIterator::GetBitRange` with
  `GetBitRange( %d -> %d ) end is before or same as start`
  (`serializedentity.h`), printed per field by `sub_180061360` as
  `%s:  %d : %s bits %d to %d [%d bits] : %s`.

### 5.3 `encode_flags` / quantisation

`quantizedfloatencoder.h` flags table @ `0x18026FC10` (VERIFIED):

| name | value |
|---|---|
| none | 0 |
| rnd_down | 1 |
| rnd_up | 2 |
| zero | 4 |
| int | 8 |

Diagnostics bound to these bits: `Field %s tried to quantize an out-of-range value`,
`Field %s was flagged QFE_ENCODE_INTEGERS_EXACTLY, but didn't specify enough bits`,
`Field %s has inverted min/max values`, `AssignRangeMultipler with bitcount=32!`,
`nBits != 32`, plus the named encoder strings
`normal`, `qangle_precise`, `qangle_pitch_yaw`, `coord`, `fixed8`, `fixed32`, `fixed64`,
`coord_integral` @ `0x1802348C0..0x180234910`, and `QuantizedFloatEncoderAlias_t`
/ `quantized_float_encoder_aliases`.

---

## 6. The per-field serializer object (`field+0x00`)

Type name unknown (`CDTIField`-family / `FlattenedSerializerField_t::m_pFieldSerializer`);
~216 bytes base by the spew accounting. Offsets below are **VERIFIED by use**, member names
**INFERRED**.

| offset | type | meaning | evidence |
|---|---|---|---|
| `+0x00` | dword | codegen type id (when `+0x80 == 0`) | `sub_18005F430`: `v21 = *(DWORD*)(obj+128); if (!v21) v21 = *obj;` |
| `+0x08` | `char*` | short/primary field name | `v47 = *(char**)(v34+8)` |
| `+0x20` | `u16` | member offset inside the class storage block | added in `sub_18005D250` / `sub_18009B160` / `sub_18007E4D0` (`ptr + *(u16*)(obj+32)`) |
| `+0x26` | `u16` | priority (bits 0..6) | §5 `+0x26` |
| `+0x28` | ptr | **send-proxy table**: 16-byte entries `{fn, userdata}` indexed by depth | `sub_18007E4D0`: `(*(*(QWORD*)(obj+40) + 16*depth))(&fs, ctx, &idx, &recipients, isArray)` |
| `+0x38` | ptr | encoder object (vtable, §8) | `sub_180063890`: `(*(obj+56)+16)()` name, `(*(obj+56)+24)(out, variant)` range |
| `+0x40` | ptr | polymorphic variant base (byte array addressed `base + variantIndex`) | `sub_180063890` (`obj+64 + *(u8*)(obj+0xC9)`), `sub_18007E4D0` |
| `+0x48`/`+0x4A` | `u8[]` | per-depth array-count / variant index byte arrays indexed by nesting depth (`0xFF` = none) | `sub_18007E4D0` (`obj + 0x48 + depth`, `obj + 0x4A + depth`) |
| `+0x4C` | `int` | extra offset delta, printed as `[+%d]` after the field offset | `sub_18005C160`, `sub_18009B160`, `sub_180063890` |
| `+0x58` | fn ptr | `const char* (*)()` → field serializer name, emitted as `var_serializer_sym` and printed as "serializer(%s)" | `sub_180063890`, `sub_18005C160`, `sub_1800AB550` |
| `+0x60` | ptr | non-null ⇒ object has a nested/network sub-object (leaf detection in `sub_18009B160`); exact target INFERRED | `if (*(QWORD*)(*field + 96) == 0) break;` |
| `+0x68` | ptr | `CUtlVector<ChangeCallback_t>` (48-byte elements, §6.1) | `sub_18005C160`, `sub_1800AB550` |
| `+0x80`/`+0x88` | `{u32 len; char* data}` | **full name** (`CBufferString`-shaped: len/flags at `+0x80`, ptr at `+0x88`) | `if (*(DWORD*)(obj+128)) name = *(char**)(obj+136); else name = *(char**)(obj+8)` |
| `+0x90`/`+0x98` | same | type name string | `v10 = *(DWORD*)(obj+144) ? *(char**)(obj+152) : (*(QWORD*)(obj+176) ? *(char**)(obj+176) : "")` |
| `+0xB0` | `char*` | fallback type/class name | as above |
| `+0xC9` | `u8` | polymorphic variant index (0xFF = none); indexes the variant base at `+0x40` | `sub_180063890` (`obj+201`), `sub_18007E4D0` |
| `+0xCA` | `u8` | change-callback slot index, printed as `[%d]` after `cb(...)` | `sub_18005C160`, `sub_1800AB550` (`obj+202`) |
| `+0xD0` | `u8` | flags: `0x01` skip-recurse, `0x04` fake field, `0x10` signed enum, `0x40` polymorphic, `0x80` dynamic/pointer | `sub_18005C160`, `sub_18009B160` (`v12 < 0`), `sub_18009C1A0` |

(The child `CFlattenedSerializer*` at `field+0x08` carries its own `version` at `+0x220`, §4 —
that offset does **not** exist on this object.)

`* 0x80/0x90/0xB0` are *offset guesses inside a CBufferString pattern*; the exact flags word at
`+0x80`/`+0x90` was not decoded bit-by-bit (**INFERRED** naming, **VERIFIED** control flow).

### 6.1 `ChangeCallback_t` — 48 bytes (VERIFIED)

`fieldSerializer+0x68` → `CUtlVector` (`count@+0`, `data@+8`, cap@`+0x10`):

* element `+0x00`: (unused in reads)
* element `+0x10`: `char*` callback name
* element `+0x18`: `u32` tag/argument; when non-zero the spew prints `tag='%s':%u`
* stride 48 confirmed by `v73 += 48` / `v39 += 48` in `sub_18005C160` and `sub_1800AB550`.

Change-callback **identity/order** comes from the registry, not the wire:
`NetSerializers_RegisterNetworkFieldChangeCallback` (`0x180236638` string),
`NetSerializers_RegisterFieldChangeCallbackPriority` (`0x180236670`),
`NetSerializers_ComputeOrderForPriority` (`0x180236A60`), `CPriorityLess` sort
(`CUtlSortVector<int, CPriorityLess>::InsertIfNotFound`), `s_priorityToOrderMap`
(`nIndex != s_priorityToOrderMap.InvalidIndex()`), and the errors
`Cannot use priority equal to NETWORK_FIELD_CHANGE_DEFAULT_PRIORITY!`,
`Network field tried to use a priority that has not been registered!`,
`Encountered 2 fields "%s" and "%s" in struct "%s" using the same change callback with different
change callback types!`, `CNetworkSerializer::AssignSharedChangeCallbackIndex`.

---

## 7. Metadata attribute enums (VERIFIED data tables)

`MNetwork*` attributes — table @ `0x18026FA40` (int32 name→value pairs, terminator
`0xFFFFFFFF`):

| attribute | value |
|---|---|
| `MNetworkSerializer` | 0 |
| `MNetworkEncoder` | 1 |
| `MNetworkChangeCallback` | 2 |
| `MNetworkChangeTag` | 3 |
| `MNetworkBitCount` | 4 |
| `MNetworkUserGroup` | 5 |
| `MNetworkPriority` | 6 |
| `MNetworkOutOfPVSUpdates` | 7 |
| `MNetworkRemoveAll` | 8 |
| `MNetworkOverride_Invalid` | `0xFFFFFFFF` |

Serialized-entity metadata keys @ `0x18026FA10`: `arraycount` = 0, `polymorphic_id` = 1
(terminator `0xFF`). Used by `ValidateSerializedEntity` /
`RemoveArrayElementsOutsideOfArrayMetadataBounds` and by the decode path `sub_18005FF10`.

Remote/fake-field metadata KV3 keys @ `0x18026FCF0`: `sendnode` = 0, `name` = 1, `type` = 2,
`encoder` = 3, `change` = 4, `classes` = 5. Parsed by `sub_18008AB80`, consumed by
`sub_18008AD50` (`InitFakeField`) and `sub_18008BA30`; diagnostics
`Field %s::%s specified an unknown field change callback %s!`,
`InitFakeField:  Parser function returned false for '%s' of type '%s'`,
`Constructing fake local field from metadata %s::%s in %s`,
`field serializer '%s' already matched to meta variant %d, cloning serializer ...`.

`MNetworkOutOfPVSUpdates` values @ `0x18026FAF0`: `OptOut` 0, `OptIn` 1, `Default` 2
(spew prints `OOPVS`).

Priority names @ `0x18026FB30` and the `NETWORK_FIELD_*_PRIORITY` mirror @ `0x18026FBA0`:

| name / macro | value |
|---|---|
| `highest` / `NETWORK_FIELD_HIGHEST_PRIORITY` | `0x00` |
| `often` / `..._CHANGES_OFTEN_PRIORITY` | `0x20` |
| `oft_top` / `..._CHANGES_OFTEN_PRIORITY_TOPOOGICAL` | `0x30` |
| `oft_top_low` / `..._TOPOOGICAL_SORTLOWER` | `0x38` |
| `default` / `NETWORK_FIELD_DEFAULT_PRIORITY` | `0x40` |
| `lowest` / `NETWORK_FIELD_LOWEST_PRIORITY` | `0x7F` |

The field value is the 7-bit `fieldSerializer+0x26 & 0x7F`; spew omits it when it equals
`0x40`.

---

## 8. Encoders and send proxies

### 8.1 Encoder objects

`fieldSerializer+0x38` points at an object whose first qword is a vtable (code calls
`(*(obj+56)+16)()` for the name and `(*(obj+56)+24)(out, variant)` for range/bit-count).

* VERIFIED: name getter at vtable slot `+0x10`; range/quantisation probe at `+0x18`, returning
  a packed `int` whose **low 12 bits** are the bit count and whose **`>>12`** is the
  `encode_flags` (`sub_180063890`: `HIDWORD(v111) = (__int16)(16*v122)>>4; v113 = v122>>12;`
  and `if (bitCount==32) {low=0; flags=0;}`).
* INFERRED: the exact C++ signature (the decompiler shows zero explicit args for the name
  call; the real member call passes `this` in `rcx`).
* Encoder names not found → `CNetworkSerializer: Unable to find network encoder named %s!`
  (string @ `0x180234920`); mismatch → `%s::%s encoder mismatch, local '%s' vs. remote '%s',
  using local`.

### 8.2 `NetworkFieldSerializerGroup_t` table

`CUtlDict<NetworkFieldSerializerGroup_t*>` built at init (`CUtlDict<...>::Insert` string @
`0x1802363C0`); the static groups live at `0x18026FE10` with **0x80 stride**:

| address | entry name | note |
|---|---|---|
| `0x18026FE10` | `default` | scalar bank |
| `0x18026FE90` | `fixed8` | |
| `0x18026FF10` | `fixed32` | |
| `0x18026FF90` | `fixed64` | |
| `0x180270010` | `default` | second bank (array/vector variant) |
| `0x180270090` | `fixed8` | |
| `0x180270110` | `fixed32` | |
| `0x180270190` | `fixed64` | |

Entry layout (VERIFIED stride/size, INFERRED slots): `+0x00` `const char* name`,
then **15 qword slots** (`+0x08 .. +0x78`) holding codec function pointers. `default` scalar
bank: `sub_1800D8B00`, `sub_18000A6D0`, `sub_18000A6E0`, `sub_1800D8B10`, `sub_1800D8B10`,
`sub_1800D8BB0`, `sub_1800D8C00`, `0`, `0`, `0`, `sub_1800D8BD0`, `sub_1800D8C00`, `0`, `0`,
`0`. Slot→semantic mapping is **UNRESOLVED**; the registry string
`Error: Components count + networkable data type must be the same for all instances of network
field serializer (%s)!` implies slots are grouped into "components".

### 8.3 Send proxies

* Per-field proxy table: `fieldSerializer+0x28`, 16-byte entries `{fn, userdata}` indexed by
  nesting depth; called as
  `fn(&fieldSerializer, decodeCtx, &outIndex, &outRecipients, isArray)` in `sub_18007E4D0`.
  Failure paths: `CFlattenedSerializer::GatherSendProxyResults_R failed`, and
  `GatherSendProxyResults only walks struct and array fields, skipping scalar fields.`
* Validation strings: `%s: field %s has MNetworkSendProxyRecipientsFilter but type '%s' is not
  declared DECLARE_EMBEDDED_NETWORKVAR_NOTFLATTENED()` and
  `... but is not declared using CNetworkVarEmbeddedNotFlattened`, both in `sub_18009C1A0`
  area (`0x18022F6F0`, `0x18022F770`).
* Usergroup proxy functions live in the 72-byte records at `serializer+0x188` (§4).

### 8.4 `CSendNode` and packed proxy paths

`sub_180058D30` = `CSendNode::SetRecursiveProxyIndices_R(node, serializerName, &counter)`:

```
if (*counter >= 0x40) log "Too many proxies for serializer %s."
*(u16*)(node + 0x48) = *counter;      // node->m_nProxyIndex
++*counter;
for (child in node->children /* +0x18 array, count at +0x10 */)
    SetRecursiveProxyIndices_R(child, serializerName, counter);
```

Packed proxy path: `sub_1800AC620` decodes one 32-bit value into up to 3 level indices:

| mask (table `0x18022C6C0`) | shift (table `0x18022C730`) | width |
|---|---|---|
| `0x7FC00000` | 22 | 9 bits |
| `0x003FF800` | 11 | 11 bits |
| `0x000007FF` | 0 | 11 bits |

Decoding is `index = ((packed & mask) >> shift) - 1`; `packed == -1` yields the sentinel
`0x7FFF` and a 12-slot output buffer; `0` levels means "no proxy path". Encoded as
"index+1" so that 0 = absent. Bit 31 is not part of the path.

---

## 9. Capture path for the `fenv-schema` worker

Target process: Dota 2 (`dota2.exe`) with `networksystem.dll` loaded. Three independent paths;
A and B are complements, not alternatives.

### 9.1 Path A — wire truth (svc 41/40/42)

Best fidelity for *what the client actually knows*, and the only path that is stable across
Dota updates (schema is self-describing).

1. Hook the net-message receive for SVC id **41** (`svc_FlattenedSerializer`) — either the
   generic `CNetworkMessages` parse dispatch or (server side) the emit at `sub_180063890`.
   On the send side the message object is assembled in three pieces:
   `a3` = `serializers` vector, `a5` = symbol table (`CUtlSymbolTable`-shaped; `AddString` is
   `CUtlSymbolTable::AddString`, lookup `sub_18006A450` returns index or `-1`), `a6` = `fields`
   vector with **96-byte** element size (VERIFIED `UtlVectorMemory_Alloc(..., 96*n, ...)` and
   `96*index` copy via `sub_18006A5E0`).
2. Decode with the exact field numbers of §2. Every `*_sym` is an index into
   `CSVCMsg_FlattenedSerializer.symbols`; `ProtoFlattenedSerializer_t.fields_index[k]` is an
   index into `fields` (VERIFIED by the emit path writing `fields_index` per serializer and
   `bit_count`/`low_value`/`high_value`/`encode_flags` from the encoder probe).
3. Join with SVC id **42** `CSVCMsg_ClassInfo` on `class_name` == `serializer_name`
   (INFERRED equality; VERIFIED that the serializer spew entry takes a serializer/class name
   and `sub_1800B2390` prints `serializer->name`). Treat this join as a hypothesis to validate
   against the consumer module (§10.2).
4. Emit rows: `class`, `field name/type`, `bit_count`, `low/high`, `encode_flags`, `encoder`,
   `send_node` (= send-node/user-group name), `var_serializer`, `field_serializer (+version)`,
   `polymorphic variants`, `signed_enum`. Priority, proxy bindings and storage offsets are
   **absent by design** — fill them from Path B.

Do **not** parse `CSVCMsg_SendTable` for this: `sendprop_t` is the legacy Source-1 shape and
carries `priority`/`num_bits` for the old path only.

### 9.2 Path B — local graph truth (priority, usergroup, proxies, offsets)

In-process, no injection of code, read-only:

```
fs = CreateInterface("FlattenedSerializersVersion001", &rc)   // preferred: no RVA (§12.1)
fs = base + 0x273BA0                                          // equivalent in this build only
```

1. Enumerate serializers (details and safety in §12):
   * call `base + 0xC1690` with `rcx = fs + 0x38`, `rdx = &vec` where `vec` is a 24-byte
     `CUtlVector<void*>` (`{int count; int pad; void** data; int cap; int capFlags}`) — it
     appends every stored serializer pointer; or
   * preferred: walk the 32 pages directly — `page = (u8*)fs + 0x48 + 0x90*k`,
     `u16 n = *(u16*)page`, `arr = *(void**)(page+8)`, value at `arr + 16*i + 8` (§12.2/§12.7).
     No code address needed.
2. Per serializer, follow the permutation chain `next = *(void**)(ser+0x20)`:
   `name = *(char**)(ser+0)`, `version = *(int*)(ser+0x220)`,
   `fieldCount = *(int*)(ser+0x28)`, `fields = *(void**)(ser+0x30)`, stride 0x2E (§5).
3. Per field record `f`:
   * `obj = *(void**)(f+0)`; `child = *(void**)(f+8)`;
   * name/type from `obj+0x80/0x88` and `obj+0x90/0x98` (fall back to `obj+0x08`, `obj+0xB0`);
   * `priority = *(u16*)(obj+0x26) & 0x7F`;
   * `storageOffset = *(u16*)(f+0x28)`, `offsetDelta = *(int*)(obj+0x4C)`;
   * `sendNodeName = *(char**)( *(void**)( (char*)(*(void**)(ser+0xA8)) + 8*(*(u8*)(f+0x2A)) ) )`
     — the array holds owning pointers (`CUtlString*`), so dereference the slot once
     (VERIFIED shape in `sub_18005C160`: `v36 = *(char***)(base + 8*idx); name = *v36`; this is
     the same value the emit path writes to `send_node_sym`);
   * encoder: `enc = *(void**)(obj+0x38)`, `name = ((const char*(*)(void*))(*(void***)enc)[2])(enc)`
     (calling convention INFERRED, §8.1);
   * change callbacks: `vec = *(int**)(obj+0x68)` → `count = *vec`, `data = *(char**)(vec+2)`,
     element 48 bytes, `name = *(char**)(elem+0x10)`, `tag = *(u32*)(elem+0x18)`;
   * `polymorphicCount = *(int*)(f+0x10)`, entries 16 bytes at `*(void**)(f+0x18)`
     (`{serializer*, u32 typeId}`);
   * `flags = *(u8*)(obj+0xD0)` (`0x04` fake, `0x10` signed enum, `0x40` polymorphic);
   * `sendProxyTable = *(void**)(obj+0x28)` (do not call it during capture; record existence).
4. Class → serializer: enumerate with steps 1–2 and index by `name` (preferred, no unknown
   base pointer). `sub_180089C90(obj, className, version)` performs the same lookup against a
   map at `obj+0x68` and returns `CFlattenedSerializer*` (or `0`); it is only usable once `obj`
   is identified — in `sub_1800B3760` it is called with that function's `a2`, **not** with the
   singleton, so do not pass `fs` blindly.
5. Validation oracle for anything you reconstruct: `sub_18005F430` (`IsEqualSerializer`,
   compares `+0x228`, `+0x180`, the 72-byte group records, `+0xF0`, `+0xD0`, then per-field
   `+0/8/0x10/0x18/0x2A/0x2C/0x2D` and recursive child equality).

### 9.3 Path C — text spew (bootstrap / cross-check)

Already-implemented formatters; scrape only as a check, never as the contract.

| command / function | address | output |
|---|---|---|
| `net_spewcounts` / `net_spewserializer` family (convar→handler binding **not** verified; these are the functions those handlers drive) | `sub_1800AA0A0` | `%u serializers with %u fields (approx memory ...) bytes (sizeof field %d, sizeof serializer %d)`, `depth %2d: %d serializers`, `serializer,permutations` CSV grid |
| per-serializer spew | `sub_1800B2390` → `sub_18005C160` | `%-75s %-75s offset %10.10s %9.9s %s` with `pri(%u)`, `encoder(%s)`, `cb(tag='%s':%u)`, `[+%d]`, `[SENTINEL]`, `[COMPLEX]`, `fake`, `polymorphic`, `[signed enum]` |
| permutation listing | `sub_1800AB550` | `g(%s)` (user group, INFERRED), `s(%s)` serializer, `e(%s)` encoder, `float[%s]`, `cb(...)`, `pri(%s=%u)` |
| per-entity dump | `sub_180061360` | `%s:  %d : %s bits %d to %d [%d bits] : %s` |
| ambient counters | string anchors only: `0x18023A4E8`, `0x18023A580`, `0x18023A600`, `0x18023A640` (owning functions not identified) | CFieldPath / CSerializedEntity memory stats |
| DTI CSV export | `sub_18004C020` (row writer), `sub_18004E110` (`dti` console config loader) | `Class,Field,Field Path,Decode Count,Total Bits,Avg Bits,...` |

### 9.4 Resolver notes (no hard-coded RVA)

Re-locate per build, in this order of preference:

1. `CreateInterface` (export ordinal 2, `0x1801C9320`) —
   `void* __fastcall CreateInterface(const char* name, int* pReturnCode)`; it walks
   `qword_18029DE10` with a byte-wise strcmp and calls `node->factory()`. The returned object
   **is** the singleton (`sub_1800A8490` returns `&off_180273BA0`), sets `*pReturnCode = 0`,
   and on miss returns `nullptr` with `*pReturnCode = 1`. This is the only RVA-free acquisition
   and survives ASLR/image-base changes. (`sub_1800FDB30` is *not* `CreateInterface`; it is a
   separate string→pointer helper with no callers here.)
2. Fallback structure scan: find a `.data` qword that points into `.rdata` and whose `+0x38`
   region looks like the serializer map (§12.2: `u16` count at `+0x48`, pointer at `+0x50`, and
   the sentinel span `+0x48 .. +0x1248`). Fix up the singleton base once; all §4–§6 offsets are
   then *object* offsets, not code RVAs.
3. Validate any resolution by checking `*(char**)(ser+0)` is a printable class name and
   `version` (`+0x220`) is a small int.

---

## 10. Status summary

| claim | status |
|---|---|
| `CreateInterface` export (ordinal 2 @ `0x1801C9320`), registry `qword_18029DE10`, node `{factory,name,next}`, factory `sub_1800A8490` → `0x180273BA0` | VERIFIED (§12.1) |
| serializer container `fs+0x38`: 32 pages × `0x90`, count@page+0, array@page+8, value@+8, lock@page+0x78 | VERIFIED (§12.2) |
| no count/get vtable slot; slot 34 = read-only all-dump, slot 38 = reset | VERIFIED (§12.4/§12.5) |
| singleton at `0x180273BA0`, vtable `0x1802301B0`, `CreateInterface` path | VERIFIED |
| proto field numbers/types for messages in §2 | VERIFIED (descriptor blobs decoded) |
| SVC ids 40/41/42 | VERIFIED |
| `FlattenedSerializerField_t` stride 46 and offsets `+0/+8/+0x10/+0x18/+0x26/+0x28/+0x2A/+0x2B/+0x2C/+0x2D` | VERIFIED |
| `+0x20..+0x25` inside the field record | UNRESOLVED (no reader found) |
| `CFlattenedSerializer` offsets of §4 (`+0/+0x20/+0x28/+0x30/+0xA8/+0x220/+0x228/+0x229`, group table `+0x180/+0x188`) | VERIFIED |
| `send_node_sym` carries the send-node/user-group name; emit-side field↔proto mapping (§2.8) | VERIFIED (single emit function, 96-byte temp copied raw) |
| serializer `+0x120/+0x128` auxiliary 40-byte records | VERIFIED layout/use; **purpose INFERRED** |
| field-serializer object offsets of §6 | VERIFIED control flow; member names INFERRED |
| priority values/table, OOPVS, MNetwork attribute ids, metadata keys, QFE flags | VERIFIED |
| `ChangeCallback_t` = 48 bytes, name `+0x10`, tag `+0x18` | VERIFIED |
| user-group record 72 bytes, name `+0x38`, proxies `+0x28/+0x30` | VERIFIED |
| `CSendNode` `+0x10` count, `+0x18` children, `+0x48` proxy index; 0x40 limit | VERIFIED |
| 3-level proxy packing masks/shifts | VERIFIED |
| encoder vtable `+0x10` name / `+0x18` range+bitcount+flags packing | VERIFIED (arithmetic); signatures INFERRED |
| `NetworkFieldSerializerGroup_t` 0x80 stride, name + 15 slots | VERIFIED; slot semantics UNRESOLVED |
| `CSVCMsg_ClassInfo` consumer | **not present in this module** (VERIFIED absence of callers); external consumer UNRESOLVED (see below) |
| serializer name == class name | INFERRED (strong: spew/command semantics) |
| `field+0x28` is bytes, wire offsets are bits | VERIFIED |

### Remaining unknowns

1. **Where `svc_FlattenedSerializer` is consumed.** Inside this module the only code that
   touches the message shape is the *emit* path (`sub_180063890`). The generated
   `CSVCMsg_FlattenedSerializer` factory (`sub_18002AA60`, message size `104`) and destructor
   (`sub_18000E570`) have **no callers**, and no handler registration site references them —
   so the receive/parse side is outside `networksystem.dll` (engine2/client or the demo
   recorder). Consequence: Path B cannot rely on "the client's parser"; it reads the graph.
   Once a suitable module IDB/instance is available, look for the registration of id 41 there.
2. **`CSVCMsg_ClassInfo`.** Same situation: `CSVCMsg_ClassInfo` factory `sub_180029240` /
   `class_t` factory `sub_1800292C0` have no code callers; the strings `class_id`/`class_name`
   exist only as descriptor bytes; the `class_id → class_name` map used by the entity system is
   therefore not in this module. Do not assume `CSVCMsg_ClassInfo` is how cs2-era clients learn
   class names — verify on the consumer module before depending on it.
3. Field record bytes `+0x20..+0x25` (6 bytes) are never read by any decompiled consumer.
4. `NetworkFieldSerializerGroup_t` 15-slot semantics, and which bank (scalar vs second) is
   selected per field/array.
5. Exact `CFieldPath` / `CFieldPath::Path_t` layout (the inline vector is declared
   `CUtlLeanVectorFixedGrowableBase<CFieldPath::Path_t, 6, int, ...>`, and the push helper
   `sub_1800581D0` stores an 8-byte `CUtlString` built from `path+0x10`; the pairing of
   serializer/field indices is done by the huffman packer `CFieldPathHuffmanEncoder` /
   `FieldPathEncodeFinish`).
6. Whether replay-compat / fake serializers (`sub_1800B3130`, `sub_1800B3760`,
   `sub_18008E790`, `sub_18008AD50`) should be exported by `fenv-schema` or filtered as fake
   (they are marked by `obj+0xD0 & 0x04` and print as `fake`). `CreateReplayCompatSerializerFromMeta`
   also synthesises serializers that never existed in game code.
7. Index unit of `serializer+0x128` 40-byte records (field index vs group index) — matters only
   for reconstructing `field+0x28` exactly; capture reads the already-computed value instead, so
   Path B is unaffected.

---

## 11. Method / evidence log

IDA MCP against the already-open `networksystem.dll` instance `79a8103380f6`
(`schemasystem.dll` instance `fdea60eb4aee` was listed but not used). Read-only: no bytes,
types, names or code were patched, and no repository code was modified.

Operations actually performed:

* `list_databases`, database metadata (`path`, `base_address`, `md5`, `sha256`, compiler).
* String enumeration/filtering over the full string list (the `MNetwork*`, `flattenedserializer*`,
  priority and metadata table strings quoted above).
* Name enumeration; vtable enumeration by reading qwords from `0x1802301B0`,
  `0x180273BA0`, `0x180230470`, `0x180230438`.
* Cross-reference queries (`xrefs.to_item`) for the strings/paths used as anchors
  (`flattenedserializer.cpp`, `flattenedserializers.cpp`, `setup_gamecode.cpp`,
  `Serialize`/`Decode` diagnostics, the attribute tables).
* Raw data reads of the enum tables at `0x18026FA10..0x18026FE10` and the proxy masks/shifts at
  `0x18022C6C0` / `0x18022C730`.
* A byte scan of `.text` for `imul reg, reg, 0x2E` encodings to enumerate the 46-byte-stride
  consumers (108 hits; the ones cited above were decompiled).
* Decompilation (Hex-Rays via `functions.get_pseudocode`) of:
  `sub_1800FDB30`, `sub_180002B50`, `sub_1800A8490`, `sub_1800B4AD0`, `sub_1800B4AF0`,
  `sub_1800B5E20`, `sub_1800B2F50`, `sub_1800B2390`, `sub_1800B2370`, `sub_1800B3760`,
  `sub_18009B160`, `sub_18009B310`, `sub_18009C960`, `sub_18009C1A0`, `sub_1800C1690`,
  `sub_1800AA0A0`, `sub_1800AB550`, `sub_18005C160`, `sub_18005F430`, `sub_18005D250`,
  `sub_18005D330`, `sub_18005D4D0`, `sub_18005DF10`, `sub_18005FF10` (head), `sub_180058280`,
  `sub_1800585C0`, `sub_180058D30`, `sub_1800581D0`, `sub_180061360` (excerpt),
  `sub_180063890`, `sub_18007E4D0` (excerpt), `sub_180089C90`, `sub_18008E790` (callers only),
  `sub_1800AF030`, `sub_1800B15B0` (head), `sub_1800ACA90` (head), `sub_18004C020`,
  `sub_18004E110`, `sub_18002AA60`, `sub_18000C980`, `sub_18000E570`.
* Manual protobuf decode of the serialized `FileDescriptorProto` blobs found by scanning `.rdata`
  for `0x0A <len> "<file>.proto"` (§2). All field numbers above come from that decode, not from
  memory of the public `.proto` files.

Follow-up pass (enumeration contract, §12) — operations actually performed:

* Export-table enumeration (`db.entries.get_all`): 9 entries; `CreateInterface` = ordinal 2 at
  `0x1801C9320`.
* Decompiled `CreateInterface` (`0x1801C9320`) and `sub_1800A8490`; read the CRT
  static-initializer pointer table at `0x180202260` (contains `sub_180002B50`).
* Decompiled the full `sub_1800C1690` (366 bytes) and checked the base argument at every call
  site (`sub_1800A9530`, `sub_1800AA0A0`, `sub_1800AC110`, `sub_1800B2F50`, `sub_1800B4AF0`,
  `sub_1800B55E0`).
* Enumerated all 48 vtable entries at `0x1802301B0`; decompiled slots 24, 25, 26, 28, 29, 30,
  31, 32, 34, 36, 39, 40, 43 to rule out a count/get-by-index slot.
* Decompiled `sub_1800A93B0` (slot 34), `sub_1800B55E0` (page cleanup/locks),
  `sub_1800B4AF0`, `sub_1800A9530`, `sub_180062DB0`, and the `off_1802750D0` vtable targets
  `sub_1800EC390`, `sub_1800EC3A0`, `sub_1800EC440`, `sub_1800EC460`.

---

## 12. Enumeration contract (D3)

Question answered: *from the `FlattenedSerializersVersion001` singleton, can all serializers be
enumerated without a hard-coded RVA?* — **Yes for acquisition** (`CreateInterface` by name),
**yes for the walk** (page table offsets only), **no interface slot is needed**. The internal
helper `sub_1800C1690` exists but is not required; the only whole-container vtable entry is a
text dump, not a getter.

### 12.1 Acquisition (VERIFIED, zero RVA)

* Export table has 9 entries; `CreateInterface` is **ordinal 2 @ `0x1801C9320`**.
* Signature from the decompile:
  `void* __fastcall CreateInterface(const char* name, int* pReturnCode)`.
* Body (VERIFIED):
  ```
  for (node = qword_18029DE10; node; node = node->next) {
      if (strcmp_bytes(name, node->name) == 0) {
          if (pReturnCode) *pReturnCode = 0;
          return node->factory();            // call through node->factory
      }
  }
  if (pReturnCode) *pReturnCode = 1;
  return nullptr;
  ```
* Node layout (VERIFIED from the same loop + the writer `sub_180002B50`):
  `+0x00` `void* (*factory)()`, `+0x08` `const char* name`, `+0x10` `node* next`.
* Registration of this interface (VERIFIED):
  `qword_18029FCE0[0] = sub_1800A8490`, `[1] = "FlattenedSerializersVersion001"`,
  `[2] = oldHead`, then `qword_18029DE10 = qword_18029FCE0`. `sub_180002B50` appears in the
  function-pointer table at `0x180202260` (CRT static initializers), so the list is populated
  during module load; `CreateInterface` is safe as soon as the DLL is loaded.
* Factory `sub_1800A8490` is an 8-byte function: `return &off_180273BA0`.
* Therefore `CreateInterface("FlattenedSerializersVersion001", &rc) == 0x180273BA0`, `rc == 0`,
  and repeated calls return the same static object. No RVA, no image-base math.

**Do not use `sub_1800FDB30` for this** — it is a name→pointer helper
(`NetworkMessagesVersion001`, `FlattenedSerializersVersion001`, `SerializedEntitiesVersion001`)
with **no callers inside this module**; it is not the export and its caller lives elsewhere
(UNRESOLVED).

### 12.2 Container layout (VERIFIED)

The serializer set lives at `fs + 0x38` and is an array of **32 pages, stride `0x90`**:

```
page(k)      = fs + 0x38 + 0x10 + 0x90*k        k = 0..31
page+0x00    u16   n            // entries consumed by the enumerator
page+0x08    void** entries     // array of 16-byte records
entry +0x00  u32   hash/key     // not read by the enumerator
entry +0x08  void* serializer   // CFlattenedSerializer*
page+0x10    u32   capacity
page+0x14    u32   capacity flags (tested with 0xC0000000)
page+0x18    CUtlSymbolTable (per page; cleared with RemoveAll under the page lock)
page+0x78    SRWLOCK (per page)
```

Span: `fs+0x48` … `fs+0x1248`. Evidence:

* `sub_1800C1690` — page loop `map+0x10 → map+0x1210`, step `0x90`; reads `u16` at page+0,
  pointer at page+8, value at `entries + 16*i + 8`.
* `sub_1800B5E20` — iterates page locks at `map+0x88 + 0x90*k` (terminating against `fs+4664`),
  and does `AcquireSRWLockShared`/`ReleaseSRWLockShared` around each page read → lock is at
  `page+0x78`.
* `sub_1800B55E0` — per page: `size = 0`, free `page+0x08`, clear `page+0x10/0x14`, then
  `AcquireSRWLockExclusive(page+0x78)` + `CUtlSymbolTable::RemoveAll(page+0x18)`.
* `sub_1800A9530` — passes the compile-time literal `&unk_180273BD8` (= `fs+0x38`) to the
  enumerator, independently confirming the base.

INFERRED: the enumerator reads `0..n-1` without inspecting the hash/key word or any empty
marker, so the array must be kept compact (removal compacts or the container never leaves
holes); the exact insert/erase bookkeeping was not decompiled.

### 12.3 The internal enumerator (VERIFIED, not needed)

```c
void __fastcall sub_1800C1690(uint8_t* map /*rcx*/, CUtlVector<void*>* out /*rdx*/);
```
```c
for (uint8_t* page = map + 0x10; page != map + 0x1210; page += 0x90)
    for (uint16_t i = 0; i < *(uint16_t*)page; ++i)
        out->AddToTail(*(void**)(*(uint8_t**)(page + 8) + 16u*i + 8));
```
Properties read off the function:

* Returns 0. No lock acquire/release inside (only `UtlVectorMemory_*` calls).
* **No null filter, no hash-state filter, no de-duplication.**
* It grows the caller's `CUtlVector<void*>` with the engine allocator, so that vector must be a
  real 24-byte `CUtlVector` (`count@0x00`, `data@0x08`, `capacity@0x10`, `flags@0x14`) and freed
  with the engine allocator. Calling it from a foreign process/allocator is therefore not
  attractive, and it requires the code address (signature scan). The page walk in §12.7 needs
  neither.

Callers and their base argument (VERIFIED): `sub_1800AA0A0` (`this+0x38`), `sub_1800AC110`
(`this+0x38`, `net_permutation_info`), `sub_1800B2F50` (slot 38), `sub_1800B4AF0`,
`sub_1800B55E0`, `sub_1800A9530` (literal `fs+0x38`). No caller passes any other base.

### 12.4 Is there a vtable slot that enumerates? (VERIFIED: no)

All 48 vtable entries were read individually; 46 resolve to defined functions (45 and 47 do
not). Only two slots touch the whole container:

| slot | function | behaviour |
|---|---|---|
| 34 | `sub_1800A93B0(this, int flags, char spewEach)` | calls `sub_1800AA0A0` = enumerate + counts text dump (safe, read-only) |
| 38 | `sub_1800B2F50(this, char force)` | enumerates, then **writes** `ser+0x224 = -1` and re-creates `fs+0x12D8` (state reset — not a dump) |

There is **no** `GetSerializerCount`, `GetSerializerAt`, `FindSerializerByName` slot:

* slot 3 (`sub_1800AC4E0`) resolves a *field path* to a name, not a class to a serializer;
* slots 24–26, 40 are per-field helpers;
* slots 29/30 dump a **live entity** through `sub_180061360`, not the schema table;
* the name+version lookup (`sub_180089C90(obj, name, version)`, map at `obj+0x68`) is an
  intra-module function, never exposed through the interface.

Consequence: D3 should not look for an enumeration slot. If a slot-based call is required for
policy reasons, slot 34 is the only candidate and it produces **text on the engine log channel**,
not structured data.

### 12.5 Safe dump slot (present, text-only)

`vtable[34]` = `sub_1800A93B0`:

* calls `sub_1800AA0A0(this, flags, spewEach)`:
  * enumerates via `sub_1800C1690`;
  * prints `"%u serializers with %u fields (approx memory %llu / %llu in fields ) bytes (sizeof
    field %d, sizeof serializer %d)"`, a `depth %2d: %d serializers` histogram and the
    `serializer,permutations` grid over channel `dword_18029FC7C`;
  * when `spewEach != 0`, spews every permutation through `sub_1800B2390` → `sub_18005C160`
    (`pri(%u)`, `encoder(%s)`, `cb(tag='%s':%u)`, `[+%d]`, `[SENTINEL]`, `[COMPLEX]`, `fake`, …);
  * then prints field-mempool stats via `off_1802750D0[2]` = `sub_1800EC440`
    (`Msg("%d (%d peak) fields allocated in mempool\n")`);
* read-only with respect to the serializer graph: the only side effects are local vectors, log
  output and the mempool stats line. The accounting walker `sub_180062DB0` writes only into its
  out-parameter.
* `flags` is forwarded to `sub_18005C160`'s `a6`, which is never read there (only forwarded in
  recursion) → pass `0`.

`vtable[16]` (`sub_1800B2370` → `sub_1800B2390`) spews a single permutation, but the decompiler
truncates one of its pointer arguments through a 32-bit temp, so its exact marshalling is
**INFERRED/ambiguous** — do not call it from an external worker; use the game command instead.

### 12.6 Sufficiency, permutations, dedupe, threading

* **The `CreateInterface` pointer is sufficient.** Every §4–§6 field hangs off it; nothing else
  (no second object) is required for a full dump.
* **The container is a set of serializer objects, not a name index.** One entry per inserted
  serializer. Permutations are separate objects chained through `ser+0x20`; `sub_1800B2F50`
  walks that chain from every set member (`for (i = *set; i; i = *(void**)(i+0x20)) i->+0x224 = -1`),
  which proves the chains contain objects that are not necessarily set members. **Follow `+0x20`
  to see every permutation.**
* **Dedupe yourself.** The walker neither filters nulls nor de-duplicates. De-duplicate by
  pointer and keep a visited set while following `+0x20` (cycles are very unlikely but the walk
  is cheap to guard).
* **Threading.** The set mutates: `sub_1800B5E20` (BuildEntityNetworking during signon) inserts;
  `sub_1800B55E0` (shutdown / rebuild) clears pages under `AcquireSRWLockExclusive(page+0x78)`.
  The engine's own readers take `AcquireSRWLockShared(page+0x78)` per page (verified in
  `sub_1800B5E20`). So either:
  1. snapshot on a quiescent frame after signon and before disconnect (no locks), or
  2. acquire the 32 shared locks in ascending page order, read, release in reverse.
  Zero-initialized static `SRWLOCK` is valid without `InitializeSRWLock` (**INFERRED**: no
  explicit init call was observed; the object is static `.data`).
* **Validity.** Neither the walker nor the internal enumerator validates pointers. Before
  dereferencing a candidate check: readable range, `*(char**)ser` printable,
  `*(int*)(ser+0x28)` (field count) sane, `*(void**)(ser+0x30)` non-null when count > 0.

### 12.7 Minimal pseudocode (in-process, no RVA except the export)

```c
typedef void* (*CreateInterfaceFn)(const char* name, int* rc);

CreateInterfaceFn ci = (CreateInterfaceFn)GetProcAddress(hNetworksystem, "CreateInterface");
int rc = 0;
uint8_t* fs = (uint8_t*)ci("FlattenedSerializersVersion001", &rc);
if (!fs || rc != 0) return FAIL;

uint8_t* map = fs + 0x38;
for (int k = 0; k < 32; ++k) {
    uint8_t* page = map + 0x10 + 0x90u * k;
    SRWLOCK* lock = (SRWLOCK*)(page + 0x78);
    AcquireSRWLockShared(lock);                       /* optional: quiescent snapshot needs none */
    uint16_t n   = *(uint16_t*)(page + 0x00);
    uint8_t* arr = *(uint8_t**)(page + 0x08);
    for (uint16_t i = 0; i < n; ++i) {
        uint8_t* ser = *(uint8_t**)(arr + 16u * i + 8);
        if (!valid(ser)) continue;
        for (uint8_t* p = ser; p && !seen(p); p = *(uint8_t**)(p + 0x20))
            visit_serializer(p);                      /* name@p+0, fields@p+0x30, count@p+0x28 */
    }
    ReleaseSRWLockShared(lock);
}
```

### 12.8 Status of this section

| claim | status |
|---|---|
| `CreateInterface` = ordinal 2 @ `0x1801C9320`, `(name, int*) -> void*`, list at `qword_18029DE10`, node `{factory,name,next}` | VERIFIED |
| registration `sub_180002B50` runs from the static-init table (`0x180202260`), factory `sub_1800A8490` returns `0x180273BA0` | VERIFIED |
| singleton acquisition needs no RVA; returned pointer is the static object | VERIFIED |
| container base `fs+0x38`, 32 pages × `0x90`, count@page+0, array@page+8, value@entry+8, lock@page+0x78, symbol table@page+0x18 | VERIFIED |
| internal enumerator `sub_1800C1690(map, CUtlVector<void*>*)` — no locks, no null check, no dedupe | VERIFIED |
| no enumeration/getter vtable slot; only slot 34 (text dump) and slot 38 (destructive reset) | VERIFIED |
| slot 34 is read-only on the graph and prints to the log channel | VERIFIED |
| slot 16 marshalling | UNRESOLVED (decompiler truncation) |
| arrays are hole-free / compact | INFERRED (enumerator reads `0..n-1` blindly) |
| static `SRWLOCK` usable without explicit init | INFERRED (static `.data`, no init call observed) |
| permutation objects in `+0x20` chains may not be set members | VERIFIED (`sub_1800B2F50` chain walk) |
