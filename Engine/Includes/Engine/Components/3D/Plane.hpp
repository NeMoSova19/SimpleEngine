#pragma once
#include <Engine/Core/Component.hpp>
#include <Engine/Events/IEventOnEditable.hpp>

struct ENGINE_API Plane : public virtual GraphicComponent, public ITransformEditableHandler
{
	void Awake() override;

	void OnEditable(EditData) override;

	void OnDrawAdvanced(std::shared_ptr<VertexAdvanced>&, RenderStates&) override;

	RGBA color;
	std::shared_ptr<Shader> shader;
	std::shared_ptr<GPUTexture> texture;
	std::shared_ptr<GPUTexture> normalMap;
	std::shared_ptr<GPUTexture> roughnessMap;
	std::shared_ptr<GPUTexture> metallicMap;
	std::shared_ptr<GPUTexture> aoMap;

private:
	RGBA prevColor;

	void Load();
	void ReColor();

	CLASSREGISTER1HPP(Plane)
	CLASSREGISTER2HPP
};

