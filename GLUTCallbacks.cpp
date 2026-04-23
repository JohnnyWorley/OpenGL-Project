#include "GLUTCallbacks.h"
#include "HelloGL.h"

//We use GLUTCallbacks instead of calling display in helloGL directly because OpenGL/FreeGLUT is a C library
//Because of this we use a C wrapper to call C++ functions
namespace GLUTCallbacks {
	namespace { //anonymous namespace, anything inside of here is only visible to parent namespace
		HelloGL* helloGL = nullptr;
		InputManager* inputManager = nullptr;
	}
	void Init(HelloGL* gl, InputManager* im) {
		helloGL = gl;
		inputManager = im;
	}

	void Display() {
		if (helloGL != nullptr) {
			helloGL->Display();
		}
	}
	void Timer(int preferredRefreshRate) {
		int updateTime = glutGet(GLUT_ELAPSED_TIME);
		helloGL->Update();
		updateTime = glutGet(GLUT_ELAPSED_TIME) - updateTime;
		glutTimerFunc(preferredRefreshRate - updateTime, GLUTCallbacks::Timer, preferredRefreshRate);
	}

	void KeyboardUp(unsigned char key, int x, int y) //keyboard callbacks
	{
		inputManager->KeyboardUp(key, x, y);
	}
	void KeyboardDown(unsigned char key, int x, int y) {
		inputManager->KeyboardDown(key, x, y);
	}
	void SpecialKeyboardUp(int key, int x, int y){
		inputManager->SpecialKeyboardUp(key,x,y);
	}
	void SpecialKeyboardDown(int key, int x, int y){
		std::cout << key << "\n";
		inputManager->SpecialKeyboardDown(key, x, y);
	}
	void MouseInput(int button, int state, int x, int y) {
		inputManager->MouseInput(button, state, x, y);
	}
	void MouseSceneMovement(int x, int y) {
		inputManager->MouseSceneMovement(x, y);
	}
	void GetMousePosition(int x, int y) {
		inputManager->GetMousePosition(x, y);
	}
	void ResizeWindow(int width, int height) {
		helloGL->ResizeWindow(width, height);
	}
}