// The smallest plugin. Read sdk/include/dota/script.hpp for the rest of the map.
// Build lands in the COFF object plugins:first_script_obj.

#include <dota/script.hpp>
#include <dota/detail/abi_autogen.hpp>
#include <dota/inspector_plugin.hpp>

using namespace dota;
using namespace dota::literals;

struct FirstScriptConfig {
  bool enabled = true;
  int32_t report_period_s = 2;
  float spot_radius = 1200.0f;
};

class FirstScript {
  FirstScriptConfig config_{};
  script::Every report_{2.0_s};

public:
  bool OnLoad() {
    Log::Info("first script loaded");
    dota::RegisterInspectorPlugin(dota::detail::g_Api, "first_script", &config_);
    return true;
  }

  void OnUnload() {
    if (dota::detail::g_Api && dota::detail::g_Api->Inspector_UnregisterPlugin)
      dota::detail::g_Api->Inspector_UnregisterPlugin(
          dota::Hash("first_script"));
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
