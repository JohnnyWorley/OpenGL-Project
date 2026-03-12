#pragma once
#include <map>
#include "HelloGL.h"
#include "KeyInput.h"

class InputManager {
#define INPUTKEYAMOUNT 256
private:
	HelloGL* Game;
	static bool keysHeld[INPUTKEYAMOUNT];
	static bool keysPressedThisFrame[INPUTKEYAMOUNT];
	static bool keysReleasedThisFrame[INPUTKEYAMOUNT];
	static uintmax_t keysHeldBytes;

public:

	

	InputManager(HelloGL* game);
	static void ResetFrameInput();

	//Alphanumeric Characters
	void KeyboardUp(unsigned char key, int x, int y);
	void KeyboardDown(unsigned char key, int x, int y);
	//Special Characters
	void SpecialKeyboardDown(int key, int x, int y);
	void SpecialKeyboardUp(int key, int x, int y);
	//Player Input Functions
	static bool GetKeyHeld(unsigned char key);
	static bool GetKeyDown(unsigned char key);
	static bool GetKeyUp(unsigned char key);
};

