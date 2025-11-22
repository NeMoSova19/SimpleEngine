#include <Engine/Core/Vector2.hpp>
#include <Engine/Core/Vector3.hpp>
#include <ImGUI/ImGUI.hpp>
#include <string>

Vector2::Vector2(const Vector2& v)
{
	x = v.x;
	y = v.y;
}
Vector2::Vector2(Vector3 const& v)
{
	x = v.x;
	y = v.y;
}
Vector2::Vector2(Vector3&& v)
{
	x = v.x;
	y = v.y;
}
Vector2::Vector2(float x, float y)
{
	this->x = x;
	this->y = y;
}

Vector2::Vector2(float x)
{
	this->x = this->y = x;
}

bool Vector2::operator<(const Vector2& v)
{
	return (x < v.x) && (y < v.y);
}

bool Vector2::operator<=(const Vector2& v)
{
	return (x <= v.x) && (y <= v.y);
}

bool Vector2::operator>(const Vector2& v)
{
	return (x > v.x) && (y > v.y);
}

bool Vector2::operator>=(const Vector2& v)
{
	return (x >= v.x) && (y >= v.y);
}

bool Vector2::operator==(const Vector2& v)
{
	return (x == v.x) && (y == v.y);
}
bool Vector2::operator!=(const Vector2& v)
{
	return (x != v.x) || (y != v.y);
}


void Vector2::operator *= (float v)
{
	x *= v;
	y *= v;
}
void Vector2::operator /= (float v)
{
	x /= v;
	y /= v;
}
void Vector2::operator += (const Vector2& v)
{
	x += v.x;
	y += v.y;
}
void Vector2::operator+=(const float v)
{
	x += v;
	y += v;
}
void Vector2::operator -= (const Vector2& v)
{
	x -= v.x;
	y -= v.y;
}

void Vector2::operator-=(const float v)
{
	x -= v;
	y -= v;
}

Vector2& Vector2::operator = (const Vector2& v)
{
	x = v.x;
	y = v.y;
	return *this;
}
Vector2 Vector2::operator * (float v) const
{
	return { x * v, y * v };
}
Vector2 Vector2::operator / (float v) const
{
	return { x / v, y / v };
}
Vector2 Vector2::operator + (const Vector2& v) const
{
	return { x + v.x, y + v.y };
}
Vector2 Vector2::operator+(const float v) const
{
	return { x + v, y + v };
}
Vector2 Vector2::operator - (const Vector2& v) const
{
	return { x - v.x, y - v.y };
}

Vector2 Vector2::operator-(const float v) const
{
	return { x - v, y - v };
}

Vector2 Vector2::operator-() const
{
	return { -x, -y };
}

Vector2& Vector2::DivideTermWise(Vector2 const& with)
{
	x /= with.x;
	y /= with.y;
	return *this;
}

Vector2& Vector2::MultiplyTermWise(Vector2 const& with)
{
	x *= with.x;
	y *= with.y;
	return *this;
}

Vector3 Vector2::CrossProduct(const Vector2& with) const
{
	return { 0.f, 0.f, x * with.y - y * with.x };
}

float Vector2::DotProduct(const Vector2& with) const
{
	return x * with.x + y * with.y;
}

float Vector2::Length() const
{
	return sqrtf(LengthSquared());
}

float Vector2::LengthSquared() const
{
	return x * x + y * y;
}

Vector2 Vector2::DivideTermWise(Vector2 const& a, Vector2 const& b)
{
	return Vector2(a.x / b.x, a.y / b.y);
}

Vector2 Vector2::MultiplyTermWise(Vector2 const& a, Vector2 const& b)
{
	return Vector2(a.x * b.x, a.y * b.y);
}

Vector2 Vector2::Perpendicular() const
{
	return { y, -x };
}

Vector2 Vector2::Inverse() const
{
	return { -x, -y };
}

Vector2& Vector2::SetInverse()
{
	x = -x;
	y = -y;
	return *this;
}

Vector2& Vector2::SetNormalize()
{
	constexpr float epsilon = 1e-6f;
	const float len = Length();

	if (fabs(len - 1.0f) < epsilon) {
		// Вектор уже нормализован
		return *this;
	}

	if (len < epsilon) {
		// Длина слишком мала — обнуляем
		x = y = 0.0f;
	}
	else {
		// Нормализация
		float invLen = 1.0f / len;
		x *= invLen;
		y *= invLen;
	}

	return *this;
}

Vector2 Vector2::Normalize()
{
	Vector2 v = *this; v.SetNormalize();
	return v;
}

Vector2& Vector2::Round(int n)
{
	float k = powf(10.f, n);
	x = round(x / k) * k;
	y = round(y / k) * k;
	return *this;
}


bool Vector2::AllMoreThan(Vector2 const& other) const
{
	return this->x > other.x && this->y > other.y;
}

bool Vector2::AllMoreEqThan(Vector2 const& other) const
{
	return this->x >= other.x && this->y >= other.y;
}

bool Vector2::AllLessThan(Vector2 const& other) const
{
	return this->x < other.x && this->y < other.y;
}

bool Vector2::AllLessEqThan(Vector2 const& other) const
{
	return this->x <= other.x && this->y <= other.y;
}

bool Vector2::AnyMoreThan(Vector2 const& other) const
{
	return this->x > other.x || this->y > other.y;
}

bool Vector2::AnyMoreEqThan(Vector2 const& other) const
{
	return this->x >= other.x || this->y >= other.y;
}

bool Vector2::AnyLessThan(Vector2 const& other) const
{
	return this->x < other.x || this->y < other.y;
}

bool Vector2::AnyLessEqThan(Vector2 const& other) const
{
	return this->x <= other.x || this->y <= other.y;
}

void Vector2::Print() const
{
	std::cout << std::format("[{}, {}]", x, y);
}
void Vector2::PrintLn() const
{
	Print();
	std::cout << '\n';
}

std::string Vector2::ToString() const
{
	return "{ " + std::to_string(x) + ' ' + std::to_string(y) + " }";
}

bool Vector2::IsInvalid() const
{
	return this->x == invalid.x && this->y == invalid.y;
}

bool Vector2::IsZero() const
{
	return this->x == zero.x && this->y == zero.y;
}

void Vector2::inspectorView(Type& val, std::string name, size_t id)
{
	void* ptr = (void*)id;

	Vector2 value = val._getter
		? val._getter->Apply(ptr).Get<Vector2>()
		: val.Get<Vector2>();

	bool edited = false;

	ImGuiHistory::path.push("x");
	edited |= ImGui::LabelTextEx("X", std::format("##Vec2X{}{}", name, id).c_str(), &value.x, .01f);
	ImGui::SameLine(); ImGui::PushItemWidth(100);
	edited |= ImGui::InputFieldEx(std::format("##Vec2XInput{}{}", name, id).c_str(), &value.x);
	ImGui::PopItemWidth(); ImGui::SameLine();
	ImGuiHistory::path.pop();
	ImGuiHistory::path.push("y");
	edited |= ImGui::LabelTextEx("Y", std::format("##Vec2Y{}{}", name, id).c_str(), &value.y, .01f);
	ImGui::SameLine(); ImGui::PushItemWidth(100);
	edited |= ImGui::InputFieldEx(std::format("##Vec2YInput{}{}", name, id).c_str(), &value.y);
	ImGuiHistory::path.pop();
	ImGui::PopItemWidth();

	if (edited) {
		if (val._setter) val._setter->Apply(ptr, { Type::GetType(value) });
		else              val.Get<Vector2>() = value;
	}
}

const Vector2 Vector2::invalid = Vector2(std::numeric_limits<float>::infinity(), std::numeric_limits<float>::infinity());
const Vector2 Vector2::max = Vector2(std::numeric_limits<float>::max(), std::numeric_limits<float>::max());
const Vector2 Vector2::min = Vector2(std::numeric_limits<float>::min(), std::numeric_limits<float>::min());
const Vector2 Vector2::zero = Vector2(0.f, 0.f);