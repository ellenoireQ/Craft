#pragma once

#include <Craft/Craft.hpp>
#include <glad/glad.h>
#include <optional>
#include <vector>

namespace craft {

// Line: Draw single line with coordinate needed
class Line {
private:
  Craft *owner = nullptr;

public:
  Shapes shape;
  bool isAvailable = false;

  int setup(std::vector<float> vertices, Craft &craft, int shader_id) {
    shape.shape = CGL_LINE;
    shape.shader_id = shader_id;
    glGenVertexArrays(1, &shape.VAO);
    glGenBuffers(1, &shape.VBO);

    glBindVertexArray(shape.VAO);
    glBindBuffer(GL_ARRAY_BUFFER, shape.VBO);
    glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(float),
                 vertices.data(), GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float),
                          (void *)0);
    glEnableVertexAttribArray(0);

    owner = &craft;
    CRAFT_LOG("shader_id: " << shader_id);
    int result = craft.m_register(shape);
    isAvailable = result == 0;
    return result;
  }

  void draw(std::optional<float> thickness = std::nullopt) {
    if (thickness.has_value())
      glLineWidth(thickness.value());
    glBindVertexArray(shape.VAO);
    glDrawArrays(GL_LINES, 0, 2);

    if (thickness.has_value()) {
      glLineWidth(1.0f);
    }
  }

  void release() {
    isAvailable = false;
    if (owner) {
      owner->m_unregister(shape);
      owner = nullptr;
    }
    if (shape.VAO != 0) {
      glDeleteVertexArrays(1, &shape.VAO);
      shape.VAO = 0;
    }
    if (shape.VBO != 0) {
      glDeleteBuffers(1, &shape.VBO);
      shape.VBO = 0;
    }
  }

  ~Line() { release(); }
};

} // namespace craft
