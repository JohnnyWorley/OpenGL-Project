#pragma once
#include <iostream>
#include <fstream>

#include <Windows.h>
#include <gl/GL.h>
#include <gl/GLU.h>
#include <vector>

#include "GL/freeglut.h"
#include "GLUTCallbacks.h"
#include "stb_image.h"
struct Texture2D{
public:
	GLuint textureID;
	int textureWidth;
	int textureHeight;
	int textureChannels;

	Texture2D();
	~Texture2D();

	bool LoadTexture(const char* path);
};