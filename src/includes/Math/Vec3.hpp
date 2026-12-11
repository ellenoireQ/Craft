#pragma once

#include <array>
#include <cmath>
#include <cstddef>

namespace craft {

template <typename T> class Vec3 {
private:
  std::array<T, 3> vec3;

public:
  Vec3(T x, T y, T z) : vec3({x, y, z}) {}

  Vec3 operator+(const Vec3 &n) const {
    return Vec3(vec3[0] + n.vec3[0], vec3[1] + n.vec3[1], vec3[2] + n.vec3[2]);
  }
  Vec3 operator-(const Vec3 &n) const {
    return Vec3(vec3[0] - n.vec3[0], vec3[1] - n.vec3[1], vec3[2] - n.vec3[2]);
  }
  Vec3 operator*(T s) const {
    return Vec3(vec3[0] * s, vec3[1] * s, vec3[2] * s);
  }
  T &operator[](std::size_t id) { return vec3[id]; }
  const T &operator[](std::size_t id) const { return vec3[id]; }
  T dot(const Vec3 &n) const {
    return vec3[0] * n.vec3[0] + vec3[1] * n.vec3[1] + vec3[2] * n.vec3[2];
  }
  Vec3 cross(const Vec3 &n) const {
    return Vec3(vec3[1] * n.vec3[2] - vec3[2] * n.vec3[1],
                vec3[2] * n.vec3[0] - vec3[0] * n.vec3[2],
                vec3[0] * n.vec3[1] - vec3[1] * n.vec3[0]);
  }
  Vec3 normalize() const {
    T len = std::sqrt(dot(*this));
    return Vec3(vec3[0] / len, vec3[1] / len, vec3[2] / len);
  }

  T &x() { return vec3[0]; }
  T &y() { return vec3[1]; }
  T &z() { return vec3[2]; }
};

} // namespace craft
