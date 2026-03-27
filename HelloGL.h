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
#include "Camera.h"
#include "DebugTools.h"
#include "Scene.h"

#include <iostream>

class HelloGL {
public:
#define REFRESHRATE 16

	Camera* camera;
	void Display();
	void Update();

	void DrawMesh(Transform transform, Mesh mesh, int vrxc);
	HelloGL(int argc, char* argv[]);
	~HelloGL(void);
	
	int screenX = 800;
	int screenY = 800;
};

