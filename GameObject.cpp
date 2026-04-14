#include "GameObject.h"
#include "InputManager.h"


GameObject::GameObject(Vector3 position, Vector3 rotation) {
	this->transform.position = position;
	this->transform.rotation = rotation;
	parent = nullptr;
}

void GameObject::SetParent(GameObject* parent) {
	this->parent = parent;
}

void GameObject::AddChild(GameObject* child) {
	child->SetParent(this);
	children.push_back(child);
	
}
void GameObject::Update(){

}

