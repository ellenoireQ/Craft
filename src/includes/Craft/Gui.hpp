#pragma once
#include <glad/glad.h>
//
#include <GLFW/glfw3.h>

#include "Craft/Grid.hpp"
#include "GUI/CraftPanel.hpp"
#include "Shapes/Triangle.hpp"

#include <memory>

class Gui {
  std::unique_ptr<CraftPanel> craftPanel;

public:
  void init(GLFWwindow *window, Craft &craft, Triangle &triangle, Grid &grid);
  void draw();
  void beginFrame();
  void endFrame();
  void shutdown();
};
