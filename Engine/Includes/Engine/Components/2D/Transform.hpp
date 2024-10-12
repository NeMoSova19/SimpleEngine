#pragma once
#include <Engine/Events/IEventOnEditable.hpp>
#include <Engine/System/StandartTypes.hpp>
#include <Engine/Window/Windower.hpp>
#include <Engine/System/Component.hpp>
#include <set>
#include <Engine/Settings.hpp>

struct Rect  : public virtual BasicClass {
	Rect() = default;
	Rect(float left, float top, float right, float bottom) : left(left), top(top), right(right), bottom(bottom) {}
	Rect(Vector2 left_top, Vector2 right_bottom): left(left_top.x), top(left_top.y), right(right_bottom.x), bottom(right_bottom.y) {}
	Vector2 LeftTop() const { return { left, top }; }
	Vector2 RightBottom() const { return { right, bottom }; }
	Vector2 Plus() const { return { right+left, bottom+top }; }
	Vector2 Minus() const { return { right-left, bottom-top }; }
	bool IsZero() const { return !(left || top || right || bottom); }
	float left{ 0 }, top{ 0 }, right{ 0 }, bottom{ 0 };

public:
    BasicClass* New() override; 
    BasicClass* Copy() override;

    std::string GetName() override;
    size_t GetHash() override;
    void Reset(std::string_view const& name = "") override;

    std::vector<std::pair<const std::string, SVariable>> GetFields() override;
    SVariable GetField(std::string_view const& name) override;
    std::vector<std::string> const& GetFieldNames() override;
    bool HasFieldName(std::string_view const& name) override;

    Json Serialize() override;
    void Deserialize(Json const& json) override;

private:
	static inline
	struct _{
		_();
		~_();
	} __init_class__;
};

struct Anchor  : public virtual BasicClass {
	Anchor() = default;
	Anchor(float min_x, float min_y, float max_x, float max_y) : Minimum(min_x, min_y), Maximum(max_x, max_y) {}
	Anchor(Vector2 minimum, Vector2 maximum) : Minimum(minimum), Maximum(maximum) {}
	Vector2 Plus() const { return Maximum+Minimum; }
	Vector2 Minus() const { return Maximum-Minimum; }
	Vector2 Minimum{ 0.5f,0.5f }, Maximum{0.5f,0.5f};

public:
    BasicClass* New() override; 
    BasicClass* Copy() override;

    std::string GetName() override;
    size_t GetHash() override;
    void Reset(std::string_view const& name = "") override;

    std::vector<std::pair<const std::string, SVariable>> GetFields() override;
    SVariable GetField(std::string_view const& name) override;
    std::vector<std::string> const& GetFieldNames() override;
    bool HasFieldName(std::string_view const& name) override;

    Json Serialize() override;
    void Deserialize(Json const& json) override;

private:
	static inline
	struct _{
		_();
		~_();
	} __init_class__;
};

struct VISUALIZER_DLL Transform :  public virtual BasicClass, public Component, public IEventOnEditable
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
	static inline bool isTransformUpdated{ false };
	Vector2 pos, size;
	Anchor anchor;

	void ShiftPoses(Vector2);
	static void ShiftPoses(std::shared_ptr<Transform>, Vector2);

	void Shift(Rect);
	static void Shift(std::shared_ptr<Transform>, Rect);

public:
    BasicClass* New() override; 
    BasicClass* Copy() override;

    std::string GetName() override;
    size_t GetHash() override;
    void Reset(std::string_view const& name = "") override;

    std::vector<std::pair<const std::string, SVariable>> GetFields() override;
    SVariable GetField(std::string_view const& name) override;
    std::vector<std::string> const& GetFieldNames() override;
    bool HasFieldName(std::string_view const& name) override;

    Json Serialize() override;
    void Deserialize(Json const& json) override;

private:
	static inline
	struct _{
		_();
		~_();
	} __init_class__;
};
