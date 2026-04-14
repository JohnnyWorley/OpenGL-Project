#pragma once
#include "Vector3.h"
class Camera {
public:
	float yaw;
	float pitch;
	Vector3 eye;
	Vector3 center;
	Vector3 up;

	Vector3 forward;
	Vector3 right;

	float sensitivty = 0.01;

	Camera() {
		eye = Vector3(0,0,1);
		center = Vector3(0,0,0);
		up = Vector3(0,1,0);
		yaw = -90;
		pitch = 0;
	}
	
};