// Easy script for newcomers: last-hit + harass + buy + draw.
// Only dota::dx + script helpers. No Schema, no Hash32, no Result/Option.
//
// Copy to plugins/my_first_script.cpp, rename class, then:
//   just build-plugins   (or just build)
// Enable the "easy/" menu page in game, values hot-reload + persist.
//
// What this shows in 90 lines:
//   Me / World / TryLastHit / Enemies / TryCastOn / TryBuy / Render / Toggle

#include <dota/script.hpp>

#include <dota/generated/easy_config.gen.hpp>

using namespace dota;
using namespace dota::literals;

class EasyScript {
  script::Every report_{2.0_s};
  // Generated from tools/codegen-cue/manifest_easy.cue
  // (`just gen-config easy`); edit the manifest, not the members.
  script::config::EasyConfig config_;

public:
  bool OnLoad() {
    Log::Info("easy script loaded: farm with TryLastHit, harass when rich");
    return true;
  }

  void OnUpdate() {
    if (!dx::InGame() || !config_.enabled_.Get()) return;
    CHero me = dx::MyHero();
    if (!dx::Ready(me)) return;

    // 1. Money first: last-hit wins over harass.
    if (dx::TryLastHit(me)) return;

    // 2. Harass: cheapest ready nuke when healthy and enemy close.
    const float radius = config_.radius_.Get();
    if (dx::HpPct(me) > 0.45f) {
      for (CHero enemy : dx::Enemies(me, radius)) {
        if (dx::HpPct(enemy) < config_.harass_hp_pct_.Get()) continue;
        if (dx::TryNuke(me, enemy)) return;
        if (auto hex = me.Item<items::Sheepstick>()) {
          if (dx::TryCastOn(*hex, enemy)) return;
        }
        break;  // one decision per tick is enough
      }
    }

    // 3. Spend gold without opening the shop manually.
    if (Players::Local().TotalGold().amount > 2000) dx::TryBuy(ItemId::Blink);

    // 4. Status once per 2s, no allocations.
    if (report_.Due()) {
      fn::StrBuf<96> msg;
      msg << "easy: hp=" << static_cast<int>(dx::HpPct(me) * 100.0f)
          << "% foes=" << static_cast<uint32_t>(dx::EnemiesNear(me, radius));
      Log::Info(msg.View());
    }
  }

  void OnDraw() {
    if (!config_.enabled_.Get()) return;
    CHero me = dx::MyHero();
    if (!dx::Ready(me)) return;
    Render::Circle3D(me.Pos().ValueOr(Vector{}), Distance{config_.radius_.Get()},
                     Color{80, 180, 255, 160});
  }
};

DOTA_SCRIPT(EasyScript)
