#include "Triangle.hpp"

// Every single each vertex the size is 4 bytes (sizeof(float))
// stride = vertIndex x 4
// layout: {0, 4, 8}
static float vertices[] = {-0.5f, -0.5f, 0.0f, //
                           0.5f,  -0.5f, 0.0f, //
                           0.0f,  0.5f,  1.0f};

void Triangle::setup() {
  glGenVertexArrays(1, &VAO);
  glGenBuffers(1, &VBO);

  glBindVertexArray(VAO);

  glBindBuffer(GL_ARRAY_BUFFER, VBO);
  glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STREAM_DRAW);

  glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void *)0);
  glEnableVertexAttribArray(0);
}

void Triangle::draw() {
  glBindVertexArray(VAO);
  glDrawArrays(GL_TRIANGLES, 0, 3);
}

void Triangle::move(float dx, float dy) {
  state.x += dx;
  state.y += dy;
}

void Triangle::reset() {
  state.x    = 0.0f;
  state.y    = 0.0f;
  state.size = 1.0f;
}

Triangle::~Triangle() {
  glDeleteVertexArrays(1, &VAO);
  glDeleteBuffers(1, &VBO);
}
