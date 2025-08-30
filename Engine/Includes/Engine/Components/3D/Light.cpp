#include <Engine/Core/ITransform.hpp>
#include <Engine/Components/3D/Light.hpp>
#include <Engine/Core/GameObject.hpp>
#include <GL/glew.h>

struct GPU_LightBlockHeader {
	int numLights;
	int _pad0;
	int _pad1;
	int _pad2;
};

void Light::Awake() {
	bool isRebirth{ false };

	if (deleted_lights.empty()) {
		ind = lights.size();
		lights.emplace_back(shader_light());
	}
	else {
		ind = deleted_lights.front();
		deleted_lights.pop_front();
		lights[ind] = shader_light();
		isRebirth = true;
	}

	auto pos3d = GetGameObject()->transform->GetGlobalPosition3D();
	auto& l_pos = lights[ind].position;
	l_pos.x = pos3d.x;
	l_pos.y = pos3d.y;
	l_pos.z = pos3d.z;

	auto& l_color = lights[ind].color;
	l_color.r = col.r;
	l_color.g = col.g;
	l_color.b = col.b;
	l_color.a = col.a;

	if (isRebirth) {
		UpdateIndexBuffer(ind);
	}
	else {
		UpdateAllBuffer();
	}
}

void Light::OnDestroy() {
	lights[ind].isDeleted = true;
	deleted_lights.emplace_back(ind);
	UpdateIndexBuffer(ind);
}

void Light::OnEditable(EditData)
{
	auto pos3d = GetGameObject()->transform->GetGlobalPosition3D();
	auto& l_pos = lights[ind].position;
	l_pos.x = pos3d.x;
	l_pos.y = pos3d.y;
	l_pos.z = pos3d.z;
	UpdateIndexBuffer(ind);
}

void Light::OnDraft(Draft& draft)
{
	draft.SetColor(RGBA::Red);


	draft.DrawIcon(Draft::IconType::Light, GetGameObject()->transform->GetGlobalPosition3D()); 
}

void Light::InitLightingSystem() {
	GPU_LightBlockHeader header = { static_cast<int>(lights.size()), 0, 0, 0 };

	glGenBuffers(1, &ssbo);
	glBindBuffer(GL_SHADER_STORAGE_BUFFER, ssbo);
	//glBufferData(GL_SHADER_STORAGE_BUFFER, 1, nullptr, GL_DYNAMIC_DRAW); // временно
	glBufferData(GL_SHADER_STORAGE_BUFFER, sizeof(header), nullptr, GL_DYNAMIC_DRAW);
	glBufferSubData(GL_SHADER_STORAGE_BUFFER, 0, sizeof(header), &header);
	glBindBufferBase(GL_SHADER_STORAGE_BUFFER, 1, ssbo); // binding = 1
}

void Light::ShutdownLightingSystem() {
	glDeleteBuffers(1, &ssbo);
	ssbo = 0;
	lights.clear();
}

void Light::SetterColor(RGBA rgba)
{
	col = rgba;

	auto& l_color = lights[ind].color;
	l_color.r = col.r;
	l_color.g = col.g;
	l_color.b = col.b;
	l_color.a = col.a;

	UpdateIndexBuffer(ind);
}

void Light::UpdateAllBuffer() {
	GPU_LightBlockHeader header = { static_cast<int>(lights.size()), 0, 0, 0 };

	glBindBuffer(GL_SHADER_STORAGE_BUFFER, ssbo);
	glBufferData(GL_SHADER_STORAGE_BUFFER, sizeof(header) + sizeof(shader_light) * lights.size(), nullptr, GL_DYNAMIC_DRAW); // пересоздание

	glBufferSubData(GL_SHADER_STORAGE_BUFFER, 0, sizeof(header), &header);

	if (!lights.empty()) {
		glBufferSubData(GL_SHADER_STORAGE_BUFFER, sizeof(header), sizeof(shader_light) * lights.size(), lights.data());
	}

	glMemoryBarrier(GL_SHADER_STORAGE_BARRIER_BIT);
}

void Light::UpdateIndexBuffer(size_t i) {
	GPU_LightBlockHeader header = { static_cast<int>(lights.size()), 0, 0, 0 };

	glBindBuffer(GL_SHADER_STORAGE_BUFFER, ssbo);

	if (!lights.empty()) {
		glBufferSubData(GL_SHADER_STORAGE_BUFFER, sizeof(GPU_LightBlockHeader) + sizeof(shader_light) * i, sizeof(shader_light), &lights[i]);
	}

	glMemoryBarrier(GL_SHADER_STORAGE_BARRIER_BIT);
}

