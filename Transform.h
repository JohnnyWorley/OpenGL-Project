#pragma once
#include "Vector3.h"
class Transform {
public:

	Transform();
	Transform(const Transform &t);
	Transform(Vector3 pos, Vector3 rot, Vector3 scale);
	Vector3 position;
	Vector3 rotation;
	Vector3 scale; 
	Transform operator=(Transform t);
	
};

