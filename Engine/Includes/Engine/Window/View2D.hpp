#pragma once
#include <Engine/Core/Vector2.hpp>
#include <glm/gtc/type_ptr.hpp>

class View3D;

class ENGINE_API View2D
{
	friend View3D;
public:
	View2D() = default;

	// setters
	void SetPosition(Vector2 pos);
	void Move(Vector2 delta);
	void SetRotation(float angle);
	void SetHeight(float h);
	void SetAspectRatio(float ar);
	void SetScale(float s);

	// getters
	Vector2 GetPosition() const;
	float GetRotation() const;
	float GetHeight() const;
	float GetWidth() const;
	Vector2 GetSize() const;
	float GetAspectRatio() const;
	float GetScale() const;

	const glm::mat4& GetProjectionMatrix() const;
	const glm::mat4& GetViewMatrix() const;

	/// <summary>
	/// 
	/// </summary>
	/// <param name="screenPoint">-1..1</param>
	/// <returns></returns>
	glm::vec2 ScreenToWorld(const Vector2& screenPoint) const;

	void ZoomToPoint(float newScale, const Vector2& screenPoint);

	void CopyFromView3D(View3D const& view);

private:
	glm::vec2 position{ 0 };// global world
	float rotation{ 0.f };	// in radians
	float height{ 100.f };	// real height
	float aspect{ 1.f };	// render target aspect
	float scale{ 1.f };

	mutable bool needUpdateProj{ true };
	mutable bool needUpdateView{ true };

	mutable glm::mat4 projectionMatrix{ 1 };
	mutable glm::mat4 viewMatrix{ 1 };

	void UpdateProjection() const;
	void UpdateView() const;
};

class ENGINE_API View
{
public:
	enum Type {
		Orthographic, // 2D
		Perspective, // 3D
	};

	enum Dimension {
		_2D,
		_3D,
	};

public:
	View() = default;

	// setters
	void SetPosition(Vector2 pos);	 // XY
	void SetPosition(Vector3 pos);	 // XYZ
									 
	void Move(Vector2 delta);		 // XY
	void Move(Vector3 delta);		 // XYZ
	void MoveForward(Vector3 delta); // XYZ

	void SetRotationZ(float angle);	 // Z
	void SetRotation(Vector3 angle); // XYZ

	void AddRotationZ(float angle);	 // Z
	void AddRotation(Vector3 angle); // XYZ

	void SetAspectRatio(float aspect); // UV

	void SetHeight(float h); // 2D
	void SetScale(float s);  // 2D / 3D

	void SetFOV(float fov);	 // 3D

	void SetType(Type type);

	void SetDimension(Dimension dim);

	// getters
	Vector2 GetPosition2D() const;
	Vector3 GetPosition() const;
	glm::vec2 GetGlmPosition2D() const;
	glm::vec3 GetGlmPosition() const;

	float GetRotationZ() const;
	glm::quat GetGlmQuaternion() const;

	float GetHeight() const;  // 2D
	float GetWidth() const;	  // 2D
	Vector2 GetSize() const;  // 2D

	float GetAspectRatio() const;

	float GetScale() const;   // 2D / 3D

	float GetFOV() const;	  // 3D

	Type GetType() const;

	Dimension GetDimension() const;

	const glm::mat4& GetProjectionMatrix() const;
	const glm::mat4& GetViewMatrix() const;

	/// <param name="screenPoint">-1..1</param>
	glm::vec2 ScreenToWorld(const Vector2& screenPoint) const;

	void ZoomToPoint(float newScale, const Vector2& screenPoint);

private:
	Type type{ Type::Orthographic };
	Dimension dimension{ Dimension::_2D };
	glm::vec3 position{ 0.f,0.f,0.f };
	glm::quat orientation{ 1.f, 0.f, 0.f, 0.f };

	float aspect{ 1.f };	// render target aspect

	float height{ 100.f };	// real height
	float scale{ 1.f };		// scale / zoom
	float fov{ 1.f };		// fov in radians

	mutable bool needUpdateProj{ true };
	mutable bool needUpdateView{ true };

	mutable glm::mat4 projectionMatrix{ 1 };
	mutable glm::mat4 viewMatrix{ 1 };

	void UpdateProjection() const;
	void UpdateView() const;
};