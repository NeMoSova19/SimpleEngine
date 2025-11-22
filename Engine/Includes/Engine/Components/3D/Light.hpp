#pragma once
#include <Engine/Core/Component.hpp>
#include <Engine/Events/IEventOnEditable.hpp>
#include <glm/glm.hpp>

struct alignas(16) shader_light {
	glm::vec4 position{ 0.f, 0.f, 0.f, 1.f };  // offset 0
	glm::vec4 color{ 1.f, 1.f, 1.f, 0.8f };              // offset 16
	int isDeleted = 0;									// offset 32 (bool → int)
	int _pad0 = 0;										// offset 36
	int _pad1 = 0;										// offset 40
	int _pad2 = 0;										// offset 44
};

struct ENGINE_API Light : public GraphicComponent, public ITransformEditableHandler
{
	void Awake() override;
	void OnDestroy() override;

	void OnEditable(EditData) override;

	void OnDraft(Draft&) override;

	static void InitLightingSystem();       // вызывается один раз при старте
	static void ShutdownLightingSystem();   // вызывается один раз при завершении
private:

	RGBA col;
	void SetterColor(RGBA rgba);

	// --- [1] Статические методы и поля для SSBO
	static void UpdateAllBuffer();          // вызывается при любом изменении
	static void UpdateIndexBuffer(size_t i);          // вызывается при любом изменении


	size_t ind;
	static inline std::vector<shader_light> lights;
	static inline std::list<size_t> deleted_lights;
	static inline unsigned int ssbo = 0;    // OpenGL SSBO handle

	CLASSREGISTER1(Light)
	PATHFORCOMPONENT("3D/")
	DEFINEMETHOD(SetterColor)
	DEFINEVARSETTER(col, SetterColor);
	CLASSREGISTER2
};