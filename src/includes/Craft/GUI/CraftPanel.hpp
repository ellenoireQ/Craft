#pragma once

#include "Craft/Craft.hpp"
#include "Craft/Grid.hpp"
#include "Craft/Shapes/Triangle.hpp"

class CraftPanel {
private:
  Craft *craft;
  Triangle *triangle;
  Grid *grid;
  float clearColor[3] = {1.0f, 1.0f, 1.0f};

public:
  CraftPanel(Craft &craft, Triangle &triangle, Grid &grid)
      : craft(&craft), triangle(&triangle), grid(&grid) {}
  void draw();
};
