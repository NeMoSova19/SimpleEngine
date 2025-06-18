#pragma once
#include <Engine/Core/Vector2.hpp>
#include <Engine/Core/Component.hpp>
#include <Engine/Events/IEventOnEditable.hpp>
//#include <Engine/Window/Windower.hpp>
//#include <set>
//#include <Engine/Settings.hpp>

struct Rect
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
	CLASSREGISTER2(Rect)
};

struct Anchor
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
	CLASSREGISTER2(Anchor)
};

//struct AnchorPreset
//{
//	AnchorPreset() = default;
//	AnchorPreset(Anchor* ptr) : anchor(ptr) {};
//	Anchor* anchor{ nullptr };
//
//	CLASSREGISTER1(AnchorPreset)
//		type->inspectorView = [](Type& val, std::string name, size_t id) {
//		//AnchorPreset value;
//		//if (val._getter) {
//		//	value = val._getter->Apply().Get<AnchorPreset>();
//		//}
//		//else {
//		//	value = val.Get<AnchorPreset>();
//		//}
//		//
//		//bool edited{ false };
//		//
//		//edited |= ImGui::LabelTextEx("X", std::format("##Anchor::Minimum::X{}{}", name, id).c_str(), &value.anchor->Minimum.x, .01f);
//		//ImGui::SameLine();
//		//ImGui::PushItemWidth(100);
//		//edited |= ImGui::InputFieldEx(std::format("##Anchor::Minimum::X{}{}", name, id).c_str(), &value.anchor->Minimum.x);
//		//ImGui::PopItemWidth();
//		//ImGui::SameLine();
//		//edited |= ImGui::LabelTextEx("Y", std::format("##Anchor::Minimum::Y{}{}", name, id).c_str(), &value.anchor->Minimum.y, .01f);
//		//ImGui::SameLine();
//		//ImGui::PushItemWidth(100);
//		//edited |= ImGui::InputFieldEx(std::format("##Anchor::Minimum::Y{}{}", name, id).c_str(), &value.anchor->Minimum.y);
//		//ImGui::PopItemWidth();
//		//ImGui::NextColumn();
//		//
//		//if (edited) {
//		//	if (val._setter) {
//		//		val._setter->Apply({ Type::GetType(value) });
//		//	}
//		//	else {
//		//		val.Get<AnchorPreset>() = value;
//		//	}
//		//}
//		//
//		//
//		//
//		AnchorPreset value = val._getter
//			? val._getter->Apply().Get<AnchorPreset>()
//			: val.Get<AnchorPreset>();
//		bool edited = false;
//		edited |= ImGui::LabelTextEx("X", std::format("##MinX{}{}", name, id).c_str(), &value.anchor->Minimum.x, .01f);
//		ImGui::SameLine(); ImGui::PushItemWidth(100);
//		edited |= ImGui::InputFieldEx(std::format("##MinXInput{}{}", name, id).c_str(), &value.anchor->Minimum.x);
//		ImGui::PopItemWidth();
//		ImGui::SameLine();
//		edited |= ImGui::LabelTextEx("Y", std::format("##MinY{}{}", name, id).c_str(), &value.anchor->Minimum.y, .01f);
//		ImGui::SameLine(); ImGui::PushItemWidth(100);
//		edited |= ImGui::InputFieldEx(std::format("##MinYInput{}{}", name, id).c_str(), &value.anchor->Minimum.y);
//		ImGui::PopItemWidth();
//		if (edited) {
//			if (val._setter) val._setter->Apply({ Type::GetType(value) });
//			else              val.Get<AnchorPreset>() = value;
//		}
//		};
//	CLASSREGISTER2(AnchorPreset)
//};

struct Transform : public Component, 
	public IEventOnEditable
{   
	enum class Type : uint8_t { Local, Global };
	enum class Point : uint8_t { LU, CU, RU, LC, CC, RC, LD, CD, RD,
		TL = LU, TM = CU, TR = RU, 
		ML = LC, C = CC, MR = RC, 
		BL = LD, BM = CD, BR = RD
	};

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


	//
	void SetLeftByAnchor(float left);
	void SetTopByAnchor(float top);
	void SetRightByAnchor(float right);
	void SetBottomByAnchor(float bottom);

	void SetXByPivot(float x);
	void SetYByPivot(float y);

	void SetWidthByPivot(float width);
	void SetHeightByPivot(float height);



	float GetLeftByAnchor();
	float GetTopByAnchor();
	float GetRightByAnchor();
	float GetBottomByAnchor();

	float GetXByPivot();
	float GetYByPivot();

	//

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

	//template<class T>
	//operator sf::Rect<T>() {
	//	return sf::Rect<T>((T)pos.x, (T)pos.y, (T)size.x, (T)size.y);
	//}
	//
	Rect GetRect() {
		return { pos.x, pos.y, pos.x+size.x, pos.y+size.y };
	}

	static bool PopTransformUpdate();

private:
	Vector2 pos, size;
	float rotation;
	Anchor anchor;
	Vector2 pivot{ 0.5f };
	static inline bool isTransformUpdated{ false };

	void ShiftPoses(Vector2);
	static void ShiftPoses(std::shared_ptr<Transform>, Vector2);

	void Shift(Rect);
	static void Shift(std::shared_ptr<Transform>, Rect);

	void SetterPosition(Vector2 const& p) {
		if (anchor.Minimum.x == anchor.Maximum.x) { // posX, width
			SetXByPivot(p.x);
		}
		else { // left, right
			SetLeftByAnchor(p.x);
		}
		if (anchor.Minimum.y == anchor.Maximum.y) { // posY, height
			SetYByPivot(p.y);
		}
		else { // top, bottom
			SetTopByAnchor(p.y);
		}
	}

	Vector2 GetterPosition() {
		Vector2 ret;
		if (anchor.Minimum.x == anchor.Maximum.x) { // posX, width
			ret.x = GetXByPivot();
		}
		else { // left, right
			ret.x = GetLeftByAnchor();
		}
		if (anchor.Minimum.y == anchor.Maximum.y) { // posY, height
			ret.y = GetYByPivot();
		}
		else { // top, bottom
			ret.y = GetTopByAnchor();
		}
		return ret;
	}

	void SetterSize(Vector2 const& s) {
		if (anchor.Minimum.x == anchor.Maximum.x) { // posX, width
			SetWidthByPivot(s.x);
		}
		else { // left, right
			SetRightByAnchor(s.x);
		}
		if (anchor.Minimum.y == anchor.Maximum.y) { // posY, height
			SetHeightByPivot(s.y);
		}
		else { // top, bottom
			SetBottomByAnchor(s.y);
		}
	}

	Vector2 GetterSize() {
		Vector2 ret;
		if (anchor.Minimum.x == anchor.Maximum.x) { // posX, width
			ret.x = GetWidth();
		}
		else { // left, right
			ret.x = GetRightByAnchor();
		}
		if (anchor.Minimum.y == anchor.Maximum.y) { // posY, height
			ret.y = GetHeight();
		}
		else { // top, bottom
			ret.y = GetBottomByAnchor();
		}
		return ret;
	}

	CLASSREGISTER1(Transform)
		PATHFORCOMPONENT("2D/")
	PRIORITY(-1)

	DEFINEMETHOD(Transform, SetterPosition)
	DEFINEMETHOD(Transform, GetterPosition)

	DEFINEMETHOD(Transform, SetterSize)
	DEFINEMETHOD(Transform, GetterSize)

	DEFINEVARSETTERGETTER(Transform, pos, SetterPosition, GetterPosition)
	DEFINEVARSETTERGETTER(Transform, size, SetterSize, GetterSize)

	DEFINEVAR(Transform, anchor)
	DEFINEVAR(Transform, pivot)
	DEFINEVAR(Transform, rotation)
	CLASSREGISTER2(Transform)
};
