#pragma once
#include <Craft/Craft.hpp>
#include <Craft/Shapes/Line.hpp>
#include <vector>

namespace craft {

class Grid {
private:
  bool state = false;
  Line lineX;
  Line lineY;
  std::vector<Pointer<Line>> xPow;
  std::vector<Pointer<Line>> yPow;

public:
  int setup(Craft &craft, int shader_id) {
    constexpr float planeDepth = -0.01f;
    if (lineX.setup(craft.coord(1.0, 0.0, planeDepth), craft, shader_id) != 0 ||
        lineY.setup(craft.coord(0.0, 1.0, planeDepth), craft, shader_id) != 0)
      return -1;

    for (int i = -9; i <= 9; ++i) {
      if (i == 0)
        continue;

      float position = i / 10.0f;

      auto vertical = Pointer<Line>();
      if (vertical->setup(
              {position, -1.0f, planeDepth, position, 1.0f, planeDepth}, craft,
              shader_id) != 0)
        return -1;
      xPow.push_back(std::move(vertical));

      auto horizontal = Pointer<Line>();
      if (horizontal->setup(
              {-1.0f, position, planeDepth, 1.0f, position, planeDepth}, craft,
              shader_id) != 0)
        return -1;
      yPow.push_back(std::move(horizontal));
    }
    return 0;
  }

  void draw() {
    if (!state)
      return;

    lineX.draw(2.0f);
    lineY.draw(3.0f);

    for (auto &line : xPow)
      line->draw();
    for (auto &line : yPow)
      line->draw();
  }

  void enable() { state = true; }
  void disable() { state = false; }
  bool isEnabled() const { return state; }

  void release() {
    lineX.release();
    lineY.release();
    for (auto &line : xPow)
      line->release();
    for (auto &line : yPow)
      line->release();
  }
};

} // namespace craft
