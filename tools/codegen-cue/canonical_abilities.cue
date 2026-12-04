package codegen

// Curated ability roster + class pins (transcribed 1:1 from
// tools/gen/gen_domain_sdk.py: CANONICAL_ABILITIES and
// CANONICAL_ABILITY_CLASS_MAP). Order matters: the generator emits
// canonical abilities first, in this order.

canonicalAbilities: [...#CuratedAbility] & [
    {enumIdent: "Tinker_Laser", name: "tinker_laser"},
    {enumIdent: "Tinker_MarchOfTheMachines", name: "tinker_march_of_the_machines"},
    {enumIdent: "Tinker_Rearm", name: "tinker_rearm"},
    {enumIdent: "Tinker_KeenTeleport", name: "tinker_keen_teleport"},
    {enumIdent: "Tinker_DefenseMatrix", name: "tinker_defense_matrix"},
    {enumIdent: "ArcWarden_Flux", name: "arc_warden_flux"},
    {enumIdent: "ArcWarden_MagneticField", name: "arc_warden_magnetic_field"},
    {enumIdent: "ArcWarden_SparkWraith", name: "arc_warden_spark_wraith"},
    {enumIdent: "ArcWarden_TempestDouble", name: "arc_warden_tempest_double"},
]

canonicalAbilityClasses: [...#CuratedAbilityClass] & [
    {norm: "arcwardenflux", cls: "ArcWardenFlux"},
    {norm: "arcwardenmagneticfield", cls: "ArcWardenMagneticField"},
    {norm: "arcwardensparkwraith", cls: "ArcWardenSparkWraith"},
    {norm: "arcwardentempestdouble", cls: "ArcWardenTempestDouble"},
    {norm: "tinkerkeenteleport", cls: "TinkerKeenTeleport"},
    {norm: "tinkerlaser", cls: "TinkerLaser"},
    {norm: "tinkermarch", cls: "TinkerMarch"},
    {norm: "tinkermarchofthemachines", cls: "TinkerMarch"},
    {norm: "tinkerrearm", cls: "TinkerRearm"},
]
