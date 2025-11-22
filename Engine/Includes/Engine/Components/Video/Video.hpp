#pragma once
#include <Engine/Core/Component.hpp>
#include <Engine/Graphics/RenderTexture.hpp>

struct ENGINE_API Video : public Component
{

	void Update() override {

	}

	bool isStopped{ true };
	std::shared_ptr<RenderTexture> renderTexture;


	CLASSREGISTER1(Video)
	DEFINEVAR(isStopped)
	DEFINEVAR(renderTexture)
	CLASSREGISTER2
};