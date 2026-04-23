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
	std::vector<Vertex> vertexs;
	std::vector<unsigned int> indices;

	Material material;
	Texture2D* texture;
	

	void DrawMesh(Transform objectTransform);
};