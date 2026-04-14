#pragma once
#include "Vector3.h"
#include "Vector2.h"
#include "Color3.h"
struct Vertex{
public:
	Vector3 position;
	Color3 color;
	Vector2 textureCoord;
	Vector3 normal;
	Vertex(Vector3 v){
		position = v;

	}
	Vertex() {
		position = Vector3::Zero;
	}
	/*
	Vertex operator=(Vertex v) {
		position = v.position;
		color = v.color;
		textureCoord = v.textureCoord;
		normal = v.normal;
	}
	*/
};