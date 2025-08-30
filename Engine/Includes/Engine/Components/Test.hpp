#pragma once
#include <Engine/Core/Component.hpp>
#include <Engine/Events/IEventOnEditable.hpp>

struct Test : public virtual GraphicComponent, public ITransformEditableHandler
{
	void Awake() override;

	void OnEditable(EditData) override;

	void OnDraw3D(std::shared_ptr<Vertex3DArray>&, RenderStates&) override;

	std::shared_ptr<Shader> shader;

private:

	CLASSREGISTER1(Test)
	PATHFORCOMPONENT("3D/")
	DEFINEVAR(shader)
	CLASSREGISTER2
};