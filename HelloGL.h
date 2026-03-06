#pragma once
#include <Windows.h>
#include <gl/GL.h>
#include <gl/GLU.h>

#include "GL/freeglut.h"
#include "GLUTCallbacks.h"

#include <iostream>

class HelloGL {
public:
#define REFRESHRATE 16;

	void Display();
	void DrawTriangle(float x, float y, float size);
	void DrawSquare(float x, float y, float size, int drawMode = GL_POLYGON);
	HelloGL(int argc, char* argv[]);
	~HelloGL(void);
	
};

