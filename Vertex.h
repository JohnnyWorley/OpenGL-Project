#pragma once
#include "Vector3.h"
struct Vertex{
public:
	Vector3 position;
	Vector3 color;
	Vector3 textureCoord;
	Vector3 normal;
	Vertex(Vector3 v){
		position = v;
	}
};