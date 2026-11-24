#include "CraftPanel.hpp"
#include <Craft/Craft.hpp>
#include <imgui.h>

void CraftPanel::draw() {
  ImGui::Begin("DEBUG");
  ImGui::Text("FPS: %.1f", ImGui::GetIO().Framerate);
  ImGui::Separator();
  ImGui::ColorEdit3("Clear Color", clearColor);
  ImGui::SliderFloat("XPos", &xOffset, -10.0, 10.0);
  ImGui::SliderFloat("YPos", &yOffset, -10.0, 10.0);
  ImGui::SliderFloat("size", &size, -10.0, 10.0);

  craft->shader().setVec2("offset", xOffset, yOffset);
  craft->shader().setFloat("size", size);

  craft->setBackgroundColor(clearColor[0], clearColor[1], clearColor[2], 1.0f);

  ImGui::End();
}
