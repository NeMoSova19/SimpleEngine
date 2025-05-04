#pragma once
#include <glm/gtc/type_ptr.hpp>
#include <Engine/Core/Vector2.hpp>

class View2D
{
public:
	View2D() = default;

	// setters
	void SetPosition(Vector2 pos);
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

private:
	glm::vec2 position{ 0 }; // global world
	float rotation{ 0.f }; // in radians
	float height{ 100.f }; // real height
	float aspect{ 1.f }; // render target aspect
	float scale{ 1.f };
	mutable bool needUpdateProj{ true };
	mutable bool needUpdateView{ true };

	mutable glm::mat4 projectionMatrix{ 1 };
	mutable glm::mat4 viewMatrix{ 1 };

	void UpdateProjection() const;
	void UpdateView() const;
};

//#include <Engine/Core/Vector3.hpp>
//
//class View3D
//{
//public:
//	// setters
//	void SetPosition(Vector3 pos);
//	void SetRotation(Vector3 angle);
//	void SetHeight(float h);
//	void SetFOV(float fov);
//
//	// getters
//	Vector3 GetPosition() const;
//	Vector3 GetRotation() const;
//	float GetHeight() const;
//	float GetFOV() const;
//
//	const glm::mat4& GetProjectionMatrix() const;
//	const glm::mat4& GetViewMatrix() const;
//
//private:
//	glm::vec3 position; // global world
//	glm::vec3 rotation; // in radians
//	float height; // real height
//	float fov; // render target aspect
//
//	glm::mat4 projectionMatrix;
//	glm::mat4 viewMatrix;
//
//	void UpdateProjection();
//	void UpdateView();
//};

