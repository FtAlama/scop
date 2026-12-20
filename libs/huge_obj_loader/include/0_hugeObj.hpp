#ifndef HUGE_OBJ_HPP

#define HUGE_OBJ_HPP

#include <vector>
#include <string>

namespace hugeobj {

struct attrib_t {
	std::vector<float> vertices;
	std::vector<float> normals;
	std::vector<float> texcoords;
};

struct index_t {
	int vertex_index = -1;
	int normal_index = -1;
	int texcoord_index = -1;
};

struct mesh_t {
	std::vector<index_t> indices;
	std::vector<unsigned int> num_face_vertices;
};


struct shape_t {
	std::string name;
	mesh_t mesh;
};

} // namespace hugeobj

#endif
