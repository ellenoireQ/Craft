#pragma once

#include <Craft/Craft.hpp>
#include <glad/glad.h>

namespace craft {

static float verticesCube[] = {
    0.5f,  0.5f,  0.0f, // top right
    0.5f,  -0.5f, 0.0f, // bottom right
    -0.5f, -0.5f, 0.0f, // bottom left
    -0.5f, 0.5f,  0.0f  // top left
};
static unsigned int indices[] = {0, 1, 3, 1, 2, 3};

class Cube {
private:
  Craft *owner = nullptr;

public:
  Shapes shape;
  bool isAvailable = false;

  int setup(Craft &craft, int shader_id) {
    shape.shape = CGL_CUBE;
    shape.shader_id = shader_id;
    glGenVertexArrays(1, &shape.VAO);
    glGenBuffers(1, &shape.VBO);
    glGenBuffers(1, &shape.EBO);

    glBindVertexArray(shape.VAO);

    glBindBuffer(GL_ARRAY_BUFFER, shape.VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(verticesCube), verticesCube,
                 GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, shape.EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices,
                 GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float),
                          (void *)0);
    glEnableVertexAttribArray(0);

    owner = &craft;
    CRAFT_LOG("shader_id: " << shape.shader_id);
    int result = craft.m_register(shape);
    isAvailable = result == 0;
    return result;
  }

  void draw() {
    glBindVertexArray(shape.VAO);
    glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
    glBindVertexArray(0);
  }

  void move(float dx, float dy) {
    shape.state.position.x() += dx;
    shape.state.position.y() += dy;
  }

  void reset() {
    shape.state.position.x() = 0.0f;
    shape.state.position.y() = 0.0f;
    shape.state.size = 1.0f;
  }

  ~Cube() {
    if (owner)
      owner->m_unregister(shape);
    glDeleteVertexArrays(1, &shape.VAO);
    glDeleteBuffers(1, &shape.VBO);
    glDeleteBuffers(1, &shape.EBO);
  }
};

} // namespace craft
