#include "HelloGL.h"
int i = 0;
HelloGL::HelloGL(int argc, char* argv[]) {
	GLUTCallbacks::Init(this); //set up GLUTCallbacks
	glutInit(&argc, argv); //initialise glut
	glutInitWindowSize(640, 360); //set window size
	glutCreateWindow("My First OpenGL Window!"); //create window with name
	glutDisplayFunc(GLUTCallbacks::Display); //assign the display function of GLUT to Display
	glutMainLoop(); //begins the main display loop
}

HelloGL::~HelloGL(void) {
	std::cout << "HelloGL Destroyed";
}
void HelloGL::Display() {
	std::cout << "x: " << glutGet(GLUT_WINDOW_WIDTH) << " y: " << glutGet(GLUT_WINDOW_HEIGHT) << "\n";
	glClear(GL_COLOR_BUFFER_BIT); //clears the screen
	DrawTriangle(1,0, 0.1f); //
	DrawTriangle(-1,0, 0.1f);
	DrawSquare(0, -0.5f, 0.5f, GL_LINE_LOOP);
	glFlush(); //send information to the graphics card

}

/// <summary>
/// Draws a triangle with a given position and size. Position is from the center.
/// </summary>
/// <param name="x">X Position</param>
/// <param name="y">Y Position</param>
/// <param name="size">Size of Triangle</param>
void HelloGL::DrawTriangle(float x, float y, float size) {
	
	glBegin(GL_TRIANGLES);
	{
		
		glColor3f(1, 0, 0);//define vertex colour
		glVertex2f((0.5f + x) * size, (-0.9f + y) * size); //define vertex position

		glColor3f(0, 1, 0);
		glVertex2f((-0.5f + x) * size, (-0.9f + y) * size);

		glColor3f(0, 0, 1);
		glVertex2f((0.0f + x) * size, (0.9f + y) * size);


		glColor3f(1, 1, 1); //resets colour back to default
		glEnd();
	}
	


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

