#include "CraftPanel.hpp"
#include <Craft/Craft.hpp>
#include <imgui.h>

void CraftPanel::draw() {
  ImGui::Begin("DEBUG");
  ImGui::Text("FPS: %.1f", ImGui::GetIO().Framerate);
  ImGui::Separator();
  ImGui::ColorEdit3("Clear Color", clearColor);
  ImGui::SliderFloat("XPos", &triangle->state.x, -10.0f, 10.0f);
  ImGui::SliderFloat("YPos", &triangle->state.y, -10.0f, 10.0f);
  ImGui::SliderFloat("Size", &triangle->state.size, 0.1f, 5.0f);
  if (ImGui::Button("Reset"))
    triangle->reset();

  craft->shader().setVec2("offset", triangle->state.x, triangle->state.y);
  craft->shader().setFloat("size", triangle->state.size);

  craft->setBackgroundColor(clearColor[0], clearColor[1], clearColor[2], 1.0f);

  ImGui::End();
}
