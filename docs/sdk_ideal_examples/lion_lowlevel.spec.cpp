// SAM-56 [1/8]. Эталон Lion-комбо, вариант (а): ЦЕЛИКОМ low-level.
// Статус: НЕ СОБИРАЕТСЯ (падающий спек). Собирать НЕ нужно — файл в docs/,
// plugins/*.cpp собирается glob'ом (plugins/BUCK).
//
// Разрешён low-level слой + L1-данные кодогена (ID/enum'ы/Hash/хэндлы/verb'ы 1:1).
// Запрещены core (CEntity/CHero/CAbility/World::/Duration/Distance) и high.
// COMPILE-GATE (будущее): копия файла компилируется как
// plugins/lion_combo_lowlevel.cpp с -DSAM56_SPEC_GATE
// после закрытия G-J-01, G-P-01, G-L-03.
//
// Защита от случайного подхвата сборкой — содержимым, а не только
// расположением в docs/ (см. docs/sdk_ideal_gap.md §8): без SAM56_SPEC_GATE
// файл не транслируется.
#ifndef SAM56_SPEC_GATE
#error "SAM-56 ideal spec: not a translation unit (see docs/sdk_ideal_gap.md)"
#endif
//
// Блокеры (см. docs/sdk_ideal_gap.md):
//   B1 (G-L-03): поиск Finger — только строкой (NPC_GetAbility(npc, name)) или
//      ручным перебором NPC_GetAbilities + сравнение хэшей; типизированного
//      AbilityId-резолва на verb-уровне нет.
//   B2 (G-P-01): нет Jobs_SnapshotAcquire — параллельный обход через
//      Jobs_ParallelFor читал бы живой мир с воркеров (гонка); вариант ниже
//      вынужденно последовательный.
//   B3 (G-P-01/М1): нет фаз тика на verb-уровне — порядок «посчитал→выдал»
//      держится вручную флагом, платформа его не гарантирует.

#include <dota/detail/bridge_def.hpp> // DOTA_SDK_API_TABLE (L0 реестр)
#include <dota/detail/runtime_bind.hpp>

using namespace dota;

class LionComboLowLevel {
  Handle me_ = {};
  Handle finger_ = {};

  static bool IsEnemyOf(Handle a, Handle b) noexcept {
    auto *api = detail::g_Api;
    return api && api->Entity_GetTeamNum(a) != api->Entity_GetTeamNum(b);
  }

public:
  void OnLoad() {
    auto *api = detail::g_Api;
    if (!api) return;
    me_ = api->Heroes_GetLocal();
    // B1: перебор слотов вместо AbilityId-резолва.
    Handle buf[16]{};
    size_t n = api->NPC_GetAbilities(me_, buf, 16);
    for (size_t i = 0; i < n; ++i) {
      if (api->Data_GetRuntimeNameHash(buf[i]) ==
          static_cast<Hash32>(AbilityId::LionFingerOfDeath))
        finger_ = buf[i];
    }
  }

  void OnUpdate() {
    auto *api = detail::g_Api;
    if (!api || !me_.IsValid() || !finger_.IsValid()) return;
    if (!api->Ability_IsReady(finger_)) return;
    if (api->NPC_GetMana(me_) < api->Ability_GetManaCost(finger_)) return;

    const float range = api->Ability_GetCastRange(finger_);
    Vec3 origin = api->Entity_GetAbsOrigin(me_);
    // B2: последовательный радиус-запрос вместо снапшота + .par().
    Handle buf[24]{};
    size_t n = api->Heroes_InRadius(origin, range, api->Entity_GetTeamNum(me_),
                                    Enum::TeamType::Enemy, true, true,
                                    buf, 24);
    for (size_t i = 0; i < n; ++i) {
      if (!api->Entity_IsAlive(buf[i])) continue;
      if (api->NPC_HasState(buf[i], Enum::ModifierState::MagicImmune)) continue;
      // B3: прямой Order_Submit без фазы Orders и без ExpectedState.
      // Имена полей — по реальному ABI (см. types.hpp:1153):
      // order/issuer/target_unit/ability, а не unit/target/type.
      OrderEvent ord{};
      ord.order = Enum::UnitOrder::CastTarget;
      ord.issuer = me_;
      ord.ability = finger_;
      ord.target_unit = buf[i];
      api->Order_Submit(ord, /*priority=*/0, /*ttl_ms=*/50);
      return; // один ордер на тик — humanizer-гейт вручную
    }
  }
};
