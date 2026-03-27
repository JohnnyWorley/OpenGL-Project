#pragma once
#include "GameObject.h"
class Node {

public:
	GameObject* sceneObject;
	Node* child;
	Node* sibling;
	Node* parent;
	Node(GameObject* sceneObject);
	Node();

	bool isRootNode = false;
	void AddChild(GameObject* childObject);


	//Node operator=(Node n);
};

