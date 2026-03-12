#pragma once


class HelloGL;
class InputManager;

namespace GLUTCallbacks {
	void Init(HelloGL* gl, InputManager* im);
	void Display();
	void Timer(int preferredRefresh);
	void KeyboardUp(unsigned char key, int x, int y);
	void KeyboardDown(unsigned char key, int x, int y);
	void SpecialKeyboardUp(int key, int x, int y);
	void SpecialKeyboardDown(int key, int x, int y);
}

