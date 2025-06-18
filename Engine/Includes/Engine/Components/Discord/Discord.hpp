#pragma once
#include <Engine/Core/Component.hpp>
#include <Discord/discord.h>
#pragma comment (lib, "discord.lib")

struct Discord : public Component {
	
	bool isInitialized{ false };

	void Start() override;

	void FixedUpdate() override;

	void OnDestroy() override;

	DiscordState state;

	CLASSREGISTER1(Discord)
		PATHFORCOMPONENT("Third party/")
	ADDBASES(Discord, Component)
	CLASSREGISTER2(Discord)
};