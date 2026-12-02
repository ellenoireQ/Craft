#pragma once
#include "Craft/Shader.hpp"
#include <cstdint>
#include <glad/glad.h>

#include <GLFW/glfw3.h>
#include <cstddef>
#include <functional>
#include <iostream>
#include <memory>
#include <optional>
#include <utility>
#include <vector>

namespace craft {

struct RGB {
  float r;
  float g;
  float b;
};

struct Shapes {
  long id;
  float x;
  float y;
  float size;

  unsigned int VBO;
  unsigned int VAO;
  unsigned int EBO;
};

struct CraftContext {
  struct RGB bgColor;
  std::vector<Shapes> shapes;
};

struct WindowCfg {
  const char *title;
  int width;
  int height;
};

class Craft {
private:
  GLFWwindow *window = nullptr;
  std::unique_ptr<CraftContext> ctx;
  std::vector<std::unique_ptr<Shader>> _shaders;

  static void framebuffer_size_callback(GLFWwindow *, int width, int height) {
    glViewport(0, 0, width, height);
  }

public:
  int start(WindowCfg cfg) {
    ctx = std::make_unique<CraftContext>();
    ctx->bgColor = RGB{1.0f, 1.0f, 1.0f};
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    window =
        glfwCreateWindow(cfg.width, cfg.height, cfg.title, nullptr, nullptr);
    if (window == nullptr) {
      glfwTerminate();
      return -1;
    }

    glfwMakeContextCurrent(window);
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
      return -1;

    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);
    return 0;
  }

  // Build and store a shader owned by this Craft instance.
  // Returns 0 on success, -1 on failure.
  int buildShader(const char *vertPath, const char *fragPath) {
    auto shader = std::make_unique<Shader>();
    int result = shader->build(vertPath, fragPath);
    if (result != 0)
      return result;

    _shaders.push_back(std::move(shader));
    return 0;
  }

  Shader &shader(size_t index = 0) { return *_shaders.at(index); }

  GLFWwindow *getWindow() const { return window; }
  Craft &setBackgroundColor(float r, float g, float b, float) {
    if (!ctx)
      return *this;

    ctx->bgColor = {r, g, b};
    glClearColor(r, g, b, 1.0f);
    return *this;
  }
  void terminate() { glfwTerminate(); }

  template <typename Func> void dowith(Func &&callback) {
    while (!glfwWindowShouldClose(window)) {
      glfwPollEvents();

      callback();

      glfwSwapBuffers(window);
    }
  }

  std::vector<float> coord(float x, float y,
                           std::optional<float> z = std::nullopt) {
    float zVal = z.value_or(0.0f);
    return {x, y, zVal, -x, -y, zVal};
  }

  int m_register(const Shapes &shape) {
    if (!ctx)
      return -1;

    auto m_shape = shape;
    m_shape.id = static_cast<long>(ctx->shapes.size()) + 1;

    ctx->shapes.push_back(m_shape);
    return 0;
  }

#define dowith dowith([&]()
};

} // namespace craft
