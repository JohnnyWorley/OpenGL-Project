#pragma once
#include <iostream>
class Vector3 {
public:
	float x, y, z;
	Vector3(float x, float y, float z);
	Vector3();
	//Operator Overloads
	Vector3 operator+(const Vector3& v);
	Vector3 operator-(const Vector3& v);

	Vector3 operator*(const Vector3& v);
	Vector3 operator*(const int& v);
	Vector3 operator*(const float& v);
	Vector3 operator*(const double& v);

	Vector3 operator/(const int& v);
	Vector3 operator/(const float& v);
	Vector3 operator/(const double& v);

	friend std::ostream& operator<<(std::ostream& os, const Vector3& v);
};

