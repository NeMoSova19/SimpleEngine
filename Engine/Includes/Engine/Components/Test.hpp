#pragma once
#include <Engine/Core/Component.hpp>
#include <Engine/Events/IEventOnEditable.hpp>

struct ENGINE_API Test : public virtual GraphicComponent, public ITransformEditableHandler
{
	void Awake() override;

	void OnEditable(EditData) override;

	void OnDrawAdvanced(std::shared_ptr<VertexAdvanced>&, RenderStates&) override;

	std::shared_ptr<Shader> shader;

private:

	CLASSREGISTER1HPP(Test)
	CLASSREGISTER2HPP
};