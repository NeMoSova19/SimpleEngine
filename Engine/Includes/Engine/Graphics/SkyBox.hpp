#pragma once
#include <Engine/Core/Component.hpp>
#include <Engine/Graphics/Vertex3D.hpp>
#include <Engine/Serialization/Serialization.hpp>

struct ENGINE_API SkyBox : GraphicComponent
{
	void Awake() override;
	void OnDrawAdvanced(std::shared_ptr<VertexAdvanced>&, RenderStates&);

	std::shared_ptr<Shader> shader;
	std::shared_ptr<GPUTexture> texture;

private:

	CLASSREGISTER1HPP(SkyBox)
	CLASSREGISTER2HPP;
};