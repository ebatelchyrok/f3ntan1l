// SAM-126: Lion-комбо в форме §3.1 (Plugin<T>, Tick<TickPhase::X>).
//
// Новая форма: хост находит Think/Orders/OnEvent по сигнатурам, фаза тика и
// affinity — в типе. Think решает (фаза Think, ордеров у неё нет), выдача —
// только в Orders: Think копит через PhaseGate::SubmitPhased, Orders
// сбрасывает через PhaseGate::FlushPhased. Вне Orders фазы ордер физически
// не уходит (строгий маяк PhaseBeacon).
//
// Low-level эквивалент каждого шага:
//   Think      — подписка Topic::OnUpdate + PhaseBeacon::Current() == Think
//   SubmitPhased — PhaseBeacon==Orders ? Order_Submit : pending.Push
//   Orders     — подписка Topic::OnUpdate с гейтом маяка Orders +
//                FlushPhased (Order_Submit по очереди)
// Точка входа — инстанцирование dota::PluginEntry (не макрос DOTA_SCRIPT);
// ручной DotaPluginEntry остаётся первоклассным (см. plugin-authoring.md).
//
// Цели плагинов/BUCK подхватывают файл автоматически (Direct + COFF).

#include <dota/heroes/lion.hpp>
#include <dota/plugin.hpp>

using namespace dota;
using namespace dota::literals;

struct Sam126LionCombo {
  // Один незавершённый ордер: не копим очередь поверх недовыданного.
  fn::Vec<OrderEvent, 4> pending_{};

  size_t PendingSize() const noexcept { return pending_.Size(); }

  void Think(Tick<TickPhase::Think>, WorldView &w) {
    if (!pending_.Empty())
      return;
    CHero me = w.LocalHero();
    if (!me || !me.IsAlive())
      return;
    if (auto lion = me.As<heroes::Lion>()) {

      CAbility finger = me.Ability(AbilityId::LionFingerOfDeath);
      if (!finger)
        return;
      const Distance range = finger.Range() + 150_u;
      for (CHero foe : w.Heroes()
                           .EnemiesOf(me)
                           .Alive()
                           .NotDormant()
                           .ExcludeIllusions()
                           .InRadiusOf(me, range)) {
        if (foe.IsMagicImmune() || foe.IsLinkensProtected())
          continue;
        const float need = foe.EffectiveHP(Enum::DamageType::Magical);
        const float have = finger.Special(SpecialKey::Damage);
        if (have < need)
          continue;
        if (!finger.JudgeOn(me, foe).Ok())
          continue;
        // Тот же OrderEvent, что собрал бы CAbility::SubmitAbilityOrder
        // (CastTarget, issuer/target/ability/queue/show_effects/execute_fast),
        // но через фазовый гейт: вне Orders — в pending_, не на верб.
        OrderEvent ev{};
        ev.order = OrderType::CastTarget;
        ev.issuer = me.Id();
        ev.ability = finger.Id();
        ev.target_unit = foe.Id();
        ev.queue = false;
        ev.show_effects = true;
        ev.execute_fast = false;
        ev.is_from_script = true;
        PhaseGate::SubmitPhased(ev, pending_);
        return;
      }
    }
  }

  void Orders(Tick<TickPhase::Orders>, WorldView &) {
    PhaseGate::FlushPhased(pending_);
  }

  bool OnLoad() { return true; }
  void OnUnload() { pending_.Clear(); }
};

inline constexpr auto kSam126Lion = Plugin<Sam126LionCombo>{
    .name = "Lion combo",
    .lane_weight = 1,
};

DOTA_EXPORT_ATTR bool DotaPluginEntry(const dota::detail::CoreApiTable *api,
                                      dota::PluginCallbacks *out_cb) {
  return dota::PluginEntry(api, out_cb, kSam126Lion);
}

// SAM-160: ручной паттерн манифеста групп (в DOTA_SCRIPT* это делает макрос):
// хост читает символ при загрузке и гейтит группы через host::AbiGateCheck.
DOTA_EXPORT_ATTR const char
    DotaPluginAbiRequires[] = DOTA_ABI_REQUIRES_DEFAULT_LITERAL;
