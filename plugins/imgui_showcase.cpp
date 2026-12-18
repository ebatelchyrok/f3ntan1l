// ImGui overlay showcase: exercises the dota::ui facade (Ui_* ABI) from both
// Direct .dll and CRT-free COFF .obj builds. No imgui.h here by design.

#include <dota/script.hpp>

using namespace dota;

class ImguiShowcase {
  bool open_ = true;
  bool enabled_ = true;
  float speed_ = 0.5f;
  int32_t level_ = 3;
  int32_t mode_ = 0;
  Color tint_{80, 180, 255, 255};
  char name_[64]{};
  float history_[32]{};
  uint32_t tick_ = 0;
  float progress_ = 0.35f;

public:
  bool OnLoad() {
    open_ = true;
    return true;
  }

  void OnDraw() {
    ui::SetNextWindowPos(Vec2{40.0f, 40.0f});
    ui::SetNextWindowSize(Vec2{460.0f, 420.0f});
    if (ui::Window win{"ImGui Showcase", &open_}) {
      if (ui::MenuBar bar{}) {
        if (ui::Menu file{"File"}) {
          if (ui::MenuItem("Reset demo", "Ctrl+R").pressed) {
            speed_ = 0.5f;
            level_ = 3;
            mode_ = 0;
            progress_ = 0.35f;
          }
        }
        if (ui::Menu tools{"Tools", false}) {
          ui::Text("disabled menu body");
        }
      }
      ui::Text("Fentanyl Ui_* overlay (host ImGui, POD ABI only)");
      ui::TextColored(Color{120, 255, 150, 255},
                      "facade: dota::ui, no imgui.h");
      ui::Separator();

      ui::Checkbox("Enabled", enabled_);
      ui::SliderFloat("Speed", speed_, 0.0f, 2.0f);
      ui::SliderInt("Level", level_, 1, 30);
      ui::Combo("Mode", mode_, {"Alpha", "Beta", "Gamma"});
      ui::InputText("Name", name_);
      ui::ColorEdit("Tint", tint_);

      if (ui::Button("Reset", Vec2{ui::Dp(120.0f), ui::Dp(0.0f)}).pressed) {
        speed_ = 0.5f;
        level_ = 3;
        mode_ = 0;
        progress_ = 0.35f;
      }
      ui::SameLine();
      ui::Text("tick counter below");
      ui::NewLine();
      ui::Spacing();

      {
        ui::StyleColor accent{UiStyleColor::Accent, tint_};
        ui::ProgressBar(progress_, Vec2{0.0f, 0.0f});
      }

      history_[tick_ % 32] = speed_;
      ++tick_;
      ui::PlotLines("speed history", {history_, 32});

      if (ui::Tree node{"Details"}) {
        ui::Text("hovered item rect is outlined by the test");
        if (ui::CollapsingHeader("More")) {
          ui::Text("nested header body");
          (void)ui::IsItemHovered();
          (void)ui::IsItemClicked();
          (void)ui::GetItemRect();
          (void)ui::GetCursorScreenPos();
        }
      }

      if (ui::Child pane{"pane", Vec2{0.0f, 0.0f}}) {
        ui::Text("child pane");
      }

      if (ui::Table tbl{"stats", 2,
                        UiTableFlags::Borders | UiTableFlags::RowBg}) {
        ui::TableSetupColumn("Key", 0, 160.0f);
        ui::TableSetupColumn("Value", 0, 0.0f);
        ui::TableNextRow();
        ui::TableNextColumn();
        ui::Text("speed");
        ui::TableNextColumn();
        ui::TextColored(tint_, "live");
      }

      ui::PushId("showcase");
      ui::PopId();
      (void)ui::WantCaptureMouse();
      (void)ui::WantCaptureKeyboard();

      if (ui::TabBar tabs{"showcase_tabs"}) {
        if (ui::TabItem tab0{"Widgets"}) {
          ui::TextWrapped("Wrapped: sliders, drags, inputs and selects share "
                          "one POD UiResponse path.");
          ui::BulletText("drag + input row below");
          ui::DragFloat("DragSpeed", speed_, 0.01f, 0.0f, 2.0f);
          ui::DragInt("DragLevel", level_, 1.0f, 1, 30);
          ui::InputInt("InputLevel", level_);
          ui::InputFloat("InputSpeed", speed_);
          ui::LabelText("Mode", mode_ == 0 ? "Alpha" : "Beta");
          ui::SeparatorText("pickers");
          bool sel = (mode_ == 1);
          if (ui::Selectable("Beta option", sel).pressed)
            mode_ = sel ? 1 : 0;
          if (ui::RadioButton("Alpha radio", mode_ == 0).pressed)
            mode_ = 0;
          if (ui::Button("Hover me").hovered)
            ui::SetTooltip("showcase tooltip");
        }
        if (ui::TabItem tab1{"List"}) {
          if (ui::ListBox box{"history", Vec2{0.0f, 60.0f}}) {
            for (int i = 0; i < 4; ++i) {
              bool s = (i == (tick_ % 4));
              (void)ui::Selectable("entry", s);
            }
          }
          ui::InputTextMultiline("Notes", name_);
        }
      }
    }
  }
};

DOTA_SCRIPT(ImguiShowcase)
