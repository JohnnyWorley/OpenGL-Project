#pragma once
//#include "HelloGL.h"
#include "Texture2D.h"
struct Vector4 {
public:
	GLfloat r, g, b, a;
	Vector4(){
		r = 0;
		g = 0;
		b = 0;
		a = 0;
	}

	Vector4(float r, float g, float b, float a){
		this->r = r;
		this->g = g;
		this->b = b;
		this->a = a;
	}
};

class Material {
public:
	Texture2D* texture;
	float shininess;
	Vector4	ambient;
	Vector4	diffuse;
	Vector4	specular;
	Material() {
		shininess = 0;
		ambient.r = 0.2f;
		ambient.g = 0.2f;
		ambient.b = 0.2f;
		ambient.a = 1;

		diffuse.r = 0.8;
		diffuse.g = 0.8;
		diffuse.b = 0.8;
		diffuse.a = 1;

		specular.r = 0.0f;
		specular.g = 0.0f;
		specular.b = 0.0f;
		specular.a = 1;

		shininess = 0;
	}
};