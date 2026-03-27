#include "Node.h"
Node::Node(GameObject* sceneObject) {
	this->sceneObject = sceneObject;
	child = nullptr;
	sibling = nullptr;
	parent = nullptr;
}
Node::Node() {
	child = nullptr;
	sibling = nullptr;
	parent = nullptr;
	this->sceneObject = new GameObject(Vector3::Zero, Vector3::Zero);
}
/// <summary>
/// Adds a new node as a child of this node.
/// </summary>
/// <param name="childObject">Game Object that will be associated with the node.</param>
void Node::AddChild(GameObject* childObject) {
	Node* addedNode = new Node(childObject);
	addedNode->parent = this;
	if (this->child == nullptr) {
		this->child = addedNode;
	}

	else {
		Node* currentSiblingNode = this->child;
		while (currentSiblingNode->sibling != nullptr) {
			currentSiblingNode = currentSiblingNode->sibling;
		}
		currentSiblingNode->sibling = addedNode;
	}
}
