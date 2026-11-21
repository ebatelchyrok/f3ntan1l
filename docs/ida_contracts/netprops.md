# Netprops / FlattenedSerializer contract - IDA read-only analysis

Source build: local Steam Dota 2, 2026-11-21, image base 0x180000000 (docs/ida_raw/README.md:7).
Artifacts: docs/ida_raw/networksystem_selected|strings|functions|exports.txt
Rule: file:line below refers to those artifacts. No RVA is committed as ABI here.

> Status model: VERIFIED = literal string / pseudocode / export present in the artifact.
> INFERRED = role or layout guessed from decompiler arithmetic or naming, not confirmed.

## 1. Entry points (VERIFIED)

- networksystem_exports.txt:2 - only CreateInterface (+ module-metadata exports); there is no GetFlattenedSerializers-style export. Acquisition must go through CreateInterface.
- networksystem_selected.txt:2-10 (sub_180002B50) - registers version string FlattenedSerializersVersion001, factory sub_1800A8490, linked into the interface list.
- networksystem_selected.txt:16161-16176 (sub_1800FDB30) - CreateInterface dispatcher: NetworkMessagesVersion001, FlattenedSerializersVersion001 (off_180273BA0), SerializedEntitiesVersion001, compared with V_stricmp_fast.
- Related interface names per docs/ida_findings.md:106-109 (VERIFIED strings): NetworkSystemVersion001 alongside the three above.

## 2. Wire / protobuf model (VERIFIED strings)

### 2.1 CSVCMsg_ClassInfo

- networksystem_strings.txt:1632-1643: CSVCMsg_ClassInfo with create_on_client and classes of type .CSVCMsg_ClassInfo.class_t; class_t has class_id and class_name.
- networksystem_strings.txt:2139-2141: service-msg names svc_FlattenedSerializer and svc_ClassInfo.

### 2.2 CSVCMsg_SendTable (legacy descriptor, still in binary)

- networksystem_strings.txt:1746-1770: CSVCMsg_SendTable with is_end, net_table_name, needs_decoder, props of type .CSVCMsg_SendTable.sendprop_t; sendprop_t has var_name, flags, priority, dt_name, num_elements, low_value, high_value, num_bits.

### 2.3 ProtoFlattenedSerializer set / CSVCMsg_FlattenedSerializer (authoritative wire shape)

Field-name symbols are embedded back to back (VERIFIED):

- networksystem_strings.txt:1918-1948: ProtoFlattenedSerializerField_t, var_type_sym, var_name_sym, bit_count, low_value, high_value, encode_flags, field_serializer_name_sym, field_serializer_version, send_node_sym, var_encoder_sym, polymorphic_types, polymorphic_field_t with polymorphic_field_serializer_name_sym and polymorphic_field_serializer_version, var_serializer_sym, var_enum_info, proto_enum_info_t with is_signed_enum.
- networksystem_strings.txt:1949-1972: ProtoFlattenedSerializer_t with serializer_name_sym, serializer_version, fields_index; ProtoCoordSizeParams_t with coord_integer_bits, coord_fractional_bits, coord_integer_bits_mp, coord_fractional_bits_mp, normal_fractional_bits, angle_bits; CSVCMsg_FlattenedSerializer with serializers, symbols, fields, coord_size_params.
- INFERRED (needs a proto decode to confirm): symbols is a CUtlSymbolTableLarge-backed string table and every *_sym is an index into it; fields_index is the first-field offset for that serializer. Do not hard-code field numbers - decode with the network_connection.proto descriptor from the binary (networksystem_strings.txt:2233 names network_connection.proto).

## 3. Runtime C++ objects (VERIFIED names, INFERRED layout)

- CFlattenedSerializer, CFlattenedSerializerSpewFunc_Log, IFlattenedSerializerSpewFunc vtables referenced in networksystem_selected.txt:11327,12747-12750.
- CFlattenedSerializers (plural registry): networksystem_strings.txt:3791 (CFlattenedSerializers::SpewSerializer: called with NULL serializer); dict type CUtlDict(CFlattenedSerializer ...)::Insert at networksystem_selected.txt:13894.
- Serializer handle map: networksystem_selected.txt:131-147 names CUtlHashMap(CSerializerHandle_t(CFlattenedSerializer), CDTISerializerInfo ...).
- CSendNode::SetRecursiveProxyIndices_R: networksystem_strings.txt:3297.
- CNetworkSerializer::DetermineFieldSerializerGroup: networksystem_selected.txt:14746.
- CNetworkSerializer::AssignSharedChangeCallbackIndex: networksystem_selected.txt:15480.
- CNetworkFieldChangedEventQueue with QueueChange / QueueReplayCompatFieldChange: networksystem_strings.txt:3819-3850; networksystem_selected.txt:13456 documents the fake-struct limitation (cannot place MNetworkReplayCompatField callback on a fully fake struct).
- CSerializedEntity, CSerializedEntityFieldIterator::GetBitRange, CFieldPath::Path_t, fieldpathpacker.cpp plus packer op names (PushOneLeftDeltaZero ... FieldPathEncodeFinish): networksystem_strings.txt:1140-1180,3427-3429 and selected:16462+.
- INFERRED strides (do not bake in): IsEqualSerializer walks one table with step 46 (selected:526-528,9649: v17 += 46) and a second table with steps 56/72 (selected:609-644). These look like sizeof(FlattenedSerializerField_t)-family and a group/member table, but the decompiler gives no type names - treat as leads for a live debugger, not constants.

### 3.1 FindPolymorphicFieldInfoByCodegenBinding (VERIFIED behavior)

- networksystem_selected.txt:176-261 (sub_180058280, sub_1800585C0) and :400-435: linear scan over 16-byte entries (result += 16), comparing a codegen-binding hash against sub_1801BB770(...), fatal-asserting Unable to find polymorphic type for %s in %s (flattenedserializer.cpp:27, asserted at :198-210 and :411-424). Polymorphic fields resolve by hash equality, not by index.

### 3.2 IsEqualSerializer (VERIFIED comparison keys)

networksystem_selected.txt:462-653 (sub_18005F430, CFlattenedSerializer::IsEqualSerializer):

1. Byte flag at +552 must match, count at +384 must match, else unequal.
2. When count > 0: first a 56/72-byte group table is compared with sub_180056FE0 per 88-byte element (:609-644), then the per-field loop runs.
3. Per field (:520-603): child serializer pointer at +8 equal; flag bytes +42/+44/+45 equal; codegen type id ((*v18)[32] if nonzero else **v18) equal after resolving the +128 class-data deref (the Class data is a ... path, strings:3237); GetTypeName equality via sub_1800EC770; recursive IsEqualSerializer on non-null child serializers; then element count at +16 and per-element m_pFlattenedSerializer non-null plus m_unPolymorphicTypeId equality (:554-596, asserts at :562-588 naming pmInfoDest/Source.m_pFlattenedSerializer and m_unPolymorphicTypeId).

Dumper use: this is the ready-made did-my-recreated-serializer-match oracle. Unresolved: exact struct and field names for offsets +240/+208/+48/+40/+384/+392/+552.

## 4. MNetwork attribute pipeline (VERIFIED strings + logs)

Attribute spellings (networksystem_strings.txt:3209-3218): MNetworkOverride_Invalid, MNetworkSerializer, MNetworkEncoder, MNetworkChangeCallback, MNetworkChangeTag, MNetworkBitCount, MNetworkUserGroup, MNetworkPriority, MNetworkOutOfPVSUpdates, MNetworkRemoveAll.

Build and override logs (all VERIFIED):

- Hierarchy: strings:3613-3614 (Exceeded max number proxies in CFlattenedSerializer::BuildHierarchy(), CFlattenedSerializer::BuildHierarchy_R); enforcement *(a9+120) >= 255 in selected:9321-9341 - max about 255 send proxies per hierarchy walk (INFERRED counter width: ++*(a9+120)).
- Include/exclude by name: selected:9584-9586, :9630-9643 (marked MNetworkExcludeByName / MNetworkIncludeByName, recurse-children).
- By class derivation: selected:9481-9519 (marking %s::%s because it derives from or is a ...).
- By user group: strings:3640-3641 (MNetworkIncludeByUserGroup, MNetworkExcludeByUserGroup).
- By path suffix: selected:9554-9577 (found %s in path %s, CBufferString::EndsWith).
- NoBase: selected:10092-10111 (due to MNetworkNoBase, excluding %s::%s due to MNetworkNoBase).
- Missing field: selected:10415-10416 (in serializer ... could not find field %s::%s, possibly already marked MNetworkExclude).
- MNetworkEnable without CNetworkVar: selected:11128 (MNetworkEnable but not using CNetworkVar: struct %s, fields: %s (could be intentional)).
- MNetworkVarTypeOverride unknown class: strings:4231.

Registration entry points (VERIFIED names, signatures INFERRED from the decompiler):

- NetSerializers_RegisterNetworkFieldSerializer - selected:15493-15596 (networkserializerregistry.cpp:168/173): keyed on name via CUtlSymbolTable, stores component-count and networkable-type, per-kind function pointers indexed by slot; duplicate or count/type mismatch logs Error: Duplicate network field serializer registered / Components count + networkable data type must be the same ....
- NetSerializers_RegisterNetworkFieldChangeCallback - selected:15598-15743 (networkserializerregistry.cpp:310): duplicate registration is a fatal assert (Error: Duplicate network field change callback registered).
- NetSerializers_RegisterFieldChangeCallbackPriority + NetSerializers_ComputeOrderForPriority + s_priorityToOrderMap - selected:15745-15866,15935-15939 (networkserializerregistry.cpp:335/338): 0x80000000 (NETWORK_FIELD_CHANGE_DEFAULT_PRIORITY) is rejected; unregistered priorities log Network field tried to use a priority that has not been registered; late registration after s_bCanStillRegisterCallbackPriorities=false asserts.
- Group dict: strings:4239 (CUtlDict(NetworkFieldSerializerGroup_t ...)::Insert).

Field-metadata keys the pipeline produces (VERIFIED format and log strings):

- Spew line pieces (strings:3297-3329): serializer(%s), %s.%s, [%s], encoder(%s), tag=%s:%u, pri(%u), [signed enum], offset layout, [+%d], [COMPLEX], [SENTINEL], polymorphic, fake, OOPVS, sentinel, Polymorphic, nullptr/valid.
- Encode/decode: GatherSendProxyResults only walks struct and array fields, skipping scalar fields (strings:3429); CFlattenedSerializer::EncodeField encoder wrote %d bits ... (strings:3450); overflowed ..., GatherSendProxyResults_R failed ..., GatherBranchChanges_R failed ..., BuildDeltaProperties ..., MergeDeltas ..., Decode ... out of range ..., ValidateSerializedEntity ..., DumpSerializedEntityToConsole (strings:3346-3549).
- Change kinds: NETWORK_FIELD_CHANGED_ NONE/NO_VALUE/WITH_VALUE/.../REPLAY_COMPAT/TAG/... (strings:3200-3208); convars net_serializedentitymemory, net_serializedentitymetadatainfo (strings:4745-4748, handlers at selected:12-30,16178+); net_skip_redundant_change_callbacks (strings:3705); DTI CSV export Class,Field,Field Path,Decode Count,Total Bits,... with dti_%02d%02d%02d-%02d%02d%02d_%s.csv (strings:3246-3262).

## 5. Capture design for a dumper (proposal, INFERRED wiring)

Pick one per environment; all avoid committing RVAs:

1. In-process interface walk (preferred, live game). CreateInterface returns FlattenedSerializersVersion001; enumerate its CUtlDict(CFlattenedSerializer) (dict-insert at selected:13894) via the existing SpewSerializer path (selected:12336-12448, sub_1800B2390 calls sub_18005C160 to build the dump buffer) with an IFlattenedSerializerSpewFunc log-sink (vtable at selected:12747-12750). Validate with MaybeWriteFlattenedSerializers_R (strings:3355) and IsEqualSerializer (selected:462+). Output rows: class, field list with var_name, var_type, bit_count, low/high, encode_flags, encoder, send_node, field_serializer name+version, change callback/tag, priority, polymorphic variants, fake/sentinel/complex flags.
2. Passive wire capture (no injection). Parse svc_FlattenedSerializer + svc_ClassInfo from a demo or server stream into CSVCMsg_FlattenedSerializer / CSVCMsg_ClassInfo (section 2). This yields exactly the symbols + serializers + fields tables the client uses - sufficient for a netprop overlay without touching the registry. Field numbers must be decoded from the current network_connection.proto descriptor, never assumed.
3. DTI / console-spew fallback. CFlattenedSerializer::DumpSerializedEntityToConsole (selected:1032-1411, sub_180061360) and SpewSerializer already format metadata( %d: ... ) plus per-field %s = ... lines (strings:3347-3350); scrape only as a bootstrap, not the contract.

SDK-side mapping: join serializer_name_sym to SchemaClassInfoData_t by name, keep engine indices private, expose only stable (FNV-1a class, FNV-1a field-path, bit_count, priority, encoder-id, flags) rows - consistent with the Zero-Hardcode and FNV-enum-ID invariants in AGENTS.md.

## 6. Unresolved symbols / next experiments

1. CFlattenedSerializer / CFlattenedSerializers / CDTISerializerInfo / CSerializerHandle_t / CSendNode member layouts (only stride hints 46/56/72/88). Next: live debugger inspection of the interface object plus the sub_18005C160 buffer builder.
2. IFlattenedSerializerSpewFunc vtable indices used by sub_1800B2390 (+8 = log-line sink VERIFIED at selected:12364-12386; other slots unknown).
3. field_serializer / var_encoder function signatures and the quantized_float_encoder_aliases (strings:2791) / codegen_delta_encoder (strings:3144) registries. Next: xrefs from EncodeField (selected:6990+).
4. Symbol-table interning (CUtlSymbolTableLarge limits at strings:3362-3366) and symbols[] index width for *_sym fields. Next: decode one CSVCMsg_FlattenedSerializer payload and check the max symbol id.
5. CNetworkFieldChangedEventQueue scratch sizing (QueueChange: ran out of scratch data space, strings:3826) and m_nSharedChangeCallbackCount cap (strings:3389) - needed before replaying change callbacks in a dumper.
6. CreateReplayCompatSerializerFromMeta fake-serializer path (selected:12450+) and NetworkReplayCompatField_t this-pointer caveat (strings:3407) - replay-compat coverage stays best-effort until then.
7. Exact CFieldPath / Path_t bit-packing (fieldpathpacker.cpp, ops at strings:1140-1179, GetBitRange assert at selected:16462+) for standalone field-path decoding.

No code was changed; this file is the only output.

