#pragma once
#include <Engine/Core/Vector3.hpp>
//#include <glm/gtc/type_ptr.hpp>
#define GLM_FORCE_RADIANS
#include <glm/glm.hpp>

class View3D
{
public:
	View3D();

	// setters
	void SetPosition(Vector3 pos);
	void Move(Vector3 dir);
	void AddRotation(Vector3 angle);
	void SetRotation(Vector3 angle);
	void SetAspectRatio(float aspect);
	void SetFOV(float fov);

	// getters
	Vector3 GetPosition() const;
	glm::vec3 GetGlmPosition() const;
	glm::mat4 GetGlmRotation() const;
	float GetAspectRatio() const;
	float GetFOV() const;

	const glm::mat4& GetProjectionMatrix() const;
	const glm::mat4& GetViewMatrix() const;

private:
	//glm::vec3 rotation{1.f,1.f,1.f};	// in radians
	//float height{ 500.f };		// real height

	float fov{ 1.f };			// fov in radians
	float ar{ 1920.f / 1080.f };

	glm::vec3 front{};
	glm::vec3 up{};
	glm::vec3 right{};
	glm::vec3 dir{};

	glm::vec3 position{ 0.f,0.f,0.f };

	float zoom{ 1.0f };
	glm::mat4 rotation{ 1.0f };
	//bool perspective{ true };
	//bool flipped{ false };
	//float near{ 0.05f };
	//float far{ 1e4 };

	mutable bool needUpdateProj{ true };
	mutable bool needUpdateView{ true };

	mutable glm::mat4 projectionMatrix;
	mutable glm::mat4 viewMatrix;

	void UpdateProjection() const;
	void UpdateView() const;

	void UpdateVectors();
};