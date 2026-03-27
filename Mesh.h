#pragma once
#include <vector>

#include <Windows.h>
#include <gl/GL.h>
#include <gl/GLU.h>

#include "GL/freeglut.h"
#include "GLUTCallbacks.h"


#include "Vertex.h"
#include "Vector2.h"
#include "Transform.h"
struct Mesh {
	std::vector<Vertex> vertexs;
	std::vector<int> indices;
	std::vector<Vector2> textureCoordinates;
	Vertex* vertexsArray;
	int* indicesArray;
	Mesh() {

	}
	void DrawMesh(Transform objectTransform);
};