#pragma once

#include <Craft/Craft.hpp>
#include <Craft/GUI/LogWindow.hpp>
#include <Craft/Grid.hpp>
#include <Craft/Logger.hpp>
#include <Craft/Shapes/Shape.hpp>
#include <imgui.h>

namespace craft {

struct Panel {
  Shapes *obj = nullptr;
};

class CraftPanel {
private:
  Craft *craft;
  Shape *triangle;
  Grid *grid;
  Panel panel;
  LogWindow logWindow;
  std::vector<Pointer<Shape>> t_x;
  bool showDebug = true;
  float clearColor[3] = {1.0f, 1.0f, 1.0f};
  float triangleColor[4] = {1.0f, 0.5f, 0.2f, 1.0f};

public:
  CraftPanel(Craft &craft, Grid &grid) : craft(&craft), grid(&grid) {}

  std::vector<Pointer<Shape>> &getShapes() { return t_x; }

  void draw() {
    bool enabledGrid = grid->isEnabled();

    if (ImGui::BeginMainMenuBar()) {
      if (ImGui::BeginMenu("View")) {
        ImGui::MenuItem("Debug Panel", nullptr, &showDebug);
        ImGui::MenuItem("Craft Log", nullptr, &logWindow.open);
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

      if (ImGui::CollapsingHeader("Scene")) {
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
       * - [x] Drawing a shapes with current mouse pointer location
       * - Creating and deleting the shapes
       */
      if (ImGui::CollapsingHeader("Draw shapes")) {
        if (ImGui::BeginTable("Shapes", 3)) {
          ImGui::TableNextColumn();
          if (ImGui::Button("Triangle")) {
            auto t_xt = Pointer<Shape>();
            int triangleShader = craft->buildShader("src/glsl/shader.glsl");
            if (t_xt->setup(*craft, triangleShader, CGL_TRIANGLE) != 0) {
              CRAFT_LOG("Object Spawner: returning " << -1);
            } else {
              t_x.push_back(std::move(t_xt));
              CRAFT_LOG("Object Spawner: spawning a triangle is successful");
            }
          }
          if (ImGui::IsItemHovered()) {
            ImGui::SetTooltip("Draw a Triangle");
          }

          ImGui::TableNextColumn();
          if (ImGui::Button("Cube")) {
            auto c_xt = Pointer<Shape>();
            int cubeShader = craft->buildShader("src/glsl/cube.glsl");
            if (c_xt->setup(*craft, cubeShader, CGL_CUBE) != 0) {
              CRAFT_LOG("Object Spawner: returning " << -1);
            } else {
              t_x.push_back(std::move(c_xt));
              CRAFT_LOG("Object Spawner: spawning a cube is successful");
            }
          }
          if (ImGui::IsItemHovered()) {
            ImGui::SetTooltip("Draw a Cube");
          }

          ImGui::TableNextColumn();
          if (ImGui::Button("Line")) {
            auto l_xt = Pointer<Shape>();
            int lineShader = craft->buildShader("src/glsl/line.glsl");
            if (l_xt->setup(*craft, lineShader, CGL_LINE,
                            {-0.5f, 0.0f, 0.0f, 0.5f, 0.0f, 0.0f}) != 0) {
              CRAFT_LOG("Object Spawner: returning " << lineShader);
            } else {
              t_x.push_back(std::move(l_xt));
              CRAFT_LOG("Object Spawner: spawning a line is successful");
            }
          }
          if (ImGui::IsItemHovered()) {
            ImGui::SetTooltip("Draw a Line");
          }

          ImGui::EndTable();
        }
      }

      if (ImGui::CollapsingHeader("Shape properties")) {
        if (panel.obj != nullptr) {
          ImGui::SliderFloat("XPos", &panel.obj->state.position.x(), -10.0f,
                             10.0f);
          ImGui::SliderFloat("YPos", &panel.obj->state.position.y(), -10.0f,
                             10.0f);
          ImGui::SliderFloat("Size", &panel.obj->state.size, 0.1f, 5.0f);
          CRAFT_LOG("Position X: " << panel.obj->state.position.x()
                                   << "Position Y: "
                                   << panel.obj->state.position.y());
        }

        if (ImGui::Button("Reset"))
          triangle->reset();

        ImGui::ColorEdit4("Choose a colors", triangleColor);
        craft->shader(0).use();
        craft->shader(0).setVec4("uFragColor", triangleColor[0],
                                 triangleColor[1], triangleColor[2],
                                 triangleColor[3]);
      }

      if (ImGui::CollapsingHeader("Shapes")) {
        auto &items = craft->shapes();
        static int selectedIndex = 0;

        if (ImGui::BeginCombo("Shape selector",
                              (items[selectedIndex]->shape != CGL_LINE)
                                  ? items[selectedIndex]->label.c_str()
                                  : "Select a shape")) {
          for (int i = 0; i < items.size(); ++i) {
            const bool isSelected = (selectedIndex == i);
            if (items[i]->shape != CGL_LINE) {
              if (ImGui::Selectable(items[i]->label.c_str(), isSelected)) {
                selectedIndex = i;
                panel.obj = items[selectedIndex];
                CRAFT_LOG("Shape Selector: selected " << panel.obj->label);
              }
            }

            if (isSelected) {
              ImGui::SetItemDefaultFocus();
            }
          }
          ImGui::EndCombo();
        }

        ImGui::Text("Shapes: %zu", items.size());
        for (const auto &shape : items)
          if (shape->shape != CGL_LINE)
            ImGui::BulletText("id #%ld", shape->id);
      }
    }
    ImGui::End();

    logWindow.draw();
  }
};

} // namespace craft
