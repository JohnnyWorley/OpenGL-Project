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
