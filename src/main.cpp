#include "0_triangleApplication.hpp"
#include "mini_glm.hpp"

int main(void) {
  mini_glm::vec2 vec2;
  mini_glm::vec4 l(3);
  mini_glm::vec1 v;

  mini_glm::vec3 v3(10, 2, -5);
  mini_glm::vec3 v3bis(20, 4, -2);
  v += 10;
  l += 5;
  std::cout << v.Normalize() << std::endl;
  std::cout << vec2 << std::endl;
  std::cout << l << std::endl;
  std::cout << l + 2 << std::endl;
  std::cout << mini_glm::normalize(l) << " " << l.Normalize() << std::endl;
  mini_glm::vec2 two(0.0f, 5.0f);
  std::cout << "magnitude : " << mini_glm::length(two) << std::endl;
  std::cout << v << std::endl;

  std::cout << "product: " << v * (v + 10) << std::endl;
  std::cout << "dot product: " << mini_glm::dot(v, v + 5) << std::endl;
  std::cout << "dot product in the struct : " << v.dot(v + 5.10) << std::endl;
  std::cout << "cross product: " << mini_glm::cross(v3bis, v3) << std::endl;
  std::cout << "cross product in the struct : " << v3.cross(v3bis) << std::endl;
  vec2 += 50;

  mini_glm::mat4 m(2);
  mini_glm::mat4 m2(0.8f);

  std::cout << m << std::endl;
  std::cout << "m[2][2] : " << m[2][2] << std::endl;
	std::cout << m2 << std::endl;
	std::cout << "m * m2 : " << m * m2 << std::endl;

  TriangleApplication app;
  try {
    app.run();
  } catch (const std::exception &e) {
    std::cerr << e.what() << std::endl;
  }
  return (0);
}
