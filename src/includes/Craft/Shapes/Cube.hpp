#pragma once

#include "Craft/Craft.hpp"
#include <glad/glad.h>

namespace craft {

static float verticesCube[] = {
    0.5f,  0.5f,  0.0f, // top right
    0.5f,  -0.5f, 0.0f, // bottom right
    -0.5f, -0.5f, 0.0f, // bottom left
    -0.5f, 0.5f,  0.0f  // top left
};
static unsigned int indices[] = {0, 1, 3, 1, 2, 3};

struct CubeState {
  float x = 0.0f;
  float y = 0.0f;
  float size = 1.0f;
};

class Cube {
private:
  unsigned int VAO = 0;
  unsigned int VBO = 0;
  unsigned int EBO = 0;

public:
  CubeState state;

  int setup(Craft &craft) {
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
    glGenBuffers(1, &EBO);

    glBindVertexArray(VAO);

    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(verticesCube), verticesCube,
                 GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices,
                 GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float),
                          (void *)0);
    glEnableVertexAttribArray(0);

    return craft.m_register(Shapes{.id = 0,
                                   .x = state.x,
                                   .y = state.y,
                                   .size = state.size,
                                   .VBO = VBO,
                                   .VAO = VAO,
                                   .EBO = EBO});
  }

  void draw() {
    glBindVertexArray(VAO);
    glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
    glBindVertexArray(0);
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

  ~Cube() {
    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);
    glDeleteBuffers(1, &EBO);
  }
};

} // namespace craft
