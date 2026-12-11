#pragma once

#include <Craft/Craft.hpp>
#include <array>
#include <glad/glad.h>

namespace craft {

// Every single each vertex the size is 4 bytes (sizeof(float))
// stride = vertIndex x 4
// layout: {0, 4, 8}
static const std::array<Vec3<float>, 3> vertices = {
    Vec3<float>{-0.5f, -0.5f, 0.0f},
    Vec3<float>{0.5f, -0.5f, 0.0f},
    Vec3<float>{0.0f, 0.5f, 0.0f},
};

class Triangle {
private:
  Craft *owner = nullptr;

public:
  Shapes shape;
  bool isAvailable = false;

  int setup(Craft &craft, int shader_id) {
    shape.shape = CGL_TRIANGLE;
    shape.shader_id = shader_id;
    glGenVertexArrays(1, &shape.VAO);
    glGenBuffers(1, &shape.VBO);

    glBindVertexArray(shape.VAO);

    glBindBuffer(GL_ARRAY_BUFFER, shape.VBO);
    const float packedVertices[] = {
        vertices[0].x, vertices[0].y, vertices[0].z,
        vertices[1].x, vertices[1].y, vertices[1].z,
        vertices[2].x, vertices[2].y, vertices[2].z,
    };
    glBufferData(GL_ARRAY_BUFFER, sizeof(packedVertices), packedVertices,
                 GL_STREAM_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float),
                          (void *)0);
    glEnableVertexAttribArray(0);

    owner = &craft;
    CRAFT_LOG("shader_id: " << shape.shader_id);
    int result = craft.m_register(shape);
    isAvailable = result == 0;
    return result;
  }

  bool draw() {
    glBindVertexArray(shape.VAO);
    glDrawArrays(GL_TRIANGLES, 0, 3);

    return isAvailable;
  }

  void move(float dx, float dy) {
    shape.state.position.x += dx;
    shape.state.position.y += dy;
  }

  void reset() {
    shape.state.position.x = 0.0f;
    shape.state.position.y = 0.0f;
    shape.state.size = 1.0f;
  }

  ~Triangle() {
    if (owner)
      owner->m_unregister(shape);
    glDeleteVertexArrays(1, &shape.VAO);
    glDeleteBuffers(1, &shape.VBO);
  }
};

} // namespace craft
