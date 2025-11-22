#include <Engine/Core/Vector3.hpp>
#include <Engine/Core/Vector2.hpp>
#include <ImGUI/ImGUI.hpp>
#include <string>

Vector3::Vector3(const Vector3& v)
{
	x = v.x;
	y = v.y;
	z = v.z;
}
Vector3::Vector3(const Vector2& v)
{
	x = v.x;
	y = v.y;
	z = 0;
}
Vector3::Vector3(const Vector2& v, float z_)
{
	x = v.x;
	y = v.y;
	z = z_;
}
Vector3::Vector3(float x_, const Vector2& v)
{
	x = x_;
	y = v.x;
	z = v.y;
}
Vector3::Vector3(float all_axis)
{
	this->x = this->y = this->z = all_axis;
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

Vector3 Vector3::CrossProduct(const Vector3& with) const
{
	return { y * with.z - z * with.y, z * with.x - x * with.z, x * with.y - y * with.x };
}

float Vector3::DotProduct(const Vector3& with) const
{
	return x * with.x + y * with.y + z * with.z;
}

float Vector3::Length() const
{
	return sqrtf(LengthSquared());
}

float Vector3::LengthSquared() const
{
	return x * x + y * y + z * z;
}


Vector3 Vector3::DivideTermWise(Vector3 const& a, Vector3 const& b)
{
	return Vector3(a.x / b.x, a.y / b.y, a.z / b.z);
}

Vector3 Vector3::MultiplyTermWise(Vector3 const& a, Vector3 const& b)
{
	return Vector3(a.x * b.x, a.y * b.y, a.z * b.z);
}

Vector3& Vector3::DivideTermWise(Vector3 const& with)
{
	x /= with.x;
	y /= with.y;
	z /= with.z;
	return *this;
}

Vector3& Vector3::MultiplyTermWise(Vector3 const& with)
{
	x *= with.x;
	y *= with.y;
	z *= with.z;
	return *this;
}

Vector3 Vector3::Perpendicular() const
{
	Vector3 helper;

	if (fabs(x) < fabs(y) && fabs(x) < fabs(z))
		helper = { 1, 0, 0 };
	else if (fabs(y) < fabs(z))
		helper = { 0, 1, 0 };
	else
		helper = { 0, 0, 1 };

	Vector3 perpendicular = {
		y * helper.z - z * helper.y,
		z * helper.x - x * helper.z,
		x * helper.y - y * helper.x
	};

	return perpendicular;
}

Vector3 Vector3::Inverse() const
{
	return { -x, -y, -z };
}

Vector3& Vector3::SetInverse()
{
	x = -x;
	y = -y;
	z = -z;
	return *this;
}

Vector3& Vector3::SetNormalize()
{
	constexpr float epsilon = 1e-6f;
	const float len = Length();

	if (fabs(len - 1.0f) < epsilon) {
		// Вектор уже нормализован
		return *this;
	}

	if (len < epsilon) {
		// Длина слишком мала — обнуляем
		x = y = z = 0.0f;
	}
	else {
		// Нормализация
		float invLen = 1.0f / len;
		x *= invLen;
		y *= invLen;
		z *= invLen;
	}

	return *this;
}

Vector3 Vector3::Normalize()
{
	Vector3 v = *this;
	return v.SetNormalize();
}

Vector3& Vector3::Round(int n)
{
	float k = powf(10.f, n);
	x = round(x / k) * k;
	y = round(y / k) * k;
	z = round(z / k) * k;
	return *this;
}

bool Vector3::IsInvalid() const
{
	return this->x == invalid.x && this->y == invalid.y && this->z == invalid.z;
}

bool Vector3::IsZero() const
{
	return this->x == zero.x && this->y == zero.y && this->z == zero.z;
}

void Vector3::inspectorView(Type& val, std::string name, size_t id)
{
	void* ptr = (void*)id;

	Vector3 value = val._getter
		? val._getter->Apply(ptr).Get<Vector3>()
		: val.Get<Vector3>();

	bool edited = false;

	ImGuiHistory::path.push("x");
	edited |= ImGui::LabelTextEx("X", std::format("##Vec3X{}{}", name, id).c_str(), &value.x, .01f);
	ImGui::SameLine(); ImGui::PushItemWidth(60);
	edited |= ImGui::InputFieldEx(std::format("##Vec3XInput{}{}", name, id).c_str(), &value.x);
	ImGui::PopItemWidth();
	ImGuiHistory::path.pop();

	ImGui::SameLine();

	ImGuiHistory::path.push("y");
	edited |= ImGui::LabelTextEx("Y", std::format("##Vec3Y{}{}", name, id).c_str(), &value.y, .01f);
	ImGui::SameLine(); ImGui::PushItemWidth(60);
	edited |= ImGui::InputFieldEx(std::format("##Vec3YInput{}{}", name, id).c_str(), &value.y);
	ImGuiHistory::path.pop();
	ImGui::PopItemWidth();

	ImGui::SameLine();

	ImGuiHistory::path.push("z");
	edited |= ImGui::LabelTextEx("Z", std::format("##Vec3Z{}{}", name, id).c_str(), &value.z, .01f);
	ImGui::SameLine(); ImGui::PushItemWidth(60);
	edited |= ImGui::InputFieldEx(std::format("##Vec3ZInput{}{}", name, id).c_str(), &value.z);
	ImGuiHistory::path.pop();
	ImGui::PopItemWidth();

	if (edited) {
		if (val._setter) val._setter->Apply(ptr, { Type::GetType(value) });
		else              val.Get<Vector3>() = value;
	}
}



const Vector3 Vector3::invalid = Vector3(std::numeric_limits<float>::infinity(), std::numeric_limits<float>::infinity(), std::numeric_limits<float>::infinity());
const Vector3 Vector3::max = Vector3(std::numeric_limits<float>::max(), std::numeric_limits<float>::max(), std::numeric_limits<float>::max());
const Vector3 Vector3::min = Vector3(std::numeric_limits<float>::min(), std::numeric_limits<float>::min(), std::numeric_limits<float>::min());
const Vector3 Vector3::zero = Vector3(0.f, 0.f, 0.f);