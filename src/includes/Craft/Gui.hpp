#pragma once
#include <glad/glad.h>
//
#include <GLFW/glfw3.h>

#include "GUI/CraftPanel.hpp"

#include <memory>

class Gui {
  std::unique_ptr<CraftPanel> craftPanel;

public:
  void init(GLFWwindow *window, Craft &craft);
  void draw();
  void beginFrame();
  void endFrame();
  void shutdown();
};
