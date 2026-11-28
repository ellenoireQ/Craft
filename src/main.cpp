#include "Craft/Shader.hpp"
#include <Craft/Craft.hpp>
#include <Craft/Gui.hpp>
#include <Craft/Shapes/Line.hpp>
#include <Craft/Shapes/Triangle.hpp>
static float X[] = {-0.0f, -1.0f, 0.0f,

                    0.0f,  1.0f,  0.0f};

static float Y[] = {-1.0f, -0.0f, 0.0f,

                    1.0f,  0.0f,  0.0f};

int main() {
  Craft craft;
  if (craft.start({.title = "Craft", .width = 1200, .height = 1200}) != 0) {
    return -1;
  }

  if (craft.buildShader("src/glsl/shader.vert", "src/glsl/shader.frag") != 0) {
    return -1;
  }
  if (craft.buildShader("src/glsl/line.vert", "src/glsl/line.frag") != 0) {
    return -1;
  }

  Triangle triangle;
  triangle.setup();

  Line line;
  line.setup(craft.coord(1.0, 0.0, 0.0));
  Line lines;
  lines.setup(craft.coord(0.0, 1.0, 0.0));

  // IMGui setup
  Gui gui;
  gui.init(craft.getWindow(), craft, triangle);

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

    craft.shader(0).use();
    craft.shader(0).setVec2("offset", triangle.state.x, triangle.state.y);
    craft.shader(0).setFloat("size", triangle.state.size);
    triangle.draw();

    craft.shader(1).use();
    line.draw();
    lines.draw();

    gui.endFrame();
  });

  gui.shutdown();
  craft.terminate();
  return 0;
}
