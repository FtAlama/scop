#ifndef VK_MATRICE_HPP
#define VK_MATRICE_HPP

#include "vk_vector.hpp"
#include <array>
#include <cstdint>

namespace mini_glm {
template <int row, int col, typename T> struct mat;
typedef mat<3, 3, float> mat3;
typedef mat<4, 4, float> mat4;

template <typename T> struct mat<4, 4, T> {
  std::array<vec<4, T>, 4> arr;

  constexpr mat() {
    arr[0] = vec4(1, 0, 0, 0);
    arr[1] = vec4(0, 1, 0, 0);
    arr[2] = vec4(0, 0, 1, 0);
    arr[3] = vec4(0, 0, 0, 1);
  };
  
	constexpr mat(const int &scalar) {
    arr[0] = vec4(scalar, 0, 0, 0);
    arr[1] = vec4(0, scalar, 0, 0);
    arr[2] = vec4(0, 0, scalar, 0);
    arr[3] = vec4(0, 0, 0, scalar);
  };

  constexpr vec4 &operator[](uint32_t i) { return arr[i]; };
  constexpr const vec4 &operator[](uint32_t i) const { return arr[i]; };
};
}



std::ostream &operator<<(std::ostream &os, const mini_glm::mat4 &mat); 


#endif
