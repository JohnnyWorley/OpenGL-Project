#pragma once
#include <iostream>
class Vector3 {
public:
	float x, y, z;
	/// <summary>
	/// 3 Parameter Constructor
	/// </summary>
	/// <param name="x">X Position</param>
	/// <param name="y">Y Position</param>
	/// <param name="z">Z Position</param>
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

	Vector3 operator=(Vector3 v);
	friend std::ostream& operator<<(std::ostream& os, const Vector3& v);


	static Vector3 Zero;
	static Vector3 One;
	static Vector3 MinusOne;
	static Vector3 Up;
	static Vector3 Down;
	static Vector3 Left;
	static Vector3 Right;
	static Vector3 Forward;
	static Vector3 Back;

	float Magnitude();
	void Normalize();
	static Vector3 CrossProduct(const Vector3& v1, const Vector3& v2);
	static Vector3 Lerp(Vector3& v1,  Vector3& v2, float interpolation);
	static Vector3 Lerp(Vector3* v1,  Vector3* v2, float interpolation);
};



