#pragma once
#include <vector>
#include "Vertex.h"
struct Mesh {
	std::vector<Vertex> vertexs;
	std::vector<int> indices;
	Vertex* vertexsArray;
	int* indicesArray;
	Mesh() {

	}
};