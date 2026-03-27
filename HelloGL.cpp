#include "HelloGL.h"
GameObject g1(Vector3(10,0,0));
GameObject g2(Vector3(5,0,0));
GameObject g3;
Mesh teapotMesh;
Scene scene;

HelloGL::HelloGL(int argc, char* argv[]) {

	
	screenX = 800;
	screenY = 800;
	camera = new Camera();
	//Set up GLUT
	glutInit(&argc, argv); //initialise glut (MUST CALL FIRST)
	GLUTCallbacks::Init(this, new InputManager(this)); //set up GLUTCallbacks
	glutSetKeyRepeat(GLUT_KEY_REPEAT_OFF); //stops keyboard down func being called continously when held, needed for my custom input manager :)
	glutInitDisplayMode(GLUT_DOUBLE); //enables double buffering
	glutInitWindowSize(screenX, screenY); //set window size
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

	teapotMesh = FileLoader::LoadOBJ("Models/Owlk.obj");
	g1.mesh = teapotMesh;
	g1.transform.scale = Vector3::One;
	g1.transform.position = Vector3(1, 0, -3);

	g2.mesh = teapotMesh;
	g2.transform.scale = Vector3::One;
	g2.transform.position = Vector3(1, 1, 0);
	
	g3.mesh = teapotMesh;
	g3.transform.scale = Vector3::One;
	g3.transform.position = Vector3(1, -3, 0);

	scene.root.AddChild(&g1);
	g1.AddChild(&g2);
	g2.AddChild(&g3);

	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();

	glViewport(0, 0, 800, 800);
	gluPerspective(45, 1, 0.00001f, 1000);

	glMatrixMode(GL_MODELVIEW);
	

	//std::cout << "Scene Object Count (Including Root): " << scene.GetNodeCountFromNode(&scene.root);


	glutMainLoop(); //begins the main display loop
}

HelloGL::~HelloGL(void) {
	std::cout << "HelloGL Destroyed";
	delete camera;
}



void HelloGL::Display() {
	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	screenX = glutGet(GLUT_WINDOW_WIDTH);
	screenY = glutGet(GLUT_WINDOW_HEIGHT);
	glViewport(0, 0, screenX, screenY);
	gluPerspective(45, (float)screenX / (float)screenY, 0.00001f, 1000);
	glMatrixMode(GL_MODELVIEW);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT); //clears the screen

	scene.RenderObjectsInScene(&scene.root);
	
	glFlush(); //send information to the graphics card
	glutSwapBuffers();
}
/// <summary>
/// //////////
/// </summary>

bool wireframeEnabled = false;
void HelloGL::Update() {
	glLoadIdentity();
	camera->right = Vector3::CrossProduct(camera->up, camera->forward); 
	gluLookAt
	(
		camera->eye.x, camera->eye.y, camera->eye.z, 
		camera->center.x, camera->center.y, camera->center.z, 
		camera->up.x, camera->up.y, camera->up.z
	);
	camera->forward = camera->center - camera->eye;
	camera->forward.Normalize();

	if (InputManager::GetKeyHeld(KeyInput::R)) {
		g2.transform.rotation.z++;
	}

	if (InputManager::GetKeyHeld(KeyInput::W)) {
		camera->eye = camera->eye + (camera->forward * camera->sensitivty);
		camera->center = camera->center + (camera->forward * camera->sensitivty);
	}
	if (InputManager::GetKeyHeld(KeyInput::S)) {
		camera->eye = camera->eye - (camera->forward * camera->sensitivty);
		camera->center = camera->center - (camera->forward * camera->sensitivty);
	}
	if (InputManager::GetKeyHeld(KeyInput::D)) {
		camera->eye = camera->eye - (camera->right * camera->sensitivty);
		camera->center = camera->center - (camera->right * camera->sensitivty);
	}
	if (InputManager::GetKeyHeld(KeyInput::A)) {
		camera->eye = camera->eye + (camera->right * camera->sensitivty);
		camera->center = camera->center + (camera->right * camera->sensitivty);
	}
	if (InputManager::GetKeyHeld(KeyInput::Q)) {
		camera->center = camera->center - (Vector3::CrossProduct(camera->forward, camera->right) * (camera->sensitivty * 3));
		camera->eye = camera->eye - (Vector3::CrossProduct(camera->forward, camera->right) * (camera->sensitivty * 3));
	}
	if (InputManager::GetKeyHeld(KeyInput::E)) {
		camera->center = camera->center + (Vector3::CrossProduct(camera->forward, camera->right) * (camera->sensitivty * 3));
		camera->eye = camera->eye + (Vector3::CrossProduct(camera->forward, camera->right) * (camera->sensitivty * 3));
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

void HelloGL::DrawMesh(Transform transform, Mesh mesh, int vrxc) {
	glEnableClientState(GL_VERTEX_ARRAY);
	glEnableClientState(GL_COLOR_ARRAY);

	

	glPushMatrix();
	glTranslatef(transform.position.x, transform.position.y, transform.position.z);

	glRotatef(transform.rotation.y, 0, 1, 0);
	glRotatef(transform.rotation.z, 0, 0, 1);
	glRotatef(transform.rotation.x, 1, 0, 0);

	glScalef(transform.scale.x, transform.scale.y, transform.scale.z);
	glBegin(GL_TRIANGLES);
	{
		Vertex v;
		Vector2 vt(0,0);
		for (int i = 0; i < mesh.indices.size(); i++) {
			int verticeIndex = mesh.indices[i];
			v = mesh.vertexs[verticeIndex];
			glColor3f(0, 0, 0);
			glVertex3fv(&v.position.x);
		}
		glEnd();
	}
	glDisable(GL_TEXTURE_2D);

	glPopMatrix();
}
