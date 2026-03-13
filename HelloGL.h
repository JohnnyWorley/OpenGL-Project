#pragma once
#include <Windows.h>
#include <gl/GL.h>
#include <gl/GLU.h>
#include <vector>

#include "GL/freeglut.h"
#include "GLUTCallbacks.h"

#include "InputManager.h"
#include "GameObject.h"
#include "Mesh.h"
#include "Vertex.h"
#include "FileLoader.h"


#include <iostream>

class HelloGL {
public:
#define REFRESHRATE 16


	void Display();
	void Update();

	void DrawShape(Transform transform, Mesh mesh, int vrxc);
	HelloGL(int argc, char* argv[]);
	~HelloGL(void);


	float xRotation;
	float yRotation;
	float zRotation;
	float gravity;


};

