#include "HelloGL.h"
GameObject map;
GameObject plane;
GameObject skybox;
GameObject trees;

GameObject windmillBase;
GameObject windmillTurbine;
GameObject skeleton;

GameObject pendulum1;
GameObject pendulum2;
GameObject pendulum3;

Mesh pendulumMesh;

GameObject temple;
Mesh templeMesh;

Mesh mapMesh;
Mesh planeMesh;
Mesh skyboxMesh;
Mesh treesMesh;


Mesh windmillBaseMesh;
Mesh windmillTurbineMesh;

Mesh skeletonMesh;

Vector3 sunPosition(610, 473, 248);

Scene desertScene;
Scene templeScene;
Light sun;
Light spotLight;

int objectsInScene = 0;

HelloGL::HelloGL(int argc, char* argv[]) {
	//Sun Settings
	sun.position = Vector3(1,1,0);
	sun.diffuse = Color3(1, 0.9, 0.2);
	sun.ambient = Color3(0.1,0.1,0);
	sun.specular = Color3::White;
	sun.isSpotLight = 0;


	//Spot Light Settings
	spotLight.position = Vector3(0, 1, 0);
	spotLight.direction = Vector3(0,-1, 0);
	spotLight.diffuse = Color3(1, 0, 0);
	spotLight.ambient = Color3(0, 1, 0);
	spotLight.specular = Color3(1, 1, 1);
	spotLight.isSpotLight = true;

	screenX = 800;
	screenY = 800;
	camera = new Camera();
	camera->eye.y = 3;
	//Set up GLUT
	glutInit(&argc, argv); //initialise glut (MUST CALL FIRST)
	GLUTCallbacks::Init(this, new InputManager(this)); //set up GLUTCallbacks
	glutSetKeyRepeat(GLUT_KEY_REPEAT_OFF); //stops keyboard down func being called continously when held, needed for my custom input manager :)
	glutInitDisplayMode(GLUT_DOUBLE); //enables double buffering
	glutInitWindowSize(screenX, screenY); //set window size
	glutCreateWindow("Gar"); //create window with name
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

	glEnable(GL_NORMALIZE);
	glEnable(GL_CULL_FACE);
	glCullFace(GL_BACK);
	glEnable(GL_DEPTH_TEST);
	glEnable(GL_TEXTURE_2D);

	glEnable(GL_LIGHTING);
	glEnable(GL_LIGHT0);
	//glEnable(GL_LIGHT1);

	glClearColor(0,0,0,0);

	glShadeModel(GL_SMOOTH);

	mapMesh = FileLoader::LoadOBJ("Models/opengl_desert_map.obj");
	planeMesh = FileLoader::LoadOBJ("Models/desert_plane.obj");
	skyboxMesh = FileLoader::LoadOBJ("Models/desert_skybox.obj");
	treesMesh = FileLoader::LoadOBJ("Models/desert_trees.obj");
	windmillBaseMesh = FileLoader::LoadOBJ("Models/desert_windmillbase.obj");
	windmillTurbineMesh = FileLoader::LoadOBJ("Models/desert_windmillturbine.obj");
	skeletonMesh = FileLoader::LoadOBJ("Models/skeleton.obj");
	pendulumMesh = FileLoader::LoadOBJ("Models/pendulum.obj");
	//templeMesh = FileLoader::LoadOBJ("Models/temple.obj");

	map.mesh = mapMesh;
	map.transform.scale = Vector3::One / 10;
	map.transform.position = Vector3(0, 0, 0);

	plane.mesh = planeMesh;
	plane.transform.scale = map.transform.scale;
	plane.transform.position = Vector3(0,0,0);

	skybox.mesh = skyboxMesh;
	skybox.transform.position = Vector3::Zero;
	//skybox.mesh.lit = false;

	trees.mesh = treesMesh;
	trees.transform.position = Vector3::Zero;
	trees.transform.scale = map.transform.scale;

	windmillTurbine.mesh = windmillTurbineMesh;
	windmillTurbine.transform.scale = map.transform.scale;
	windmillTurbine.transform.position = Vector3(17.9149, 26.4604, -38.2114) / 10;
	windmillTurbine.transform.rotation = Vector3(0,-45,0);

	windmillBase.mesh = windmillBaseMesh;
	windmillBase.transform.scale = map.transform.scale;
	windmillBase.transform.position = Vector3::Zero;

	skeleton.mesh = skeletonMesh;
	skeleton.transform.scale = Vector3(0.3,0.3,0.3);
	skeleton.transform.position = Vector3(5.6, 11.3, -1.5);
	
	pendulum1.mesh = pendulumMesh;
	pendulum1.transform.position = Vector3(0,5,0);
	pendulum1.transform.scale = Vector3(0.1,0.1,0.1);

	pendulum2.mesh = pendulumMesh;
	pendulum2.transform.position = Vector3(0, 4, 0);

	pendulum3.mesh = pendulumMesh;
	pendulum3.transform.position = Vector3(0, 4, 0);

	desertScene.root.AddChild(&pendulum1);
	pendulum1.AddChild(&pendulum2);
	pendulum2.AddChild(&pendulum3);

	desertScene.root.AddChild(&map);
	desertScene.root.AddChild(&plane);
	desertScene.root.AddChild(&trees);
	desertScene.root.AddChild(&windmillBase);
	desertScene.root.AddChild(&windmillTurbine);
	map.AddChild(&skeleton);



	desertScene.root.AddChild(&skybox);


	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();

	glViewport(0, 0, 800, 800);
	gluPerspective(45, 1, 0.001f, 1000);

	glMatrixMode(GL_MODELVIEW);
	

	objectsInScene = desertScene.GetNumberOfObjectsInScene(&desertScene.root, desertScene.root.children.size());

	glutMainLoop(); //begins the main display loop
}

HelloGL::~HelloGL(void) {
	std::cout << "HelloGL Destroyed";
	delete camera;
}
bool lookAtSun = false;
bool canMoveCamera = true;

void HelloGL::Display() {
	std::string objInSceneString = "Objects In Scene: " + std::to_string(objectsInScene);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT | GL_STENCIL_BUFFER_BIT); //clears the screen
	if (DebugTools::uiEnabled) {
		if (!lookAtSun) {
			RenderText(screenX / 2, screenY / 15, "Hold SPACE To Look at The Sun", Color3::Black);
		}
		else {
			RenderText(screenX / 2, screenY / 15, "Wow. Isn't It Bright!", Color3::Black);
		}

		RenderText(screenX / 15, screenY / 1.05, "Press G To Toggle Wirefrane", Color3::Red);
		RenderText(screenX / 15, screenY / 1.1, "Press L To Toggle Lighting", Color3::Red);
		RenderText(screenX / 15, screenY / 1.15, "Press F To Toggle Fullscreen", Color3::Red);
		RenderText(screenX / 15, screenY / 1.2, "Press H To Toggle UI", Color3::Red);

		RenderText(screenX / 15, screenY / 1.4, objInSceneString.data(), Color3::Blue);

	}

	desertScene.RenderObjectsInScene(&desertScene.root);
	glFlush(); //send information to the graphics card
	glutSwapBuffers();
}

Vector3 lerpPosB(0,20,0);
void HelloGL::Update() {
	glLoadIdentity();
	camera->right = Vector3::CrossProduct(camera->up, camera->forward);
	if (!lookAtSun) {
		gluLookAt
		(
			camera->eye.x, camera->eye.y, camera->eye.z,
			camera->center.x, camera->center.y, camera->center.z,
			camera->up.x, camera->up.y, camera->up.z
		);
	}
	else {
		Vector3 sunLookAt = (sunPosition - camera->center);
		gluLookAt
		(
			camera->eye.x, camera->eye.y, camera->eye.z,
			sunLookAt.x, sunLookAt.y, sunLookAt.z,
			camera->up.x, camera->up.y, camera->up.z
		);
	}

	camera->forward = camera->center - camera->eye;
	camera->forward.Normalize();

	 
	glLightfv(GL_LIGHT0, GL_AMBIENT, &sun.ambient.r);
	glLightfv(GL_LIGHT0, GL_DIFFUSE, &sun.diffuse.r);
	glLightfv(GL_LIGHT0, GL_SPECULAR, &sun.specular.r);
	glLightfv(GL_LIGHT0, GL_POSITION, &sun.position.x);
	/*
	const GLfloat cutoff = 1.0;
	const GLfloat exponent = 1.0;
	glLightfv(GL_LIGHT1, GL_AMBIENT, &spotLight.ambient.r);
	glLightfv(GL_LIGHT1, GL_DIFFUSE, &spotLight.diffuse.r);
	glLightfv(GL_LIGHT1, GL_SPECULAR, &spotLight.specular.r);
	glLightfv(GL_LIGHT1, GL_POSITION, &spotLight.position.x);
	glLightfv(GL_LIGHT1, GL_SPOT_DIRECTION, &spotLight.direction.x);
	glLightf(GL_LIGHT1, GL_SPOT_CUTOFF, 160);
	glLightf(GL_LIGHT1, GL_SPOT_EXPONENT, 0.1);
	glLightf(GL_LIGHT1, GL_CONSTANT_ATTENUATION, 1);
	glLightf(GL_LIGHT1, GL_LINEAR_ATTENUATION, 1);
	glLightf(GL_LIGHT1, GL_QUADRATIC_ATTENUATION, 1);
	*/
	
	//std::cout << (sin((float)glutGet(GLUT_ELAPSED_TIME) / 1000.0f) + 1) / 2 << "\n";
	

	//Camera Movement In Scene
	if (canMoveCamera) {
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
	}
	if (InputManager::GetKeyHeld(KeyInput::Space)){
		lookAtSun = true;
		canMoveCamera = false;
	}
	else{
		lookAtSun = false;
		canMoveCamera = true;
	}
	if (InputManager::GetKeyDown(KeyInput::G)){
		DebugTools::ToggleWireFrame();
	}
	if (InputManager::GetKeyDown(KeyInput::L)){
		DebugTools::ToggleLighting();
	}
	if (InputManager::GetKeyDown(KeyInput::F)){
		glutFullScreenToggle();
	}
	if (InputManager::GetKeyDown(KeyInput::H)) {
		DebugTools::ToggleUI();
	}


	if (InputManager::GetKeyUp(KeyInput::Escape)){
		glutLeaveMainLoop();
	}
	if (InputManager::GetMouseUp(KeyInput::Mouse2)) {
		glutSetCursor(GLUT_CURSOR_INHERIT);
	}
	



	desertScene.CallAllObjectUpdates(&desertScene.root);
	InputManager::ResetFrameInput();

	float lerpValue = (sin((float)glutGet(GLUT_ELAPSED_TIME) / 1000.0f) + 1) / 2;
	windmillTurbine.transform.rotation = Vector3::Lerp(new Vector3(0,-45,-25), new Vector3(0,-45,15), lerpValue);

	pendulum1.transform.rotation.z++;
	pendulum2.transform.rotation.z++;
	pendulum3.transform.rotation.z++;
	glutPostRedisplay();
}

void HelloGL::ResizeWindow(int width, int height) {
	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();

	glViewport(0, 0, width, height);
	gluPerspective(45, (float)width / (float)height, 0.01, 1000);
	screenX = width;
	screenY = height;

	glMatrixMode(GL_MODELVIEW);
}

int GetTextWidth(const char* string) {
	int width = 0;
	std::string tempString(string);
	for (int i = 0; i < tempString.length(); i++) {
		width += glutBitmapWidth(GLUT_BITMAP_HELVETICA_18, tempString[i]);
	}
	return width;
}

void HelloGL::RenderText(float x, float y, const char* text, Color3 color) {
	int textWidth = GetTextWidth(text) / 2;
	glDisable(GL_LIGHTING);
	glMatrixMode(GL_PROJECTION);
	glPushMatrix();
	glLoadIdentity();
	gluOrtho2D(0, screenX, 0, screenY);

	glMatrixMode(GL_MODELVIEW);
	glPushMatrix();
	glLoadIdentity();

	glColor3fv(&color.r);
	glRasterPos2i(x - textWidth, y);
	const unsigned char* textToDisplay = reinterpret_cast<const unsigned char*>(text);
	glutBitmapString(GLUT_BITMAP_HELVETICA_18, textToDisplay);

	glPopMatrix();
	glMatrixMode(GL_PROJECTION);
	glPopMatrix();
	glMatrixMode(GL_MODELVIEW);
	if (DebugTools::lightingEnabled){
		glEnable(GL_LIGHTING);
	}

	glColor3f(1, 1, 1);
}

