#include "HelloGL.h"
GameObject g1(Vector3(10,0,0));
GameObject g2(Vector3(-10,0,0));
GameObject g3(Vector3(0,0,10));
GameObject g4(Vector3(0,0,-10));
Mesh teapotMesh;

HelloGL::HelloGL(int argc, char* argv[]) {

	camera = new Camera();
	//Set up GLUT
	glutInit(&argc, argv); //initialise glut (MUST CALL FIRST)
	GLUTCallbacks::Init(this, new InputManager(this)); //set up GLUTCallbacks
	glutSetKeyRepeat(GLUT_KEY_REPEAT_OFF); //stops keyboard down func being called continously when held, needed for my custom input manager :)
	glutInitDisplayMode(GLUT_DOUBLE); //enables double buffering
	glutInitWindowSize(800, 800); //set window size
	glutCreateWindow("My First OpenGL Window!"); //create window with name

	glutDisplayFunc(GLUTCallbacks::Display); //assign the display function of GLUT to Display
	glutTimerFunc(REFRESHRATE, GLUTCallbacks::Timer, REFRESHRATE);

	glutKeyboardFunc(GLUTCallbacks::KeyboardDown); //when key is pushed down
	glutKeyboardUpFunc(GLUTCallbacks::KeyboardUp); //when key is released
	glutSpecialFunc(GLUTCallbacks::SpecialKeyboardDown);
	glutSpecialUpFunc(GLUTCallbacks::SpecialKeyboardUp);
	glutMouseFunc(GLUTCallbacks::MouseInput);
	glutMotionFunc(GLUTCallbacks::MouseSceneMovement);
	glutPassiveMotionFunc(GLUTCallbacks::GetMousePosition);

	glEnable(GL_DEPTH_TEST);

	
	glClearColor(1,1,1,1);

	Mesh temple = FileLoader::LoadOBJ("Models/Temple.obj");
	teapotMesh = FileLoader::LoadOBJ("Models/Owlk.obj");
	g1.mesh = temple;
	g1.transform.scale = Vector3::One / 5;
	g1.transform.position = Vector3(2, 0, 0);

	g2.mesh = teapotMesh;
	g2.transform.scale = Vector3::One / 5;
	g2.transform.position = Vector3(-2, 0, 0);


	g3.mesh = teapotMesh;
	g3.transform.scale = Vector3::One / 5;
	g3.transform.position = Vector3(0, 0, 2);


	g4.mesh = teapotMesh;
	g4.transform.scale = Vector3::One / 5;
	g4.transform.position = Vector3(0, 0, -2);

	
	

	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();

	glViewport(0, 0, 800, 800);
	gluPerspective(45, 1, 0.00001f, 1000);

	glMatrixMode(GL_MODELVIEW);

	glutMainLoop(); //begins the main display loop
}

HelloGL::~HelloGL(void) {
	std::cout << "HelloGL Destroyed";
	delete camera;
}




void HelloGL::Display() {
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT); //clears the screen

	DrawShape(g1.transform, g1.mesh, g1.mesh.indices.size());
	DrawShape(g2.transform, g2.mesh, g2.mesh.indices.size());
	DrawShape(g3.transform, g3.mesh, g3.mesh.indices.size());
	DrawShape(g4.transform, g3.mesh, g4.mesh.indices.size());
	glFlush(); //send information to the graphics card
	glutSwapBuffers();
}
bool wireframeEnabled = false;
void HelloGL::Update() {
	glLoadIdentity();
	gluLookAt
	(
		camera->eye.x, camera->eye.y, camera->eye.z, 
		camera->center.x, camera->center.y, camera->center.z, 
		camera->up.x, camera->up.y, camera->up.z
	);
	if (InputManager::GetKeyHeld(KeyInput::W)) {
		camera->eye.z -= 0.01f;
		camera->center.z -= 0.01f;
	}
	if (InputManager::GetKeyHeld(KeyInput::S)) {
		camera->eye.z += 0.01f;
		camera->center.z += 0.01f;
	}
	if (InputManager::GetKeyHeld(KeyInput::D)) {
		camera->eye.x += 0.01f;
		camera->center.x += 0.01f;

	}
	if (InputManager::GetKeyHeld(KeyInput::A)) {
		camera->eye.x -= 0.01f;
		camera->center.x -= 0.01f;

	}
	if (InputManager::GetKeyHeld(KeyInput::Q)) {
		camera->center.y -= 0.01f;
		camera->eye.y -= 0.01f;
	}
	if (InputManager::GetKeyHeld(KeyInput::E)) {
		camera->center.y += 0.01f;
		camera->eye.y += 0.01f;
	}
	if (InputManager::GetKeyDown(KeyInput::L)) {
		camera->center = g3.transform.position;
	}

	if (InputManager::GetKeyDown(KeyInput::G)){
		if (!wireframeEnabled){
			glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
			wireframeEnabled = true;
		}
		else {
			glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
			wireframeEnabled = false;
		}
	}

	if (InputManager::GetKeyUp(KeyInput::Escape)){
		glutLeaveMainLoop();
	}
	if (InputManager::GetMouseUp(KeyInput::Mouse2)) {
		glutSetCursor(GLUT_CURSOR_INHERIT);
	}

	InputManager::ResetFrameInput();
	glutPostRedisplay();
}

void HelloGL::DrawShape(Transform transform, Mesh mesh, int vrxc) {
	glPushMatrix();
	glTranslatef(transform.position.x, transform.position.y, transform.position.z);

	glRotatef(transform.rotation.y, 0, 1, 0);
	glRotatef(transform.rotation.z, 0, 0, 1);
	glRotatef(transform.rotation.x, 1, 0, 0);

	glScalef(transform.scale.x, transform.scale.y, transform.scale.z);
	glPointSize(1);
	glBegin(GL_TRIANGLES);
	{
		Vertex v;
		for (int i = 0; i < mesh.indices.size(); i++) {
			int verticeIndex = mesh.indices[i];
			v = mesh.vertexs[verticeIndex];
			glColor3f(0,0,0);
			glVertex3f(v.position.x, v.position.y, v.position.z);
		}
		glEnd();
	}
	glPopMatrix();
}
