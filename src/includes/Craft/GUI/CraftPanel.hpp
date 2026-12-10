#pragma once

#include <Craft/Craft.hpp>
#include <Craft/Grid.hpp>
#include <Craft/Logger.hpp>
#include <Craft/Shapes/Triangle.hpp>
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
  std::vector<Triangle> t_x;
  bool showDebug = true;
  float clearColor[3] = {1.0f, 1.0f, 1.0f};
  float triangleColor[4] = {1.0f, 0.5f, 0.2f, 1.0f};

public:
  CraftPanel(Craft &craft, Triangle &triangle, Grid &grid)
      : craft(&craft), triangle(&triangle), grid(&grid) {}

  std::vector<Triangle> getShapes() { return t_x; }

  void draw() {
    bool enabledGrid = grid->isEnabled();

    if (ImGui::BeginMainMenuBar()) {
      if (ImGui::BeginMenu("View")) {
        ImGui::MenuItem("Debug Panel", nullptr, &showDebug);
        if (ImGui::MenuItem("Plane", nullptr, &enabledGrid)) {
          if (enabledGrid)
            grid->enable();
          else
            grid->disable();
        }
        ImGui::Separator();
        if (ImGui::MenuItem("Reset Triangle"))
          triangle->reset();
        ImGui::EndMenu();
      }
      ImGui::EndMainMenuBar();
    }

    craft->setBackgroundColor(clearColor[0], clearColor[1], clearColor[2],
                              1.0f);

    if (ImGui::Begin("DEBUG", &showDebug)) {
      ImGui::Text("FPS: %.1f", ImGui::GetIO().Framerate);

      if (ImGui::CollapsingHeader("Scene", ImGuiTreeNodeFlags_DefaultOpen)) {
        ImGui::ColorEdit3("Clear Color", clearColor);
        ImGui::PushStyleColor(ImGuiCol_CheckMark,
                              ImVec4(1.0f, 1.0f, 1.0f, 1.0f));
        if (ImGui::Checkbox("Enable plane", &enabledGrid)) {
          if (enabledGrid)
            grid->enable();
          else
            grid->disable();
        }
        ImGui::PopStyleColor();
      }

      /**
       * ID: "Object Spawner"
       * Spawn a object with different shapes type in one place
       *
       * TODO: Creating a feature to drawing shapes, targeted features:
       * - Drawing a shapes with current mouse pointer location
       * - Creating and deleting the shapes
       */
      if (ImGui::CollapsingHeader("Draw shapes",
                                  ImGuiTreeNodeFlags_DefaultOpen)) {
        if (ImGui::BeginTable("Shapes", 3)) {
          ImGui::TableNextColumn();
          if (ImGui::Button("Triangle")) {
            Triangle t_xt;
            int triangleShader = craft->buildShader("src/glsl/shader.glsl");
            if (t_xt.setup(*craft, triangleShader) != 0) {
              CRAFT_LOG("Object Spawner: returning " << -1);
            }
            t_x.push_back(t_xt);
            if (t_xt.draw()) {
              CRAFT_LOG("Object Spawner: spawning a triangle is successful");
              t_xt.shape.state.x = 1.553f;
              CRAFT_LOG(t_xt.shape.state.x);
            }
          }
          if (ImGui::IsItemHovered()) {
            ImGui::SetTooltip("Draw a Triangle");
          }

          ImGui::TableNextColumn();
          if (ImGui::Button("Cube")) {
          }
          if (ImGui::IsItemHovered()) {
            ImGui::SetTooltip("Draw a Cube");
          }

          ImGui::TableNextColumn();
          if (ImGui::Button("Line")) {
          }
          if (ImGui::IsItemHovered()) {
            ImGui::SetTooltip("Draw a Line");
          }

          ImGui::EndTable();
        }
      }

      if (ImGui::CollapsingHeader("Triangles",
                                  ImGuiTreeNodeFlags_DefaultOpen)) {
        ImGui::SliderFloat("XPos", &triangle->shape.state.x, -10.0f, 10.0f);
        ImGui::SliderFloat("YPos", &triangle->shape.state.y, -10.0f, 10.0f);
        ImGui::SliderFloat("Size", &triangle->shape.state.size, 0.1f, 5.0f);
        if (ImGui::Button("Reset"))
          triangle->reset();

        ImGui::ColorEdit4("Choose a colors", triangleColor);
        craft->shader(0).use();
        craft->shader(0).setVec4("uFragColor", triangleColor[0],
                                 triangleColor[1], triangleColor[2],
                                 triangleColor[3]);
      }

      if (ImGui::CollapsingHeader("Shapes", ImGuiTreeNodeFlags_DefaultOpen)) {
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

        ImGui::Text("Shapes: %zu", items.size());
        for (const Shapes *shape : items)
          if (shape->shape != CGL_LINE)
            ImGui::BulletText("id #%ld", shape->id);
      }
    }
    ImGui::End();
  }
};

} // namespace craft
