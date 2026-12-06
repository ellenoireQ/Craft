#include "Craft/Grid.hpp"
#include "Craft/Shader.hpp"
#include "Craft/Shapes/Cube.hpp"
#include <Craft/Craft.hpp>
#include <Craft/Gui.hpp>
#include <Craft/Shapes/Line.hpp>
#include <Craft/Shapes/Triangle.hpp>

using namespace craft;

int main() {
  Craft craft;
  Grid grid;
  if (craft.start({.title = "Craft", .width = 1200, .height = 1200}) != 0) {
    return -1;
  }

  if (craft.buildShader("src/glsl/shader.vert", "src/glsl/shader.frag") != 0) {
    return -1;
  }
  if (craft.buildShader("src/glsl/line.vert", "src/glsl/line.frag") != 0) {
    return -1;
  }
  if (craft.buildShader("src/glsl/cube.vert", "src/glsl/cube.frag") != 0) {
    return -1;
  }
  if (grid.setup(craft) != 0) {
    return -1;
  }

  Triangle triangle;
  if (triangle.setup(craft) != 0) {
    return -1;
  }
  Cube cube;
  if (cube.setup(craft) != 0) {
    return -1;
  }

  // IMGui setup
  Gui gui;
  gui.init(craft.getWindow(), craft, triangle, grid);

  GLFWwindow *window = craft.getWindow();

  const float speed = 0.02f;
  craft.dowith {
    gui.beginFrame();
    gui.draw();
    glClear(GL_COLOR_BUFFER_BIT);

    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
      glfwSetWindowShouldClose(window, true);

    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
      triangle.move(0.0f, speed);
    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
      triangle.move(0.0f, -speed);
    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
      triangle.move(-speed, 0.0f);
    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
      triangle.move(speed, 0.0f);
    if (glfwGetKey(window, GLFW_KEY_R) == GLFW_PRESS)
      triangle.reset();

    craft.shader(2).use();
    craft.shader(2).setVec2("offsetCube", cube.shape.state.x,
                            cube.shape.state.y);
    craft.shader(2).setFloat("sizeCube", cube.shape.state.size);
    // triangle.draw();
    cube.draw();

    grid.draw();

    gui.endFrame();
  });

  grid.release();
  craft.terminate();
  return 0;
}
