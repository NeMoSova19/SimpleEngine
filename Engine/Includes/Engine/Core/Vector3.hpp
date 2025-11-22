#pragma once
#include <Engine/Serialization/Serialization.hpp>
#pragma warning (disable: 4244) // преобразование : возможна потеря данных

struct Vector2;

template<class T>
struct ENGINE_API Vector3T {
	T x, y, z;
};

struct ENGINE_API Vector3
{
	float x{0}, y{0}, z{0};

	Vector3() = default;
	Vector3(const Vector3& v);
	explicit Vector3(const Vector2& v);
	explicit Vector3(const Vector2& v, float z);
	explicit Vector3(float x, const Vector2& v);
	Vector3(float all_axis);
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

	Vector3 CrossProduct(const Vector3& with) const;
	float DotProduct(const Vector3& with) const;
	float Length() const;
	float LengthSquared() const;

	static Vector3 DivideTermWise(Vector3 const& a, Vector3 const& b);
	static Vector3 MultiplyTermWise(Vector3 const& a, Vector3 const& b);
	// разделить x / x, y / y и вернет оригинал
	Vector3& DivideTermWise(Vector3 const& with);
	// перемножить x * x, y * y и вернет оригинал
	Vector3& MultiplyTermWise(Vector3 const& with);
	// вернет перпендикуляр
	Vector3 Perpendicular() const;
	// вернет инвертированную копию
	Vector3 Inverse() const;
	// вернет инвертированный оригинал
	Vector3& SetInverse();
	// вернет нормализованный оригинал
	Vector3& SetNormalize();
	// вернет нормализованную копию
	Vector3 Normalize();
	Vector3& Round(int n);

	bool IsInvalid() const;
	bool IsZero() const;

	const static Vector3 invalid;
	const static Vector3 zero;
	const static Vector3 max;
	const static Vector3 min;

	static void inspectorView(Type& val, std::string name, size_t id);
	CLASSREGISTER1(Vector3)
		DEFINEVAR(x)
		DEFINEVAR(y)
		DEFINEVAR(z)
		type->inspectorView = inspectorView;
	CLASSREGISTER2
};