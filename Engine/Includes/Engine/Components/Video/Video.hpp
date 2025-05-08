#pragma once
#include <Engine/Core/Component.hpp>
#include <Engine/Graphics/RenderTexture.hpp>

struct Video : public Component
{

	void Update() override {

	}

	bool isStopped{ true };
	std::shared_ptr<RenderTexture> renderTexture;


	CLASSREGISTER1(Video)
	DEFINEVAR(Video, isStopped)
	DEFINEVAR(Video, renderTexture)
	CLASSREGISTER2(Video)
};