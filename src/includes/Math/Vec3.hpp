#pragma once

#include <cmath>

namespace craft {

struct Vec3 {
  float x, y, z;

  Vec3 operator-(const Vec3 &n) const { return {x - n.x, y - n.y, z - n.z}; }
  Vec3 operator+(const Vec3 &n) const { return {x + n.x, y + n.y, z + n.z}; }
  Vec3 operator*(float s) const { return {x * s, y * s, z * s}; }
  float dot(const Vec3 &n) const { return x * n.x + y * n.y + z * n.z; }
  Vec3 cross(const Vec3 &n) const {
    return {y * n.z - z * n.y, z * n.x - x * n.z, x * n.y - y * n.x};
  }
  Vec3 normalize() const {
    float len = std::sqrt(dot(*this));
    return {x / len, y / len, z / len};
  }
};

} // namespace craft
