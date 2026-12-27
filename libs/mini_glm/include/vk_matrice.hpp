#ifndef VK_MATRICE_HPP
#define VK_MATRICE_HPP

#include "vk_vector.hpp"
#include <array>
#include <cstdint>

namespace mini_glm {

template <typename T> struct mat4 {
  std::array<vec<4, T>, 4> arr;

  constexpr mat4() {
    arr[0] = vec4(1, 0, 0, 0);
    arr[1] = vec4(0, 1, 0, 0);
    arr[2] = vec4(0, 0, 1, 0);
    arr[3] = vec4(0, 0, 0, 1);
  };

  constexpr mat4(const int &scalar) {
    arr[0] = vec4(scalar, 0, 0, 0);
    arr[1] = vec4(0, scalar, 0, 0);
    arr[2] = vec4(0, 0, scalar, 0);
    arr[3] = vec4(0, 0, 0, scalar);
  };

  constexpr vec4 &operator[](uint32_t i) { return arr[i]; };
  constexpr const vec4 &operator[](uint32_t i) const { return arr[i]; };
};
} // namespace mini_glm

template<typename T>
std::ostream &operator<<(std::ostream &os, const mini_glm::mat4<T> &);

#endif
