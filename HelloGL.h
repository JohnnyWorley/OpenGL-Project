#pragma once
#include <Windows.h>
#include <gl/GL.h>
#include <gl/GLU.h>

#include "GL/freeglut.h"
#include "GLUTCallbacks.h"

#include "InputManager.h"
#include "Transform.h"

#include <iostream>

class HelloGL {
public:
#define REFRESHRATE 16


	void Display();
	void Update();

	void DrawTriangle(float x, float y, float size, float rotationSpeed = 1);
	HelloGL(int argc, char* argv[]);
	~HelloGL(void);


	float xRotation;
	float yRotation;
	float zRotation;
	float gravity;
};

