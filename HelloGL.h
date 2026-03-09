#pragma once
#include <Windows.h>
#include <gl/GL.h>
#include <gl/GLU.h>

#include "GL/freeglut.h"
#include "GLUTCallbacks.h"

#include "InputManager.h"

#include <iostream>

class HelloGL {
public:
#define REFRESHRATE 16


	void Display();
	void Update();

	void DrawTriangle(float x, float y, float size, float rotationSpeed = 1);
	void DrawSquare(float x, float y, float size, int drawMode = GL_POLYGON);
	HelloGL(int argc, char* argv[]);
	~HelloGL(void);

	

//private:
	float rotation;
};

