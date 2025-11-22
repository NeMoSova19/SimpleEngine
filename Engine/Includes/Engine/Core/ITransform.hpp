#pragma once
#include <Engine/Core/Component.hpp>
#include <Engine/Core/Vector2.hpp>
#include <Engine/Core/Vector3.hpp>
#include <Engine/Core/Rect.hpp>
#include <Engine/Core/Cube.hpp>
#include <cstdint>

struct Anchor2D;
struct Anchor3D;

struct ENGINE_API ITransform : Component
{
	virtual ~ITransform() = default;
	enum class Type : uint8_t { Local, Global };

	enum class Point : uint8_t {
		LU, CU, RU, LC, CC, RC, LD, CD, RD,
		TL = LU, TM = CU, TR = RU,
		ML = LC, C = CC, MR = RC,
		BL = LD, BM = CD, BR = RD
	};

	//|===================================================| 2D |===================================================|\\
	//|																											   |\\
	//|===================================================| 3D |===================================================|\\

	struct Point2D
	{
		static inline Vector2 _00{ 0.f,   0.f  };
		static inline Vector2 _01{ 0.f,   0.5f };
		static inline Vector2 _10{ 0.5f,  0.f  };
		static inline Vector2 _11{ 0.5f,  0.5f };
		static inline Vector2 _20{ 1.f,   0.f  };
		static inline Vector2 _02{ 0.f,   1.f  };
		static inline Vector2 _22{ 1.f,   1.f  };
		static inline Vector2 _21{ 1.f,   0.5f };
		static inline Vector2 _12{ 0.5f,  1.f  };
	};

	struct Point3D
	{
		static inline Vector3 _000{ 0.f,   0.f,   0.f  };
		static inline Vector3 _010{ 0.f,   0.5f,  0.f  };
		static inline Vector3 _100{ 0.5f,  0.f,   0.f  };
		static inline Vector3 _110{ 0.5f,  0.5f,  0.f  };
		static inline Vector3 _200{ 1.f,   0.f,   0.f  };
		static inline Vector3 _020{ 0.f,   1.f,   0.f  };	  	    
		static inline Vector3 _220{ 1.f,   1.f,   0.f  };
		static inline Vector3 _210{ 1.f,   0.5f,  0.f  };
		static inline Vector3 _120{ 0.5f,  1.f,   0.f  };

		static inline Vector3 _001{ 0.f,   0.f,   0.5f };
		static inline Vector3 _011{ 0.f,   0.5f,  0.5f };
		static inline Vector3 _101{ 0.5f,  0.f,   0.5f };
		static inline Vector3 _111{ 0.5f,  0.5f,  0.5f };
		static inline Vector3 _201{ 1.f,   0.f,   0.5f };
		static inline Vector3 _021{ 0.f,   1.f,   0.5f };
		static inline Vector3 _221{ 1.f,   1.f,   0.5f };
		static inline Vector3 _211{ 1.f,   0.5f,  0.5f };
		static inline Vector3 _121{ 0.5f,  1.f,   0.5f };

		static inline Vector3 _002{ 0.f,   0.f,   1.f  };
		static inline Vector3 _012{ 0.f,   0.5f,  1.f  };
		static inline Vector3 _102{ 0.5f,  0.f,   1.f  };
		static inline Vector3 _112{ 0.5f,  0.5f,  1.f  };
		static inline Vector3 _202{ 1.f,   0.f,   1.f  };
		static inline Vector3 _022{ 0.f,   1.f,   1.f  };
		static inline Vector3 _222{ 1.f,   1.f,   1.f  };
		static inline Vector3 _212{ 1.f,   0.5f,  1.f  };
		static inline Vector3 _122{ 0.5f,  1.f,   1.f  };
	};

	//|===================================================| 2D |===================================================|\\
	// Set
	virtual void SetPosition(Vector3 const& p, Type type = Type::Local) = 0; //
	virtual void SetPosition(Vector2 const& p, Type type = Type::Local) = 0;
	virtual void SetX(float x, Type type = Type::Local) = 0;
	virtual void SetY(float y, Type type = Type::Local) = 0;
	virtual void SetZ(float z, Type type = Type::Local) = 0; //
	
	virtual void SetLocalPosition3D(Vector3 const& p) = 0; //
	virtual void SetLocalPosition(Vector2 const& p) = 0;
	virtual void SetLocalX(float x) = 0;
	virtual void SetLocalY(float y) = 0;
	virtual void SetLocalZ(float z) = 0;
	
	virtual void SetGlobalPosition(Vector3 const& p) = 0; //
	virtual void SetGlobalPosition(Vector2 const& p) = 0;
	virtual void SetGlobalX(float x) = 0;
	virtual void SetGlobalY(float y) = 0;
	virtual void SetGlobalZ(float z) = 0;

	virtual void SetRotation(float oz) = 0;
	virtual void SetRotation(Vector3 oxyz) = 0;
	
	virtual void SetBorderPosition(Vector2 const& p, Type type = Type::Local, Point your_point = Point::CC, Point parent_point = Point::CC) = 0;
	virtual void SetGlobalBorderPosition(Vector2 const& p, Point your_point = Point::CC, Point parent_point = Point::CC) = 0;
	virtual void SetLocalBorderPosition(Vector2 const& p, Point your_point = Point::CC, Point parent_point = Point::CC) = 0;
	
	virtual void SetBorderPosition(Vector3 const& p, Type type = Type::Local, Vector3 your_point = Point3D::_111) = 0; //
	virtual void SetGlobalBorderPosition(Vector3 const& p, Vector3 your_point = Point3D::_111) = 0; //
	virtual void SetLocalBorderPosition(Vector3 const& p, Vector3 your_point = Point3D::_111) = 0; //

	virtual void SetSize3D(Vector3 const& p) = 0; //
	virtual void SetSize(Vector2 const& p) = 0;
	virtual void SetWidth(float x) = 0;
	virtual void SetHeight(float y) = 0;
	virtual void SetDepth(float z) = 0; //
	
	virtual void SetAnchor(float x_min, float y_min, float x_max, float y_max) = 0;
	virtual void SetAnchor(float x_min, float y_min, float x_max, float y_max, float z_min, float z_max) = 0;
	virtual void SetAnchorMin(float x, float y) = 0;
	virtual void SetAnchorMax(float x, float y) = 0;
	virtual void SetAnchorMin(float x, float y, float z) = 0;
	virtual void SetAnchorMax(float x, float y, float z) = 0;
	virtual void SetAnchorMinX(float x) = 0;
	virtual void SetAnchorMinY(float y) = 0;
	virtual void SetAnchorMinZ(float z) = 0;
	virtual void SetAnchorMaxX(float x) = 0;
	virtual void SetAnchorMaxY(float y) = 0;
	virtual void SetAnchorMaxZ(float z) = 0;


	 //
	virtual void SetLeftByAnchor(float left) = 0;
	virtual void SetTopByAnchor(float top) = 0;
	virtual void SetRightByAnchor(float right) = 0;
	virtual void SetBottomByAnchor(float bottom) = 0;

	virtual void SetXByPivot(float x) = 0;
	virtual void SetYByPivot(float y) = 0;
	virtual void SetZByPivot(float z) = 0; //

	virtual void SetWidthByPivot(float width) = 0;
	virtual void SetHeightByPivot(float height) = 0;
	virtual void SetDepthByPivot(float depth) = 0; //

 

	virtual float GetLeftByAnchor() const = 0;
	virtual float GetTopByAnchor() const = 0;
	virtual float GetRightByAnchor() const = 0;
	virtual float GetBottomByAnchor() const = 0;

	virtual float GetXByPivot() const  = 0;
	virtual float GetYByPivot() const  = 0;
	virtual float GetZByPivot() const = 0; //

 // Move
	virtual void Move(Vector3 const& p) = 0; //
	virtual void Move(Vector2 const& p) = 0;
	virtual void MoveX(float x) = 0;
	virtual void MoveY(float y) = 0;
	virtual void MoveZ(float z) = 0; //



 // Get
	virtual Vector3 GetParentGlobalPosition3DByAnchor() const = 0;
	virtual Vector2 GetParentGlobalPositionByAnchor() const = 0;

	virtual Vector3 GetPosition3D(Type type = Type::Local) const = 0; //
	virtual Vector2 GetPosition(Type type = Type::Local) const = 0;
	virtual float GetX(Type type = Type::Local) const  = 0;
	virtual float GetY(Type type = Type::Local) const  = 0;
	virtual float GetZ(Type type = Type::Local) const = 0; //

	virtual Vector3 GetLocalPosition3D() const = 0; //
	virtual Vector2 GetLocalPosition() const = 0;
	virtual float   GetLocalX() const  = 0;
	virtual float   GetLocalY() const  = 0;
	virtual float   GetLocalZ() const = 0; //

	virtual float	GetRotation() const  = 0;
	virtual Vector3 GetRotation3D() const  = 0;

	virtual Vector3 GetGlobalPosition3D() const = 0; //
	virtual Vector2 GetGlobalPosition() const = 0;
	virtual float   GetGlobalX() const  = 0;
	virtual float   GetGlobalY() const  = 0;
	virtual float   GetGlobalZ() const = 0; //
 
	virtual Vector3 GetSize3D() const = 0; //
	virtual Vector2 GetSize() const = 0;
	virtual float GetWidth() const = 0;
	virtual float GetHeight() const = 0;
	virtual float GetDepth() const = 0; //
 
	virtual Vector3 GetAnchorMin3D() const = 0;
	virtual Vector3 GetAnchorMax3D() const = 0;
	virtual Vector2 GetAnchorMin() const = 0;
	virtual Vector2 GetAnchorMax() const = 0;
	virtual float GetAnchorMinX() const = 0;
	virtual float GetAnchorMinY() const = 0;
	virtual float GetAnchorMinZ() const = 0;
	virtual float GetAnchorMaxX() const = 0;
	virtual float GetAnchorMaxY() const = 0;
	virtual float GetAnchorMaxZ() const = 0;


	virtual bool Contains(Vector2 const& p) const = 0;
	virtual bool Contains(Vector3 const& p) const = 0; //

	virtual Rect GetRect() const = 0;
	virtual Cube GetCube() const = 0; //


	virtual void AddRawXY(Vector2 const& add) = 0;
	virtual void AddRawXYZ(Vector3 const& add) = 0; //
	virtual void AddRawWH(Vector2 const& add) = 0;
	virtual void AddRawWHD(Vector3 const& add) = 0; //

	virtual Vector2 GetRawXY() const = 0;
	virtual Vector3 GetRawXYZ() const = 0;
	virtual float GetRawX() const = 0;
	virtual float GetRawY() const = 0;
	virtual float GetRawZ() const = 0; //

	virtual Vector2 GetRawWH() const = 0;
	virtual Vector3 GetRawWHD() const = 0;
	virtual float GetRawW() const = 0;
	virtual float GetRawH() const = 0;
	virtual float GetRawD() const = 0; //

	virtual Anchor2D GetRawAnchor2D() = 0;
	virtual Anchor3D GetRawAnchor3D() = 0;

// special
	static bool PopTransformUpdate();

protected:
	static inline bool isTransformUpdated{ false };

};