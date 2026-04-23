#include "HelloGL.h"
GameObject g1(Vector3(10,0,0));
GameObject g2(Vector3(5,0,0));
GameObject g3;
Mesh headMesh;
Mesh eyesMesh;
Scene scene;


struct lighting {
	float ambient[4];
	float diffuse[4];
	float specular[4];
};

struct material {
	float ambient[4];
	float diffuse[4];
	float specular[4];
	float shininess;
};

lighting whiteLighting;
material mat;
float light0pos[] = { 1,0,0,0};



HelloGL::HelloGL(int argc, char* argv[]) {

	 whiteLighting = {
		0.2,0.2,0.2,1.0,
		0.7,0,0,1.0,
		0.5,0.5,0.5,1.0
	};

	 mat = {
		1,1,1,1,
		1,1,1,1,
		1,1,1,1,
		100.0
	};
	
	screenX = 800;
	screenY = 800;
	camera = new Camera();
	//Set up GLUT
	glutInit(&argc, argv); //initialise glut (MUST CALL FIRST)
	GLUTCallbacks::Init(this, new InputManager(this)); //set up GLUTCallbacks
	glutSetKeyRepeat(GLUT_KEY_REPEAT_OFF); //stops keyboard down func being called continously when held, needed for my custom input manager :)
	glutInitDisplayMode(GLUT_DOUBLE); //enables double buffering
	glutInitWindowSize(screenX, screenY); //set window size
	glutCreateWindow("Gar Engine"); //create window with name
	glutReshapeFunc(GLUTCallbacks::ResizeWindow);


	glutDisplayFunc(GLUTCallbacks::Display); //assign the display function of GLUT to Display
	glutTimerFunc(REFRESHRATE, GLUTCallbacks::Timer, REFRESHRATE);

	glutKeyboardFunc(GLUTCallbacks::KeyboardDown); //when key is pushed down
	glutKeyboardUpFunc(GLUTCallbacks::KeyboardUp); //when key is released
	glutSpecialFunc(GLUTCallbacks::SpecialKeyboardDown);
	glutSpecialUpFunc(GLUTCallbacks::SpecialKeyboardUp);
	glutMouseFunc(GLUTCallbacks::MouseInput);
	glutMotionFunc(GLUTCallbacks::MouseSceneMovement);
	glutPassiveMotionFunc(GLUTCallbacks::GetMousePosition);

	glEnable(GL_CULL_FACE);
	glCullFace(GL_BACK);
	glEnable(GL_DEPTH_TEST);

	glEnable(GL_LIGHTING);
	glEnable(GL_LIGHT0);

	glClearColor(1,0,1,0);

	headMesh = FileLoader::LoadOBJ("Models/makarov.obj");

 	Texture2D* texture = new Texture2D();

	texture->LoadTexture("texture.png");
	
	headMesh.texture = texture;

	g1.mesh = headMesh;
	g1.transform.scale = Vector3::One;
	g1.transform.position = Vector3(1, 0, 0);

	g2.mesh = eyesMesh;
	g2.transform.scale = Vector3::One;
	g2.transform.position = Vector3::Zero;


	scene.root.AddChild(&g1);
	g2.SetParent(&g1);
	//g2.AddChild(&g3);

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

const GLfloat shiny = 100;
void HelloGL::Display() {
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT); //clears the screen

	RenderText(400, 400, "TestText at 400,400");

	
	//glutSolidSphere(0.25, 20, 20);
	scene.RenderObjectsInScene(&scene.root);
	glFlush(); //send information to the graphics card
	glutSwapBuffers();
}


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
	
	 
	//glTranslatef(0, 0, 0);
	glLightfv(GL_LIGHT0, GL_AMBIENT, whiteLighting.ambient);
	glLightfv(GL_LIGHT0, GL_DIFFUSE, whiteLighting.diffuse);
	glLightfv(GL_LIGHT0, GL_SPECULAR, whiteLighting.specular);
	glLightfv(GL_LIGHT0, GL_POSITION, light0pos);

	glMaterialfv(GL_FRONT, GL_AMBIENT, mat.ambient);
	glMaterialfv(GL_FRONT, GL_DIFFUSE, mat.diffuse);
	glMaterialfv(GL_FRONT, GL_SPECULAR, mat.specular);
	glMaterialfv(GL_FRONT, GL_SHININESS, &shiny);
	
	//Camera Movement In Scene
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
			glDisable(GL_TEXTURE_2D);
			wireframeEnabled = true;
		}
		else {
			glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
			glEnable(GL_TEXTURE_2D);
			wireframeEnabled = false;
		}
	}

	if (InputManager::GetKeyUp(KeyInput::Escape)){
		glutLeaveMainLoop();
	}
	if (InputManager::GetMouseUp(KeyInput::Mouse2)) {
		glutSetCursor(GLUT_CURSOR_INHERIT);
	}
	scene.CallAllObjectUpdates(&scene.root);
	InputManager::ResetFrameInput();
	glutPostRedisplay();
}

void HelloGL::ResizeWindow(int width, int height) {
	std::cout << "Resized\n";
	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();

	glViewport(0, 0, width, height);
	gluPerspective(45, (float)width / (float)height, 0.00001f, 1000);


	glMatrixMode(GL_MODELVIEW);
}

void HelloGL::RenderText(float x, float y, const char* text, Color3 color) {

	glMatrixMode(GL_PROJECTION);
	glPushMatrix();
	glLoadIdentity();
	gluOrtho2D(0, screenX, 0, screenY);

	glMatrixMode(GL_MODELVIEW);
	glPushMatrix();
	glLoadIdentity();

	glColor3fv(&color.r);
	glRasterPos2i(x, y);
	const unsigned char* textToDisplay = reinterpret_cast<const unsigned char*>(text);
	glutBitmapString(GLUT_BITMAP_HELVETICA_18, textToDisplay);

	glPopMatrix();
	glMatrixMode(GL_PROJECTION);
	glPopMatrix();
	glMatrixMode(GL_MODELVIEW);


	glColor3f(1, 1, 1);
}