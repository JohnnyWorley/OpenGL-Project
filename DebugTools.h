#pragma once
#include <Windows.h>
#include <gl/GL.h>
#include <gl/GLU.h>
#include "GL/freeglut.h"

#include "Vector3.h"
#include "Color3.h"
class DebugTools {
public:
	static void DrawRay(Vector3 start, Vector3 direction, float distance, Color3 color = Color3::Red);
	static void DrawLine(Vector3 start, Vector3 end, Color3 color = Color3::Red);

};

