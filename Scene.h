#pragma once
#include "GameObject.h"
#include <vector>
class Scene {
public:

	GameObject root;


	void CallAllObjectUpdates(GameObject* currentObject){
		if (currentObject == nullptr) {
			return;
		}
		currentObject->Update();
		for (int i = 0; i < currentObject->children.size(); i++) {
			CallAllObjectUpdates(currentObject->children.at(i));
		}
	}
	/// <summary>
	/// Renders all objects in a given scene, must pass in the root of the scene to render everything from that, it is then called
	/// recursively with the next parameters being the rest of the scene graph
	/// </summary>
	/// <param name="currentObject">Object to render.</param>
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
	
};