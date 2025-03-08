#pragma once
#include <string>
#include <ImGUI/ImGUI.hpp>
#include <SFML/System/Vector2.hpp>
#include <Engine/Serialization/Serialization.hpp>

#pragma warning (disable: 4244) // преобразование : возможна потеря данных




template<class T>
struct Vector2T {
	T x, y;
};


struct Vector2 : Object
{
	float x{ 0 }, y{ 0 };

	Vector2() = default;
	Vector2(Vector2 const& v);
	template<class T>
	Vector2(sf::Vector2<T> const& v) {
		x = float(v.x);
		y = float(v.y);
	}
	Vector2(float x, float y);
	Vector2(float x);
	~Vector2() = default;

	template<class T>
	operator sf::Vector2<T>() const {
		return { (T)x, (T)y };
	}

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

	Vector2& operator = (const Vector2& v);
	Vector2 operator * (float v) const;
	Vector2 operator / (float v) const;
	Vector2 operator + (const Vector2& v) const;
	Vector2 operator + (const float v) const;
	Vector2 operator - (const Vector2& v) const;
	Vector2 operator - (const float v) const;
	Vector2 operator - () const;

	//Vector3 cross_product(const Vector2& with) const;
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

	// this.x > other.x && this.y > other.y
	bool AllMoreThen(Vector2 const& other);
	// this.x >= other.x && this.y >= other.y
	bool AllMoreEqThen(Vector2 const& other);
	// this.x < other.x && this.y < other.y
	bool AllLessThen(Vector2 const& other);
	// this.x <= other.x && this.y <= other.y
	bool AllLessEqThen(Vector2 const& other);

	// this.x > other.x || this.y > other.y
	bool AnyMoreThen(Vector2 const& other);
	// this.x >= other.x || this.y >= other.y
	bool AnyMoreEqThen(Vector2 const& other);
	// this.x < other.x || this.y < other.y
	bool AnyLessThen(Vector2 const& other);
	// this.x <= other.x || this.y <= other.y
	bool AnyLessEqThen(Vector2 const& other);

	void Print() const;
	void PrintLn() const;
	std::string ToString() const;

	bool IsInvalid() const;
	bool IsZero() const;

	const static Vector2 invalid;
	const static Vector2 zero;
	const static Vector2 max;
	const static Vector2 min;

	CLASSREGISTER1(Vector2)
		DEFINEVAR(Vector2, x)
		DEFINEVAR(Vector2, y)
		type->inspectorView = [](Object* obj, std::string name, size_t id) {
		auto ptr = dynamic_cast<Vector2*>(obj);
		if (!ptr) return; // Если объект не является RGBA, выходим

		ImGui::LabelTextEx("X", std::format("##Vector2::X{}{}", name, id).c_str(), &ptr->x, .01f);
		ImGui::SameLine();
		ImGui::PushItemWidth(100);
		ImGui::InputFieldEx(std::format("##Vector2::X{}{}", name, id).c_str(), &ptr->x);
		ImGui::PopItemWidth();
		ImGui::SameLine();
		ImGui::LabelTextEx("Y", std::format("##Vector2::Y{}{}", name, id).c_str(), &ptr->y, .01f);
		ImGui::SameLine();
		ImGui::PushItemWidth(100);
		ImGui::InputFieldEx(std::format("##Vector2::Y{}{}", name, id).c_str(), &ptr->y);
		ImGui::PopItemWidth();
		ImGui::NextColumn();
		};
	CLASSREGISTER2()
};


//struct Vertex2 {
//	Vector3 m_position;
//	RGBA m_color;
//	Vector2 m_uv;
//};