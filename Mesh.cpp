#include "Mesh.h"



void Mesh::DrawMesh(const Transform objectTransform) {
	if (indices.size() > 0) {
		glEnable(GL_TEXTURE_2D);

		glEnableClientState(GL_VERTEX_ARRAY);
		glBindTexture(GL_TEXTURE_2D, material.texture->textureID);
		glEnableClientState(GL_TEXTURE_COORD_ARRAY);

		glEnableClientState(GL_NORMAL_ARRAY);

		glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
		glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);



		glVertexPointer(3, GL_FLOAT, sizeof(Vertex), &vertexs[0].position);
		glTexCoordPointer(2, GL_FLOAT, sizeof(Vertex), &vertexs[0].textureCoord);
		glNormalPointer(GL_FLOAT, sizeof(Vertex), &vertexs[0].normal);

		glMaterialfv(GL_FRONT, GL_AMBIENT, &material.ambient.r);
		glMaterialfv(GL_FRONT, GL_DIFFUSE, &material.diffuse.r);
		glMaterialfv(GL_FRONT, GL_SPECULAR, &material.specular.r);
		glMaterialfv(GL_FRONT, GL_SHININESS, &material.shininess);

		glScalef(objectTransform.scale.x, objectTransform.scale.y, objectTransform.scale.z);
		glRotatef(objectTransform.rotation.y, 0, 1, 0);
		glRotatef(objectTransform.rotation.z, 0, 0, 1);
		glRotatef(objectTransform.rotation.x, 1, 0, 0);
		glTranslatef(objectTransform.position.x, objectTransform.position.y, objectTransform.position.z);


		glDrawElements(GL_TRIANGLES, indices.size(), GL_UNSIGNED_INT, indices.data());
		glDisableClientState(GL_VERTEX_ARRAY);
		glDisableClientState(GL_TEXTURE_COORD_ARRAY);
		glDisableClientState(GL_NORMAL_ARRAY);
		glDisable(GL_TEXTURE_2D);

	}
}

