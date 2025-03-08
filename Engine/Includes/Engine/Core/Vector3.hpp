#pragma once
#pragma warning (disable: 4244) // преобразование : возможна потеря данных

struct Vector2;

template<class T>
struct Vector3T {
	T x, y, z;
};

struct Vector3
{
	float x{0}, y{0}, z{0};

	Vector3() = default;
	Vector3(const Vector3& v);
	explicit Vector3(const Vector2& v);
	Vector3(float x, float y, float z);
	~Vector3() = default;

	void operator *= (float v);
	void operator /= (float v);
	void operator += (const Vector3& v);
	void operator -= (const Vector3& v);

	Vector3& operator = (const Vector3& v);
	Vector3& operator = (const Vector2& v);
	Vector3 operator * (float v) const;
	Vector3 operator / (float v) const;
	Vector3 operator + (const Vector3& v) const;
	Vector3 operator - (const Vector3& v) const;
};

//struct Vertex3 {
//	Vector3 m_position;
//	RGBA m_color;
//	Vector2 m_uv;
//};