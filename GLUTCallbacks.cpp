#include "GLUTCallbacks.h"
#include "HelloGL.h"

//We use GLUTCallbacks instead of calling display in helloGL directly because OpenGL/FreeGLUT is a C library
//Because of this we use a C wrapper to call C++ functions
namespace GLUTCallbacks {
	namespace { //anonymous namespace, anything inside of here is only visible to parent namespace
		HelloGL* helloGL = nullptr;
	}
	void Init(HelloGL* gl) {
		helloGL = gl;
	}

	void Display() {
		if (helloGL != nullptr) {
			helloGL->Display();
		}
	}
	void Idle() {
		std::cout << "Idle";
	}
}