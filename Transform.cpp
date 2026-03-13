#include "Transform.h"

Transform::Transform() {
	position = Vector3(0, 0, 0);
	rotation = Vector3(0, 0, 0);
	scale = Vector3(1, 1, 1);
}

Transform::Transform(const Transform& t) {
	position = t.position;
	rotation = t.rotation;
	scale = t.scale;
}

Transform::Transform(Vector3 pos, Vector3 rot, Vector3 scale) {
	position = pos;
	rotation = rot;
	this->scale = scale;
}

Transform Transform::operator=(Transform t) {
	return Transform(position = t.position, rotation = t.rotation, scale = t.rotation);
}

