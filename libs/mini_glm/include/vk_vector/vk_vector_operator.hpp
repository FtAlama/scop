#ifndef VK_VECTOR_OPERATOR_HPP

#define VK_VECTOR_OPERATOR_HPP

#include <ostream>

namespace mini_glm {

template <int len, typename T> struct vec;
template <int len, typename T> float length(const vec<len, T> &v);
template <int len, typename T> vec<len, T> normalize(const vec<len, T> &v);

template <int len, typename T>
constexpr vec<len, T> operator+(const vec<len, T> &a, const vec<len, T> &b) {
  vec<len, T> r;
  for (int i = 0; i < len; i++)
    r[i] = a[i] + b[i];
  return r;
}

template <int len, typename T>
constexpr vec<len, T> operator-(const vec<len, T> &a, const vec<len, T> &b) {
  vec<len, T> r;
  for (int i = 0; i < len; i++)
    r[i] = a[i] - b[i];
  return r;
}

template <int len, typename T>
constexpr vec<len, T> operator*(const vec<len, T> &a, const vec<len, T> &b) {
  vec<len, T> r;
  for (int i = 0; i < len; i++)
    r[i] = a[i] * b[i];
  return r;
}

template <int len, typename T>
constexpr vec<len, T> operator/(const vec<len, T> &a, const vec<len, T> &b) {
  vec<len, T> r;
  for (int i = 0; i < len; i++) {
    assert(b[i] != T(0));
    r[i] = a[i] / b[i];
  }
  return r;
}

template <int len, typename T, typename S>
constexpr vec<len, T> operator+(const vec<len, T> &a, S s) {
  vec<len, T> r;
  for (int i = 0; i < len; i++)
    r[i] = a[i] + static_cast<T>(s);
  return r;
}

template <int len, typename T, typename S>
constexpr vec<len, T> operator-(const vec<len, T> &a, S s) {
  vec<len, T> r;
  for (int i = 0; i < len; i++)
    r[i] = a[i] - static_cast<T>(s);
  return r;
}

template <int len, typename T, typename S>
constexpr vec<len, T> operator*(const vec<len, T> &a, S s) {
  vec<len, T> r;
  for (int i = 0; i < len; i++)
    r[i] = a[i] * static_cast<T>(s);
  return r;
}

template <int len, typename T, typename S>
constexpr vec<len, T> operator/(const vec<len, T> &a, S s) {
  assert(static_cast<T>(s) != T(0));
  vec<len, T> r;
  for (int i = 0; i < len; i++)
    r[i] = a[i] / static_cast<T>(s);
  return r;
}

template <int len, typename T, typename S>
constexpr vec<len, T> operator*(S s, const vec<len, T> &a) {
  return a * s;
}

template <int len, typename T>
constexpr vec<len, T> operator-(const vec<len, T> &a) {
  vec<len, T> r;
  for (int i = 0; i < len; i++)
    r[i] = -a[i];
  return r;
}

template <int len, typename T>
constexpr bool operator==(const vec<len, T> &a, const vec<len, T> &b) {
  for (int i = 0; i < len; i++)
    if (a[i] != b[i])
      return false;
  return true;
}

template <int len, typename T>
constexpr bool operator!=(const vec<len, T> &a, const vec<len, T> &b) {
  return !(a == b);
}

template <int len, typename T>
std::ostream &operator<<(std::ostream &os, const vec<len, T> &v) {
  os << "(";
  for (int i = 0; i < len; i++)
    os << (i ? " " : "") << v[i];
  return os << ")";
}

} // namespace mini_glm

#endif
