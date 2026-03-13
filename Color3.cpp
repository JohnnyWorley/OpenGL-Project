#include "Color3.h"


Color3::Color3() {
	r = 0;
	g = 0;
	b = 0;
}

Color3::Color3(float r, float g, float b) {
	this->r = r;
	this->g = g;
	this->b = b;
}

Color3 Color3::Red = Color3(1, 0, 0);
Color3 Color3::Green = Color3(0, 1, 0);
Color3 Color3::Blue = Color3(0, 0, 1);
Color3 Color3::White = Color3(1, 1, 1);
Color3 Color3::Black = Color3(0, 0, 0);
