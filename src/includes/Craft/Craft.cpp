#include "Craft.hpp"
#include <cstddef>
#include <iostream>

void Craft::framebuffer_size_callback(GLFWwindow *window, int width,
                                      int height) {
  glViewport(0, 0, width, height);
}

int Craft::start(WindowCfg cfg) {
  ctx = std::make_unique<CraftContext>();
  ctx->bgColor = RGB{1.0f, 1.0f, 1.0f};
  glfwInit();
  glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
  glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
  glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

  window = glfwCreateWindow(cfg.width, cfg.height, cfg.title, NULL, NULL);

  if (window == NULL) {
    glfwTerminate();
    return -1;
  }

  glfwMakeContextCurrent(window);

  if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
    return -1;
  }

  glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

  return 0;
}

int Craft::buildShader(const char *vertPath, const char *fragPath) {
  auto shader = std::make_unique<Shader>();
  int result = shader->build(vertPath, fragPath);
  if (result != 0)
    return result;

  _shaders.push_back(std::move(shader));
  return 0;
}

Shader &Craft::shader(size_t index) { return *_shaders.at(index); }

GLFWwindow *Craft::getWindow() const { return window; }

void Craft::terminate() { glfwTerminate(); }

Craft &Craft::setBackgroundColor(float r, float g, float b, float alpha) {
  if (!ctx)
    return *this;

  ctx->bgColor = {r, g, b};

  glClearColor(ctx->bgColor.r, ctx->bgColor.g, ctx->bgColor.b, 1.0f);
  return *this;
}

std::vector<float> Craft::coord(float x, float y, std::optional<float> z) {
  float zVal = z.value_or(0.0f);
  return {x, y, zVal, -x, -y, zVal};
}
