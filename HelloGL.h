#pragma once
#include <Windows.h>
#include <gl/GL.h>
#include <gl/GLU.h>
#include <vector>

#include "GL/freeglut.h"
#include "GLUTCallbacks.h"

#include "InputManager.h"
#include "GameObject.h"
#include "Vertex.h"

#include <iostream>

class HelloGL {
public:
#define REFRESHRATE 16


	void Display();
	void Update();

	void DrawTriangle(Transform transform);
	void DrawSquare(Transform transform);
	void DrawShape(Transform transform, Vertex* vertex, int vrxc);
	HelloGL(int argc, char* argv[]);
	~HelloGL(void);


	float xRotation;
	float yRotation;
	float zRotation;
	float gravity;

	std::vector<GameObject> objectsInScene;

};

