#ifndef VK_MATH_HPP

#define VK_MATH_HPP

#include <cassert>
#include <cmath>

namespace mini_glm {

template <int len, typename T> struct vec;
template <int len, typename T> float length(const vec<len, T> &v);
template <int len, typename T> vec<len, T> normalize(const vec<len, T> &v);

template <int len, typename T> struct vec {
  static_assert(len >= 1 && len <= 4, "vector : only() 1 to 4");
  T data[len];

  constexpr vec() : data{} {}
  template <typename... Args>
  constexpr vec(Args... args) : data{static_cast<T>(args)...} {
    for (unsigned int i = sizeof...(Args); i < len; i++)
      data[i] = T(0);
  }

  template <int copyLen> constexpr vec(const vec<copyLen, T> &copy) {
    constexpr int clen = copyLen < len ? copyLen : len;

    for (unsigned int i = 0; i < clen; i++)
      data[i] = copy.data[i];
    for (unsigned int i = clen; i < len; i++)
      data[i] = T(0);
  }

  constexpr T &x() { return data[0]; }
  constexpr T x() const { return data[0]; }
  constexpr T &y() {
    static_assert(len >= 2, "vector : vec cant have y");
    return data[1];
  }
  constexpr T y() const {
    static_assert(len >= 2, "vector : vec cant have y");
    return data[1];
  }
  constexpr T &z() {
    static_assert(len >= 3, "vector : vec cant have z");
    return data[2];
  }
  constexpr T z() const {
    static_assert(len >= 3, "vector : vec cant have z");
    return data[2];
  }
  constexpr T &w() {
    static_assert(len == 4, "vector : vec cant have z");
    return data[3];
  }
  constexpr T w() const {
    static_assert(len == 4, "vector : vec cant have z");
    return data[3];
  }
  constexpr T &operator[](unsigned int i) {
    assert(i < static_cast<unsigned int>(len));
    return (data[i]);
  }
  constexpr T operator[](unsigned int i) const {
    assert(i < static_cast<unsigned int>(len));
    return (data[i]);
  }

  constexpr vec &operator+=(const vec &rhs) {
    for (int i = 0; i < len; ++i)
      data[i] += rhs.data[i];
    return *this;
  }

  constexpr vec &operator+=(T scalar) {
    for (int i = 0; i < len; ++i)
      data[i] += scalar;
    return *this;
  }

  constexpr vec<len, T> Normalize() { return (mini_glm::normalize(*this)); };
};

template <int leng, typename T> float length(const vec<leng, T> &v) {
  float m = 0;
  for (int i = 0; i < leng; i++)
    m += v[i] * v[i];
  return sqrtf(m);
}

template <int len, typename T>
vec<len, T> normalize(const vec<len, T> &v) {
  float m = length(v);
  vec<len, T> r;
  for (int i = 0; i < len; i++)
    r[i] = v[i] / m;
  return r;
}

using vec1 = vec<1, float>;
using vec2 = vec<2, float>;
using vec3 = vec<3, float>;
using vec4 = vec<4, float>;

} // namespace mini_glm

#include "vk_vector_operator.hpp"

#endif

