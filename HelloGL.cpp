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


GameObject g(Vector3::Zero);

void HelloGL::Display() {
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT); //clears the screen

	Vertex a(Vector3(0.5f, -0.9f, 0));
	Vertex b(Vector3(-0.5f, -0.9f, 0));
	Vertex c(Vector3(0.0f, 0.3f, 0));
	Vertex vertexs[3] = {
		a,b,c
	};


	std::cout << a.position;

	g.transform.scale = Vector3::One / 5;
	DrawShape(g.transform, vertexs, 3);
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
		g.transform.rotation.y++;
	}
	if (InputManager::GetKeyHeld(KeyInput::A)) {
		g.transform.rotation.y--;
	}
	if (InputManager::GetKeyHeld(KeyInput::W)) {
		g.transform.rotation.x++;
	}
	if (InputManager::GetKeyHeld(KeyInput::S)) {
		g.transform.rotation.x--;

	}
	if (InputManager::GetKeyUp(KeyInput::Escape)){
		glutLeaveMainLoop();
	}
	Vector3 v(1,25,2321);
	Vector3 v2(10,10,15);
	v = v2;
	InputManager::ResetFrameInput();
	glutPostRedisplay();
}

/// <summary>
/// Draws a triangle with a given position and size. Position is from the center.
/// </summary>
/// <param name="x">X Position</param>
/// <param name="y">Y Position</param>
/// <param name="size">Size of Triangle</param>
void HelloGL::DrawTriangle(Transform transform) {

	glPushMatrix();

	glRotatef(transform.rotation.y, 0, 1, 0);
	glRotatef(transform.rotation.z, 0, 0, 1);
	glRotatef(transform.rotation.x, 1, 0, 0);


	glScalef(transform.scale.x, transform.scale.y, transform.scale.z);

	glTranslatef(transform.position.x, transform.position.y, transform.position.z);

	float array[2] = {
		0.5f, -0.9f
	};
	glBegin(GL_TRIANGLES);
	{
		glColor3f(1, 0, 0);//define vertex colour
		glVertex2fv(array); //define vertex position

		glColor3f(0, 1, 0);
		glVertex2f(-0.5f, -0.9f);

		glColor3f(0, 0, 1);
		glVertex2f(0.0f, 0.3f);


		glColor3f(1, 1, 1); //resets colour back to default
		glEnd();
	}
	glPopMatrix();
}

void HelloGL::DrawSquare(Transform transform) {
	glPushMatrix();

	glRotatef(transform.rotation.y, 0, 1, 0);
	glRotatef(transform.rotation.z, 0, 0, 1);
	glRotatef(transform.rotation.x, 1, 0, 0);

	glScalef(transform.scale.x, transform.scale.y, transform.scale.z);

	glTranslatef(transform.position.x, transform.position.y, transform.position.z);

	glPointSize(5);
	
	glBegin(GL_POINTS);
	{
		glColor3f(1,1,1);
		glVertex3f(-1, -1, -1);

		glColor3f(0, 1, 1);
		glVertex3f(1, -1, -1);
		
		glColor3f(1, 0, 1);
		glVertex3f(1, 1, -1);
		
		glColor3f(1, 1, 0);
		glVertex3f(-1, 1, -1);
		
		glColor3f(0, 0, 1);
		glVertex3f(-1, -1, 1);
		
		glColor3f(0, 1, 0);
		glVertex3f(1, -1, 1);
		
		glColor3f(0, 0, 1);
		glVertex3f(1, 1, 1);
		
		glColor3f(0.5f, 1, 0.3f);
		glVertex3f(-1, 1, 1);

		glEnd();
	}
	glPopMatrix();
}

void HelloGL::DrawShape(Transform transform, Vertex* vertex, int vrxc) {
	std::cout << vertex[0].position;
	glPushMatrix();

	glRotatef(transform.rotation.y, 0, 1, 0);
	glRotatef(transform.rotation.z, 0, 0, 1);
	glRotatef(transform.rotation.x, 1, 0, 0);

	glScalef(transform.scale.x, transform.scale.y, transform.scale.z);

	glTranslatef(transform.position.x, transform.position.y, transform.position.z);


	glBegin(GL_TRIANGLES);
	{
		for (int i = 0; i < vrxc; i++){
			glVertex3f(vertex[i].position.x, vertex[i].position.y, vertex[i].position.z);
		}
		glEnd();
	}
	glPopMatrix();
}






