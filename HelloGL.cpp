#include "HelloGL.h"


HelloGL::HelloGL(int argc, char* argv[]) {

	rotation = 10;

	//Set up GLUT
	GLUTCallbacks::Init(this, new InputManager); //set up GLUTCallbacks
	glutInit(&argc, argv); //initialise glut
	glutInitDisplayMode(GLUT_DOUBLE); //enables double buffering
	glutInitWindowSize(640, 360); //set window size
	glutCreateWindow("My First OpenGL Window!"); //create window with name

	glutDisplayFunc(GLUTCallbacks::Display); //assign the display function of GLUT to Display
	glutTimerFunc(REFRESHRATE, GLUTCallbacks::Timer, REFRESHRATE);

	glutKeyboardFunc(GLUTCallbacks::KeyboardDown);
	glutKeyboardUpFunc(GLUTCallbacks::KeyboardUp);

	glutMainLoop(); //begins the main display loop
}

HelloGL::~HelloGL(void) {
	std::cout << "HelloGL Destroyed";
}


void HelloGL::Display() {
	glClear(GL_COLOR_BUFFER_BIT); //clears the screen
	DrawTriangle(0.0f, 0.0f, 0.5f , 1);

	glutSwapBuffers();
	glFlush(); //send information to the graphics card

}

void HelloGL::Update() {
	if (rotation > 360) {
		rotation = 0;
	}
	glutPostRedisplay();
}

/// <summary>
/// Draws a triangle with a given position and size. Position is from the center.
/// </summary>
/// <param name="x">X Position</param>
/// <param name="y">Y Position</param>
/// <param name="size">Size of Triangle</param>
void HelloGL::DrawTriangle(float x, float y, float size, float rotationSpeed) {
	glPushMatrix();

	glTranslatef(x, y, 0);
	glRotatef(rotation * rotationSpeed, 0, 1, 0);
	glScalef(size, size, size);


	glBegin(GL_TRIANGLES);
	{
		glColor3f(1, 0, 0);//define vertex colour
		glVertex2f(0.5f, -0.9f); //define vertex position

		glColor3f(0, 1, 0);
		glVertex2f(-0.5f, -0.9f);

		glColor3f(0, 0, 1);
		glVertex2f(0.0f, 0.9f);


		glColor3f(1, 1, 1); //resets colour back to default
		glEnd();
	}
	glPopMatrix();
}

void HelloGL::DrawSquare(float x, float y, float size, int drawMode) {
	glBegin(drawMode);
	{
		glVertex2f((-0.25f + x) * size, (-0.25f + y) * size);
		glVertex2f((-0.25f + x) * size, (0.25f + y) * size);
		glVertex2f((0.25f + x) * size, (0.25f + y) * size);
		glVertex2f((0.25f + x) * size, (-0.25f + y) * size);
	}
	glEnd();
}




