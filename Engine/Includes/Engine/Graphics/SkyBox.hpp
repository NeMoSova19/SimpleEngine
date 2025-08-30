#pragma once
#include <Engine/Core/Component.hpp>
#include <Engine/Graphics/Vertex3D.hpp>
#include <Engine/Serialization/Serialization.hpp>

struct SkyBox : GraphicComponent
{
	void Awake() override;
	void OnDraw3D(std::shared_ptr<Vertex3DArray>&, RenderStates&) override;

	std::shared_ptr<Shader> shader;
	std::shared_ptr<GPUTexture> texture;

private:

	CLASSREGISTER1(SkyBox)
	PATHFORCOMPONENT("3D/")
	ADDBASES(Component)
	DEFINEVAR(shader)
	DEFINEVAR(texture)
	CLASSREGISTER2;
};