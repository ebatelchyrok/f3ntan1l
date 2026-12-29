package codegen

// GameIR — единый версионируемый артефакт кодогена (SAM-62 §2.1, §2.4).
//
// Пять источников, из которых собран SDK:
//   schema   — SchemaSystem-дамп игры (живой oracle, source2-dump/)
//   kv       — SpecialKey/абилити KV из игровых файлов (живой oracle, VPK) +
//              курируемый слепок canonicalSpecialKeys
//   events   — game events (живой oracle, VPK game.gameevents) +
//              замороженные game_event*.gen.hpp (см. NOTE в justfile)
//   protobuf — поля net-сообщений (dota2dumped-main, слепок —
//              generated/protobuf_fields.gen.hpp)
//   patterns — сигнатуры движка (source2-dump/patterns.json)
//
// Генераторы — чистые функции IR → .hpp: codegen-rs читает только экспорты
// этого модуля (cue export) и живые oracle через --vpk-dir/--dump-dir, что
// зафиксировано реестром codegenInputs. Ни один генератор не читает игру
// напрямую вне этих входов. Хэши нигде не хранятся: потребители
// пересчитывают FNV-1a (= dota::Hash32).
//
// Версия: 2 (v2: +heroes/abilities/items/buffs, SAM-93). Смена патча игры
// = новый слепок gameIR + `just gameir-diff`
// (IR-diff отчёт для patch-check, §2.4): что добавилось/удалилось —
// автоматически список изменений SDK, без ручного аудита после патча.

#GameIRSource: {
	// Один из пяти источников GameIR.
	kind: "schema" | "kv" | "events" | "protobuf" | "patterns"
	// Откуда берётся слепок: cue = экспорт этого модуля; live-vpk/live-dump =
	// живые игровые файлы (см. codegenInputs); repo = закоммиченный слепок.
	origin: "cue" | "live-vpk" | "live-dump" | "repo"
	// Путь к слепку или экспортируемому выражению.
	ref: string
	// Provenance-заметка: кто/как заверил слепок.
	note: string
}

#GameIR: {
	// Версия схемы артефакта (bump при смене состава источников или таблиц).
	version: int & >= 1
	sources: {
		schema:   #GameIRSource
		kv:       #GameIRSource
		events:   #GameIRSource
		protobuf: #GameIRSource
		patterns: #GameIRSource
	}
	// Канонические таблицы — композиция существующих экспортов модуля.
	tables: {
		orders:      _
		convars:     _
		concommands: _
		heroes:      _
		abilities:   _
		items:       _
		buffs:       _
		specialKeys: _
		specialKindTables: _
		routing:     _
		manifests:   _
	}
}

gameIR: #GameIR & {
	version: 2
	sources: {
		schema: {
			kind:   "schema"
			origin: "live-dump"
			ref:    "source2-dump/schema-dump"
			note:   "SchemaSystem-дамп игры (just fenv-schema / fenv-schema-dump); classTables/schemaTables/unitTables/gameTables сверяются с ним"
		}
		kv: {
			kind:   "kv"
			origin: "live-vpk"
			ref:    "FENTANYL_VPK_DIR pak01_dir.vpk (discovery) + canonicalHeroes/canonicalAbilities/canonicalItems/canonicalBuffs/canonicalSpecialKeys (curated snapshots)"
			note:   "Полный корпус — VPK-открытие (just special-kinds-check); курируемые слепки — canonicalHeroes/canonicalAbilities/canonicalItems/canonicalBuffs/canonicalSpecialKeys в этом модуле; модификаторы = buffs, спешлы = specialKeys + specialKindTables"
		}
		events: {
			kind:   "events"
			origin: "live-vpk"
			ref:    "game.gameevents (VPK) + sdk/include/dota/generated/game_event*.gen.hpp (frozen snapshot, см. NOTE в justfile)"
			note:   "Генерация событий заморожена до переезда в codegen-rs; слепок — закоммиченные game_event*.gen.hpp"
		}
		protobuf: {
			kind:   "protobuf"
			origin: "repo"
			ref:    "dota2dumped-main/hpp + sdk/include/dota/generated/protobuf_fields.gen.hpp"
			note:   "Слепок полей net-сообщений; message id — dota::proto-константы из него"
		}
		patterns: {
			kind:   "patterns"
			origin: "repo"
			ref:    "source2-dump/patterns.json"
			note:   "Сигнатуры движка без RVA; живой oracle не требуется"
		}
	}
	tables: {
		orders:            canonicalOrders
		convars:           canonicalConvars
		concommands:       canonicalConCommands
		heroes:            canonicalHeroes
		abilities:         canonicalAbilities
		items:             canonicalItems
		buffs:             canonicalBuffs
		specialKeys:       canonicalSpecialKeys
		specialKindTables: _specialKindTables
		routing:           _routing
		manifests:         _manifests
	}
}

// Package-level aliases: inside `tables` a field of the same name as the
// package-level value would shadow it and become a self-reference.
_routing:           routing
_manifests:         manifests
_specialKindTables: specialKindTables
