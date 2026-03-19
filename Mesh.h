#pragma once
#include <vector>
#include "Vertex.h"
#include "Vector2.h"
struct Mesh {
	std::vector<Vertex> vertexs;
	std::vector<int> indices;
	std::vector<Vector2> textureCoordinates;
	Vertex* vertexsArray;
	int* indicesArray;
	Mesh() {

	}
};