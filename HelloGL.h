#pragma once
#include <Windows.h>
#include <gl/GL.h>
#include <gl/GLU.h>
#include <vector>
#include <mmsystem.h>

#include "GL/freeglut.h"
#include "GLUTCallbacks.h"

#include "InputManager.h"
#include "GameObject.h"
#include "Mesh.h"
#include "Light.h"
#include "Vertex.h"
#include "FileLoader.h"
#include "Camera.h"
#include "DebugTools.h"
#include "Scene.h"
#include "stb_image.h"
#include "RotateWindmill.h"

#include <iostream>

class HelloGL {
public:
#define REFRESHRATE 16

	Camera* camera;
	void Display();
	void Update();
	void ResizeWindow(int width, int height);

	void RenderText(float x, float y, const char* text, Color3 color = Color3::White);

	HelloGL(int argc, char* argv[]);
	~HelloGL(void);
	
	int screenX = 800;
	int screenY = 800;
};

