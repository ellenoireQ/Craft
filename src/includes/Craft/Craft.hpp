#pragma once
#include "Craft/Shader.hpp"
#include <glad/glad.h>

#include <GLFW/glfw3.h>
#include <functional>
#include <memory>
#include <optional>
#include <vector>

struct RGB {
  float r;
  float g;
  float b;
};

struct CraftContext {
  struct RGB bgColor;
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

  static void framebuffer_size_callback(GLFWwindow *window, int width,
                                        int height);

public:
  int start(WindowCfg cfg);

  // Build and store a shader owned by this Craft instance.
  // Returns 0 on success, -1 on failure.
  int buildShader(const char *vertPath, const char *fragPath);

  Shader &shader(size_t index = 0);

  GLFWwindow *getWindow() const;
  Craft &setBackgroundColor(float r, float g, float b, float alpha);
  void terminate();

  template <typename Func> void dowith(Func &&callback) {
    while (!glfwWindowShouldClose(window)) {
      glfwPollEvents();

      callback();

      glfwSwapBuffers(window);
    }
  }

  std::vector<float> coord(float x, float y, std::optional<float> z);

#define dowith dowith([&]()
};
