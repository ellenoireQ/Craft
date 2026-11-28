#pragma once
#include "Craft/Craft.hpp"
#include "Craft/Shapes/Line.hpp"

class Grid {
private:
  bool state = false;
  Line lineX;
  Line lineY;

public:
  void setup(Craft &craft) {
    lineX.setup(craft.coord(1.0, 0.0, 0.0));
    lineY.setup(craft.coord(0.0, 1.0, 0.0));
  }

  void draw() {
    if (!state)
      return;

    lineX.draw(2.0f);
    lineY.draw(3.0f);
  }

  void enable() { state = true; }
  void disable() { state = false; }
  bool isEnabled() const { return state; }

  void release() {
    lineX.release();
    lineY.release();
  }
};
