#pragma once
#include "GameObject.h"
#include <vector>
class Scene {
public:

	GameObject root;

	Scene() {
		
	}


	void RenderObjectsInScene(GameObject* currentObject) {
		if (currentObject == nullptr) {
			return;
		}
		glPushMatrix();
		currentObject->mesh.DrawMesh(currentObject->transform);
		for (int i = 0; i < currentObject->children.size(); i++) {
			RenderObjectsInScene(currentObject->children.at(i));
		}
		glPopMatrix();
	}




	/*
	int GetNodeCountFromNode(Node* root) {
		if (!root) {
			return 0;
		}
		else {
			int childHeight = GetNodeCountFromNode(root->child);
			int siblingHeight = GetNodeCountFromNode(root->sibling);
			return childHeight + siblingHeight + 1;
		}
	}//i hate recursion
	void RenderObjectsInScene(Node* gameObjectNode) {
		if (gameObjectNode == nullptr) {
			return;
		}
		glPushMatrix();
		gameObjectNode->sceneObject->mesh.DrawMesh(gameObjectNode->sceneObject->transform);
		glPopMatrix();
		RenderObjectsInScene(gameObjectNode->child);
		RenderObjectsInScene(gameObjectNode->sibling);
	}
	*/
};