#pragma once
#include <Engine/Core/Vector2.hpp>
#include <Engine/Core/Vector3.hpp>
#include <Engine/Core/ITransform.hpp>

struct Transform2D;

struct ENGINE_API Anchor3D
{
	Anchor3D() = default;
	Anchor3D(float min_x, float min_y, float min_z, float max_x, float max_y, float max_z) : Minimum(min_x, min_y, min_z), Maximum(max_x, max_y, max_z) {}
	Anchor3D(Vector3 minimum, Vector3 maximum) : Minimum(minimum), Maximum(maximum) {}
	Vector3 Plus() const { return Maximum + Minimum; }
	Vector3 Minus() const { return Maximum - Minimum; }
	Vector3 Center() const { return (Maximum + Minimum) / 2.f; };
	Vector3 Minimum{ 0.5f,0.5f,0.5f }, Maximum{ 0.5f,0.5f,0.5f };

	CLASSREGISTER1(Anchor3D)
	DEFINEVAR(Minimum)
	DEFINEVAR(Maximum)
	CLASSREGISTER2
};

struct ENGINE_API Transform3D : ITransform {
	friend Transform2D;

	Transform3D() = default;
	Transform3D(std::unique_ptr<ITransform>&);

	void SetPosition(Vector3 const& p, Type type = Type::Local) override; //
	void SetPosition(Vector2 const& p, Type type = Type::Local) override;
	void SetX(float x, Type type = Type::Local) override;
	void SetY(float y, Type type = Type::Local) override;
	void SetZ(float z, Type type = Type::Local) override; //

	void SetLocalPosition3D(Vector3 const& p) override; //
	void SetLocalPosition(Vector2 const& p) override;
	void SetLocalX(float x) override;
	void SetLocalY(float y) override;
	void SetLocalZ(float z) override;

	void SetGlobalPosition(Vector3 const& p) override; //
	void SetGlobalPosition(Vector2 const& p) override;
	void SetGlobalX(float x) override;
	void SetGlobalY(float y) override;
	void SetGlobalZ(float z) override;

	void SetRotation(float oz) override;
	void SetRotation(Vector3 oxyz) override;

	void SetBorderPosition(Vector2 const& p, Type type = Type::Local, Point your_point = Point::CC, Point parent_point = Point::CC) override;
	void SetGlobalBorderPosition(Vector2 const& p, Point your_point = Point::CC, Point parent_point = Point::CC) override;
	void SetLocalBorderPosition(Vector2 const& p, Point your_point = Point::CC, Point parent_point = Point::CC) override;

	void SetBorderPosition(Vector3 const& p, Type type = Type::Local, Vector3 your_point = Point3D::_111) override; //
	void SetGlobalBorderPosition(Vector3 const& p, Vector3 your_point = Point3D::_111) override; //
	void SetLocalBorderPosition(Vector3 const& p, Vector3 your_point = Point3D::_111) override; //

	void SetSize3D(Vector3 const& p) override; //
	void SetSize(Vector2 const& p) override;
	void SetWidth(float x) override;
	void SetHeight(float y) override;
	void SetDepth(float z) override; //

	void SetAnchor(float x_min, float y_min, float x_max, float y_max) override;
	void SetAnchor(float x_min, float y_min, float x_max, float y_max, float z_min, float z_max) override;
	void SetAnchorMin(float x, float y) override;
	void SetAnchorMax(float x, float y) override;
	void SetAnchorMin(float x, float y, float z) override;
	void SetAnchorMax(float x, float y, float z) override;
	void SetAnchorMinX(float x) override;
	void SetAnchorMinY(float y) override;
	void SetAnchorMinZ(float z) override;
	void SetAnchorMaxX(float x) override;
	void SetAnchorMaxY(float y) override;
	void SetAnchorMaxZ(float z) override;


	//
	void SetLeftByAnchor(float left) override;
	void SetTopByAnchor(float top) override;
	void SetRightByAnchor(float right) override;
	void SetBottomByAnchor(float bottom) override;

	void SetXByPivot(float x) override;
	void SetYByPivot(float y) override;
	void SetZByPivot(float z) override; //

	void SetWidthByPivot(float width) override;
	void SetHeightByPivot(float height) override;
	void SetDepthByPivot(float depth) override; //



	float GetLeftByAnchor() const override;
	float GetTopByAnchor() const override;
	float GetRightByAnchor() const override;
	float GetBottomByAnchor() const override;

	float GetXByPivot() const override;
	float GetYByPivot() const override;
	float GetZByPivot() const override; //

	// Move
	void Move(Vector3 const& p) override; //
	void Move(Vector2 const& p) override;
	void MoveX(float x) override;
	void MoveY(float y) override;
	void MoveZ(float z) override; //



	// Get
	Vector3 GetParentGlobalPosition3DByAnchor() const override;
	Vector2 GetParentGlobalPositionByAnchor() const override;

	Vector3 GetPosition3D(Type type = Type::Local) const override; //
	Vector2 GetPosition(Type type = Type::Local) const override;
	float GetX(Type type = Type::Local) const override;
	float GetY(Type type = Type::Local) const override;
	float GetZ(Type type = Type::Local) const override; //

	Vector3 GetLocalPosition3D() const override; //
	Vector2 GetLocalPosition() const override;
	float   GetLocalX() const override;
	float   GetLocalY() const override;
	float   GetLocalZ() const override; //

	Vector3 GetGlobalPosition3D() const override; //
	Vector2 GetGlobalPosition() const override;
	float   GetGlobalX() const override;
	float   GetGlobalY() const override;
	float   GetGlobalZ() const override; //

	float	GetRotation() const;
	Vector3 GetRotation3D() const;

	Vector3 GetSize3D() const override; //
	Vector2 GetSize() const override;
	float GetWidth() const override;
	float GetHeight() const override;
	float GetDepth() const override; //

	Vector3 GetAnchorMin3D() const override;
	Vector3 GetAnchorMax3D() const override;
	Vector2 GetAnchorMin() const override;
	Vector2 GetAnchorMax() const override;
	float GetAnchorMinX() const override;
	float GetAnchorMinY() const override;
	float GetAnchorMinZ() const override;
	float GetAnchorMaxX() const override;
	float GetAnchorMaxY() const override;
	float GetAnchorMaxZ() const override;

	bool Contains(Vector2 const& p) const override;
	bool Contains(Vector3 const& p) const override; //

	Rect GetRect() const override;
	Cube GetCube() const override; //


	void AddRawXY(Vector2 const& add) override;
	void AddRawXYZ(Vector3 const& add) override; //
	void AddRawWH(Vector2 const& add) override;
	void AddRawWHD(Vector3 const& add) override; //

	Vector2 GetRawXY() const  override;
	Vector3 GetRawXYZ() const override;
	float GetRawX() const override;
	float GetRawY() const override;
	float GetRawZ() const override; //

	Vector2 GetRawWH() const override;
	Vector3 GetRawWHD() const override;
	float GetRawW() const override;
	float GetRawH() const override;
	float GetRawD() const override; //

	Anchor2D GetRawAnchor2D() override;
	Anchor3D GetRawAnchor3D() override;

private:
	Vector3 pos{ 0.f };
	Vector3 size{ 0.f };
	Vector3 rotation{ 0.f };
	Anchor3D anchor;
	Vector3 pivot{ 0.5f };

	void ShiftPoses(Vector3);
	static void ShiftPoses(std::unique_ptr<ITransform>&, Vector3);

	void Shift(Cube);
	static void Shift(std::unique_ptr<ITransform>&, Cube);

	void SetterPosition(Vector3 const& p) {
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
		if (anchor.Minimum.z == anchor.Maximum.z) { // posY, height
			SetZByPivot(p.y);
		}
		else { // top, bottom
			//SetBackByAnchor(p.y);
			std::cerr << "Transform3D::SetBackByAnchor not implemented\n";
		}
	}

	Vector3 GetterPosition() {
		Vector3 ret;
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
		if (anchor.Minimum.z == anchor.Maximum.z) { // posY, height
			ret.z = GetZByPivot();
		}
		else { // top, bottom
			//ret.z = GetTopByAnchor();
			std::cerr << "Transform3D::GetBackByAnchor not implemented\n";
		}
		return ret;
	}

	void SetterSize(Vector3 const& s) {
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
		if (anchor.Minimum.z == anchor.Maximum.z) { // posY, height
			SetHeightByPivot(s.z);
		}
		else { // top, bottom
			//SetBottomByAnchor(s.z);
			std::cerr << "Transform3D::SetFrontByAnchor not implemented\n";
		}
	}

	Vector3 GetterSize() {
		Vector3 ret;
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
		if (anchor.Minimum.z == anchor.Maximum.z) { // posY, height
			ret.z = GetDepth();
		}
		else { // top, bottom
			//ret.z = GetBottomByAnchor();
			std::cerr << "Transform3D::GetFrontByAnchor not implemented\n";
		}
		return ret;
	}

	CLASSREGISTER1(Transform3D)
	PATHFORCOMPONENT("2D/")
	PRIORITY(-1)

	//DEFINEMETHOD(SetterPosition)
	//DEFINEMETHOD(GetterPosition)

	//DEFINEMETHOD(SetterSize)
	//DEFINEMETHOD(GetterSize)

	DEFINEMETHOD(SetLocalPosition3D)
	DEFINEMETHOD(GetLocalPosition3D)

	DEFINEMETHOD(SetSize3D)
	DEFINEMETHOD(GetSize3D)

	//DEFINEVARSETTERGETTER(pos, SetterPosition, GetterPosition)
	//DEFINEVARSETTERGETTER(size, SetterSize, GetterSize)

	DEFINEVARSETTERGETTER(pos, SetLocalPosition3D, GetLocalPosition3D)
	DEFINEVARSETTERGETTER(size, SetSize3D, GetSize3D)

	//DEFINEVAR(pos)
	//DEFINEVAR(size)

	DEFINEVAR(anchor)
	DEFINEVAR(pivot)
	DEFINEVAR(rotation)
	CLASSREGISTER2
};