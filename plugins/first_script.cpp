// The smallest plugin. Read sdk/include/dota/script.hpp for the rest of the map.
// Build lands in the COFF object plugins:first_script_obj.

#include <dota/script.hpp>

using namespace dota;
using namespace dota::literals;

class FirstScript {
  script::Every report_{2.0_s};

public:
  bool OnLoad() {
    Log::Info("first script loaded");
    return true;
  }

  void OnUpdate() {
    if (!script::Playing())
      return;
    CHero me = script::Me();
    if (!me || !me.IsAlive())
      return;
    if (!report_.Due())
      return;

    fn::StrBuf<96> msg;
    msg << "enemies within 1200: "
        << static_cast<uint32_t>(script::EnemyHeroesNear(me, 1200_u));
    Log::Info(msg.View());
  }

  void OnDraw() {
    CHero me = script::Me();
    if (!me || !me.IsAlive())
      return;
    Render::Circle3D(me.Pos().ValueOr(Vector{}), 1200_u, Color{80, 180, 255, 160});
  }
};

DOTA_SCRIPT(FirstScript)
