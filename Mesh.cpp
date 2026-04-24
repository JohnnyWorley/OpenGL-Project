#include "Mesh.h"



void Mesh::DrawMesh(const Transform objectTransform) {
	if (indices.size() > 0) {
		glEnable(GL_TEXTURE_2D);
		glEnable(GL_NORMALIZE);

		glEnableClientState(GL_VERTEX_ARRAY);
		glBindTexture(GL_TEXTURE_2D, material.texture->textureID);
		glEnableClientState(GL_TEXTURE_COORD_ARRAY);

		glEnableClientState(GL_NORMAL_ARRAY);

		glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
		glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);



		glVertexPointer(3, GL_FLOAT, sizeof(Vertex), &vertexs[0].position);
		glTexCoordPointer(2, GL_FLOAT, sizeof(Vertex), &vertexs[0].textureCoord);
		glNormalPointer(GL_FLOAT, sizeof(Vertex), &vertexs[0].normal);



		glTranslatef(objectTransform.position.x, objectTransform.position.y, objectTransform.position.z);
		glRotatef(objectTransform.rotation.y, 0, 1, 0);
		glRotatef(objectTransform.rotation.z, 0, 0, 1);
		glRotatef(objectTransform.rotation.x, 1, 0, 0);
		glScalef(objectTransform.scale.x, objectTransform.scale.y, objectTransform.scale.z);


		glDrawElements(GL_TRIANGLES, indices.size(), GL_UNSIGNED_INT, indices.data());
		glDisableClientState(GL_VERTEX_ARRAY);
		glDisableClientState(GL_TEXTURE_COORD_ARRAY);
		glDisableClientState(GL_NORMAL_ARRAY);
		glDisable(GL_TEXTURE_2D);
		glDisable(GL_NORMALIZE);

	}
}

