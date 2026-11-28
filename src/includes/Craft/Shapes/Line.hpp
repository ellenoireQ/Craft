#pragma once

#include <glad/glad.h>

static float lineVertices[] = {-0.5f, -0.5f, 0.0f,
                               0.5f,  0.5f,  0.0f};

class Line {
private:
  unsigned int VAO = 0;
  unsigned int VBO = 0;

public:
  void setup() {
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);

    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(lineVertices), lineVertices,
                 GL_STATIC_DRAW);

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
