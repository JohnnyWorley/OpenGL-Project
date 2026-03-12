#include "HelloGL.h"

HelloGL::HelloGL(int argc, char* argv[]) {

	xRotation = 0;
	yRotation = 0;
	zRotation = 0;
	gravity = -0.002f;
	//Set up GLUT
	GLUTCallbacks::Init(this, new InputManager(this)); //set up GLUTCallbacks
	glutInit(&argc, argv); //initialise glut
	glutSetKeyRepeat(GLUT_KEY_REPEAT_OFF); //stops keyboard down func being called continously when held, needed for my custom input manager :)
	glutInitDisplayMode(GLUT_DOUBLE); //enables double buffering
	glutInitWindowSize(640, 360); //set window size
	glutCreateWindow("My First OpenGL Window!"); //create window with name

	glutDisplayFunc(GLUTCallbacks::Display); //assign the display function of GLUT to Display
	glutTimerFunc(REFRESHRATE, GLUTCallbacks::Timer, REFRESHRATE);

	glutKeyboardFunc(GLUTCallbacks::KeyboardDown); //when key is pushed down
	glutKeyboardUpFunc(GLUTCallbacks::KeyboardUp); //when key is released
	glutSpecialFunc(GLUTCallbacks::SpecialKeyboardDown);
	glutSpecialUpFunc(GLUTCallbacks::SpecialKeyboardUp);

	glEnable(GL_DEPTH_TEST);

	glLoadIdentity();
	glClearColor(0,0,0,0);

	

	glutMainLoop(); //begins the main display loop
}

HelloGL::~HelloGL(void) {
	std::cout << "HelloGL Destroyed";
}



void HelloGL::Display() {
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT); //clears the screen
	DrawTriangle(-0.75f, 0.0f, 0.25f, 1);


	glutSwapBuffers();
	glFlush(); //send information to the graphics card

}
bool start = false;
float velocityY = 0;
float yMovement = 0;
void HelloGL::Update() {
	if (xRotation > 360) {
		xRotation = 0;
	}

	if (InputManager::GetKeyHeld(KeyInput::D)) {
		yRotation++;
	}
	if (InputManager::GetKeyHeld(KeyInput::A)) {
		yRotation--;
	}
	if (InputManager::GetKeyHeld(KeyInput::W)) {
		xRotation++;
	}
	if (InputManager::GetKeyHeld(KeyInput::S)) {
		xRotation--;
	}
	if (InputManager::GetKeyUp(KeyInput::Escape)){
		glutLeaveMainLoop();
	}
	Vector3 v(1,25,2321);
	Vector3 v2(10,10,15);
	v = v + v2;
	std::cout << v;
	InputManager::ResetFrameInput();
	glutPostRedisplay();
}

/// <summary>
/// Draws a triangle with a given position and size. Position is from the center.
/// </summary>
/// <param name="x">X Position</param>
/// <param name="y">Y Position</param>
/// <param name="size">Size of Triangle</param>
Transform t;

void HelloGL::DrawTriangle(float x, float y, float size, float rotationSpeed) {
	glPushMatrix();




	glRotatef(yRotation * rotationSpeed, 0, 1, 0);
	glRotatef(zRotation * rotationSpeed, 0, 0, 1);
	glRotatef(xRotation * rotationSpeed, 1, 0, 0);


	glScalef(size, size, size);


	glBegin(GL_TRIANGLES);
	{
		glColor3f(1, 0, 0);//define vertex colour
		glVertex2f(0.5f, -0.9f); //define vertex position

		glColor3f(0, 1, 0);
		glVertex2f(-0.5f, -0.9f);

		glColor3f(0, 0, 1);
		glVertex2f(0.0f, 0.3f);


		glColor3f(1, 1, 1); //resets colour back to default
		glEnd();
	}
	glPopMatrix();
}






