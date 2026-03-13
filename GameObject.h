#pragma once
#include "Transform.h"

class GameObject {
public:
	enum ObjectType {
		Triangle = 1,
		Square = 2
	};
	/// <summary>
	/// Default Constructor
	/// </summary>
	/// <param name="type">Type of Object To Render</param>
	/// <param name="position">Position of object</param>
	/// <param name="rotation">Rotation of object</param>
	GameObject(Vector3 position = Vector3::One, Vector3 rotation = Vector3::Zero);
	Transform transform;
};

