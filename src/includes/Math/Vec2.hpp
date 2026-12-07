/**
 * Vector 2D: Two dimensional vector pairs, represented (x, y) values in 2D
 * plane. Vector 2D is commonly used for dimensional, positions and velocities.
 * TODO: Implementing of vector 2D operations, such as:
 * - #Addition, #Subsctraction
 * - Scalar Multiplication
 * - Dot Product
 */

#include <array>
#include <iostream>
#include <ostream>
#include <stddef.h>

namespace craft {

template <typename T> class Vec2 {
private:
  float x, y;
  std::array<T, 2> vec2;

public:
  Vec2(T x, T y) : x(x), y(y), vec2({x, y}) {}

  Vec2 operator+(const Vec2 &n) { return Vec2(x + n.x, y + n.y); };
  Vec2 operator-(const Vec2 &n) { return Vec2(x - n.x, y - n.y); };
  Vec2 operator*(const Vec2 &n) { return Vec2(x * n.x, y * n.y); };
  T operator[](std::size_t id) { return vec2[id]; };
  T dot(const Vec2 &n) { return (x * n.x) + (y * n.y); };
  friend std::ostream &operator<<(std::ostream &os, const Vec2<T> &v) {
    return os << "(" << v.x << ", " << v.y << ")";
  }
};

} // namespace craft
