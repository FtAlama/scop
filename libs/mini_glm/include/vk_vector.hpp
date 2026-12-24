#ifndef VK_MATH_HPP

#define VK_MATH_HPP

#include <iostream>
#include <ostream>

namespace mini_glm {
template <int len, typename T> struct vec;
typedef vec<1, float> vec1;
typedef vec<2, float> vec2;
typedef vec<3, float> vec3;
typedef vec<4, float> vec4;

template <int leng, typename T> float length(const vec<leng, T> &v) {
  float m = 0;
  if constexpr (leng >= 1)
    m += powf(v.x, 2);
  if constexpr (leng >= 2)
    m += powf(v.y, 2);
  if constexpr (leng >= 3)
    m += powf(v.z, 2);
  if constexpr (leng == 4)
    m += powf(v.w, 2);
  if constexpr (leng < 1 || leng > 4)
    throw std::runtime_error("vector magnitude error\n");
  return (sqrtf(m));
}

template <int length, typename T>
vec<length, T> normalize(const vec<length, T> &v) {
  float m = mini_glm::length(v);
  if constexpr (length == 1)
    return vec1(v.x / m);
  if constexpr (length == 2)
    return vec2(v.x / m, v.y / m);
  if constexpr (length == 3)
    return vec3(v.x / m, v.y / m, v.z / m);
  if constexpr (length == 4)
    return vec4(v.x / m, v.y / m, v.z / m, v.w / m);
};

template <typename T> struct vec<1, T> {
  T x;
  constexpr vec() : x(0) {};
  constexpr vec(T x) : x(x) {};
  constexpr vec(vec<1, T> &cp) : x(cp.x) {};
  vec1 &operator=(const vec1 &rhs) {
    if (this != &rhs)
      this->x = rhs.x;
    return (*this);
  };
  vec<1, T> &operator=(float rhs) {
    this->x = rhs;
    return (*this);
  };
  vec<1, T> &operator+=(float rhs) {
    this->x += rhs;
    return (*this);
  };
  vec<1, T> &operator+=(const vec1 &rhs) {
    if (this != &rhs)
      this->x += rhs.x;
    return (*this);
  };
  vec<1, T> operator+(const vec1 &rhs) {
    vec1 ret;
    ret.x = this->x + rhs.x;
    return (ret);
  };
  vec<1, T> &operator-=(float rhs) {
    this->x -= rhs;
    return (*this);
  };
  vec<1, T> &operator-=(const vec1 &rhs) {
    if (this != &rhs)
      this->x -= rhs.x;
    return (*this);
  };
  vec<1, T> operator-(const vec1 &rhs) {
    vec1 ret;
    ret.x = this->x - rhs.x;
    return (ret);
  };
  constexpr vec<1, T> Normalize() { return (mini_glm::normalize(*this)); };
};

template <typename T> struct vec<2, T> {
  T x, y;
  constexpr vec() : x(0), y(0) {};
  constexpr vec(T x) : x(x), y(0) {};
  constexpr vec(T x, T y) : x(x), y(y) {};
  constexpr vec(vec<2, T> &cp) : x(cp.x), y(cp.y) {};
  constexpr vec(vec<1, T> &cp) : x(cp.x), y(0) {};
  vec<2, T> &operator=(float rhs) {
    this->x = rhs;
    this->y = rhs;
    return (*this);
  };
  vec2 &operator=(const vec2 &rhs) {
    if (this != &rhs) {
      this->x = rhs.x;
      this->y = rhs.y;
    }
    return (*this);
  };
  vec<2, T> &operator+=(float rhs) {
    this->x += rhs;
    this->y += rhs;
    return (*this);
  };
  vec<2, T> &operator+=(const vec2 &rhs) {
    if (this != rhs) {
      this->x += rhs.x;
      this->y += rhs.y;
    }
    return (*this);
  };
  vec<2, T> &operator-=(float rhs) {
    this->x -= rhs;
    this->y -= rhs;
    return (*this);
  };
  vec<2, T> &operator-=(const vec2 &rhs) {
    if (this != rhs) {
      this->x -= rhs.x;
      this->y -= rhs.y;
    }
    return (*this);
  };
  vec<2, T> operator+(const vec2 &rhs) {
    vec2 ret;
    ret.x = this->x + rhs.x;
    ret.y = this->y + rhs.y;
    return (ret);
  };
  vec<2, T> operator-(const vec2 &rhs) {
    vec2 ret;
    ret.x = this->x - rhs.x;
    ret.y = this->y - rhs.y;
    return (ret);
  };
  constexpr vec<2, T> Normalize() { return (mini_glm::normalize(*this)); };
};

template <typename T> struct vec<3, T> {
  T x, y, z;
  constexpr vec() : x(0), y(0), z(0) {};
  constexpr vec(T x) : x(x), y(0), z(0) {};
  constexpr vec(T x, T y) : x(x), y(y), z(0) {};
  constexpr vec(T x, T y, T z) : x(x), y(y), z(z) {};
  constexpr vec(vec<3, T> &cp) : x(cp.x), y(cp.y), z(cp.z) {};
  constexpr vec(vec<2, T> &cp) : x(cp.x), y(cp.y), z(0) {};
  constexpr vec(vec<1, T> &cp) : x(cp.x), y(0), z(0) {};
  vec3 &operator=(const vec3 &rhs) {
    if (this != &rhs) {
      this->x = rhs.x;
      this->y = rhs.y;
      this->z = rhs.z;
    }
    return (*this);
  };
  vec<3, T> &operator=(float rhs) {
    this->x = rhs;
    this->y = rhs;
    this->z = rhs;
    return (*this);
  };
  vec<3, T> &operator+=(float rhs) {
    this->x += rhs;
    this->y += rhs;
    this->z += rhs;
    return (*this);
  };
  vec<3, T> &operator+=(const vec3 &rhs) {
    if (this != rhs) {
      this->x += rhs.x;
      this->y += rhs.y;
      this->z += rhs.z;
    }
    return (*this);
  };
  vec<3, T> &operator-=(float rhs) {
    this->x -= rhs;
    this->y -= rhs;
    this->z -= rhs;
    return (*this);
  };
  vec<3, T> &operator-=(const vec3 &rhs) {
    if (this != rhs) {
      this->x -= rhs.x;
      this->y -= rhs.y;
      this->z -= rhs.z;
    }
    return (*this);
  };
  vec<3, T> operator+(const vec3 &rhs) {
    vec3 ret;
    ret.x = this->x + rhs.x;
    ret.y = this->y + rhs.y;
    ret.z = this->z + rhs.z;
    return (ret);
  };
  vec<3, T> operator-(const vec3 &rhs) {
    vec3 ret;
    ret.x = this->x - rhs.x;
    ret.y = this->y - rhs.y;
    ret.z = this->z - rhs.z;
    return (ret);
  };
  constexpr vec<3, T> Normalize() { return (mini_glm::normalize(*this)); };
};

template <typename T> struct vec<4, T> {
  T x, y, z, w;
  constexpr vec() : x(0), y(0), z(0), w(0) {};
  constexpr vec(T x) : x(x), y(0), z(0), w(0) {};
  constexpr vec(T x, T y) : x(x), y(y), z(0), w(0) {};
  constexpr vec(T x, T y, T z) : x(x), y(y), z(z), w(0) {};
  constexpr vec(T x, T y, T z, T w) : x(x), y(y), z(z), w(w) {};
  constexpr vec(vec<4, T> &cp) : x(cp.x), y(cp.y), z(cp.z), w(cp.w) {};
  constexpr vec(vec<3, T> &cp) : x(cp.x), y(cp.y), z(cp.z), w(0) {};
  constexpr vec(vec<2, T> &cp) : x(cp.x), y(cp.y), z(0), w(0) {};
  constexpr vec(vec<1, T> &cp) : x(cp.x), y(0), z(0), w(0) {};
  vec<4, T> &operator=(const vec<4, T> &rhs) {
    if (this != &rhs) {
      this->x = rhs.x;
      this->y = rhs.y;
      this->z = rhs.z;
      this->w = rhs.w;
    }
    return (*this);
  };
  vec<4, T> &operator=(float rhs) {
    this->x = rhs;
    this->y = rhs;
    this->z = rhs;
    this->w = rhs;
    return (*this);
  };
  vec<4, T> &operator+=(float rhs) {
    this->x += rhs;
    this->y += rhs;
    this->z += rhs;
    this->w += rhs;
    return (*this);
  };
  vec<4, T> &operator+=(const vec4 &rhs) {
    if (this != rhs) {
      this->x += rhs.x;
      this->y += rhs.y;
      this->z += rhs.z;
      this->w += rhs.w;
    }
    return (*this);
  };
  vec<3, T> &operator-=(float rhs) {
    this->x -= rhs;
    this->y -= rhs;
    this->z -= rhs;
    this->w -= rhs;
    return (*this);
  };
  vec<4, T> &operator-=(const vec4 &rhs) {
    if (this != rhs) {
      this->x -= rhs.x;
      this->y -= rhs.y;
      this->z -= rhs.z;
      this->w -= rhs.w;
    }
    return (*this);
  };
  vec<4, T> operator+(const vec4 &rhs) {
    vec4 ret;
    ret.x = this->x + rhs.x;
    ret.y = this->y + rhs.y;
    ret.z = this->z + rhs.z;
    ret.w = this->w + rhs.w;
    return (ret);
  };
  vec<4, T> operator-(const vec4 &rhs) {
    vec4 ret;
    ret.x = this->x - rhs.x;
    ret.y = this->y - rhs.y;
    ret.z = this->z - rhs.z;
    ret.w = this->w - rhs.w;
    return (ret);
  };
  constexpr vec<4, T> Normalize() { return (mini_glm::normalize(*this)); };
};
} // namespace mini_glm

template <int length, typename T>
std::ostream &operator<<(std::ostream &os,
                         const mini_glm::vec<length, T> &vec) {
  if constexpr (length == 1)
    os << vec.x << std::endl;
  if constexpr (length == 2)
    os << vec.x << " " << vec.y << std::endl;
  if constexpr (length == 3)
    os << vec.x << " " << vec.y << " " << vec.z << std::endl;
  if constexpr (length == 4)
    os << vec.x << " " << vec.y << " " << vec.z << " " << vec.w << std::endl;
  return (os);
}

template <int length, typename T>
mini_glm::vec<length, T> operator+(mini_glm::vec<length, T> &rhs, float val) {
  if constexpr (length == 1)
    return (mini_glm::vec1(rhs.x + val));
  if constexpr (length == 2)
    return (mini_glm::vec2(rhs.x + val, rhs.y + val));
  if constexpr (length == 3)
    return (mini_glm::vec3(rhs.x + val, rhs.y + val, rhs.z + val));
  if constexpr (length == 4)
    return (mini_glm::vec4(rhs.x + val, rhs.y + val, rhs.x + val, rhs.w + val));
}

template <int length, typename T>
mini_glm::vec<length, T> operator*(mini_glm::vec<length, T> &rhs,
                                   float scalar) {
  std::cout << "the .HPP operation call\n";
  if constexpr (length == 1)
    return (mini_glm::vec1(rhs.x * scalar));
  if constexpr (length == 2)
    return (mini_glm::vec2(rhs.x * scalar, rhs.y * scalar));
  if constexpr (length == 3)
    return (mini_glm::vec3(rhs.x * scalar, rhs.y * scalar, rhs.z * scalar));
  if constexpr (length == 4)
    return (mini_glm::vec4(rhs.x * scalar, rhs.y * scalar, rhs.x * scalar,
                           rhs.z * scalar));
}

#endif
