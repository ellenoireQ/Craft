#include "Craft/Camera.hpp"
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

  if (craft.buildShader("src/glsl/shader.glsl") != 0) {
    return -1;
  }
  if (craft.buildShader("src/glsl/line.glsl") != 0) {
    return -1;
  }
  if (craft.buildShader("src/glsl/cube.glsl") != 0) {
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

  OrbitCamera camera;
  camera.attach(craft.getWindow());

  // IMGui setup
  Gui gui;
  gui.init(craft.getWindow(), craft, triangle, grid);

  GLFWwindow *window = craft.getWindow();

  const float speed = 0.02f;
  craft.dowith {
    gui.beginFrame();
    gui.draw();
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    int fbWidth = 0;
    int fbHeight = 0;
    glfwGetFramebufferSize(window, &fbWidth, &fbHeight);
    camera.update(window, ImGui::GetIO().WantCaptureMouse);
    const float aspect =
        fbHeight > 0 ? static_cast<float>(fbWidth) / fbHeight : 1.0f;
    const Mat4 viewProj = camera.viewProjection(aspect);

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

    craft.shader(0).use();
    craft.shader(0).setVec2("offset", triangle.shape.state.x,
                            triangle.shape.state.y);
    craft.shader(0).setFloat("size", triangle.shape.state.size);
    craft.shader(0).setMat4("uViewProj", viewProj.data());
    triangle.draw();
    // cube.draw();

    craft.shader(1).use();
    craft.shader(1).setMat4("uViewProj", viewProj.data());
    grid.draw();

    gui.endFrame();
  });

  grid.release();
  craft.terminate();
  return 0;
}
