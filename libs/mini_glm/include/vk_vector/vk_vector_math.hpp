#ifndef VK_VECTOR_MATH_HPP

#define VK_VECTOR_MATH_HPP

#include <cmath>

namespace mini_glm {

template <int len, typename T> struct vec;

#define X 0
#define Y 1
#define Z 2
#define W 3

template <int leng, typename T> double length(const vec<leng, T> &v) {
  double m = 0;
  for (int i = 0; i < leng; i++)
    m += v[i] * v[i];
  return sqrtf(m);
}

template <int len, typename T> vec<len, T> normalize(const vec<len, T> &v) {
  double m = length(v);
  vec<len, T> r;
  return m > T(0) ? v * (T(1) / m) : vec<len, T>{};
}

template <int len, typename T>
vec<len, T> dot(const vec<len, T> &lhs, const vec<len, T> &rhs) {
  T r{};
  for (unsigned int i = 0; i < len; i++)
    r += lhs.data[i] * rhs.data[i];
  return r;
}

template <typename T>
constexpr vec<3, T> cross(const vec<3, T> &lhs, const vec<3, T> &rhs) {
  return (vec<3, T>(lhs.data[Y] * rhs.data[Z] - lhs.data[Z] * rhs.data[Y],
                    lhs.data[Z] * rhs.data[X] - lhs.data[X] * rhs.data[Z],
                    lhs.data[X] * rhs.data[Y] - lhs.data[Y] * rhs.data[X]));
}

} // namespace mini_glm

#endif
