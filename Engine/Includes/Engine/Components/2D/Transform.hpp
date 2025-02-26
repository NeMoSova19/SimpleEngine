#pragma once
#include <Engine/Events/IEventOnEditable.hpp>
#include <Engine/System/StandartTypes.hpp>
#include <Engine/Window/Windower.hpp>
#include <Engine/System/Component.hpp>
#include <set>
#include <Engine/Settings.hpp>

struct Rect : Object
{
	Rect() = default;
	Rect(float left, float top, float right, float bottom) : left(left), top(top), right(right), bottom(bottom) {}
	Rect(Vector2 left_top, Vector2 right_bottom): left(left_top.x), top(left_top.y), right(right_bottom.x), bottom(right_bottom.y) {}
	Vector2 LeftTop() const { return { left, top }; }
	Vector2 RightBottom() const { return { right, bottom }; }
	Vector2 Plus() const { return { right+left, bottom+top }; }
	Vector2 Minus() const { return { right-left, bottom-top }; }
	bool IsZero() const { return !(left || top || right || bottom); }
	float left{ 0 }, top{ 0 }, right{ 0 }, bottom{ 0 };

	CLASSREGISTER1(Rect)
	DEFINEVAR(Rect, left)
	DEFINEVAR(Rect, top)
	DEFINEVAR(Rect, right)
	DEFINEVAR(Rect, bottom)
	CLASSREGISTER2()
};

struct Anchor : Object
{
	Anchor() = default;
	Anchor(float min_x, float min_y, float max_x, float max_y) : Minimum(min_x, min_y), Maximum(max_x, max_y) {}
	Anchor(Vector2 minimum, Vector2 maximum) : Minimum(minimum), Maximum(maximum) {}
	Vector2 Plus() const { return Maximum+Minimum; }
	Vector2 Minus() const { return Maximum-Minimum; }
	Vector2 Minimum{ 0.5f,0.5f }, Maximum{0.5f,0.5f};

	CLASSREGISTER1(Anchor)
	DEFINEVAR(Anchor, Minimum)
	DEFINEVAR(Anchor, Maximum)
	CLASSREGISTER2()
};

struct Transform : public Component, 
	public IEventOnEditable
{   
	enum class Type : uint8_t { Local, Global };
	enum class Point : uint8_t { LU, CU, RU, LC, CC, RC, LD, CD, RD };

	// Set
	void SetPosition(Vector2 const& p, Type type = Type::Local, Point your_point = Point::CC, Point parent_point = Point::CC);
	void SetX(float x, Type type = Type::Local, Point across = Point::CC, Point parent_point = Point::CC);
	void SetY(float y, Type type = Type::Local, Point across = Point::CC, Point parent_point = Point::CC);

	void SetLocalPosition(Vector2 const& p, Point your_point = Point::CC, Point parent_point = Point::CC);
	void SetLocalX(float x, Point across = Point::CC, Point parent_point = Point::CC);
	void SetLocalY(float y, Point across = Point::CC, Point parent_point = Point::CC);

	void SetGlobalPosition(Vector2 const& p, Point across = Point::CC);
	void SetGlobalX(float x, Point across = Point::CC);
	void SetGlobalY(float y, Point across = Point::CC);
	
	void SetBorderPosition(Vector2 const& p, Type type = Type::Local, Point your_point = Point::CC, Point parent_point = Point::CC);
	
	void SetGlobalBorderPosition(Vector2 const& p, Point your_point = Point::CC, Point parent_point = Point::CC);
	
	void SetLocalBorderPosition(Vector2 const& p, Point your_point = Point::CC, Point parent_point = Point::CC);

	void SetSize(Vector2 const& p, Point across = Point::CC);
	void SetWidth(float x, Point across = Point::CC);
	void SetHeight(float y, Point across = Point::CC);

	void SetAnchor(float x_min, float y_min, float x_max, float y_max);
	void SetAnchorMin(float x, float y);
	void SetAnchorMax(float x, float y);
	void SetAnchorMinX(float x);
	void SetAnchorMinY(float y);
	void SetAnchorMaxX(float x);
	void SetAnchorMaxY(float y);




	// Move
	void Move(Vector2 const& p);
	void MoveX(float x);
	void MoveY(float y);




	// Get
	Vector2 GetPosition(Type type = Type::Local, Point across = Point::CC, Point parent_point = Point::CC);
	float GetX(Type type = Type::Local, Point across = Point::CC, Point parent_point = Point::CC);
	float GetY(Type type = Type::Local, Point across = Point::CC, Point parent_point = Point::CC);

	Vector2 GetLocalPosition(Point across = Point::CC, Point parent_point = Point::CC);
	float   GetLocalX(Point across = Point::CC, Point parent_point = Point::CC);
	float   GetLocalY(Point across = Point::CC, Point parent_point = Point::CC);

	Vector2 GetGlobalPosition(Point across = Point::CC);
	float   GetGlobalX(Point across = Point::CC);
	float   GetGlobalY(Point across = Point::CC);
	
	Vector2 GetSize();
	float GetWidth();
	float GetHeight();

	Vector2 GetAnchorMin() const;
	Vector2 GetAnchorMax() const;
	float GetAnchorMinX() const;
	float GetAnchorMinY() const;
	float GetAnchorMaxX() const;
	float GetAnchorMaxY() const;

	bool Contains(Vector2 const& p); 

	template<class T>
	operator sf::Rect<T>() {
		return sf::Rect<T>((T)pos.x, (T)pos.y, (T)size.x, (T)size.y);
	}

	template<class T>
	sf::Rect<T> GetRect() {
		return sf::Rect<T>((T)pos.x, (T)pos.y, (T)size.x, (T)size.y);
	}

	static bool PopTransformUpdate();

private:
	Vector2 pos, size;
	float rotation;
	Anchor anchor;
	static inline bool isTransformUpdated{ false };

	void ShiftPoses(Vector2);
	static void ShiftPoses(std::shared_ptr<Transform>, Vector2);

	void Shift(Rect);
	static void Shift(std::shared_ptr<Transform>, Rect);

	void SetterPosition(Vector2 const& p) {
		SetLocalPosition(p);
	}

	void SetterSize(Vector2 const& s) {
		SetSize(s);
	}

	Vector2 GetterPosition() {
		return GetLocalPosition();
	}

	CLASSREGISTER1(Transform)
	PRIORITY(-1)

	DEFINEMETHOD(Transform, SetterPosition)
	DEFINEMETHOD(Transform, GetterPosition)
	DEFINEMETHOD(Transform, SetterSize)
	DEFINEVARSETTERGETTER(Transform, pos, SetterPosition, GetterPosition)
	DEFINEVARSETTER(Transform, size, SetterSize)
	DEFINEVAR(Transform, anchor)
	DEFINEVAR(Transform, rotation)
	CLASSREGISTER2()
};
