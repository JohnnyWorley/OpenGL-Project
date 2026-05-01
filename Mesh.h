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
#include "Texture2D.h"
#include "Material.h"

struct Mesh {
	std::string name;
	std::vector<Vertex> vertexs;
	std::vector<unsigned int> indices;

	Material material;
	bool lit = true;

	void DrawMesh(Transform objectTransform);
};