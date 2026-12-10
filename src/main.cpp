#include <Craft/Camera.hpp>
#include <Craft/Craft.hpp>
#include <Craft/Grid.hpp>
#include <Craft/Gui.hpp>
#include <Craft/Shader.hpp>
#include <Craft/Shapes/Cube.hpp>
#include <Craft/Shapes/Line.hpp>
#include <Craft/Shapes/Triangle.hpp>

using namespace craft;

int main() {
  Craft craft;
  Grid grid;
  if (craft.start({.title = "Craft", .width = 1200, .height = 1200}) != 0) {
    return -1;
  }

  int triangleShader = craft.buildShader("src/glsl/shader.glsl");
  int lineShader = craft.buildShader("src/glsl/line.glsl");
  int cubeShader = craft.buildShader("src/glsl/cube.glsl");
  if (triangleShader < 0 || lineShader < 0 || cubeShader < 0) {
    return -1;
  }

  if (grid.setup(craft, lineShader) != 0) {
    return -1;
  }

  Triangle triangle;
  if (triangle.setup(craft, triangleShader) != 0) {
    return -1;
  }
  Cube cube;
  if (cube.setup(craft, cubeShader) != 0) {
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

    craft.shader(triangleShader).use();
    craft.shader(triangleShader)
        .setVec2("offset", triangle.shape.state.x, triangle.shape.state.y);
    craft.shader(triangleShader).setFloat("size", triangle.shape.state.size);
    craft.shader(triangleShader).setMat4("uViewProj", viewProj.data());
    triangle.draw();
    // cube.draw();

    craft.shader(lineShader).use();
    craft.shader(lineShader).setMat4("uViewProj", viewProj.data());
    grid.draw();

    for (auto &shape : gui.craftPanel->getShapes()) {
      craft.shader(shape->shape.shader_id).use();
      craft.shader(shape->shape.shader_id)
          .setVec2("offset", shape->shape.state.x, shape->shape.state.y);
      craft.shader(shape->shape.shader_id)
          .setFloat("size", shape->shape.state.size);
      craft.shader(shape->shape.shader_id)
          .setMat4("uViewProj", viewProj.data());

      craft.shader(shape->shape.shader_id)
          .setVec4("uFragColor", 1.0f, 0.5f, 0.2f, 1.0f);
      shape->draw();
    }

    gui.endFrame();
  });

  grid.release();
  craft.terminate();
  return 0;
}
