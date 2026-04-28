#include "InputManager.h"

bool InputManager::keysHeld[INPUTKEYAMOUNT] = { false };
bool InputManager::keysPressedThisFrame[INPUTKEYAMOUNT] = { false };
bool InputManager::keysReleasedThisFrame[INPUTKEYAMOUNT] = { false };
bool InputManager::mouseButtonsHeld[5] = { false };
bool InputManager::mouseButtonsPressedThisFrame[5] = { false };
bool InputManager::mouseButtonsReleasedThisFrame[5] = { false };

//std::bitset<256> test;
/// <summary>
/// Resets all keys pressed and released in the current frame back to false.
/// </summary>
void InputManager::ResetFrameInput() {
	memset(keysPressedThisFrame, false, INPUTKEYAMOUNT);
	memset(keysReleasedThisFrame, false, INPUTKEYAMOUNT);
	memset(mouseButtonsPressedThisFrame, false, 5);
	memset(mouseButtonsReleasedThisFrame, false, 5);
}

InputManager::InputManager(HelloGL* game) {
	Game = game;
	
}


void InputManager::KeyboardUp(unsigned char key, int x, int y) {
	keysHeld[tolower(key)] = false;
	keysReleasedThisFrame[tolower(key)] = true;
}
void InputManager::KeyboardDown(unsigned char key, int x, int y) {
	keysHeld[tolower(key)] = true;
	keysPressedThisFrame[tolower(key)] = true;

}
void InputManager::SpecialKeyboardDown(int key, int x, int y) {
	keysHeld[tolower(key)] = true;
	keysReleasedThisFrame[tolower(key)] = true;
}
void InputManager::SpecialKeyboardUp(int key, int x, int y) {
	keysHeld[tolower(key)] = false;
}
//Left Click = 0
//Middle Mouse Click = 1
//Right Mouse Click = 2
//Scroll Up = 3
//Scroll Down = 4
//State is 0 when down, 1 when released
void InputManager::MouseInput(int button, int state, int x, int y) {
	if (button < 5) {
		switch (state) {
		case 0:
			mouseButtonsHeld[button] = true;
			mouseButtonsPressedThisFrame[button] = true;
			break;
		case 1:
			mouseButtonsReleasedThisFrame[button] = true;
			mouseButtonsHeld[button] = false;
		}
	}

}

bool InputManager::GetMouseHeld(int key) {
	return mouseButtonsHeld[key];
}

bool InputManager::GetMouseDown(int key) {
	return mouseButtonsPressedThisFrame[key];
}

bool InputManager::GetMouseUp(int key) {
	return mouseButtonsReleasedThisFrame[key];
}
int previousMouseX = 0;
int previousMouseY = 0;
int mouseX = 0;
int mouseY = 0;


bool mouseJustWarped = false;
void InputManager::MouseSceneMovement(int x, int y) {
	if (mouseButtonsHeld[KeyInput::Mouse2] == true && !mouseJustWarped) {
		glutSetCursor(GLUT_CURSOR_NONE);
		previousMouseX = mouseX;
		previousMouseY = mouseY;
		mouseX = x;
		mouseY = y;

		float xDiff = mouseX - previousMouseX;
		float yDiff = mouseY - previousMouseY;

		
		Game->camera->yaw += (xDiff / 100) * 3.14f / 180.0f;
		Game->camera->pitch -= (yDiff / 100) * 3.14f / 180.0f;
		if (Game->camera->pitch > 1.57){
			Game->camera->pitch = 1.57;
		}
		else if (Game->camera->pitch < -1.57){
			Game->camera->pitch = -1.57;
		}
		float radYaw = Game->camera->yaw;
		float radPitch = Game->camera->pitch;
		Game->camera->center.x = Game->camera->eye.x + cos(radYaw) * cos(radPitch);
		Game->camera->center.y = Game->camera->eye.y + sin(radPitch);
		Game->camera->center.z = Game->camera->eye.z + sin(radYaw) * cos(radPitch);
		//Screen Wrapping

		if (mouseX > Game->screenX - 5) {
			glutWarpPointer(10, mouseY);
			previousMouseX = 10;
			mouseX = 10;
			mouseJustWarped = true;
		}
		else if (mouseX < 5) {
			glutWarpPointer(Game->screenX - 10, mouseY);
			previousMouseX = Game->screenX - 10;
			mouseX = Game->screenX - 10;
			mouseJustWarped = true;
		}
		if (mouseY > Game->screenY - 5) {
			glutWarpPointer(mouseX, 10);
			previousMouseY = 10;
			mouseY =  10;
			mouseJustWarped = true;
		}
		else if (mouseY < 5) {
			glutWarpPointer(mouseX, Game->screenY - 10);
			previousMouseY = Game->screenY - 10;
			mouseY = Game->screenY - 10;
			mouseJustWarped = true;
		}
	}
	else if (mouseJustWarped) {
		mouseJustWarped = false;
	}
}

void InputManager::GetMousePosition(int x, int y) {
	previousMouseX = mouseX;
	previousMouseY = mouseY;
	mouseX = x;
	mouseY = y;	
}


/// <summary>
/// Checks if the given key is currently being held down.
/// </summary>
/// <param name="key"> - Key to check.</param>
/// <returns>True if key held, false otherwise.</returns>
bool InputManager::GetKeyHeld(unsigned char key) { 
	return keysHeld[tolower(key)];
}
/// <summary>
/// Checks if the given key has been pressed this frame.
/// </summary>
/// <param name="key"> - Key to check.</param>
/// <returns>True if key pressed, false otherwise.</returns>
bool InputManager::GetKeyDown(unsigned char key) {
	return keysPressedThisFrame[key];
}
/// <summary>
/// Checks if the given key has been released this frame.
/// </summary>
/// <param name="key"> - Key to check.</param>
/// <returns>True if key released, false otherwise.</returns>
bool InputManager::GetKeyUp(unsigned char key) {
	return keysReleasedThisFrame[key];
}
