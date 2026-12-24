#include "vk_matrice.hpp"

std::ostream &operator<<(std::ostream &os, const mini_glm::mat4 &mat) {
  os << "array 0 : " << mat[0] << "array 1 : " << mat[1]
     << "array 2 : " << mat[2] << "array 3 : " << mat[3];
  return (os);
}
