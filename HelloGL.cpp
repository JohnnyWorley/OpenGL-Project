#include "HelloGL.h"
GameObject g(Vector3::Zero);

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

	g.mesh = FileLoader::LoadOBJ("Models/Teapot.obj");

	glutMainLoop(); //begins the main display loop
}

HelloGL::~HelloGL(void) {
	std::cout << "HelloGL Destroyed";
}






void HelloGL::Display() {
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT); //clears the screen

	


	g.transform.scale = Vector3::One / 6000;
	g.transform.position = Vector3(0, -1, 0);
	
	DrawShape(g.transform, g.mesh, g.mesh.vertexs.size());

	glFlush(); //send information to the graphics card
	glutSwapBuffers();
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
	
	InputManager::ResetFrameInput();
	glutPostRedisplay();
}


//hi
void HelloGL::DrawShape(Transform transform, Mesh mesh, int vrxc) {
	glPushMatrix();

	glRotatef(transform.rotation.y, 0, 1, 0);
	glRotatef(transform.rotation.z, 0, 0, 1);
	glRotatef(transform.rotation.x, 1, 0, 0);

	glScalef(transform.scale.x, transform.scale.y, transform.scale.z);

	glTranslatef(transform.position.x, transform.position.y, transform.position.z);
	glPointSize(1);
	glBegin(GL_TRIANGLES);
	{
		//std::cout << "Vertexs Array Size: " << mesh.vertexs.size() << "\n";
		//std::cout << "Indices Array Size: " << mesh.indices.size() << "\n";
		for (int i = 0; i < mesh.indices.size(); i++) {
			//std::cout << "I: " << i << "\n";
			int verticeIndex = mesh.indices[i];
			//std::cout << "Mesh Indices at I = " << verticeIndex << "\n";
			if (verticeIndex >= mesh.vertexs.size()) {
				continue;
			}
			Vertex v = mesh.vertexs[verticeIndex];
			glVertex3f(v.position.x, v.position.y, v.position.z);
		}
		glEnd();
	}
	glPopMatrix();
}
