#include <iostream>

//User Made Includes
#include "HelloGL.h"

int main(int argc, char* argv[]) {
	
	HelloGL *game = new HelloGL(argc, argv); //Creates HelloGL, assigned to heap
	
	delete game; //clears helloGL from memory after the main loop has been exited
	return 0;
}