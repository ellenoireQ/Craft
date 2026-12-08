#pragma once

#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include <algorithm>
#include <array>
#include <cmath>

#include <Math/Vec3.hpp>

namespace craft {

// Column-major 4x4 matrix, the layout expected by glUniformMatrix4fv.
using Mat4 = std::array<float, 16>;

class OrbitCamera {
  float yaw = 0.6f;
  float pitch = 0.4f;
  float distance = 6.0f;
  double lastX = 0.0;
  double lastY = 0.0;
  bool dragging = false;
  static inline double scrollOffset = 0.0;

  static void onScroll(GLFWwindow *, double, double yoffset) {
    scrollOffset += yoffset;
  }

  static Mat4 multiply(const Mat4 &a, const Mat4 &b) {
    Mat4 r{};
    for (int c = 0; c < 4; ++c)
      for (int row = 0; row < 4; ++row) {
        float s = 0.0f;
        for (int k = 0; k < 4; ++k)
          s += a[k * 4 + row] * b[c * 4 + k];
        r[c * 4 + row] = s;
      }
    return r;
  }

  static Mat4 perspective(float fovy, float aspect, float zNear, float zFar) {
    Mat4 m{};
    float f = 1.0f / std::tan(fovy * 0.5f);
    m[0] = f / aspect;
    m[5] = f;
    m[10] = (zFar + zNear) / (zNear - zFar);
    m[11] = -1.0f;
    m[14] = 2.0f * zFar * zNear / (zNear - zFar);
    return m;
  }

  static Mat4 lookAt(const Vec3<float> &eye, const Vec3<float> &center, const Vec3<float> &up) {
    Vec3<float> f = (center - eye).normalize();
    Vec3<float> s = f.cross(up).normalize();
    Vec3<float> u = s.cross(f);
    Mat4 m{};
    m[0] = s[0];
    m[4] = s[1];
    m[8] = s[2];
    m[1] = u[0];
    m[5] = u[1];
    m[9] = u[2];
    m[2] = -f[0];
    m[6] = -f[1];
    m[10] = -f[2];
    m[12] = -s.dot(eye);
    m[13] = -u.dot(eye);
    m[14] = f.dot(eye);
    m[15] = 1.0f;
    return m;
  }

public:
  void attach(GLFWwindow *window) {
    glfwSetScrollCallback(window, onScroll);
    glfwGetCursorPos(window, &lastX, &lastY);
  }

  // Left drag orbits, scroll zooms. Pass ImGui's WantCaptureMouse so the
  // camera ignores the mouse while it is over a GUI window.
  void update(GLFWwindow *window, bool uiWantsMouse) {
    double x = 0.0;
    double y = 0.0;
    glfwGetCursorPos(window, &x, &y);

    bool rotate = !uiWantsMouse &&
                  glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_LEFT) ==
                      GLFW_PRESS;
    if (rotate && dragging) {
      yaw -= static_cast<float>(x - lastX) * 0.01f;
      pitch = std::clamp(pitch + static_cast<float>(y - lastY) * 0.01f,
                         -1.5f, 1.5f);
    }
    dragging = rotate;
    lastX = x;
    lastY = y;

    if (!uiWantsMouse && scrollOffset != 0.0)
      distance = std::clamp(
          distance * static_cast<float>(std::pow(0.9, scrollOffset)), 1.0f,
          50.0f);
    scrollOffset = 0.0;
  }

  Mat4 viewProjection(float aspect) const {
    Vec3<float> eye = {distance * std::cos(pitch) * std::sin(yaw),
                distance * std::sin(pitch),
                distance * std::cos(pitch) * std::cos(yaw)};
    return multiply(perspective(0.785398f, aspect, 0.1f, 100.0f),
                    lookAt(eye, {0.0f, 0.0f, 0.0f}, {0.0f, 1.0f, 0.0f}));
  }
};

} // namespace craft
