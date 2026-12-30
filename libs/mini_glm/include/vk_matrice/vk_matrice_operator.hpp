#ifndef VK_MATRICE_OPERATOR_HPP

#define VK_MATRICE_OPERATOR_HPP

#include <iostream>
#include <ostream>

namespace mini_glm {
template <typename T> struct mat4T;
};

template <typename T>
std::ostream &operator<<(std::ostream &os, const mini_glm::mat4T<T> &mat) {
  os << "matrice : \n"
     << "\t[" << mat[0] << "\n\t " << mat[1] << "\n\t " << mat[2] << "\n\t "
     << mat[3] << "]";
  return os;
}

#endif
