#pragma once

struct Vector4 {
public:
	int r, g, b, a;
};

class Material {
public:
	float shininess;
	Vector4	ambient;
	Vector4	diffuse;
	Vector4	specular;
};