#include "vk_vector.hpp"
#include <iostream>

int main(void) {
  mini_glm::vec2 vec2;
  mini_glm::vec4 l(3);
  mini_glm::vec1 v;

  v += 10;
  l += 5;
  std::cout << v.Normalize() << std::endl;
  std::cout << vec2 << std::endl;
  std::cout << l << std::endl;
  std::cout << l + 2 << std::endl;
  std::cout << mini_glm::normalize(l) << " "
  << l.Normalize() << std::endl;
  mini_glm::vec2 two(0.0f, 5.0f);
  std::cout << "magnitude : " << mini_glm::length(two) << std::endl;
  vec2 += 50;
  return (0);
}
