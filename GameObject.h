#pragma once
#include "Transform.h"
#include "I_UpdateableObject.h"
#include "Mesh.h"

class GameObject : public I_UpdateableObject {
public:
	/// <summary>
	/// Default Constructor
	/// </summary>
	/// <param name="type">Type of Object To Render</param>
	/// <param name="position">Position of object</param>
	/// <param name="rotation">Rotation of object</param>
	GameObject(Vector3 position = Vector3::One, Vector3 rotation = Vector3::Zero);
	Transform transform;
	Mesh mesh;
	void Update() {

	}
};

