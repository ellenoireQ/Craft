#pragma once

#include <Craft/Logger.hpp>
#include <imgui.h>

namespace craft {
class LogWindow {
private:
  bool autoScroll = true;
  ImGuiTextFilter filter;

public:
  bool open = true;

  void draw() {
    if (!open)
      return;

    if (!ImGui::Begin("Craft Log", &open)) {
      ImGui::End();
      return;
    }

    if (ImGui::Button("Clear"))
      LogBuffer::clear();
    ImGui::SameLine();
    ImGui::Checkbox("Auto-scroll", &autoScroll);
    ImGui::SameLine();
    filter.Draw("Filter", 180.0f);

    ImGui::Separator();

    const auto &lines = LogBuffer::lines();
    ImGui::BeginChild("LogLines", ImVec2(0, 0), ImGuiChildFlags_None,
                      ImGuiWindowFlags_HorizontalScrollbar);
    for (const auto &line : lines) {
      if (filter.PassFilter(line.c_str()))
        ImGui::TextUnformatted(line.c_str());
    }
    if (autoScroll && ImGui::GetScrollY() >= ImGui::GetScrollMaxY())
      ImGui::SetScrollHereY(1.0f);
    ImGui::EndChild();

    ImGui::End();
  }
};

} // namespace craft
