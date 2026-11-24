#include <Craft/Craft.hpp>
#include <Craft/Gui.hpp>
#include <Craft/Shapes/Triangle.hpp>

int main() {
  Craft craft;
  if (craft.start({.title = "Craft", .width = 1200, .height = 1200}) != 0) {
    return -1;
  }

  if (craft.buildShader("src/glsl/shader.vert", "src/glsl/shader.frag") != 0) {
    return -1;
  }

  Triangle triangle;
  triangle.setup();

  // IMGui setup
  Gui gui;
  gui.init(craft.getWindow(), craft);

  GLFWwindow *window = craft.getWindow();

  craft.dowith {
    gui.beginFrame();
    gui.draw();

    glClear(GL_COLOR_BUFFER_BIT);

    craft.shader().use();
    triangle.draw();

    gui.endFrame();
  });

  gui.shutdown();
  craft.terminate();
  return 0;
}
