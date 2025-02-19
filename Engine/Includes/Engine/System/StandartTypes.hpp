#pragma once
#include <cmath>
#include <string>
#include <iostream>
#include <algorithm>
#include <SFML/Graphics/Color.hpp>
#include <SFML/Graphics/Shader.hpp>
#include <SFML/Graphics/Texture.hpp>
#include <SFML/System/Vector2.hpp>
#include <Engine/Settings.hpp>
#include <Engine/Serialization/Object.hpp>
#include <Engine/Serialization/Type.hpp>
#include <ImGUI/ImGUI.hpp>

#pragma warning (disable: 4244) // преобразование : возможна потеря данных

struct Vector2;
struct Vector3;
struct Vector4;

struct RGBA;
struct HSVA;


struct RenderStates {
	sf::Shader* shader{nullptr};
	sf::Texture* texture{nullptr};
};


struct VISUALIZER_DLL HSVA : Object
{
	uint16_t h{ 0 }; // 0..360
	uint8_t s{ 255 }, v{ 255 }, a{ 255 }; // 0..255

	HSVA() = default;
	HSVA(uint16_t h, uint8_t s, uint8_t v, uint8_t a = 255);
	~HSVA() = default;

	RGBA Convert2RGBA() const;
	std::string ToString() const;

	operator RGBA() const;
	operator sf::Color() const;

	CLASSREGISTER1(HSVA)
	DEFINEVAR(HSVA, h)
	DEFINEVAR(HSVA, s)
	DEFINEVAR(HSVA, v)
	DEFINEVAR(HSVA, a)
		type->inspectorView = [](Object* obj, std::string name, size_t id) {
		auto ptr = dynamic_cast<HSVA*>(obj);
		if (!ptr) return; // Если объект не является RGBA, выходим

		ImVec4 color((float)ptr->h / 360.0f, (float)ptr->s / 255.0f, (float)ptr->v / 255.0f, (float)ptr->a / 255.0f);

		if (ImGui::ColorEdit4(std::format("##HSVA{}{}", name, id).c_str(), (float*)&color, ImGuiColorEditFlags_DisplayHSV | ImGuiColorEditFlags_AlphaBar)) {
			ptr->h = static_cast<uint8_t>(color.x * 360);
			ptr->s = static_cast<uint8_t>(color.y * 255);
			ptr->v = static_cast<uint8_t>(color.z * 255);
			ptr->a = static_cast<uint8_t>(color.w * 255);
		}
		ImGui::NextColumn();
		};
	CLASSREGISTER2()
};

struct VISUALIZER_DLL RGBA : Object
{
	uint8_t r{ 255 }, g{ 255 }, b{ 255 }, a{ 255 }; // 0..255

	RGBA() = default;
	RGBA(sf::Color sf_col);
	RGBA(uint8_t red, uint8_t green, uint8_t blue, uint8_t alpha = 255);
	~RGBA() = default;

	void Shift();
	HSVA Convert2HSVA() const;
	std::string ToString() const;

	operator HSVA() const;
	operator sf::Color() const;
	RGBA operator* (RGBA const& col) const;
	RGBA& operator*= (RGBA const& col);
	RGBA operator >>(size_t n) const;
	RGBA operator <<(size_t n) const;
	bool operator == (RGBA const& other) const;

	static RGBA Lerp(RGBA const& a, RGBA const& b, float t);

	static RGBA Random();
	static bool RGB_equals(RGBA const& col1, RGBA const& col2);
	static bool RGBA_equals(RGBA const& col1, RGBA const& col2);

	static RGBA Black;
	static RGBA Red;
	static RGBA Green;
	static RGBA Blue;
	static RGBA Yellow;
	static RGBA Cyan;
	static RGBA Magenta;
	static RGBA White;

	static RGBA Amber;
	static RGBA Pink;
	static RGBA PoisonGreen;
	static RGBA SpringGreen;
	static RGBA Azure;
	static RGBA Violet;

	static RGBA Transparent;

	CLASSREGISTER1(RGBA)
	DEFINEVAR(RGBA, r)
	DEFINEVAR(RGBA, g)
	DEFINEVAR(RGBA, b)
	DEFINEVAR(RGBA, a)
	type->inspectorView = [](Object* obj, std::string name, size_t id) {
		auto ptr = dynamic_cast<RGBA*>(obj);
		if (!ptr) return; // Если объект не является RGBA, выходим

		ImVec4 color((float)ptr->r / 255.0f, (float)ptr->g / 255.0f, (float)ptr->b / 255.0f, (float)ptr->a / 255.0f);

		if (ImGui::ColorEdit4(std::format("##RGBA{}{}", name, id).c_str(), (float*)&color, ImGuiColorEditFlags_DisplayRGB | ImGuiColorEditFlags_AlphaBar)) {
			ptr->r = static_cast<uint8_t>(color.x * 255);
			ptr->g = static_cast<uint8_t>(color.y * 255);
			ptr->b = static_cast<uint8_t>(color.z * 255);
			ptr->a = static_cast<uint8_t>(color.w * 255);
		}
		ImGui::NextColumn();
	};
	CLASSREGISTER2()
};


template<class T>
struct Vector2T {
	T x, y;
};
template<class T>
struct Vector3T {
	T x, y, z;
};
template<class T>
struct Vector4T {
	T x, y, z, w;
};
struct VISUALIZER_DLL Vector2 : Object
{
	float x{0}, y{0};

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


struct VISUALIZER_DLL Vector3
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

struct VISUALIZER_DLL Vector4
{
	float x{ 0 }, y{ 0 }, z{ 0 }, w{ 0 };

	Vector4() = default;
	//Vector4(const Vector4& v);
	Vector4(float x, float y, float z, float w = 1.f)
	{
		this->x = x;
		this->y = y;
		this->z = z;
		this->w = w;
	}
	//explicit Vector4(const Vector3& v);
	~Vector4() = default;

	//void operator *= (float v);
	//void operator /= (float v);
	//void operator += (const Vector4& v);
	//void operator -= (const Vector4& v);

	//Vector4& operator = (const Vector4& v);
	//Vector4 operator * (float v) const;
	//Vector4 operator / (float v) const;
	//Vector4 operator + (const Vector4& v) const;
	//Vector4 operator - (const Vector4& v) const;
	//
	//[[nodiscard]] float DotProduct(const Vector4& with) const;
	//[[nodiscard]] Vector4 Inverse() const;
	//Vector4& SetInverse();
	//Vector4& SetNormalize();
	//void Print() const;
	//void PrintLn() const;
};
//
//
//
//struct Matrix3
//{
//	float
//		x1{0}, y1{0}, z1{0},
//		x2{0}, y2{0}, z2{0},
//		x3{0}, y3{0}, z3{0};
//
//	//Matrix3(Matrix3&&) = delete;
//	Matrix3(Matrix3&& m);
//	Matrix3() = default;
//	~Matrix3() = default;
//	Matrix3(const Matrix3& m);
//	Matrix3(float x1, float y1, float z1,
//			float x2, float y2, float z2,
//			float x3, float y3, float z3);
//	Matrix3(const Vector3& a, 
//			const Vector3& b, 
//			const Vector3& c);
//
//	void operator /= (float n);
//	void operator *= (float n);
//	//void operator *= (const Matrix3& n);
//	void operator += (const Matrix3& m);
//	void operator -= (const Matrix3& m);
//
//	Matrix3& operator = (Matrix3 const& m);
//	Matrix3 operator / (float n) const;
//	Matrix3 operator * (float n) const;
//	Vector3 operator * (const Vector3& v) const;
//	//Matrix3& operator * (const Matrix3& n) const;
//	Matrix3 operator + (const Matrix3& m) const;
//	Matrix3 operator - (const Matrix3& m) const;
//
//	void Inverse();
//	void transpose();
//	float get_determinant() const;
//	Matrix3 get_inverse() const;
//	Matrix3 get_transpose() const;
//	void Print() const;
//	void PrintLn() const;
//};

//struct Matrix4
//{
//	float
//		x1{ 0 }, y1{ 0 }, z1{ 0 }, w1{ 0 },
//		x2{ 0 }, y2{ 0 }, z2{ 0 }, w2{ 0 },
//		x3{ 0 }, y3{ 0 }, z3{ 0 }, w3{ 0 },
//		x4{ 0 }, y4{ 0 }, z4{ 0 }, w4{ 0 };
//
//	Matrix4(Matrix4&&) = delete;
//	Matrix4() = default;
//	~Matrix4() = default;
//	Matrix4(float x1, float y1, float z1, float w1,
//			float x2, float y2, float z2, float w2,
//			float x3, float y3, float z3, float w3,
//			float x4, float y4, float z4, float w4);
//	Matrix4(const Vector4& a,
//			const Vector4& b,
//			const Vector4& c,
//			const Vector4& d);
//
//	void operator /= (float n);
//	void operator *= (float n);
//	//void operator *= (const Matrix4& n);
//	void operator += (const Matrix4& m);
//	void operator -= (const Matrix4& m);
//
//	Matrix4& operator = (const Matrix4& m);
//	Matrix4& operator / (float n) const;
//	Matrix4& operator * (float n) const;
//	Vector4& operator * (const Vector4& v) const;
//	//Matrix4& operator * (const Matrix4& n) const;
//	Matrix4& operator + (const Matrix4& m) const;
//	Matrix4& operator - (const Matrix4& m) const;
//
//	//void Inverse();
//	//void transpose();
//	//[[nodiscard]] float get_determinant() const;
//	//[[nodiscard]] Matrix3& get_inverse() const;
//	//[[nodiscard]] Matrix3& get_transpose() const;
//	void Print() const;
//	void PrintLn() const;
//};

struct Vertex2 {
	Vector3 m_position;
	RGBA m_color;
	Vector2 m_uv;
};

struct Vertex3 {
	Vector3 m_position;
	RGBA m_color;
	Vector2 m_uv;
};