#pragma once

#include <cstddef>
#include <glad/glad.h>
#include <optional>
#include <vector>

namespace craft {

// Line: Draw single line with coordinate needed
class Line {
private:
  unsigned int VAO = 0;
  unsigned int VBO = 0;

public:
  void setup(std::vector<float> vertices) {
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);

    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(float),
                 vertices.data(), GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float),
                          (void *)0);
    glEnableVertexAttribArray(0);
  }

  void draw(std::optional<float> thickness = std::nullopt) {
    if (thickness.has_value())
      glLineWidth(thickness.value());
    glBindVertexArray(VAO);
    glDrawArrays(GL_LINES, 0, 2);

    if (thickness.has_value()) {
      glLineWidth(1.0f);
    }
  }

  void release() {
    if (VAO != 0) {
      glDeleteVertexArrays(1, &VAO);
      VAO = 0;
    }
    if (VBO != 0) {
      glDeleteBuffers(1, &VBO);
      VBO = 0;
    }
  }

  ~Line() { release(); }
};

} // namespace craft
