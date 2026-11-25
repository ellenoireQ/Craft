#pragma once

#include <glad/glad.h>

struct TriangleState {
  float x = 0.0f;
  float y = 0.0f;
  float size = 1.0f;
};

class Triangle {
private:
  unsigned int VAO = 0;
  unsigned int VBO = 0;

public:
  TriangleState state;

  Triangle() = default;
  void setup();
  void draw();

  void move(float dx, float dy);

  void reset();

  ~Triangle();
};
