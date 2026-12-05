#pragma once
#include <Engine/Serialization/Serialization.hpp>
#include <Engine/Settings.hpp>

#pragma warning (disable: 4244) // преобразование : возможна потеря данных


struct Vector3;

template<class T>
struct Vector2T
{	
	template<class D>
	Vector2T(Vector2T<D> const& other) {
		x = static_cast<T>(other.x);
		y = static_cast<T>(other.y);
	}

	template<class D>
	Vector2T& operator=(Vector2T<D> const& other) {
		x = static_cast<T>(other.x);
		y = static_cast<T>(other.y);
		return *this;
	}

	Vector2T() = default;
	Vector2T(T x, T y) : x(x), y(y) {}
	Vector2T(T x) : x(x), y(x) {}

	T x{ T() }, y{ T() };
};

using Vector2i = Vector2T<int>;

struct ENGINE_API Vector2 : Vector2T<float>
{
	//float x{ 0 }, y{ 0 };

	template<class D>
	Vector2(Vector2T<D> const& other) {
		x = static_cast<float>(other.x);
		y = static_cast<float>(other.y);
	}
	Vector2() = default;
	Vector2(Vector2 const& v);
	Vector2(Vector3 const& v);
	Vector2(Vector3 && v);
	Vector2(float x, float y);
	Vector2(float x);
	~Vector2() = default;

	bool operator < (const Vector2& v);	  // ???
	bool operator <= (const Vector2& v);  // ???
	bool operator > (const Vector2& v);	  // ???
	bool operator >= (const Vector2& v);  // ???
	bool operator == (const Vector2& v);
	bool operator != (const Vector2& v);

	void operator *= (float v);
	void operator /= (float v);
	void operator += (const Vector2& v);
	void operator += (const float v);
	void operator -= (const Vector2& v);
	void operator -= (const float v);

	template<class D>
	Vector2& operator = (const Vector2T<D>& other) {
		x = static_cast<float>(other.x);
		y = static_cast<float>(other.y);
		return *this;
	}
	Vector2& operator = (const Vector2& v);
	Vector2 operator * (float v) const;
	Vector2 operator / (float v) const;
	Vector2 operator + (const Vector2& v) const;
	Vector2 operator + (const float v) const;
	Vector2 operator - (const Vector2& v) const;
	Vector2 operator - (const float v) const;
	Vector2 operator - () const;

	Vector3 CrossProduct(const Vector2& with) const;
	float DotProduct(const Vector2& with) const;
	float Length() const;
	float LengthSquared() const;

	static Vector2 DivideTermWise(Vector2 const& a, Vector2 const& b);
	static Vector2 MultiplyTermWise(Vector2 const& a, Vector2 const& b);
	// разделить x / x, y / y и вернет оригинал
	Vector2& DivideTermWise(Vector2 const& with);
	// перемножить x * x, y * y и вернет оригинал
	Vector2& MultiplyTermWise(Vector2 const& with);
	// вернет перпендикуляр
	Vector2 Perpendicular() const;
	// вернет инвертированную копию
	Vector2 Inverse() const;
	// вернет инвертированный оригинал
	Vector2& SetInverse();
	// вернет нормализованный оригинал
	Vector2& SetNormalize();
	// вернет нормализованную копию
	Vector2 Normalize();
	// n=2:  123.45 -> 100.00
	// n=1:  123.45 -> 120.00
	// n=0:  123.45 -> 123.00
	// n=-1: 123.45 -> 123.40
	// n=-2: 123.45 -> 123.45
	Vector2& Round(int n);

	// this.x > other.x && this.y > other.y
	bool AllMoreThan(Vector2 const& other) const;
	// this.x >= other.x && this.y >= other.y
	bool AllMoreEqThan(Vector2 const& other) const;
	// this.x < other.x && this.y < other.y
	bool AllLessThan(Vector2 const& other) const;
	// this.x <= other.x && this.y <= other.y
	bool AllLessEqThan(Vector2 const& other) const;

	// this.x > other.x || this.y > other.y
	bool AnyMoreThan(Vector2 const& other) const;
	// this.x >= other.x || this.y >= other.y
	bool AnyMoreEqThan(Vector2 const& other) const;
	// this.x < other.x || this.y < other.y
	bool AnyLessThan(Vector2 const& other) const;
	// this.x <= other.x || this.y <= other.y
	bool AnyLessEqThan(Vector2 const& other) const;

	void Print() const;
	void PrintLn() const;
	std::string ToString() const;

	bool IsInvalid() const;
	bool IsZero() const;

	const static Vector2 invalid;
	const static Vector2 zero;
	const static Vector2 max;
	const static Vector2 min;

	static void inspectorView(Type& val, std::string name, size_t id);
	CLASSREGISTER1(Vector2)
		DEFINEVAR(x)
		DEFINEVAR(y)
		type->inspectorView = inspectorView;
	CLASSREGISTER2
};