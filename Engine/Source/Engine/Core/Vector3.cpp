#include <Engine/Core/Vector3.hpp>
#include <Engine/Core/Vector2.hpp>

Vector3::Vector3(const Vector3& v)
{
	x = v.x;
	y = v.y;
}
Vector3::Vector3(const Vector2& v)
{
	x = v.x;
	y = v.y;
}
Vector3::Vector3(float x, float y, float z)
{
	this->x = x;
	this->y = y;
	this->z = z;
}

void Vector3::operator *= (float v)
{
	x *= v;
	y *= v;
	z *= v;
}
void Vector3::operator /= (float v)
{
	x /= v;
	y /= v;
	z /= v;
}
void Vector3::operator += (const Vector3& v)
{
	x += v.x;
	y += v.y;
	z += v.z;
}
void Vector3::operator -= (const Vector3& v)
{
	x -= v.x;
	y -= v.y;
	z -= v.z;
}

Vector3& Vector3::operator = (const Vector3& v)
{
	x = v.x;
	y = v.y;
	z = v.z;
	return *this;
}
Vector3& Vector3::operator=(const Vector2& v)
{
	x = v.x;
	y = v.y;
	return *this;
}
Vector3 Vector3::operator * (float v) const
{
	return { x * v, y * v, z * v };
}
Vector3 Vector3::operator / (float v) const
{
	return { x / v, y / v, z / v };
}
Vector3 Vector3::operator + (const Vector3& v) const
{
	return { x + v.x, y + v.y, z + v.z };
}
Vector3 Vector3::operator - (const Vector3& v) const
{
	return { x - v.x, y - v.y, z - v.z };
}