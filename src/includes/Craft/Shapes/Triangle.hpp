#pragma once

#include <glad/glad.h>

class Triangle {
private:
  unsigned int VAO = 0;
  unsigned int VBO = 0;

public:
  void setup();
  void draw();
  void move();
  ~Triangle();
};
