#pragma once
#include <glad/glad.h>
//
#include <GLFW/glfw3.h>

#include <Craft/Grid.hpp>
#include <Craft/GUI/CraftPanel.hpp>
#include <Craft/Shapes/Triangle.hpp>

#include <memory>
#include <imgui.h>
#include <imgui_impl_glfw.h>
#include <imgui_impl_opengl3.h>

namespace craft {

class Gui {
  std::unique_ptr<CraftPanel> craftPanel;

public:
  void init(GLFWwindow *window, Craft &craft, Triangle &triangle, Grid &grid) {
    craftPanel = std::make_unique<CraftPanel>(craft, triangle, grid);

    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO &io = ImGui::GetIO();
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
    ImGui::StyleColorsDark();
    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init("#version 330");
  }

  void draw() { craftPanel->draw(); }
  void beginFrame() {
    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplGlfw_NewFrame();
    ImGui::NewFrame();
  }
  void endFrame() {
    ImGui::Render();
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
  }
  void shutdown() {
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();
  }
};

} // namespace craft
