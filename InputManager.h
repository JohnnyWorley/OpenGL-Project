#pragma once
#include <map>
class HelloGL;



class InputManager {
	HelloGL* Game;
public:
	InputManager(HelloGL* game);
	void KeyboardUp(unsigned char key, int x, int y);
	void KeyboardDown(unsigned char key, int x, int y);
};

