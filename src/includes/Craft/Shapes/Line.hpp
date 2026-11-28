#pragma once

#include <cstddef>
#include <glad/glad.h>

// Line: Draw single line with coordinate needed

// FIXME: When line drawn the line is going to Cube shape with X line stopped
// to zero, not to X>0. Vice Versa
class Line {
private:
  unsigned int VAO = 0;
  unsigned int VBO = 0;

public:
  void setup(float vertices[], size_t size) {
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);

    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, size, vertices, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float),
                          (void *)0);
    glEnableVertexAttribArray(0);
  }

  void draw() {
    glBindVertexArray(VAO);
    glDrawArrays(GL_LINES, 0, 2);
  }

  ~Line() {
    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);
  }
};
