#include <Engine/System/StandartTypes.hpp>

Vector2::Vector2(const Vector2& v)
{
	x = v.x;
	y = v.y;
}
//Vector2::Vector2(const Vector3& v)
//{
//	x = v.x;
//	y = v.y;
//}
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

//Vector3 Vector2::cross_product(const Vector2& with) const
//{
//	return { 0.f, 0.f, x * with.y - y * with.x };
//}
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
	*this /= Length();
	if (std::isinf(x) || std::isinf(y)) {
		x = y = 0;
	}
	return *this;
}

Vector2 Vector2::Normalize()
{
	Vector2 v = *this; v.SetNormalize();
	return v;
}


bool Vector2::AllMoreThen(Vector2 const& other)
{
	return this->x > other.x && this->y > other.y;
}

bool Vector2::AllMoreEqThen(Vector2 const& other)
{
	return this->x >= other.x && this->y >= other.y;
}

bool Vector2::AllLessThen(Vector2 const& other)
{
	return this->x < other.x && this->y < other.y;
}

bool Vector2::AllLessEqThen(Vector2 const& other)
{
	return this->x <= other.x && this->y <= other.y;
}

bool Vector2::AnyMoreThen(Vector2 const& other)
{
	return this->x > other.x || this->y > other.y;
}

bool Vector2::AnyMoreEqThen(Vector2 const& other)
{
	return this->x >= other.x || this->y >= other.y;
}

bool Vector2::AnyLessThen(Vector2 const& other)
{
	return this->x < other.x || this->y < other.y;
}

bool Vector2::AnyLessEqThen(Vector2 const& other)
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


const Vector2 Vector2::invalid = Vector2(std::numeric_limits<float>::infinity(), std::numeric_limits<float>::infinity());
const Vector2 Vector2::max = Vector2(std::numeric_limits<float>::max(), std::numeric_limits<float>::max());
const Vector2 Vector2::min = Vector2(std::numeric_limits<float>::min(), std::numeric_limits<float>::min());
const Vector2 Vector2::zero = Vector2(0.f, 0.f);