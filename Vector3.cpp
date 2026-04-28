#include "Vector3.h"

Vector3::Vector3() {
	x = 0;
	y = 0;
	z = 0;
}

Vector3::Vector3(float x, float y, float z) {
	this->x = x;
	this->y = y;
	this->z = z;
}
Vector3 Vector3::operator+(const Vector3& v) {
	return Vector3(x + v.x, y + v.y, z + v.z);
}
Vector3 Vector3::operator-(const Vector3& v) {
	return Vector3(x - v.x, y - v.y, z - v.z);
}
Vector3 Vector3::operator*(const Vector3& v) {
	return Vector3(x * v.x, y * v.y, z * v.z);
}
Vector3 Vector3::operator*(const int& v) {
	return Vector3(x * v, y * v, z * v);
}
Vector3 Vector3::operator*(const float& v) {
	return Vector3(x * v, y * v, z * v);
}
Vector3 Vector3::operator*(const double& v) {
	return Vector3(x * v, y * v, z * v);
}

Vector3 Vector3::operator/(const int& v) {
	return Vector3(x / v, y / v, z / v);
}

Vector3 Vector3::operator/(const float& v) {
	return Vector3(x / v, y / v, z / v);
}

Vector3 Vector3::operator/(const double& v) {
	return Vector3(x / v, y / v, z / v);
}

Vector3 Vector3::operator=(Vector3 v) {
	return Vector3(x = v.x, y = v.y, z = v.z);
}

float Vector3::Magnitude() {
	return std::sqrt((x * x) + (y * y) + (z * z));
}

void Vector3::Normalize() {
	float magnitude = Magnitude();
	if (magnitude == 0) {
		x = 0;
		y = 0;
		z = 0;
	}
	else {
		x /= magnitude;
		y /= magnitude;
		z /= magnitude;
	}
}

Vector3 Vector3::Lerp(Vector3& v1, Vector3& v2, float interpolation) {
	return v1 + (v2 - v1) * interpolation;
}

Vector3 Vector3::Lerp(Vector3* v1, Vector3* v2, float interpolation) {
	return *v1 + (*v2 - *v1) * interpolation;
}




Vector3 Vector3::CrossProduct(const Vector3& v1, const Vector3& v2) {
	float x = (v1.y * v2.z) - (v1.z * v2.y);
	float y = (v1.z * v2.x) - (v1.x * v2.z);
	float z = (v1.x * v2.y) - (v1.y * v2.x);
	return Vector3(x,y,z);
}




std::ostream& operator<<(std::ostream& os, const Vector3& v) {
	os << "x: " << v.x << " y: " << v.y << " z: " << v.z << "\n";
	return os;
}

Vector3 Vector3::Zero = Vector3(0,0,0);
Vector3 Vector3::One = Vector3(1,1,1);
Vector3 Vector3::MinusOne = Vector3(-1,-1,-1);
Vector3 Vector3::Up = Vector3(0,1,0);
Vector3 Vector3::Down = Vector3(0,-1,0);
Vector3 Vector3::Left = Vector3(-1,0,0);
Vector3 Vector3::Right = Vector3(1,0,0);
Vector3 Vector3::Forward = Vector3(0,0,1);
Vector3 Vector3::Back = Vector3(0,0,-1);
