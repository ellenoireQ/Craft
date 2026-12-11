#pragma once

#include <array>
#include <cmath>
#include <cstddef>
#include <stdexcept>

namespace craft {

template <typename T> class Vec3 {
public:
  T x{};
  T y{};
  T z{};

  Vec3() = default;
  Vec3(T xValue, T yValue, T zValue) : x(xValue), y(yValue), z(zValue) {}

  Vec3 operator+(const Vec3 &n) const {
    return Vec3(x + n.x, y + n.y, z + n.z);
  }
  Vec3 operator-(const Vec3 &n) const {
    return Vec3(x - n.x, y - n.y, z - n.z);
  }
  Vec3 operator*(T s) const { return Vec3(x * s, y * s, z * s); }
  T &operator[](std::size_t index) {
    if (index == 0)
      return x;
    if (index == 1)
      return y;
    if (index == 2)
      return z;
    throw std::out_of_range("Vec3 index out of range");
  }
  const T &operator[](std::size_t index) const {
    if (index == 0)
      return x;
    if (index == 1)
      return y;
    if (index == 2)
      return z;
    throw std::out_of_range("Vec3 index out of range");
  }
  T dot(const Vec3 &n) const { return x * n.x + y * n.y + z * n.z; }
  Vec3 cross(const Vec3 &n) const {
    return Vec3(y * n.z - z * n.y, z * n.x - x * n.z, x * n.y - y * n.x);
  }
  Vec3 normalize() const {
    T len = std::sqrt(dot(*this));
    return Vec3(x / len, y / len, z / len);
  }
};

} // namespace craft
