package codegen

// Curated unit-order roster: one entry per DOTA_UNIT_ORDER_* value in
// schema_enums_server.gen.hpp. Order matters: the generator emits them in
// this order. `args` lists the OrderEvent fields the order populates
// (target = target_unit, pos = target_pos, dir = vector_direction,
// ability = CAbility handle, num = int_param). Uncertain mappings carry a
// doc note instead of a guessed field.

// The Rust emitter fails closed when this roster diverges from the schema
// enum set (missing/extra/renamed orders), so a game update surfaces as a
// red orders-check, never as silent drift.

canonicalOrders: [...#CuratedOrder] & [
    {
        ident: "None"
        schema: "DOTA_UNIT_ORDER_NONE"
        args: []
        prio: "StandardCast"
        doc: "No-op placeholder."
    },
    {
        ident: "MoveToPosition"
        schema: "DOTA_UNIT_ORDER_MOVE_TO_POSITION"
        args: ["pos"]
        prio: "OrbwalkMove"
        legacy: "MoveTo"
        doc: "Move to a ground position."
    },
    {
        ident: "MoveToTarget"
        schema: "DOTA_UNIT_ORDER_MOVE_TO_TARGET"
        args: ["target"]
        prio: "StandardCast"
        doc: "Move to (follow) a unit."
    },
    {
        ident: "AttackMove"
        schema: "DOTA_UNIT_ORDER_ATTACK_MOVE"
        args: ["pos"]
        prio: "StandardCast"
        doc: "Attack-move to a ground position."
    },
    {
        ident: "AttackTarget"
        schema: "DOTA_UNIT_ORDER_ATTACK_TARGET"
        args: ["target"]
        prio: "StandardCast"
        doc: "Attack a unit or building."
    },
    {
        ident: "CastPosition"
        schema: "DOTA_UNIT_ORDER_CAST_POSITION"
        args: ["ability", "pos"]
        prio: "StandardCast"
        doc: "Cast a point-targeted ability."
    },
    {
        ident: "CastTarget"
        schema: "DOTA_UNIT_ORDER_CAST_TARGET"
        args: ["ability", "target"]
        prio: "StandardCast"
        doc: "Cast a unit-targeted ability."
    },
    {
        ident: "CastTargetTree"
        schema: "DOTA_UNIT_ORDER_CAST_TARGET_TREE"
        args: ["ability", "target"]
        prio: "StandardCast"
        doc: "Cast a tree-targeted ability (target = tree entity)."
    },
    {
        ident: "CastNoTarget"
        schema: "DOTA_UNIT_ORDER_CAST_NO_TARGET"
        args: ["ability"]
        prio: "StandardCast"
        doc: "Cast a no-target ability."
    },
    {
        ident: "CastToggle"
        schema: "DOTA_UNIT_ORDER_CAST_TOGGLE"
        args: ["ability"]
        prio: "StandardCast"
        doc: "Toggle a toggleable ability."
    },
    {
        ident: "HoldPosition"
        schema: "DOTA_UNIT_ORDER_HOLD_POSITION"
        args: []
        prio: "StandardCast"
        doc: "Hold position, cancel current order."
    },
    {
        ident: "TrainAbility"
        schema: "DOTA_UNIT_ORDER_TRAIN_ABILITY"
        args: ["ability"]
        prio: "StandardCast"
        doc: "Level up an ability."
    },
    {
        ident: "DropItem"
        schema: "DOTA_UNIT_ORDER_DROP_ITEM"
        args: ["ability", "pos"]
        prio: "StandardCast"
        doc: "Drop an inventory item at a position (ability = item)."
    },
    {
        ident: "GiveItem"
        schema: "DOTA_UNIT_ORDER_GIVE_ITEM"
        args: ["ability", "target"]
        prio: "StandardCast"
        doc: "Give an inventory item to a target unit (ability = item)."
    },
    {
        ident: "PickupItem"
        schema: "DOTA_UNIT_ORDER_PICKUP_ITEM"
        args: ["target"]
        prio: "StandardCast"
        doc: "Pick up a ground item (target = item entity)."
    },
    {
        ident: "PickupRune"
        schema: "DOTA_UNIT_ORDER_PICKUP_RUNE"
        args: ["target"]
        prio: "StandardCast"
        doc: "Pick up a rune (target = rune entity)."
    },
    {
        ident: "PurchaseItem"
        schema: "DOTA_UNIT_ORDER_PURCHASE_ITEM"
        args: ["num"]
        prio: "StandardCast"
        doc: "Buy an item (num = shop item id)."
    },
    {
        ident: "SellItem"
        schema: "DOTA_UNIT_ORDER_SELL_ITEM"
        args: ["ability"]
        prio: "StandardCast"
        doc: "Sell an inventory item (ability = item)."
    },
    {
        ident: "DisassembleItem"
        schema: "DOTA_UNIT_ORDER_DISASSEMBLE_ITEM"
        args: ["ability"]
        prio: "StandardCast"
        doc: "Disassemble an item (ability = item)."
    },
    {
        ident: "MoveItem"
        schema: "DOTA_UNIT_ORDER_MOVE_ITEM"
        args: ["ability", "num"]
        prio: "StandardCast"
        doc: "Move an item between slots (ability = item, num = slot)."
    },
    {
        ident: "CastToggleAuto"
        schema: "DOTA_UNIT_ORDER_CAST_TOGGLE_AUTO"
        args: ["ability"]
        prio: "StandardCast"
        doc: "Toggle auto-cast on an ability."
    },
    {
        ident: "Stop"
        schema: "DOTA_UNIT_ORDER_STOP"
        args: []
        prio: "StandardCast"
        doc: "Stop all orders."
    },
    {
        ident: "Taunt"
        schema: "DOTA_UNIT_ORDER_TAUNT"
        args: []
        prio: "StandardCast"
        doc: "Play the hero taunt."
    },
    {
        ident: "Buyback"
        schema: "DOTA_UNIT_ORDER_BUYBACK"
        args: []
        prio: "StandardCast"
        doc: "Buy back from death."
    },
    {
        ident: "Glyph"
        schema: "DOTA_UNIT_ORDER_GLYPH"
        args: []
        prio: "StandardCast"
        doc: "Activate team glyph."
    },
    {
        ident: "EjectItemFromStash"
        schema: "DOTA_UNIT_ORDER_EJECT_ITEM_FROM_STASH"
        args: ["ability"]
        prio: "StandardCast"
        doc: "Move a stash item into the fountain sell area (ability = item)."
    },
    {
        ident: "CastRune"
        schema: "DOTA_UNIT_ORDER_CAST_RUNE"
        args: ["ability"]
        prio: "StandardCast"
        doc: "Bottle/cast a stored rune (ability = rune item)."
    },
    {
        ident: "PingAbility"
        schema: "DOTA_UNIT_ORDER_PING_ABILITY"
        args: ["ability"]
        prio: "StandardCast"
        doc: "Alt-ping an ability/item cooldown."
    },
    {
        ident: "MoveToDirection"
        schema: "DOTA_UNIT_ORDER_MOVE_TO_DIRECTION"
        args: ["pos", "dir"]
        prio: "StandardCast"
        doc: "Move toward a position facing a direction."
    },
    {
        ident: "Patrol"
        schema: "DOTA_UNIT_ORDER_PATROL"
        args: ["pos"]
        prio: "StandardCast"
        doc: "Patrol between current position and pos."
    },
    {
        ident: "VectorTargetPosition"
        schema: "DOTA_UNIT_ORDER_VECTOR_TARGET_POSITION"
        args: ["pos", "dir"]
        prio: "StandardCast"
        doc: "Vector-targeted cast: origin pos plus direction."
    },
    {
        ident: "Radar"
        schema: "DOTA_UNIT_ORDER_RADAR"
        args: []
        prio: "StandardCast"
        doc: "Trigger team scan (radar)."
    },
    {
        ident: "SetItemCombineLock"
        schema: "DOTA_UNIT_ORDER_SET_ITEM_COMBINE_LOCK"
        args: ["ability", "num"]
        prio: "StandardCast"
        doc: "Lock/unlock item combining (ability = item, num = locked)."
    },
    {
        ident: "Continue"
        schema: "DOTA_UNIT_ORDER_CONTINUE"
        args: []
        prio: "StandardCast"
        doc: "Continue the current order after an interrupt."
    },
    {
        ident: "VectorTargetCanceled"
        schema: "DOTA_UNIT_ORDER_VECTOR_TARGET_CANCELED"
        args: []
        prio: "StandardCast"
        doc: "Cancel an in-progress vector-targeting state."
    },
    {
        ident: "CastRiverPaint"
        schema: "DOTA_UNIT_ORDER_CAST_RIVER_PAINT"
        args: ["ability", "pos"]
        prio: "StandardCast"
        doc: "Paint the river with a vial (ability = paint item)."
    },
    {
        ident: "PregameAdjustItemAssignment"
        schema: "DOTA_UNIT_ORDER_PREGAME_ADJUST_ITEM_ASSIGNMENT"
        args: ["ability", "num"]
        prio: "StandardCast"
        doc: "Pregame item reassignment between heroes (num = hero index). Mapping unverified against client.dll."
    },
    {
        ident: "DropItemAtFountain"
        schema: "DOTA_UNIT_ORDER_DROP_ITEM_AT_FOUNTAIN"
        args: ["ability"]
        prio: "StandardCast"
        doc: "Drop an inventory item at the fountain (ability = item)."
    },
    {
        ident: "TakeItemFromNeutralItemStash"
        schema: "DOTA_UNIT_ORDER_TAKE_ITEM_FROM_NEUTRAL_ITEM_STASH"
        args: ["num"]
        prio: "StandardCast"
        doc: "Claim a neutral item from the stash (num = stash slot). Mapping unverified against client.dll."
    },
    {
        ident: "MoveRelative"
        schema: "DOTA_UNIT_ORDER_MOVE_RELATIVE"
        args: ["ability", "num"]
        prio: "StandardCast"
        doc: "Relative stash/slot move (ability = item, num = delta). Mapping unverified against client.dll."
    },
    {
        ident: "CastToggleAlt"
        schema: "DOTA_UNIT_ORDER_CAST_TOGGLE_ALT"
        args: ["ability"]
        prio: "StandardCast"
        doc: "Alternate toggle (e.g. armlet-style) on an ability."
    },
    {
        ident: "ConsumeItem"
        schema: "DOTA_UNIT_ORDER_CONSUME_ITEM"
        args: ["ability"]
        prio: "StandardCast"
        doc: "Consume a charge item (ability = item)."
    },
    {
        ident: "SetItemMarkForSell"
        schema: "DOTA_UNIT_ORDER_SET_ITEM_MARK_FOR_SELL"
        args: ["ability", "num"]
        prio: "StandardCast"
        doc: "Mark an item for quick-sell (ability = item, num = marked)."
    },
    {
        ident: "InteractWithTarget"
        schema: "DOTA_UNIT_ORDER_INTERACT_WITH_TARGET"
        args: ["target"]
        prio: "StandardCast"
        doc: "Contextual interact with a target (tormentor, gate, outpost)."
    },
]
