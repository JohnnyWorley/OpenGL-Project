#include "Mesh.h"



void Mesh::DrawMesh(const Transform objectTransform) {
	glEnableClientState(GL_VERTEX_ARRAY);
	glEnableClientState(GL_COLOR_ARRAY);



	glTranslatef(objectTransform.position.x, objectTransform.position.y, objectTransform.position.z);

	glRotatef(objectTransform.rotation.y, 0, 1, 0);
	glRotatef(objectTransform.rotation.z, 0, 0, 1);
	glRotatef(objectTransform.rotation.x, 1, 0, 0);

	glScalef(objectTransform.scale.x, objectTransform.scale.y, objectTransform.scale.z);
	glBegin(GL_TRIANGLES);
	{
		Vertex v;
		Vector2 vt(0, 0);
		for (int i = 0; i < indices.size(); i++) {
			int verticeIndex = indices[i];
			v = vertexs[verticeIndex];
			glColor3f(0, 0, 0);
			glVertex3fv(&v.position.x);
		}
		glEnd();
	}
}
