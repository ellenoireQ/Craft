#pragma once

#include "Craft/Craft.hpp"

class CraftPanel {
private:
  Craft *craft;
  float clearColor[3] = {1.0f, 1.0f, 1.0f};
  float xOffset = 1.0f, yOffset = 1.0f;
  float size = 1.0f;

public:
  CraftPanel(Craft &craft) : craft(&craft) {}
  void draw();
};
