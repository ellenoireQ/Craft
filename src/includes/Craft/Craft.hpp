#pragma once
#include <Craft/Logger.hpp>
#include <Craft/Pointer.hpp>
#include <Craft/Shader.hpp>
#include <glad/glad.h>

#include <GLFW/glfw3.h>
#include <algorithm>
#include <cstddef>
#include <optional>
#include <utility>
#include <vector>

namespace craft {

enum ShapeType {
  CGL_LINE,
  CGL_TRIANGLE,
  CGL_CUBE,
};

struct RGB {
  float r;
  float g;
  float b;
};

struct ShapeState {
  float x = 0.0f;
  float y = 0.0f;
  float size = 1.0f;
};

// Each shape owns its own Shapes instance; Craft only keeps a pointer to it.
struct Shapes {
  long id = 0;
  std::string label;
  ShapeState state;
  ShapeType shape;

  unsigned int VBO = 0;
  unsigned int VAO = 0;
  unsigned int EBO = 0;
  long shader_id = 0;
};

struct CraftContext {
  struct RGB bgColor;
  std::vector<Pointer<Shapes>> shapes;
  long nextId = 1;
};

struct WindowCfg {
  const char *title;
  int width;
  int height;
};

class Craft {
private:
  GLFWwindow *window = nullptr;
  Pointer<CraftContext> ctx;
  std::vector<Pointer<Shader>> _shaders;

  static void framebuffer_size_callback(GLFWwindow *, int width, int height) {
    glViewport(0, 0, width, height);
  }

public:
  int start(WindowCfg cfg) {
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
    glEnable(GL_DEPTH_TEST);
    return 0;
  }

  // Build and store a shader owned by this Craft instance.
  // Returns its index, or -1 on failure.
  int buildShader(const char *vertPath, const char *fragPath) {
    Pointer<Shader> shader;
    int result = shader->build(vertPath, fragPath);
    if (result != 0)
      return result;

    int shaderIndex = static_cast<int>(_shaders.size());
    _shaders.push_back(std::move(shader));
    return shaderIndex;
  }

  int buildShader(const char *path) {
    Pointer<Shader> shader;
    int result = shader->build_single(path);
    if (result != 0)
      return result;

    int shaderIndex = static_cast<int>(_shaders.size());
    _shaders.push_back(std::move(shader));
    return shaderIndex;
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

  // Assigns a unique id to the shape and registers it with this Craft.
  int m_register(Shapes &shape) {
    if (!ctx)
      return -1;

    shape.id = ctx->nextId++;
    auto shape_label = (shape.shape == ShapeType::CGL_CUBE) ? "CGL_CUBE"
                       : (shape.shape == ShapeType::CGL_TRIANGLE)
                           ? "CGL_TRIANGLE"
                           : "NULL";

    shape.label =
        std::string("obj_") + shape_label + "_" + std::to_string(shape.id);

    ctx->shapes.push_back(std::move(shape));
    return 0;
  }

  void m_unregister(const Shapes &shape) {
    if (!ctx)
      return;

    auto &list = ctx->shapes;
    list.erase(std::remove_if(list.begin(), list.end(),
                              [&shape](const Pointer<Shapes> &item) {
                                return item.get() == &shape;
                              }),
               list.end());
  }

  std::vector<Pointer<Shapes>> &shapes() { return ctx->shapes; }

#define dowith dowith([&]()
};

} // namespace craft
