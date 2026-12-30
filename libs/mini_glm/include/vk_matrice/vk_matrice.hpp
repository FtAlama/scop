#ifndef VK_MATRICE_HPP
#define VK_MATRICE_HPP

#include "vk_vector.hpp"
#include <array>
#include <cassert>
#include <cstdint>

namespace mini_glm {

template <typename T> struct mat4T {
  std::array<vec<4, T>, 4> arr{};

  constexpr mat4T() {
    arr[0] = vec4T<T>(1, 0, 0, 0);
    arr[1] = vec4T<T>(0, 1, 0, 0);
    arr[2] = vec4T<T>(0, 0, 1, 0);
    arr[3] = vec4T<T>(0, 0, 0, 1);
  };

  constexpr mat4T(const T &scalar) {
    arr[0] = vec4T<T>(scalar, 0, 0, 0);
    arr[1] = vec4T<T>(0, scalar, 0, 0);
    arr[2] = vec4T<T>(0, 0, scalar, 0);
    arr[3] = vec4T<T>(0, 0, 0, scalar);
  };

  constexpr vec4T<T> &operator[](uint32_t i) {
    assert(i <= 3);
    return arr[i];
  };
  constexpr const vec4T<T> &operator[](uint32_t i) const {
    assert(i <= 3);
    return arr[i];
  };

  constexpr mat4T<T> operator*(const mat4T &rhs) {
    mat4T multi;

    for (uint32_t i = 0; i < 4; i++) {
      for (uint32_t j = 0; j < 4; j++) {
        multi[i][j] = arr[i][0] * rhs[0][j] + arr[i][1] * rhs[1][j] +
                      arr[i][2] * rhs[2][j] + arr[i][3] * rhs[3][j];
      }
    }
    return (multi);
  }
};

typedef mat4T<float> mat4;

} // namespace mini_glm

#include "vk_matrice_operator.hpp"

#endif
