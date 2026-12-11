#pragma once

#include <Craft/Craft.hpp>
#include <Craft/Shapes/Cube.hpp>
#include <Craft/Shapes/Triangle.hpp>
#include <glad/glad.h>

#include <iterator>
#include <vector>

namespace craft {

// Shape: one class for CGL_TRIANGLE, CGL_CUBE and CGL_LINE.
class Shape {
private:
  Craft *owner = nullptr;
  GLsizei count = 0;

public:
  Shapes shape;
  bool isAvailable = false;

  // lineVertices: 2 points, x/y/z each (6 floats). Only used for CGL_LINE.
  int setup(Craft &craft, int shader_id, ShapeType type,
            const std::vector<float> &lineVertices = {}) {
    std::vector<float> verts;
    std::vector<unsigned int> idx;

    switch (type) {
    case CGL_TRIANGLE:
      for (const auto &vertex : vertices) {
        verts.push_back(vertex.x);
        verts.push_back(vertex.y);
        verts.push_back(vertex.z);
      }
      count = 3;
      break;
    case CGL_CUBE:
      verts.assign(verticesCube, verticesCube + std::size(verticesCube));
      idx.assign(indices, indices + std::size(indices));
      count = 6;
      break;
    case CGL_LINE:
      if (lineVertices.size() < 6)
        return -1;
      verts = lineVertices;
      count = 2;
      break;
    }

    shape.shape = type;
    shape.shader_id = shader_id;
    glGenVertexArrays(1, &shape.VAO);
    glGenBuffers(1, &shape.VBO);

    glBindVertexArray(shape.VAO);
    glBindBuffer(GL_ARRAY_BUFFER, shape.VBO);
    glBufferData(GL_ARRAY_BUFFER, verts.size() * sizeof(float), verts.data(),
                 GL_STATIC_DRAW);

    if (type == CGL_CUBE) {
      glGenBuffers(1, &shape.EBO);
      glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, shape.EBO);
      glBufferData(GL_ELEMENT_ARRAY_BUFFER, idx.size() * sizeof(unsigned int),
                   idx.data(), GL_STATIC_DRAW);
    }

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float),
                          (void *)0);
    glEnableVertexAttribArray(0);
    glBindVertexArray(0);

    owner = &craft;
    int result = craft.m_register(shape);
    isAvailable = result == 0;
    return result;
  }

  // viewProj: 16 floats (column-major, same as Mat4::data()).
  void draw(const float *viewProj) {
    if (!owner)
      return;

    Shader &s = owner->shader(shape.shader_id);
    s.use();
    s.setMat4("uViewProj", viewProj);

    if (shape.shape == CGL_CUBE) {
      s.setVec2("offsetCube", shape.state.position.x, shape.state.position.y);
      s.setFloat("sizeCube", shape.state.size);
    } else if (shape.shape == CGL_TRIANGLE) {
      s.setVec2("offset", shape.state.position.x, shape.state.position.y);
      s.setFloat("size", shape.state.size);
    }

    glBindVertexArray(shape.VAO);
    if (shape.shape == CGL_CUBE)
      glDrawElements(GL_TRIANGLES, count, GL_UNSIGNED_INT, 0);
    else
      glDrawArrays(shape.shape == CGL_LINE ? GL_LINES : GL_TRIANGLES, 0, count);
    glBindVertexArray(0);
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

  ~Shape() {
    if (owner)
      owner->m_unregister(shape);
    if (shape.VAO != 0)
      glDeleteVertexArrays(1, &shape.VAO);
    if (shape.VBO != 0)
      glDeleteBuffers(1, &shape.VBO);
    if (shape.EBO != 0)
      glDeleteBuffers(1, &shape.EBO);
  }
};

} // namespace craft
