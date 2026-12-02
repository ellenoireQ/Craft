#pragma once

#include "Craft/Craft.hpp"
#include <glad/glad.h>

namespace craft {

// Every single each vertex the size is 4 bytes (sizeof(float))
// stride = vertIndex x 4
// layout: {0, 4, 8}
static float vertices[] = {-0.5f, -0.5f, 0.0f, //
                           0.5f,  -0.5f, 0.0f, //
                           0.0f,  0.5f,  1.0f};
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

  int setup(Craft &craft) {
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);

    glBindVertexArray(VAO);

    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STREAM_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float),
                          (void *)0);
    glEnableVertexAttribArray(0);

    return craft.m_register(Shapes{.id = 0,
                                   .x = state.x,
                                   .y = state.y,
                                   .size = state.size,
                                   .VBO = VBO,
                                   .VAO = VAO,
                                   .EBO = 0});
  }

  void draw() {
    glBindVertexArray(VAO);
    glDrawArrays(GL_TRIANGLES, 0, 3);
  }

  void move(float dx, float dy) {
    state.x += dx;
    state.y += dy;
  }

  void reset() {
    state.x = 0.0f;
    state.y = 0.0f;
    state.size = 1.0f;
  }

  ~Triangle() {
    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);
  }
};

} // namespace craft
