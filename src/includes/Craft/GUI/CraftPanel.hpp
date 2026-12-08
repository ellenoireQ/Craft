#pragma once

#include "Craft/Craft.hpp"
#include "Craft/Grid.hpp"
#include "Craft/Shapes/Triangle.hpp"
#include <imgui.h>

namespace craft {

struct Panel {
  Shapes *obj = nullptr;
};

class CraftPanel {
private:
  Craft *craft;
  Triangle *triangle;
  Grid *grid;
  Panel panel;
  float clearColor[3] = {1.0f, 1.0f, 1.0f};

public:
  CraftPanel(Craft &craft, Triangle &triangle, Grid &grid)
      : craft(&craft), triangle(&triangle), grid(&grid) {}
  void draw() {
    bool enabledGrid = grid->isEnabled();
    ImGui::Begin("DEBUG");
    ImGui::Text("FPS: %.1f", ImGui::GetIO().Framerate);
    ImGui::Separator();
    ImGui::ColorEdit3("Clear Color", clearColor);
    ImGui::SliderFloat("XPos", &triangle->shape.state.x, -10.0f, 10.0f);
    ImGui::SliderFloat("YPos", &triangle->shape.state.y, -10.0f, 10.0f);
    ImGui::SliderFloat("Size", &triangle->shape.state.size, 0.1f, 5.0f);
    ImGui::PushStyleColor(ImGuiCol_CheckMark, ImVec4(1.0f, 1.0f, 1.0f, 1.0f));
    if (ImGui::Checkbox("Enable plane", &enabledGrid)) {
      if (enabledGrid)
        grid->enable();
      else
        grid->disable();
    }
    ImGui::PopStyleColor();
    ImGui::Separator();

    auto items = craft->shapes();
    static int selectedIndex = 0;

    if (ImGui::BeginCombo("Select Shape",
                          items[selectedIndex]->label.c_str())) {
      for (int i = 0; i < items.size(); ++i) {
        const bool isSelected = (selectedIndex == i);

        if (ImGui::Selectable(items[i]->label.c_str(), isSelected)) {
          selectedIndex = i;
          panel.obj = items[selectedIndex];
        }

        if (isSelected) {
          ImGui::SetItemDefaultFocus();
        }
      }
      ImGui::EndCombo();
    }

    ImGui::Text("Shapes: %zu", craft->shapes().size());
    for (const Shapes *shape : craft->shapes())
      if (shape->shape != CGL_LINE)
        ImGui::BulletText("id #%ld", shape->id);

    if (ImGui::Button("Reset"))
      triangle->reset();

    craft->setBackgroundColor(clearColor[0], clearColor[1], clearColor[2],
                              1.0f);
    ImGui::End();
  }
};

} // namespace craft
