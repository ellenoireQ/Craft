#pragma once

#include "Craft/Craft.hpp"
#include "Craft/Shapes/Triangle.hpp"

class CraftPanel {
private:
  Craft    *craft;
  Triangle *triangle;
  float     clearColor[3] = {1.0f, 1.0f, 1.0f};

public:
  CraftPanel(Craft &craft, Triangle &triangle)
      : craft(&craft), triangle(&triangle) {}
  void draw();
};
