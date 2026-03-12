#include "InputManager.h"

bool InputManager::keysHeld[INPUTKEYAMOUNT] = { false };
bool InputManager::keysPressedThisFrame[INPUTKEYAMOUNT] = { false };
bool InputManager::keysReleasedThisFrame[INPUTKEYAMOUNT] = { false };

/// <summary>
/// Resets all keys pressed and released in the current frame back to false.
/// </summary>
void InputManager::ResetFrameInput() {
	memset(keysPressedThisFrame, false, INPUTKEYAMOUNT);
	memset(keysReleasedThisFrame, false, INPUTKEYAMOUNT);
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
