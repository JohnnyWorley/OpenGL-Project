#include "DebugTools.h"
void DebugTools::DrawLine(Vector3 start, Vector3 end, Color3 color) {
	glPushMatrix();
	glPointSize(10);
	glBegin(GL_LINE_LOOP);
	{
		glColor3f(color.r, color.g, color.b);
		glVertex3f(start.x, start.y, start.z);
		glVertex3f(end.x, end.y, end.z);
		//glTranslatef(end.x, end.y, end.z);
		//glutSolidTeapot(0.1f);
		glEnd();
	}
	glPopMatrix();
}

void DebugTools::ToggleWireFrame() {
	if (!wireFrameEnabled) {
		glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
		glDisable(GL_TEXTURE_2D);
		DebugTools::wireFrameEnabled = true;
	}
	else {
		glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
		glEnable(GL_TEXTURE_2D);
		DebugTools::wireFrameEnabled = false;
	}
}

void DebugTools::ToggleLighting() {
	if (lightingEnabled){
		glDisable(GL_LIGHTING);
		lightingEnabled = false;
	}
	else{
		glEnable(GL_LIGHTING);
		lightingEnabled = true;
	}
}

void DebugTools::ToggleUI(){
	uiEnabled = !uiEnabled;
}


bool DebugTools::wireFrameEnabled = false;
bool DebugTools::lightingEnabled = true;
bool DebugTools::uiEnabled = true;
