#pragma once
#include "Vector3.h"
#include "Color3.h"
class Light {
public:
	Vector3 position;
	Vector3 direction;
	int isSpotLight = 1;

	Color3 ambient;
	Color3 diffuse;
	Color3 specular;
	Light(){
		ambient = Color3(0,0,0);
		diffuse = Color3(0.7,0.7,0.7);
		specular = Color3(0.5,0.5,0.5);
	}
};

